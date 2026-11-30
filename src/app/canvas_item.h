#pragma once

#include <QBuffer>
#include <QColor>
#include <QElapsedTimer>
#include <QImage>
#include <QPainter>
#include <QPixmap>
#include <QPointer>
#include <QQuickItem>
#include <QQuickPaintedItem>
#include <QSGSimpleTextureNode>
#include <QSGTexture>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <memory>

#include "file_dialog_provider.h"

#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/eyedropper.h"
#include "golden/flood_fill.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"
#include "golden/selection.h"
#include "golden/shapes.h"
#include "golden/stickers.h"
#include "golden/effects.h"

void registerGoldenPaintTypes();

class GoldenCanvasItem : public QQuickItem {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int canvasWidth READ canvasWidth NOTIFY canvasWidthChanged)
    Q_PROPERTY(int canvasHeight READ canvasHeight NOTIFY canvasHeightChanged)
    Q_PROPERTY(qreal viewportWidth READ viewportWidth WRITE setViewportWidth NOTIFY viewportSizeChanged)
    Q_PROPERTY(qreal viewportHeight READ viewportHeight WRITE setViewportHeight NOTIFY viewportSizeChanged)
    Q_PROPERTY(qreal minZoom READ minZoom NOTIFY zoomLimitsChanged)
    Q_PROPERTY(qreal maxZoom READ maxZoom NOTIFY zoomLimitsChanged)
    Q_PROPERTY(qreal zoom READ zoom WRITE setZoom NOTIFY zoomChanged)
    Q_PROPERTY(bool pixelGridVisible READ pixelGridVisible NOTIFY zoomChanged)
    Q_PROPERTY(bool hasHoverPixel READ hasHoverPixel NOTIFY hoverChanged)
    Q_PROPERTY(int hoverX READ hoverX NOTIFY hoverChanged)
    Q_PROPERTY(int hoverY READ hoverY NOTIFY hoverChanged)
    Q_PROPERTY(qreal lastPressure READ lastPressure NOTIFY lastPressureChanged)
    Q_PROPERTY(QStringList recentFiles READ recentFiles NOTIFY recentFilesChanged)
    Q_PROPERTY(int defaultCanvasWidth READ defaultCanvasWidth WRITE setDefaultCanvasWidth NOTIFY settingsChanged)
    Q_PROPERTY(int defaultCanvasHeight READ defaultCanvasHeight WRITE setDefaultCanvasHeight NOTIFY settingsChanged)
    Q_PROPERTY(bool defaultCanvasTransparent READ defaultCanvasTransparent WRITE setDefaultCanvasTransparent NOTIFY settingsChanged)
    Q_PROPERTY(bool showPixelGridSetting READ showPixelGridSetting WRITE setShowPixelGridSetting NOTIFY settingsChanged)
    Q_PROPERTY(bool darkMode READ darkMode WRITE setDarkMode NOTIFY settingsChanged)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
    Q_PROPERTY(bool languageChosen READ languageChosen WRITE setLanguageChosen NOTIFY languageChanged)
    Q_PROPERTY(int autoSaveIntervalSec READ autoSaveIntervalSec WRITE setAutoSaveIntervalSec NOTIFY settingsChanged)
    Q_PROPERTY(bool hasRecoverySession READ hasRecoverySession NOTIFY recoveryChanged)
    Q_PROPERTY(qreal panX READ panX WRITE setPanX NOTIFY panXChanged)
    Q_PROPERTY(qreal panY READ panY WRITE setPanY NOTIFY panYChanged)
    Q_PROPERTY(QString currentFilePath READ currentFilePath WRITE setCurrentFilePath NOTIFY currentFilePathChanged)
    Q_PROPERTY(bool isModified READ isModified WRITE setIsModified NOTIFY isModifiedChanged)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY canUndoChanged)
    Q_PROPERTY(bool canRedo READ canRedo NOTIFY canRedoChanged)
    Q_PROPERTY(int historyCount READ historyCount NOTIFY historyChanged)
    Q_PROPERTY(int historyIndex READ historyIndex NOTIFY historyChanged)
    Q_PROPERTY(int currentTool READ currentTool WRITE setCurrentTool NOTIFY currentToolChanged)
    Q_PROPERTY(QColor activeColor READ activeColor WRITE setActiveColor NOTIFY activeColorChanged)
    Q_PROPERTY(int brushSize READ brushSize WRITE setBrushSize NOTIFY brushSizeChanged)
    Q_PROPERTY(int brushOpacity READ brushOpacity WRITE setBrushOpacity NOTIFY brushOpacityChanged)
    Q_PROPERTY(int eraserSize READ eraserSize WRITE setEraserSize NOTIFY eraserSizeChanged)
    Q_PROPERTY(bool pixelPerfectStroke READ pixelPerfectStroke WRITE setPixelPerfectStroke NOTIFY pixelPerfectStrokeChanged)
    Q_PROPERTY(bool pixelSquareTip READ pixelSquareTip WRITE setPixelSquareTip NOTIFY pixelSquareTipChanged)
    Q_PROPERTY(bool shiftPressed READ shiftPressed WRITE setShiftPressed NOTIFY shiftPressedChanged)
    Q_PROPERTY(int fillTolerance READ fillTolerance WRITE setFillTolerance NOTIFY fillToleranceChanged)
    Q_PROPERTY(bool fillContiguous READ fillContiguous WRITE setFillContiguous NOTIFY fillContiguousChanged)
    Q_PROPERTY(bool shapePixelPerfect READ shapePixelPerfect WRITE setShapePixelPerfect NOTIFY shapeOptionsChanged)
    Q_PROPERTY(bool resampleNearestNeighbor READ resampleNearestNeighbor WRITE setResampleNearestNeighbor NOTIFY resampleNearestNeighborChanged)
    Q_PROPERTY(QVariantList paletteColors READ paletteColors NOTIFY paletteColorsChanged)
    Q_PROPERTY(bool hasSelection READ hasSelection NOTIFY selectionChanged)
    Q_PROPERTY(bool hasFloatingSelection READ hasFloatingSelection NOTIFY selectionChanged)
    Q_PROPERTY(QRect selectionRect READ selectionRect NOTIFY selectionChanged)
    Q_PROPERTY(qreal selectionRotation READ selectionRotation WRITE setSelectionRotation NOTIFY selectionChanged)
    Q_PROPERTY(bool selectionFlipH READ selectionFlipH NOTIFY selectionChanged)
    Q_PROPERTY(bool selectionFlipV READ selectionFlipV NOTIFY selectionChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(bool cropActive READ cropActive NOTIFY cropChanged)
    Q_PROPERTY(QRect cropRect READ cropRect NOTIFY cropChanged)
    Q_PROPERTY(int cropAspectPreset READ cropAspectPreset WRITE setCropAspectPreset NOTIFY cropChanged)
    Q_PROPERTY(bool cropLockAspect READ cropLockAspect WRITE setCropLockAspect NOTIFY cropChanged)
    Q_PROPERTY(bool showCanvas READ showCanvas WRITE setShowCanvas NOTIFY showCanvasChanged)
    Q_PROPERTY(bool canvasTransparent READ canvasTransparent WRITE setCanvasTransparent NOTIFY canvasTransparentChanged)
    Q_PROPERTY(int canvasResizeAnchor READ canvasResizeAnchor WRITE setCanvasResizeAnchor NOTIFY canvasResizeAnchorChanged)

    Q_PROPERTY(int layerCount READ layerCount NOTIFY layersChanged)
    Q_PROPERTY(int activeLayerIndex READ activeLayerIndex NOTIFY activeLayerChanged)
    Q_PROPERTY(bool activeLayerHidden READ isActiveLayerHidden NOTIFY activeLayerChanged)
    Q_PROPERTY(QString activeLayerName READ activeLayerName NOTIFY activeLayerChanged)
    Q_PROPERTY(int activeLayerOpacity READ activeLayerOpacity WRITE setActiveLayerOpacity NOTIFY activeLayerChanged)
    Q_PROPERTY(int activeLayerBlendMode READ activeLayerBlendMode WRITE setActiveLayerBlendMode NOTIFY activeLayerChanged)
    Q_PROPERTY(QVariantList layersList READ layersList NOTIFY layersChanged)

    Q_PROPERTY(bool lastStrokeRecomposedFull READ lastStrokeRecomposedFull NOTIFY lastStrokeChanged)
    Q_PROPERTY(QRect lastUpdatedRegion READ lastUpdatedRegion NOTIFY lastStrokeChanged)
    Q_PROPERTY(int lastCompositePixelCount READ lastCompositePixelCount NOTIFY lastStrokeChanged)

    Q_PROPERTY(QStringList fontFamilies READ fontFamilies CONSTANT)
    Q_PROPERTY(QString textFontFamily READ textFontFamily WRITE setTextFontFamily NOTIFY textOptionsChanged)
    Q_PROPERTY(int textFontSize READ textFontSize WRITE setTextFontSize NOTIFY textOptionsChanged)
    Q_PROPERTY(int textFontPixelSize READ textFontPixelSize NOTIFY textOptionsChanged)
    Q_PROPERTY(bool textBold READ textBold WRITE setTextBold NOTIFY textOptionsChanged)
    Q_PROPERTY(bool textItalic READ textItalic WRITE setTextItalic NOTIFY textOptionsChanged)
    Q_PROPERTY(bool textUnderline READ textUnderline WRITE setTextUnderline NOTIFY textOptionsChanged)
    Q_PROPERTY(bool textStrike READ textStrike WRITE setTextStrike NOTIFY textOptionsChanged)
    Q_PROPERTY(int textAlignment READ textAlignment WRITE setTextAlignment NOTIFY textOptionsChanged)
    Q_PROPERTY(bool textOpaqueBackground READ textOpaqueBackground WRITE setTextOpaqueBackground NOTIFY textOptionsChanged)
    Q_PROPERTY(QColor textBackgroundColor READ textBackgroundColor WRITE setTextBackgroundColor NOTIFY textOptionsChanged)
    Q_PROPERTY(qreal textRotation READ textRotation WRITE setTextRotation NOTIFY textBoxChanged)
    Q_PROPERTY(bool textBoxActive READ textBoxActive NOTIFY textBoxChanged)
    Q_PROPERTY(QRect textBoxRect READ textBoxRect NOTIFY textBoxChanged)
    Q_PROPERTY(QString textContent READ textContent WRITE setTextContent NOTIFY textBoxChanged)

    Q_PROPERTY(int shapeType READ shapeType WRITE setShapeType NOTIFY shapeOptionsChanged)
    Q_PROPERTY(bool shapeIsOpen READ shapeIsOpen NOTIFY shapeOptionsChanged)
    Q_PROPERTY(bool shapeHasStroke READ shapeHasStroke WRITE setShapeHasStroke NOTIFY shapeOptionsChanged)
    Q_PROPERTY(int shapeStrokeWidth READ shapeStrokeWidth WRITE setShapeStrokeWidth NOTIFY shapeOptionsChanged)
    Q_PROPERTY(QColor shapeStrokeColor READ shapeStrokeColor WRITE setShapeStrokeColor NOTIFY shapeOptionsChanged)
    Q_PROPERTY(int shapeStrokeOpacity READ shapeStrokeOpacity WRITE setShapeStrokeOpacity NOTIFY shapeOptionsChanged)
    Q_PROPERTY(bool shapeHasFill READ shapeHasFill WRITE setShapeHasFill NOTIFY shapeOptionsChanged)
    Q_PROPERTY(QColor shapeFillColor READ shapeFillColor WRITE setShapeFillColor NOTIFY shapeOptionsChanged)
    Q_PROPERTY(int shapeFillOpacity READ shapeFillOpacity WRITE setShapeFillOpacity NOTIFY shapeOptionsChanged)
    Q_PROPERTY(qreal shapeRotation READ shapeRotation WRITE setShapeRotation NOTIFY shapeBoxChanged)
    Q_PROPERTY(bool shapeFlipH READ shapeFlipH WRITE setShapeFlipH NOTIFY shapeBoxChanged)
    Q_PROPERTY(bool shapeFlipV READ shapeFlipV WRITE setShapeFlipV NOTIFY shapeBoxChanged)
    Q_PROPERTY(bool shapeBoxActive READ shapeBoxActive NOTIFY shapeBoxChanged)
    Q_PROPERTY(QRect shapeBoxRect READ shapeBoxRect NOTIFY shapeBoxChanged)
    Q_PROPERTY(bool shapeUseExplicitPoints READ shapeUseExplicitPoints NOTIFY shapeBoxChanged)
    Q_PROPERTY(QVariantList shapeControlPoints READ shapeControlPoints NOTIFY shapeBoxChanged)

    Q_PROPERTY(int stickerCategory READ stickerCategory WRITE setStickerCategory NOTIFY stickerCatalogChanged)
    Q_PROPERTY(QVariantList stickerCatalog READ stickerCatalog NOTIFY stickerCatalogChanged)
    Q_PROPERTY(bool stickerBoxActive READ stickerBoxActive NOTIFY stickerBoxChanged)
    Q_PROPERTY(QRect stickerBoxRect READ stickerBoxRect NOTIFY stickerBoxChanged)
    Q_PROPERTY(qreal stickerRotation READ stickerRotation WRITE setStickerRotation NOTIFY stickerBoxChanged)
    Q_PROPERTY(int stickerOpacity READ stickerOpacity WRITE setStickerOpacity NOTIFY stickerBoxChanged)
    Q_PROPERTY(bool stickerFlipH READ stickerFlipH WRITE setStickerFlipH NOTIFY stickerBoxChanged)
    Q_PROPERTY(bool stickerFlipV READ stickerFlipV WRITE setStickerFlipV NOTIFY stickerBoxChanged)

    Q_PROPERTY(int effectPreset READ effectPreset WRITE setEffectPreset NOTIFY effectOptionsChanged)
    Q_PROPERTY(int effectIntensity READ effectIntensity WRITE setEffectIntensity NOTIFY effectOptionsChanged)
    Q_PROPERTY(QVariantList effectPresetsList READ effectPresetsList CONSTANT)

public:
    enum Tool {
        BrushTool = 0,
        EraserTool = 1,
        FloodFillTool = 2,
        EyeDropperTool = 3,
        MarkerTool = 4,
        CalligraphyTool = 5,
        OilBrushTool = 6,
        WatercolorTool = 7,
        PixelPenTool = 8,
        GraphitePencilTool = 9,
        CrayonTool = 10,
        SprayCanTool = 11,
        SelectTool = 12,
        TextTool = 13,
        CropTool = 14,
        ShapeTool = 15,
        LassoTool = 16,
        StickerTool = 17
    };
    Q_ENUM(Tool)

    explicit GoldenCanvasItem(QQuickItem* parent = nullptr);

    int canvasWidth() const;
    int canvasHeight() const;
    qreal viewportWidth() const;
    void setViewportWidth(qreal w);
    qreal viewportHeight() const;
    void setViewportHeight(qreal h);
    qreal minZoom() const;
    qreal maxZoom() const;
    qreal zoom() const;
    void setZoom(qreal z);
    bool pixelGridVisible() const;
    qreal panX() const;
    void setPanX(qreal x);
    qreal panY() const;
    void setPanY(qreal y);
    bool canUndo() const;
    bool canRedo() const;
    int historyCount() const;
    int historyIndex() const;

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

    bool pixelPerfectStroke() const;
    void setPixelPerfectStroke(bool enabled);

    bool pixelSquareTip() const;
    void setPixelSquareTip(bool square);

    bool shiftPressed() const;
    void setShiftPressed(bool pressed);

    bool hasHoverPixel() const { return m_hasHoverPixel; }
    int hoverX() const { return m_hoverX; }
    int hoverY() const { return m_hoverY; }
    bool hasLastPaintedPoint() const { return m_hasLastPaintedPoint; }
    QPoint lastPaintedPoint() const { return QPoint(m_lastPaintedPoint.x, m_lastPaintedPoint.y); }
    bool isPainting() const { return m_isPainting || m_isRightErasing; }

    int fillTolerance() const;
    void setFillTolerance(int tolerance);

    bool fillContiguous() const;
    void setFillContiguous(bool contiguous);

    bool shapePixelPerfect() const;
    void setShapePixelPerfect(bool enabled);

    bool resampleNearestNeighbor() const;
    void setResampleNearestNeighbor(bool enabled);

    QVariantList paletteColors() const;
    Q_INVOKABLE void addColorToPalette(const QColor& color);

    int layerCount() const;
    int activeLayerIndex() const;
    bool isActiveLayerHidden() const;
    QString activeLayerName() const;
    int activeLayerOpacity() const;
    void setActiveLayerOpacity(int opacityPercent);
    int activeLayerBlendMode() const;
    void setActiveLayerBlendMode(int blendMode);
    QVariantList layersList() const;

    bool lastStrokeRecomposedFull() const;
    QRect lastUpdatedRegion() const;
    int lastCompositePixelCount() const;

    Q_INVOKABLE void startStroke(qreal x, qreal y, qreal pressure = 1.0);
    Q_INVOKABLE void continueStroke(qreal x, qreal y, qreal pressure = 1.0);
    Q_INVOKABLE void endStroke();
    qreal lastPressure() const { return static_cast<qreal>(m_lastPressure); }
    Q_INVOKABLE void strokeLineFromLast(qreal x, qreal y);
    Q_INVOKABLE void eraseLineFromLast(qreal x, qreal y);
    Q_INVOKABLE void quickEyedropper(qreal x, qreal y);
    Q_INVOKABLE void startRightErase(qreal x, qreal y);
    Q_INVOKABLE void continueRightErase(qreal x, qreal y);
    Q_INVOKABLE void endRightErase();
    Q_INVOKABLE void updateHoverPixel(qreal x, qreal y);
    Q_INVOKABLE void clearHoverPixel();
    Q_INVOKABLE void undo();
    Q_INVOKABLE void redo();
    Q_INVOKABLE void goToHistoryIndex(int index);

    Q_INVOKABLE void setZoomAnchored(qreal newZoom, qreal anchorX, qreal anchorY);
    Q_INVOKABLE void panBy(qreal dx, qreal dy);
    Q_INVOKABLE void resetView(qreal workspaceWidth, qreal workspaceHeight);
    Q_INVOKABLE void fitToWindow(qreal workspaceWidth, qreal workspaceHeight);
    Q_INVOKABLE bool resizeCanvas(int newWidth, int newHeight);
    Q_INVOKABLE bool resizeOrResampleCanvas(int newWidth, int newHeight, bool resample);
    Q_INVOKABLE bool resizeOrResampleCanvasWithOffset(int newWidth, int newHeight, bool resample, int offsetX, int offsetY);
    Q_INVOKABLE void rotateCanvas90(bool clockwise);
    Q_INVOKABLE void flipCanvas(bool horizontal);

    int canvasResizeAnchor() const;
    void setCanvasResizeAnchor(int anchor);

    bool cropActive() const;
    QRect cropRect() const;
    int cropAspectPreset() const;
    void setCropAspectPreset(int preset);
    bool cropLockAspect() const;
    void setCropLockAspect(bool lock);
    bool showCanvas() const;
    void setShowCanvas(bool show);
    bool canvasTransparent() const;
    void setCanvasTransparent(bool transparent);
    Q_INVOKABLE void beginCrop();
    Q_INVOKABLE void setCropRect(int x, int y, int width, int height);
    Q_INVOKABLE void setCropDimensions(int width, int height, bool widthEdited);
    Q_INVOKABLE void resizeCropHandle(int modeX, int modeY, int canvasX, int canvasY, const QRect& startRect);
    Q_INVOKABLE bool applyCrop();
    Q_INVOKABLE void cancelCrop();
    Q_INVOKABLE bool cropToSelection();

    bool hasSelection() const;
    bool hasFloatingSelection() const;
    QRect selectionRect() const;
    qreal selectionRotation() const;
    void setSelectionRotation(qreal degrees);
    bool selectionFlipH() const;
    bool selectionFlipV() const;
    bool isLassoSelecting() const { return m_isLassoSelecting; }
    const std::vector<golden::Point>& lassoPoints() const { return m_lassoPoints; }
    const std::vector<golden::Point>& lassoPolygon() const { return m_lassoPolygon; }
    Q_INVOKABLE void selectAll();
    Q_INVOKABLE void clearSelection();
    Q_INVOKABLE bool commitFloatingSelection();
    Q_INVOKABLE void cancelFloatingSelection();
    Q_INVOKABLE void cutSelection();
    Q_INVOKABLE void copySelection();
    Q_INVOKABLE void pasteSelection(qreal workspaceWidth = 0.0, qreal workspaceHeight = 0.0);
    Q_INVOKABLE bool insertImageAsSelection(const QString& filePath, qreal workspaceWidth, qreal workspaceHeight);
    Q_INVOKABLE void deleteSelection();
    Q_INVOKABLE void moveSelection(int dx, int dy);
    Q_INVOKABLE void setSelection(int x, int y, int width, int height);
    Q_INVOKABLE bool setLassoSelection(const QVariantList& points);
    Q_INVOKABLE void setSelectionTransformRect(int x, int y, int width, int height);
    Q_INVOKABLE void rotateSelection90(bool clockwise);
    Q_INVOKABLE void flipSelection(bool horizontal);
    Q_INVOKABLE bool createStickerFromSelection();

    QString lastError() const;
    Q_INVOKABLE void clearError();
    uint64_t textureUploadCount() const { return m_textureUploadCount; }
    uint64_t thumbRenderCount() const { return m_thumbRenderCount; }

    Q_INVOKABLE bool addLayer(const QString& name = QString());
    Q_INVOKABLE bool removeLayer(int index);
    Q_INVOKABLE bool removeActiveLayer();
    Q_INVOKABLE bool duplicateLayer(int index);
    Q_INVOKABLE bool duplicateActiveLayer();
    Q_INVOKABLE bool moveLayerUp(int index);
    Q_INVOKABLE bool moveActiveLayerUp();
    Q_INVOKABLE bool moveLayerDown(int index);
    Q_INVOKABLE bool moveActiveLayerDown();
    Q_INVOKABLE bool mergeDown(int index);
    Q_INVOKABLE bool mergeActiveDown();
    Q_INVOKABLE bool renameLayer(int index, const QString& newName);
    Q_INVOKABLE bool setLayerVisibility(int index, bool visible);
    Q_INVOKABLE bool toggleLayerVisibility(int index);
    Q_INVOKABLE bool setLayerOpacity(int index, int opacityPercent);
    Q_INVOKABLE void previewActiveLayerOpacity(int opacityPercent);
    Q_INVOKABLE void commitActiveLayerOpacity();
    Q_INVOKABLE bool setLayerBlendMode(int index, int blendMode);
    Q_INVOKABLE bool selectLayer(int index);

    QString currentFilePath() const;
    void setCurrentFilePath(const QString& path);
    bool isModified() const;
    void setIsModified(bool mod);

    Q_INVOKABLE bool openFile(const QString& filePath);
    Q_INVOKABLE bool saveFile(const QString& filePath = QString());
    Q_INVOKABLE void newDocument(int width = -1, int height = -1);
    Q_INVOKABLE QVariantMap prepareExportPreview(int formatIndex, int quality, int targetWidth, int targetHeight,
                                                 bool preserveTransparency, const QColor& bgColor) const;
    Q_INVOKABLE bool exportImage(const QString& filePath, int formatIndex, int quality, int targetWidth, int targetHeight,
                                 bool preserveTransparency, const QColor& bgColor);
    Q_INVOKABLE bool printCanvas();
    Q_INVOKABLE bool printToPdf(const QString& pdfPath);

    QStringList recentFiles() const;
    Q_INVOKABLE void addRecentFile(const QString& filePath);
    Q_INVOKABLE void removeRecentFile(const QString& filePath);
    Q_INVOKABLE void clearRecentFiles();
    Q_INVOKABLE QString urlToLocalPath(const QString& rawPath) const;

    int defaultCanvasWidth() const;
    void setDefaultCanvasWidth(int width);
    int defaultCanvasHeight() const;
    void setDefaultCanvasHeight(int height);
    bool defaultCanvasTransparent() const;
    void setDefaultCanvasTransparent(bool transparent);
    bool showPixelGridSetting() const;
    void setShowPixelGridSetting(bool show);
    bool darkMode() const;
    void setDarkMode(bool dark);
    QString language() const;
    void setLanguage(const QString& lang);
    bool languageChosen() const;
    void setLanguageChosen(bool chosen);
    int autoSaveIntervalSec() const;
    void setAutoSaveIntervalSec(int seconds);
    Q_INVOKABLE void resetDefaultSettings();

    bool hasRecoverySession() const;
    Q_INVOKABLE bool saveRecoverySnapshot();
    Q_INVOKABLE bool checkRecoverySession();
    Q_INVOKABLE bool restoreRecoverySession();
    Q_INVOKABLE void discardRecoverySession();
    Q_INVOKABLE void clearRecoveryOnCleanExit();

    static void setSettingsFileOverride(const QString& iniPath);
    static void setRecoveryDirOverride(const QString& dirPath);
    static QString recoveryDir();
    Q_INVOKABLE QString getOpenFileNameNative(const QString& title = QString(), const QString& filter = QString());
    Q_INVOKABLE QString getSaveFileNameNative(const QString& title = QString(), const QString& defaultName = QString(), const QString& filter = QString());

    static void setFileDialogProvider(std::shared_ptr<FileDialogProvider> provider);
    static std::shared_ptr<FileDialogProvider> fileDialogProvider();

    Q_INVOKABLE qreal canvasToDeviceX(qreal x) const;
    Q_INVOKABLE qreal canvasToDeviceY(qreal y) const;
    Q_INVOKABLE qreal deviceToCanvasX(qreal sx) const;
    Q_INVOKABLE qreal deviceToCanvasY(qreal sy) const;

    Q_INVOKABLE QColor pixelColor(int x, int y) const;
    const golden::LayerStack& layerStack() const { return m_layerStack; }

    QStringList fontFamilies() const;
    QString textFontFamily() const;
    void setTextFontFamily(const QString& family);
    int textFontSize() const;
    void setTextFontSize(int pt);
    int textFontPixelSize() const;
    bool textBold() const;
    void setTextBold(bool bold);
    bool textItalic() const;
    void setTextItalic(bool italic);
    bool textUnderline() const;
    void setTextUnderline(bool underline);
    bool textStrike() const;
    void setTextStrike(bool strike);
    int textAlignment() const;
    void setTextAlignment(int align);
    bool textOpaqueBackground() const;
    void setTextOpaqueBackground(bool opaque);
    QColor textBackgroundColor() const;
    void setTextBackgroundColor(const QColor& color);
    qreal textRotation() const;
    void setTextRotation(qreal degrees);
    bool textBoxActive() const;
    QRect textBoxRect() const;
    QString textContent() const;
    void setTextContent(const QString& content);

    Q_INVOKABLE bool beginTextBox(int x, int y);
    Q_INVOKABLE bool commitTextBox();
    Q_INVOKABLE void cancelTextBox();
    Q_INVOKABLE void resizeTextBox(int newWidth, int newHeight);
    Q_INVOKABLE void resizeTextBoxFromRightEdge(int newWidth);
    Q_INVOKABLE void moveTextBox(int x, int y);

    int shapeType() const;
    void setShapeType(int type);
    bool shapeIsOpen() const;
    bool shapeHasStroke() const;
    void setShapeHasStroke(bool enabled);
    int shapeStrokeWidth() const;
    void setShapeStrokeWidth(int width);
    QColor shapeStrokeColor() const;
    void setShapeStrokeColor(const QColor& color);
    int shapeStrokeOpacity() const;
    void setShapeStrokeOpacity(int opacity);
    bool shapeHasFill() const;
    void setShapeHasFill(bool enabled);
    QColor shapeFillColor() const;
    void setShapeFillColor(const QColor& color);
    int shapeFillOpacity() const;
    void setShapeFillOpacity(int opacity);
    qreal shapeRotation() const;
    void setShapeRotation(qreal degrees);
    bool shapeFlipH() const;
    void setShapeFlipH(bool flip);
    bool shapeFlipV() const;
    void setShapeFlipV(bool flip);
    bool shapeBoxActive() const;
    QRect shapeBoxRect() const;
    bool shapeUseExplicitPoints() const;
    QVariantList shapeControlPoints() const;

    Q_INVOKABLE bool beginShapeBox(int x, int y, int width, int height);
    Q_INVOKABLE void setShapeBoxRect(int x, int y, int width, int height);
    Q_INVOKABLE void setShapeControlPoint(int index, qreal x, qreal y);
    Q_INVOKABLE bool stampActiveShape();
    Q_INVOKABLE bool commitActiveShape();
    Q_INVOKABLE void cancelActiveShape();
    Q_INVOKABLE bool copyActiveShape();
    Q_INVOKABLE bool cutActiveShape();

    int stickerCategory() const;
    void setStickerCategory(int category);
    QVariantList stickerCatalog() const;
    bool stickerBoxActive() const;
    QRect stickerBoxRect() const;
    qreal stickerRotation() const;
    void setStickerRotation(qreal degrees);
    int stickerOpacity() const;
    void setStickerOpacity(int opacity);
    bool stickerFlipH() const;
    void setStickerFlipH(bool flip);
    bool stickerFlipV() const;
    void setStickerFlipV(bool flip);

    Q_INVOKABLE bool selectCatalogSticker(int index);
    Q_INVOKABLE bool addCustomSticker(const QString& filePath);
    Q_INVOKABLE bool removeCustomSticker(int index);
    Q_INVOKABLE bool insertExternalImage(const QString& filePath);
    Q_INVOKABLE void setStickerBoxRect(int x, int y, int width, int height);
    Q_INVOKABLE bool stampActiveSticker();
    Q_INVOKABLE bool commitActiveSticker();
    Q_INVOKABLE void cancelActiveSticker();

    static void setCustomStickersDirOverride(const QString& dirPath);
    static QString customStickersDir();

    int effectPreset() const;
    void setEffectPreset(int preset);
    int effectIntensity() const;
    void setEffectIntensity(int intensity);
    QVariantList effectPresetsList() const;
    Q_INVOKABLE QColor previewPixelColor(int x, int y) const;
    Q_INVOKABLE bool applyActiveEffect();
    Q_INVOKABLE void resetEffectPreview();

    void updateDisplayImage();
    using QQuickItem::update;
    void update(const QRect&) { QQuickItem::update(); }

protected:
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updatePaintNodeData) override;
    void releaseResources() override;
    void itemChange(ItemChange change, const ItemChangeData& value) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

