// Golden Paint - Main Window (Paint 3D Fluent UI + Krita Core Engine)

#pragma once

#include "krita_engine/krita_document.h"
#include "krita_engine/krita_stickers.h"
#include "ui/paint3d_canvas.h"
#include "ui/paint3d_widgets.h"

#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>
#include <QSlider>
#include <QSpinBox>
#include <QStackedWidget>
#include <QToolButton>

namespace ui {

class Paint3DMainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit Paint3DMainWindow(QWidget* parent = nullptr);

    bool isDarkMode() const { return m_dark; }
    bool isPortuguese() const { return m_pt; }
    void setDarkMode(bool dark);
    void setPortuguese(bool pt);
    void selectTopTab(int idx);
    void openMenuOverlay();
    void closeMenuOverlay();

    Paint3DCanvas* canvas() const { return m_canvas; }
    krita_engine::KritaDocument* document() const { return m_doc; }

protected:
    void resizeEvent(QResizeEvent* ev) override;
    void keyPressEvent(QKeyEvent* ev) override;
    void closeEvent(QCloseEvent* ev) override;

private:
    int zoomToSlider(qreal zoom) const;
    qreal sliderToZoom(int val) const;
    void deleteActiveLayer();
    bool confirmDiscardUnsaved();
    QWidget* buildTopBar();
    QWidget* buildSubBar();
    QWidget* buildHistoryBar();
    QWidget* buildRightPanel();
    QWidget* buildBrushesPanel();
    QWidget* buildShapesPanel();
    QWidget* buildLayersPanel();
    QWidget* buildStickersPanel();
    QWidget* buildTextPanel();
    QWidget* buildEffectsPanel();
    QWidget* buildCanvasPanel();
    QWidget* buildSelectionPanel();
    QWidget* buildCropPanel();
    QWidget* buildStatusBarWidget();

    void applyThemeStyles();
    void retranslateUi();
    void refreshBrushPanelState();
    void refreshLayersList();
    void refreshStickersGrid();
    void refreshHistoryBar();
    void refreshUndoRedoButtons();
    void syncActiveColorUI(const QColor& c);
    void updateWindowTitle();

    // File actions
    void actionNew();
    void actionOpen();
    void actionOpenPath(const QString& path);
    void actionInsertImage();
    void actionSave();
    void actionSaveAsOra();
    void actionExportImage();
    void actionPrint();

    krita_engine::KritaDocument* m_doc = nullptr;
    Paint3DCanvas* m_canvas = nullptr;
    Paint3DMenuOverlay* m_menuOverlay = nullptr;

    bool m_dark = false;
    bool m_pt = false;
    int m_activeTab = 0;
    QColor m_activeColor = QColor(0x3F, 0x48, 0xCC);
    QStringList m_recentFiles;

    // Top bar
    QWidget* m_topBar = nullptr;
    QToolButton* m_btnMenu = nullptr;
    QToolButton* m_tabBtns[7] = {};
    QToolButton* m_btnPaste = nullptr;
    QToolButton* m_btnUndo = nullptr;
    QToolButton* m_btnHistory = nullptr;
    QToolButton* m_btnRedo = nullptr;

    // History scrubber bar
    QWidget* m_historyBar = nullptr;
    QSlider* m_historySlider = nullptr;
    QLabel* m_historyLabel = nullptr;

    // Sub bar
    QWidget* m_subBar = nullptr;
    QToolButton* m_btnSelect = nullptr;
    QToolButton* m_btnLasso = nullptr;
    QToolButton* m_btnCrop = nullptr;
    QToolButton* m_btnMagic = nullptr;
    QSlider* m_zoomSlider = nullptr;
    QPushButton* m_btnZoomPct = nullptr;

    // Right panel
    QWidget* m_rightPanelContainer = nullptr;
    QStackedWidget* m_rightStack = nullptr;