signals:
    void canvasWidthChanged();
    void canvasHeightChanged();
    void viewportSizeChanged();
    void zoomLimitsChanged();
    void zoomChanged();
    void panXChanged();
    void panYChanged();
    void currentFilePathChanged();
    void isModifiedChanged();
    void canUndoChanged();
    void canRedoChanged();
    void historyChanged();
    void currentToolChanged();
    void toolChanged();
    void activeColorChanged();
    void colorSampled(const QColor& color);
    void brushSizeChanged();
    void brushOpacityChanged();
    void eraserSizeChanged();
    void pixelPerfectStrokeChanged();
    void pixelSquareTipChanged();
    void shiftPressedChanged();
    void hoverChanged();
    void lastPressureChanged();
    void recentFilesChanged();
    void settingsChanged();
    void languageChanged();
    void recoveryChanged();
    void fillToleranceChanged();
    void fillContiguousChanged();
    void resampleNearestNeighborChanged();
    void paletteColorsChanged();
    void layersChanged();
    void activeLayerChanged();
    void lastStrokeChanged();
    void selectionChanged();
    void lassoPreviewChanged();
    void cropChanged();
    void showCanvasChanged();
    void canvasTransparentChanged();
    void canvasResizeAnchorChanged();
    void textOptionsChanged();
    void textBoxChanged();
    void shapeOptionsChanged();
    void shapeBoxChanged();
    void stickerCatalogChanged();
    void stickerBoxChanged();
    void effectOptionsChanged();
    void lastErrorChanged();
    void errorOccurred(const QString& message);
    void hiddenLayerActionBlocked();

private:
    struct StickerEntry {
        QString name;
        golden::Canvas image{1, 1};
        QString thumbnailUrl;
        QString filePath;
    };

    struct LayerThumbCacheEntry {
        QString url;
        int opacityPercent{-1};
        bool dirty{true};
    };

    void emitLayerChanges();
    void updateZoomLimits();
    void markPixelsDirty();
    void invalidateLayerThumbnail(int index);
    void invalidateAllLayerThumbnails();
    void setLastError(const QString& message);
    bool liftSelectionToFloating();
    bool activateFloatingPaste(int imgW, int imgH, std::vector<uint8_t> pixels, bool blend,
                               qreal workspaceWidth, qreal workspaceHeight, bool allowSelectionAnchor);
    void discardFloatingSelection();
    bool hasSelectionClip() const;
    bool isFloatingTransformed() const;
    golden::Rect floatingDestinationBounds() const;
    void clipActiveStrokeToSelection(const std::vector<uint8_t>& beforePixels, const golden::Rect& dirty);
    bool renderFloatingSelectionCanvas(golden::Canvas& outCanvas) const;
    bool renderActiveTextBoxRgba(std::vector<uint8_t>& outRgba, int& outW, int& outH) const;
    golden::Canvas compositeWithActiveOverlays() const;
    qreal activeCropAspectRatio() const;
    void resetBaseBackgroundMask(uint8_t fillVal);
    void syncBaseBackgroundMaskFromLayer0Alpha();
    void markUserPaintedLayer0FromDiff(const std::vector<uint8_t>& before, const std::vector<uint8_t>& after);
    void markUserPaintedLayer0Rect(int x, int y, int w, int h, const std::vector<uint8_t>& rgba);
    void markErasedToBackgroundLayer0FromDiff(const std::vector<uint8_t>& before, const std::vector<uint8_t>& after);
    void markClearedRectToBackgroundLayer0(const golden::Rect& rect, const std::vector<uint8_t>& mask);
    golden::Color activeEraseColor() const;
    void finishInProgressInteractions(bool commitStroke);
    bool isPointInsideSelectionOrHandles(qreal x, qreal y) const;
    bool markWhiteFloodFillLayer0(int startX, int startY, std::vector<uint8_t>& outTouchMask);
    void syncCanvasTransparentFromUndo(bool transparent, const std::vector<uint8_t>& bgMask);
    void setBaseBackgroundMaskFromUndo(const std::vector<uint8_t>& bgMask);
    void applyMaskTransformFromUndo(int transformType, bool isUndo);
    void applyMaskPatchFromUndo(const golden::Rect& rect, const std::vector<uint8_t>& patch);
    void pushWithMaskPatch(std::unique_ptr<golden::Command> inner,
                           const std::vector<uint8_t>& beforeMask,
                           const std::vector<uint8_t>& afterMask);
    void pushWithMaskSnapshot(std::unique_ptr<golden::Command> inner,
                              std::vector<uint8_t> beforeMask,
                              std::vector<uint8_t> afterMask);
    void pushLosslessTransform(golden::CanvasTransformCommand::Type type);
    int shapeControlPointCount() const;
    void initDefaultCurvePointsFromBox();
    void refreshTextBoxHeight();
    void ensureStickerCatalogLoaded() const;
    bool activateStickerCanvas(const golden::Canvas& src);
    golden::ShapeParams currentShapeParams() const;
    void loadPersistentSettings();
    void savePersistentSettings() const;
    void saveCustomPaletteToSettings() const;
    void saveRecentFilesToSettings() const;
    void restartAutoSaveTimer();
    QString localizeRuntimeMessage(const QString& message) const;
    QString recoveryFilePath() const;

    friend class ToggleCanvasTransparentCommand;
    friend class MaskSnapshotCommand;
    friend class MaskPatchCommand;
    friend class MaskLosslessTransformCommand;

    golden::LayerStack m_layerStack;
    golden::Brush m_brush;
    golden::Eraser m_eraser;
    golden::Eraser m_rightEraser;
    golden::UndoStack m_undoStack;

    qreal m_viewportWidth{960.0};
    qreal m_viewportHeight{720.0};
    qreal m_lastWorkspaceWidth{1280.0};
    qreal m_lastWorkspaceHeight{800.0};
    qreal m_zoom{1.0};
    qreal m_panX{76.0};
    qreal m_panY{68.0};

    int m_tool{MarkerTool};
    int m_eyeDropperReturnTool{-1};
    golden::Color m_activeColor{0, 0, 0, 255};
    int m_brushSize{4};
    int m_brushOpacity{100};
    int m_eraserSize{10};
    bool m_pixelPerfectStroke{true};
    bool m_pixelSquareTip{true};
    bool m_shiftPressed{false};
    int m_fillTolerance{0};
    bool m_fillContiguous{true};
    bool m_shapePixelPerfect{false};
    bool m_resampleNearestNeighbor{false};
    QVariantList m_palette;

    std::vector<uint8_t> m_strokeStartData;
    std::vector<uint8_t> m_strokeTouchMask;
    golden::Point m_lastPoint;
    golden::Point m_lastPaintedPoint{0, 0};
    bool m_hasLastPaintedPoint{false};
    std::vector<uint8_t> m_rightEraseStartData;
    bool m_isRightErasing{false};
    bool m_hasHoverPixel{false};
    int m_hoverX{0};
    int m_hoverY{0};
    QElapsedTimer m_strokeTimer;
    bool m_isPainting{false};
    QString m_currentFilePath;
    bool m_isModified{false};

    QImage m_displayImage;
    bool m_displayDirty{true};
    uint64_t m_pixelsRevision{1};
    uint64_t m_uploadedRevision{0};
    uint64_t m_textureUploadCount{0};
    mutable std::vector<LayerThumbCacheEntry> m_layerThumbCache;
    mutable uint64_t m_thumbRenderCount{0};
    QString m_lastError;
    bool m_lastStrokeRecomposedFull{false};
    QRect m_lastUpdatedRegion;
    int m_lastCompositePixelCount{0};

    bool m_hasSelection{false};
    bool m_hasFloatingSelection{false};
    bool m_floatingFromLift{false};
    bool m_floatingBlend{true};
    int m_floatingLayerIndex{0};
    int m_floatingW{0};
    int m_floatingH{0};
    std::vector<uint8_t> m_floatingPixels;
    QRect m_floatingLiftOrigRect;
    std::vector<uint8_t> m_floatingLiftOrigBlock;
    std::vector<uint8_t> m_floatingLiftPreMask;
    qreal m_selectionRotation{0.0};
    bool m_selectionFlipH{false};
    bool m_selectionFlipV{false};
    bool m_floatingExpandedCanvas{false};
    int m_floatingPreExpandW{0};
    int m_floatingPreExpandH{0};
    std::vector<std::vector<uint8_t>> m_floatingPreExpandLayers;
    std::vector<uint8_t> m_floatingPreExpandMask;
    QRect m_selectionRect;
    std::vector<uint8_t> m_selectionMask;
    std::vector<golden::Point> m_lassoPolygon;
    std::vector<QPointF> m_floatingOrigLassoNorm;
    std::vector<golden::Point> m_initialMoveLassoPolygon;
    std::vector<golden::Point> m_lassoPoints;
    bool m_isLassoSelecting{false};
    std::vector<uint8_t> m_internalClipboard;
    int m_clipboardW{0};
    int m_clipboardH{0};
    bool m_clipboardMasked{false};
    QPoint m_lastCutPos{-1, -1};
    bool m_isSelecting{false};
    bool m_isMovingSelection{false};
    QPoint m_selectionStartPos;
    QPoint m_moveStartPos;
    QRect m_initialMoveRect;

    QString m_textFontFamily;
    int m_textFontSize{24};
    bool m_textBold{false};
    bool m_textItalic{false};
    bool m_textUnderline{false};
    bool m_textStrike{false};
    int m_textAlignment{0};
    bool m_textOpaqueBackground{false};
    QColor m_textBackgroundColor{255, 255, 255, 255};
    qreal m_textRotation{0.0};
    bool m_textBoxActive{false};
    QRect m_textBoxRect;
    QString m_textContent;

    bool m_cropActive{false};
    QRect m_cropRect;
    int m_cropAspectPreset{0};
    bool m_cropLockAspect{false};
    qreal m_cropCustomRatio{1.0};
    bool m_showCanvas{true};
    bool m_canvasTransparent{false};
    int m_canvasResizeAnchor{0};
    std::vector<uint8_t> m_baseBackgroundMask;
    bool m_opacityDragActive{false};
    int m_opacityDragLayerIndex{-1};
    float m_opacityDragInitialOpacity{1.0f};

    int m_shapeType{static_cast<int>(golden::ShapeType::Rectangle)};
    bool m_shapeHasStroke{true};
    int m_shapeStrokeWidth{4};
    golden::Color m_shapeStrokeColor{0, 0, 0, 255};
    int m_shapeStrokeOpacity{100};
    bool m_shapeHasFill{false};
    golden::Color m_shapeFillColor{0, 120, 215, 255};
    int m_shapeFillOpacity{100};
    qreal m_shapeRotation{0.0};
    bool m_shapeFlipH{false};
    bool m_shapeFlipV{false};
    bool m_shapeBoxActive{false};
    QRect m_shapeBoxRect;
    bool m_shapeUseExplicitPoints{false};
    QPointF m_shapePoints[5];
    bool m_isCreatingShape{false};
    QPoint m_shapeDragStart;

    int m_stickerCategory{0};
    mutable bool m_stickerCatalogInitialized{false};
    mutable std::vector<StickerEntry> m_figurativeStickers;
    mutable std::vector<StickerEntry> m_textureStickers;
    mutable std::vector<StickerEntry> m_customStickers;
    golden::Canvas m_activeStickerCanvas{1, 1};
    bool m_stickerBoxActive{false};
    QRect m_stickerBoxRect;
    qreal m_stickerRotation{0.0};
    int m_stickerOpacity{100};
    bool m_stickerFlipH{false};
    bool m_stickerFlipV{false};

    int m_effectPreset{0};
    int m_effectIntensity{100};
    mutable QVariantList m_effectPresetsCache;

    float m_lastPressure{1.0f};
    bool m_tabletStrokeActive{false};
    QPointer<QQuickWindow> m_installedFilterWindow;
    QStringList m_recentFiles;
    int m_defaultCanvasWidth{800};
    int m_defaultCanvasHeight{600};
    bool m_defaultCanvasTransparent{false};
    bool m_showPixelGridSetting{true};
    bool m_darkMode{false};
    QString m_language{QStringLiteral("en")};
    bool m_languageChosen{true};
    int m_autoSaveIntervalSec{60};
    bool m_hasRecoverySession{false};
    bool m_recoveryOwned{false};
    QTimer m_autoSaveTimer;
};

class GoldenViewportOverlay : public QQuickPaintedItem {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(GoldenCanvasItem* canvas READ canvas WRITE setCanvas NOTIFY canvasChanged)

public:
    explicit GoldenViewportOverlay(QQuickItem* parent = nullptr);

    GoldenCanvasItem* canvas() const;
    void setCanvas(GoldenCanvasItem* c);

    void paint(QPainter* painter) override;

signals:
    void canvasChanged();

private:
    QPointer<GoldenCanvasItem> m_canvas;
};