    // Brushes panel widgets
    QLabel* m_brushTitleLbl = nullptr;
    QToolButton* m_brushBtns[10] = {};
    QWidget* m_thickSection = nullptr;
    QSlider* m_thickSlider = nullptr;
    QSpinBox* m_thickSpin = nullptr;
    QWidget* m_fillSection = nullptr;
    QSlider* m_fillTolSlider = nullptr;
    QSpinBox* m_fillTolSpin = nullptr;
    QCheckBox* m_fillContigCheck = nullptr;
    QSlider* m_opacitySlider = nullptr;
    QSpinBox* m_opacitySpin = nullptr;
    QComboBox* m_materialCombo = nullptr;
    QPushButton* m_activeColorBtn = nullptr;
    QPushButton* m_eyedropperBtn = nullptr;
    QPushButton* m_paletteBtns[18] = {};
    QPushButton* m_addColorBtn = nullptr;

    // Shapes panel widgets
    QVector<QToolButton*> m_shapeBtns;
    QCheckBox* m_shapeFillCheck = nullptr;
    QCheckBox* m_shapeStrokeCheck = nullptr;
    QSlider* m_shapeThickSlider = nullptr;
    QPushButton* m_shapeFillColorBtn = nullptr;
    QPushButton* m_shapeStrokeColorBtn = nullptr;
    QWidget* m_shapeActiveControls = nullptr;

    // Layers panel widgets (Krita Layers)
    QListWidget* m_layersList = nullptr;
    QComboBox* m_blendModeCombo = nullptr;
    QSlider* m_layerOpacitySlider = nullptr;
    QLabel* m_layerOpacityLbl = nullptr;
    bool m_syncingLayers = false;

    // Stickers panel widgets
    krita_engine::StickerCategory m_stickerCat = krita_engine::StickerCategory::Sticker;
    QPushButton* m_stickerTabBtns[3] = {};
    QWidget* m_stickersGridHost = nullptr;
    QWidget* m_stickerActiveBar = nullptr;
    QSlider* m_stickerOpacitySlider = nullptr;

    // Text panel widgets
    QComboBox* m_fontCombo = nullptr;
    QComboBox* m_fontSizeCombo = nullptr;
    QPushButton* m_textColorBtn = nullptr;
    QPushButton* m_btnBold = nullptr;
    QPushButton* m_btnItalic = nullptr;
    QPushButton* m_btnUnderline = nullptr;
    QPushButton* m_btnAlignL = nullptr;
    QPushButton* m_btnAlignC = nullptr;
    QPushButton* m_btnAlignR = nullptr;
    QCheckBox* m_textBgCheck = nullptr;
    QPushButton* m_textBgColorBtn = nullptr;

    // Effects panel widgets
    QLabel* m_effectNameLbl = nullptr;
    QVector<QPushButton*> m_effectCircleBtns;
    LightWheelWidget* m_lightWheel = nullptr;
    QSlider* m_effectIntensitySlider = nullptr;
    QSlider* m_blurRadiusSlider = nullptr;
    int m_selectedEffectIdx = 0;

    // Canvas panel widgets
    FluentSwitch* m_swShowCanvas = nullptr;
    FluentSwitch* m_swTransparent = nullptr;
    QSpinBox* m_canvasWSpin = nullptr;
    QSpinBox* m_canvasHSpin = nullptr;
    QCheckBox* m_canvasLockRatio = nullptr;
    QCheckBox* m_canvasResample = nullptr;
    bool m_syncingCanvasDims = false;

    // Selection panel widgets
    QLabel* m_selDimsLbl = nullptr;

    // Crop panel widgets
    QSpinBox* m_cropWSpin = nullptr;
    QSpinBox* m_cropHSpin = nullptr;
    bool m_syncingCrop = false;

    // Status bar
    QWidget* m_statusWidget = nullptr;
    QLabel* m_statusCoordLbl = nullptr;
    QLabel* m_statusDimLbl = nullptr;
    QLabel* m_statusLayerLbl = nullptr;
};

} // namespace ui
