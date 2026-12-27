// Golden Paint - Main Window (Paint 3D Fluent UI + Krita Core Engine)

#include "paint3d_mainwindow.h"
#include "krita_engine/krita_filters.h"
#include "krita_engine/krita_ora_io.h"
#include "krita_engine/krita_shapes.h"

#include <QAbstractSpinBox>
#include <QApplication>
#include <QCloseEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPalette>
#include <QPlainTextEdit>
#include <QPrintDialog>
#include <QPrinter>
#include <QScrollArea>
#include <QSettings>
#include <QShortcut>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ui {

namespace {

// Tag any widget with PT / EN bilingual strings so retranslateUi() updates 100% of the UI automatically
template <typename W>
W* tagI18n(W* w, const char* en, const char* pt)
{
    w->setProperty("i18n_en", QString::fromUtf8(en));
    w->setProperty("i18n_pt", QString::fromUtf8(pt));
    return w;
}

// Paint 3D exact 18-color palette from 01-janela-inicial.png & specs/ui/painel-pinceis.md
const QColor kPaint3DPalette[18] = {
    QColor(0xFF,0xFF,0xFF), QColor(0xC3,0xC3,0xC3), QColor(0x58,0x58,0x58),
    QColor(0x00,0x00,0x00), QColor(0x88,0x00,0x1B), QColor(0xEC,0x1C,0x24),
    QColor(0xFF,0x7F,0x27), QColor(0xFF,0xCA,0x18), QColor(0xFD,0xEC,0xA6),
    QColor(0xFF,0xF2,0x00), QColor(0xC4,0xFF,0x0E), QColor(0x0E,0xD1,0x45),
    QColor(0x8C,0xFF,0xFB), QColor(0x00,0xA8,0xF3), QColor(0x3F,0x48,0xCC),
    QColor(0xB8,0x3D,0xBA), QColor(0xFF,0xAE,0xC8), QColor(0xB9,0x7A,0x56),
};

struct BrushDef {
    krita_engine::BrushPreset preset;
    const char* svgPath;
    const char* nameEn;
    const char* namePt;
    int defaultThick;
};

constexpr BrushDef kBrushDefs[10] = {
    {krita_engine::BrushPreset::Marker,         ":/icons/coloridos/tinteiro.svg",       "Marker",          "Marcador",            8},
    {krita_engine::BrushPreset::Calligraphy,    ":/icons/coloridos/aparo.svg",          "Calligraphy pen", "Caneta de caligrafia", 10},
    {krita_engine::BrushPreset::OilBrush,       ":/icons/coloridos/pincel-chato.svg",   "Oil brush",       "Pincel a óleo",       20},
    {krita_engine::BrushPreset::Watercolor,     ":/icons/coloridos/pincel-redondo.svg", "Watercolor",      "Aguarela",            24},
    {krita_engine::BrushPreset::PixelPen,       ":/icons/coloridos/ponta-fina.svg",     "Pixel pen",       "Caneta de píxel",     1},
    {krita_engine::BrushPreset::GraphitePencil, ":/icons/coloridos/lapis.svg",          "Pencil",          "Lápis",               5},
    {krita_engine::BrushPreset::Eraser,         ":/icons/coloridos/borracha.svg",       "Eraser",          "Borracha",            22},
    {krita_engine::BrushPreset::Crayon,         ":/icons/coloridos/giz-de-cera.svg",    "Crayon",          "Giz de cera",         14},
    {krita_engine::BrushPreset::SprayCan,       ":/icons/coloridos/spray.svg",          "Spray can",       "Aerógrafo",           26},
    {krita_engine::BrushPreset::FillBucket,     ":/icons/coloridos/balde-tinta.svg",    "Fill",            "Preencher",           8},
};

} // anonymous namespace

int Paint3DMainWindow::zoomToSlider(qreal zoom) const
{
    // Dynamic logarithmic mapping: [minZoom() .. maxZoom()] <-> [0 .. 1000]
    qreal minZ = m_canvas ? m_canvas->minZoom() : Paint3DCanvas::kMinZoom;
    qreal maxZ = m_canvas ? m_canvas->maxZoom() : 600.0;
    qreal z = std::clamp(zoom, minZ, maxZ);
    double ratio = std::max(1.01, maxZ / minZ);
    double t = std::log(z / minZ) / std::log(ratio);
    return std::clamp(int(std::lround(t * 1000.0)), 0, 1000);
}

qreal Paint3DMainWindow::sliderToZoom(int val) const
{
    qreal minZ = m_canvas ? m_canvas->minZoom() : Paint3DCanvas::kMinZoom;
    qreal maxZ = m_canvas ? m_canvas->maxZoom() : 600.0;
    double t = std::clamp(val, 0, 1000) / 1000.0;
    double ratio = std::max(1.01, maxZ / minZ);
    return std::clamp(minZ * std::pow(ratio, t), minZ, maxZ);
}

void Paint3DMainWindow::deleteActiveLayer()
{
    int idx = m_doc->activeLayerIndex();
    if (!m_doc->removeLayer(idx))
        m_doc->clearLayer(idx);
}

bool Paint3DMainWindow::confirmDiscardUnsaved()
{
    if (!m_doc->isModified()) return true;
    auto res = QMessageBox::question(this, QStringLiteral("Golden Paint"),
        m_pt ? QStringLiteral("Existem alterações por guardar. Pretendes descartá-las?")
             : QStringLiteral("You have unsaved changes. Discard them?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    return res == QMessageBox::Yes;
}

Paint3DMainWindow::Paint3DMainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    resize(1280, 800);
    setMinimumSize(1000, 620);
    setWindowIcon(QIcon(QStringLiteral(":/GoldenPaint.png")));

    QSettings settings(QStringLiteral("GoldenPaint"), QStringLiteral("GoldenPaint"));
    // Default is ALWAYS White (Light) Mode in English (can be changed in Menu -> Settings)
    m_dark = settings.value(QStringLiteral("darkMode"), false).toBool();
    m_pt = settings.value(QStringLiteral("langPt"), false).toBool();
    m_recentFiles = settings.value(QStringLiteral("recentFiles")).toStringList();

    m_doc = new krita_engine::KritaDocument(this);
    m_canvas = new Paint3DCanvas(m_doc, this);
    m_canvas->setActiveColor(m_activeColor);

    auto* central = new QWidget(this);
    auto* rootV = new QVBoxLayout(central);
    rootV->setContentsMargins(0, 0, 0, 0);
    rootV->setSpacing(0);

    rootV->addWidget(buildTopBar());
    rootV->addWidget(buildHistoryBar());
    rootV->addWidget(buildSubBar());

    auto* bodyH = new QHBoxLayout();
    bodyH->setContentsMargins(0, 0, 0, 0);
    bodyH->setSpacing(0);
    bodyH->addWidget(m_canvas, 1);
    bodyH->addWidget(buildRightPanel(), 0);
    rootV->addLayout(bodyH, 1);

    rootV->addWidget(buildStatusBarWidget());
    setCentralWidget(central);

    // Full-window File Menu Overlay (02-menu-arquivo.png)
    m_menuOverlay = new Paint3DMenuOverlay(this);
    m_menuOverlay->hide();
    connect(m_menuOverlay, &Paint3DMenuOverlay::backRequested, this, &Paint3DMainWindow::closeMenuOverlay);
    connect(m_menuOverlay, &Paint3DMenuOverlay::newRequested, this, [this]() { closeMenuOverlay(); actionNew(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::openBrowseRequested, this, [this]() { closeMenuOverlay(); actionOpen(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::openFileRequested, this, [this](const QString& p) { closeMenuOverlay(); actionOpenPath(p); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::insertImageRequested, this, [this]() { closeMenuOverlay(); actionInsertImage(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::saveRequested, this, [this]() { closeMenuOverlay(); actionSave(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::saveAsOraRequested, this, [this]() { closeMenuOverlay(); actionSaveAsOra(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::exportImageRequested, this, [this]() { closeMenuOverlay(); actionExportImage(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::printRequested, this, [this]() { closeMenuOverlay(); actionPrint(); });
    connect(m_menuOverlay, &Paint3DMenuOverlay::darkModeToggled, this, &Paint3DMainWindow::setDarkMode);
    connect(m_menuOverlay, &Paint3DMenuOverlay::languageChanged, this, &Paint3DMainWindow::setPortuguese);

    // Connect Document & Canvas signals
    connect(m_doc, &krita_engine::KritaDocument::historyChanged, this, [this]() {
        refreshUndoRedoButtons();
        refreshHistoryBar();
        updateWindowTitle();
    });
    connect(m_doc, &krita_engine::KritaDocument::layersChanged, this, &Paint3DMainWindow::refreshLayersList);
    connect(m_doc, &krita_engine::KritaDocument::metadataChanged, this, [this]() {
        updateWindowTitle();
        if (m_swTransparent) m_swTransparent->setChecked(m_doc->transparentCanvas());
        if (m_swShowCanvas) m_swShowCanvas->setChecked(m_doc->showCanvas());
    });
    connect(m_doc, &krita_engine::KritaDocument::canvasSizeChanged, this, [this](int w, int h) {
        m_statusDimLbl->setText(QStringLiteral("%1 × %2 px").arg(w).arg(h));
        m_syncingCanvasDims = true;
        if (m_canvasWSpin) m_canvasWSpin->setValue(w);
        if (m_canvasHSpin) m_canvasHSpin->setValue(h);
        m_syncingCanvasDims = false;
        // On small pixel-art canvases (<= 128px), keep default shape stroke crisp (1px) and disable AA
        if (std::min(w, h) <= 128) {
            if (m_shapeThickSlider && m_shapeThickSlider->value() > 2)
                m_shapeThickSlider->setValue(1);
            m_canvas->shapeStyle().antiAlias = false;
        } else {
            m_canvas->shapeStyle().antiAlias = true;
        }
    });

    connect(m_canvas, &Paint3DCanvas::zoomChanged, this, [this](qreal z) {
        int pct = int(std::lround(z * 100.0));
        m_zoomSlider->blockSignals(true);
        m_zoomSlider->setValue(zoomToSlider(z));
        m_zoomSlider->blockSignals(false);
        m_btnZoomPct->setText(QStringLiteral("%1%").arg(pct));
    });
    connect(m_canvas, &Paint3DCanvas::cursorCanvasPosChanged, this, [this](const QPoint& pt, bool inside) {
        m_statusCoordLbl->setText(inside ? QStringLiteral("%1, %2 px").arg(pt.x()).arg(pt.y())
                                         : QStringLiteral("--, -- px"));
    });
    connect(m_canvas, &Paint3DCanvas::colorPicked, this, [this](const QColor& c) {
        syncActiveColorUI(c);
        if (m_canvas->toolMode() == CanvasToolMode::Eyedropper) {
            m_canvas->setToolMode(CanvasToolMode::Brush);
            refreshBrushPanelState();
        }
    });
    connect(m_canvas, &Paint3DCanvas::selectionStateChanged, this, [this](bool active, const QRect& r) {
        if (active) {
            m_selDimsLbl->setText(QStringLiteral("%1 × %2 px").arg(r.width()).arg(r.height()));
            m_rightStack->setCurrentIndex(7);
        } else if (m_rightStack->currentIndex() == 7) {
            m_rightStack->setCurrentIndex(m_activeTab);
        }
    });
    connect(m_canvas, &Paint3DCanvas::cropRectChanged, this, [this](const QRect& r) {
        m_syncingCrop = true;
        m_cropWSpin->setValue(r.width());
        m_cropHSpin->setValue(r.height());
        m_syncingCrop = false;
    });
    connect(m_canvas, &Paint3DCanvas::cropModeEnded, this, [this]() {
        m_btnCrop->setChecked(false);
        if (m_rightStack->currentIndex() == 8)
            m_rightStack->setCurrentIndex(m_activeTab);
    });
    connect(m_canvas, &Paint3DCanvas::activeOverlayChanged, this, [this]() {
        if (m_shapeActiveControls) m_shapeActiveControls->setVisible(m_canvas->hasActiveShape());
        if (m_stickerActiveBar) m_stickerActiveBar->setVisible(m_canvas->hasActiveSticker());
    });

    // Global keyboard shortcuts (covering PT/US/Numpad layouts + input-focus guard)
    auto isTyping = [this]() -> bool {
        if (m_canvas->hasActiveTextBox() || m_menuOverlay->isVisible())
            return true;
        QWidget* fw = QApplication::focusWidget();
        return fw && fw->isVisible() && (qobject_cast<QLineEdit*>(fw) ||
                      qobject_cast<QTextEdit*>(fw) ||
                      qobject_cast<QPlainTextEdit*>(fw) ||
                      qobject_cast<QAbstractSpinBox*>(fw));
    };

    auto bindKey = [&](const QKeySequence& seq, auto fn, bool guardTyping = false) {
        auto* sc = new QShortcut(seq, this);
        sc->setContext(Qt::WindowShortcut);
        connect(sc, &QShortcut::activated, this, [fn, isTyping, guardTyping]() {
            if (guardTyping && isTyping()) return;
            fn();
        });
    };

    // File & Edit & History
    bindKey(QKeySequence::Undo, [this]() { if (!m_canvas->hasActiveTextBox()) { m_canvas->discardAllTransientOverlays(); m_doc->undo(); } });
    bindKey(QKeySequence::Redo, [this]() { if (!m_canvas->hasActiveTextBox()) { m_canvas->discardAllTransientOverlays(); m_doc->redo(); } });
    bindKey(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Z), [this]() { if (!m_canvas->hasActiveTextBox()) { m_canvas->discardAllTransientOverlays(); m_doc->redo(); } });
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_H), [this]() { m_btnHistory->toggle(); });
    bindKey(QKeySequence::New, [this]() { actionNew(); });
    bindKey(QKeySequence::Open, [this]() { actionOpen(); });
    bindKey(QKeySequence::Save, [this]() { actionSave(); });
    bindKey(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_S), [this]() { actionSaveAsOra(); });
    bindKey(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_E), [this]() { actionExportImage(); });
    bindKey(QKeySequence::Print, [this]() { actionPrint(); });
    bindKey(QKeySequence::Copy, [this]() { if (!m_canvas->hasActiveTextBox()) m_canvas->copySelection(); });
    bindKey(QKeySequence::Cut, [this]() { if (!m_canvas->hasActiveTextBox()) m_canvas->cutSelection(); });
    bindKey(QKeySequence::Paste, [this]() { if (!m_canvas->hasActiveTextBox()) m_canvas->pasteFromClipboard(); });
    bindKey(QKeySequence::SelectAll, [this]() { if (!m_canvas->hasActiveTextBox()) m_canvas->selectAll(); });
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_D), [this]() { m_canvas->clearSelection(); });

    // Zoom shortcuts (Ctrl++, Ctrl+=, Ctrl+-, Ctrl+0, +, -, 1..6 — PT, US & Numpad)
    auto doZoomIn  = [this]() { m_canvas->setZoom(m_canvas->zoom() * 1.25); };
    auto doZoomOut = [this]() { m_canvas->setZoom(m_canvas->zoom() / 1.25); };
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_Plus), doZoomIn);
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_Equal), doZoomIn);
    bindKey(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Plus), doZoomIn);
    bindKey(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Equal), doZoomIn);
    bindKey(QKeySequence(QKeyCombination(Qt::ControlModifier | Qt::KeypadModifier, Qt::Key_Plus)), doZoomIn);
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_Minus), doZoomOut);
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_Underscore), doZoomOut);
    bindKey(QKeySequence(QKeyCombination(Qt::ControlModifier | Qt::KeypadModifier, Qt::Key_Minus)), doZoomOut);
    bindKey(QKeySequence(Qt::Key_Plus), doZoomIn, true);
    bindKey(QKeySequence(Qt::Key_Equal), doZoomIn, true);
    bindKey(QKeySequence(Qt::Key_Minus), doZoomOut, true);
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_0), [this]() { m_canvas->fitToWindow(); });
    bindKey(QKeySequence(QKeyCombination(Qt::ControlModifier | Qt::KeypadModifier, Qt::Key_0)), [this]() { m_canvas->fitToWindow(); });
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_1), [this]() { m_canvas->setZoom(1.0); });
    bindKey(QKeySequence(Qt::Key_1), [this]() { m_canvas->setZoom(1.0); }, true);
    bindKey(QKeySequence(Qt::Key_2), [this]() { m_canvas->setZoom(2.0); }, true);
    bindKey(QKeySequence(Qt::Key_3), [this]() { m_canvas->setZoom(3.0); }, true);
    bindKey(QKeySequence(Qt::Key_4), [this]() { m_canvas->setZoom(4.0); }, true);
    bindKey(QKeySequence(Qt::Key_5), [this]() { m_canvas->setZoom(8.0); }, true);
    bindKey(QKeySequence(Qt::Key_6), [this]() { m_canvas->setZoom(16.0); }, true);

    // Brush size, layers, flip, grid, panel toggle
    bindKey(QKeySequence(Qt::Key_BracketLeft), [this]() { m_thickSlider->setValue(std::max(1, m_thickSlider->value() - 2)); }, true);
    bindKey(QKeySequence(Qt::Key_BracketRight), [this]() { m_thickSlider->setValue(std::min(150, m_thickSlider->value() + 2)); }, true);
    bindKey(QKeySequence(Qt::SHIFT | Qt::Key_N), [this]() { m_doc->addLayer(); }, true);
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_G), [this]() { m_canvas->setPixelGridVisible(!m_canvas->isPixelGridVisible()); });
    bindKey(QKeySequence(Qt::CTRL | Qt::Key_Apostrophe), [this]() { m_canvas->setPixelGridVisible(!m_canvas->isPixelGridVisible()); });
    bindKey(QKeySequence(Qt::SHIFT | Qt::Key_H), [this]() {
        if (m_canvas->hasActiveShape()) m_canvas->flipActiveShape(true);
        else if (m_canvas->hasActiveSticker()) m_canvas->flipActiveSticker(true);
        else if (m_canvas->hasSelection()) m_canvas->flipSelection(true);
        else m_doc->flipCanvas(true);
    }, true);
    bindKey(QKeySequence(Qt::SHIFT | Qt::Key_V), [this]() {
        if (m_canvas->hasActiveShape()) m_canvas->flipActiveShape(false);
        else if (m_canvas->hasActiveSticker()) m_canvas->flipActiveSticker(false);
        else if (m_canvas->hasSelection()) m_canvas->flipSelection(false);
        else m_doc->flipCanvas(false);
    }, true);
    bindKey(QKeySequence(Qt::Key_Tab), [this]() { m_rightPanelContainer->setVisible(!m_rightPanelContainer->isVisible()); }, true);

    // Tool shortcuts (B, P, E, G, I, M, Q, C, L, U, Shift+U, T)
    bindKey(QKeySequence(Qt::Key_B), [this]() { selectTopTab(0); m_brushBtns[0]->click(); }, true);
    bindKey(QKeySequence(Qt::Key_P), [this]() { selectTopTab(0); m_brushBtns[4]->click(); }, true);
    bindKey(QKeySequence(Qt::Key_E), [this]() { selectTopTab(0); m_brushBtns[6]->click(); }, true);
    bindKey(QKeySequence(Qt::Key_G), [this]() { selectTopTab(0); m_brushBtns[9]->click(); }, true);
    bindKey(QKeySequence(Qt::Key_I), [this]() { selectTopTab(0); m_canvas->setToolMode(CanvasToolMode::Eyedropper); refreshBrushPanelState(); }, true);
    bindKey(QKeySequence(Qt::Key_M), [this]() { if (!m_btnSelect->isChecked()) m_btnSelect->click(); }, true);
    bindKey(QKeySequence(Qt::Key_Q), [this]() { if (!m_btnLasso->isChecked()) m_btnLasso->click(); }, true);
    bindKey(QKeySequence(Qt::Key_C), [this]() { if (!m_btnCrop->isChecked()) m_btnCrop->click(); }, true);
    bindKey(QKeySequence(Qt::Key_L), [this]() { selectTopTab(1); m_canvas->setShapeKind(krita_engine::Shape2DKind::Line); }, true);
    bindKey(QKeySequence(Qt::Key_U), [this]() { selectTopTab(1); m_canvas->setShapeKind(krita_engine::Shape2DKind::Rectangle); }, true);
    bindKey(QKeySequence(Qt::SHIFT | Qt::Key_U), [this]() { selectTopTab(1); m_canvas->setShapeKind(krita_engine::Shape2DKind::Circle); }, true);
    bindKey(QKeySequence(Qt::Key_T), [this]() { selectTopTab(4); }, true);

    applyThemeStyles();
    retranslateUi();
    selectTopTab(0);
    syncActiveColorUI(m_activeColor);
    refreshLayersList();
    refreshStickersGrid();
    refreshUndoRedoButtons();
    updateWindowTitle();

    QTimer::singleShot(0, this, [this]() { m_canvas->fitToWindow(); });
}

QWidget* Paint3DMainWindow::buildTopBar()
{
    m_topBar = new QWidget(this);
    m_topBar->setObjectName(QStringLiteral("topBar"));
    m_topBar->setFixedHeight(58);

    auto* h = new QHBoxLayout(m_topBar);
    h->setContentsMargins(6, 0, 8, 0);
    h->setSpacing(2);

    auto makeTopBtn = [&](const QIcon& icon, const QString& label, bool checkable = false) {
        auto* b = new QToolButton(m_topBar);
        b->setIcon(icon);
        b->setIconSize(QSize(22, 22));
        b->setText(label);
        b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        b->setCheckable(checkable);
        b->setCursor(Qt::PointingHandCursor);
        b->setFixedHeight(58);
        b->setMinimumWidth(72);
        b->setProperty("topBtn", true);
        return b;
    };

    m_btnMenu = makeTopBtn(renderWhiteGlyphIcon(QStringLiteral(
        "<rect x='3' y='4' width='18' height='16' rx='1'/><line x1='3' y1='9' x2='21' y2='9'/>")),
        QStringLiteral("Menu"));
    m_btnMenu->setMinimumWidth(68);
    connect(m_btnMenu, &QToolButton::clicked, this, &Paint3DMainWindow::openMenuOverlay);
    h->addWidget(m_btnMenu);
    h->addStretch(1);

    // 7 Paint 3D Tabs (Krita Layers replaces 3D Shapes cleanly!)
    const QIcon tabIcons[7] = {
        renderWhiteGlyphIcon(QStringLiteral("<path d='M18.4 2.6L14 7l-1.6-1.6a2 2 0 0 0-2.8 0L8 7l9 9 1.6-1.6a2 2 0 0 0 0-2.8L17 10l4.4-4.4a2.1 2.1 0 1 0-3-3Z'/><path d='M9 8c-2 3-4 3.5-7 4l8 10c2-1 6-5 6-7'/>")),
        loadSvgIcon(QStringLiteral(":/icons/brancos/formas-2d.svg"), QSize(22, 22)),
        renderWhiteGlyphIcon(QStringLiteral("<polygon points='12 2 2 7 12 12 22 7 12 2'/><polyline points='2 12 12 17 22 12'/><polyline points='2 17 12 22 22 17'/>")),
        loadSvgIcon(QStringLiteral(":/icons/brancos/autocolagem.svg"), QSize(22, 22)),
        loadSvgIcon(QStringLiteral(":/icons/brancos/texto.svg"), QSize(22, 22)),
        loadSvgIcon(QStringLiteral(":/icons/brancos/efeitos.svg"), QSize(22, 22)),
        renderWhiteGlyphIcon(QStringLiteral("<rect x='4' y='4' width='16' height='16' rx='1'/><line x1='4' y1='9' x2='20' y2='9'/><line x1='9' y1='4' x2='9' y2='20'/>")),
    };

    for (int i = 0; i < 7; ++i) {
        m_tabBtns[i] = makeTopBtn(tabIcons[i], QStringLiteral(""), true);
        m_tabBtns[i]->setProperty("topTab", true);
        connect(m_tabBtns[i], &QToolButton::clicked, this, [this, i]() { selectTopTab(i); });
        h->addWidget(m_tabBtns[i]);
    }

    h->addStretch(1);

    m_btnPaste = makeTopBtn(renderWhiteGlyphIcon(QStringLiteral(
        "<rect x='8' y='2' width='8' height='4' rx='1'/><path d='M16 4h2a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2h2'/>")),
        QStringLiteral("Paste"));
    m_btnUndo = makeTopBtn(renderWhiteGlyphIcon(QStringLiteral(
        "<path d='M3 7v6h6'/><path d='M21 17a9 9 0 0 0-9-9 9 9 0 0 0-6 2.3L3 13'/>")),
        QStringLiteral("Undo"));
    m_btnHistory = makeTopBtn(renderWhiteGlyphIcon(QStringLiteral(
        "<path d='M3 12a9 9 0 1 0 3-6.7L3 8'/><path d='M3 3v5h5'/><path d='M12 7v5l3 2'/>")),
        QStringLiteral("History"), true);
    m_btnRedo = makeTopBtn(renderWhiteGlyphIcon(QStringLiteral(
        "<path d='M21 7v6h-6'/><path d='M3 17a9 9 0 0 1 9-9 9 9 0 0 1 6 2.3L21 13'/>")),
        QStringLiteral("Redo"));

    for (auto* b : {m_btnPaste, m_btnUndo, m_btnHistory, m_btnRedo}) {
        b->setMinimumWidth(52);
        h->addWidget(b);
    }

    connect(m_btnPaste, &QToolButton::clicked, this, [this]() { m_canvas->pasteFromClipboard(); });
    connect(m_btnUndo, &QToolButton::clicked, this, [this]() { m_canvas->discardAllTransientOverlays(); m_doc->undo(); });
    connect(m_btnRedo, &QToolButton::clicked, this, [this]() { m_canvas->discardAllTransientOverlays(); m_doc->redo(); });
    connect(m_btnHistory, &QToolButton::toggled, this, [this](bool on) {
        m_historyBar->setVisible(on);
        refreshHistoryBar();
    });

    return m_topBar;
}

QWidget* Paint3DMainWindow::buildHistoryBar()
{
    m_historyBar = new QWidget(this);
    m_historyBar->setObjectName(QStringLiteral("historyBar"));
    m_historyBar->setFixedHeight(40);
    m_historyBar->hide();

    auto* h = new QHBoxLayout(m_historyBar);
    h->setContentsMargins(16, 4, 16, 4);
    h->setSpacing(12);
    m_historyLabel = new QLabel(QStringLiteral("History: 1/1"), m_historyBar);
    m_historySlider = new QSlider(Qt::Horizontal, m_historyBar);
    m_historySlider->setRange(0, 0);
    h->addWidget(m_historyLabel);
    h->addWidget(m_historySlider, 1);

    connect(m_historySlider, &QSlider::valueChanged, this, [this](int idx) {
        m_doc->jumpToHistory(idx);
    });
    return m_historyBar;
}

QWidget* Paint3DMainWindow::buildSubBar()
{
    m_subBar = new QWidget(this);
    m_subBar->setObjectName(QStringLiteral("subBar"));
    m_subBar->setFixedHeight(42);

    auto* h = new QHBoxLayout(m_subBar);
    h->setContentsMargins(8, 0, 12, 0);
    h->setSpacing(4);

    auto makeSubBtn = [&](const QString& label) {
        auto* b = new QToolButton(m_subBar);
        b->setText(label);
        b->setIconSize(QSize(18, 18));
        b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setFixedHeight(40);
        b->setProperty("subBtn", true);
        return b;
    };

    m_btnSelect = makeSubBtn(QStringLiteral("Select"));
    m_btnLasso  = makeSubBtn(QStringLiteral("Lasso"));
    m_btnCrop   = makeSubBtn(QStringLiteral("Crop"));
    m_btnMagic  = makeSubBtn(QStringLiteral("Magic select"));

    h->addWidget(m_btnSelect);
    h->addWidget(m_btnLasso);
    h->addWidget(m_btnCrop);
    h->addWidget(m_btnMagic);
    h->addStretch(1);

    // Zoom control matching 01-janela-inicial.png (- [slider] + 100%)
    auto* btnOut = new QPushButton(QStringLiteral("−"), m_subBar);
    auto* btnIn  = new QPushButton(QStringLiteral("+"), m_subBar);
    btnOut->setFixedSize(28, 28);
    btnIn->setFixedSize(28, 28);
    btnOut->setProperty("zoomBtn", true);
    btnIn->setProperty("zoomBtn", true);

    m_zoomSlider = new QSlider(Qt::Horizontal, m_subBar);
    m_zoomSlider->setRange(0, 1000);
    m_zoomSlider->setValue(zoomToSlider(1.0));
    m_zoomSlider->setFixedWidth(150);

    m_btnZoomPct = new QPushButton(QStringLiteral("100%"), m_subBar);
    m_btnZoomPct->setFixedSize(78, 28);
    m_btnZoomPct->setProperty("zoomBtn", true);
    btnOut->setProperty("tip_en", QStringLiteral("Zoom out (Ctrl+-)"));
    btnOut->setProperty("tip_pt", QStringLiteral("Reduzir zoom (Ctrl+-)"));
    btnIn->setProperty("tip_en", QStringLiteral("Zoom in (Ctrl++)"));
    btnIn->setProperty("tip_pt", QStringLiteral("Ampliar zoom (Ctrl++)"));
    m_btnZoomPct->setProperty("tip_en", QStringLiteral("Fit canvas to window (Ctrl+0)"));
    m_btnZoomPct->setProperty("tip_pt", QStringLiteral("Ajustar tela à janela (Ctrl+0)"));

    h->addWidget(btnOut);
    h->addWidget(m_zoomSlider);
    h->addWidget(btnIn);
    h->addSpacing(6);
    h->addWidget(m_btnZoomPct);

    auto setSubMode = [this](QToolButton* active, CanvasToolMode mode, int stackIdx = -1) {
        for (auto* b : {m_btnSelect, m_btnLasso, m_btnCrop, m_btnMagic})
            b->setChecked(b == active && active->isChecked());
        if (active->isChecked()) {
            m_canvas->setToolMode(mode);
            if (stackIdx >= 0) m_rightStack->setCurrentIndex(stackIdx);
        } else {
            m_canvas->setToolMode(CanvasToolMode::Brush);
            m_rightStack->setCurrentIndex(m_activeTab);
        }
    };

    connect(m_btnSelect, &QToolButton::clicked, this, [this, setSubMode]() { setSubMode(m_btnSelect, CanvasToolMode::SelectRect); });
    connect(m_btnLasso,  &QToolButton::clicked, this, [this, setSubMode]() { setSubMode(m_btnLasso,  CanvasToolMode::SelectLasso); });
    connect(m_btnCrop,   &QToolButton::clicked, this, [this, setSubMode]() { setSubMode(m_btnCrop,   CanvasToolMode::Crop, 8); });
    connect(m_btnMagic,  &QToolButton::clicked, this, [this, setSubMode]() { setSubMode(m_btnMagic,  CanvasToolMode::MagicSelect); });

    connect(btnOut, &QPushButton::clicked, this, [this]() { m_canvas->setZoom(m_canvas->zoom() / 1.25); });
    connect(btnIn,  &QPushButton::clicked, this, [this]() { m_canvas->setZoom(m_canvas->zoom() * 1.25); });
    connect(m_zoomSlider, &QSlider::valueChanged, this, [this](int v) { m_canvas->setZoom(sliderToZoom(v)); });
    connect(m_btnZoomPct, &QPushButton::clicked, this, [this]() { m_canvas->fitToWindow(); });

    return m_subBar;
}

QWidget* Paint3DMainWindow::buildRightPanel()
{
    m_rightPanelContainer = new QWidget(this);
    m_rightPanelContainer->setObjectName(QStringLiteral("rightPanel"));
    m_rightPanelContainer->setFixedWidth(332);

    auto* v = new QVBoxLayout(m_rightPanelContainer);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);

    auto* scroll = new QScrollArea(m_rightPanelContainer);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_rightStack = new QStackedWidget(scroll);
    m_rightStack->setMaximumWidth(324);
    m_rightStack->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_rightStack->addWidget(buildBrushesPanel());   // 0
    m_rightStack->addWidget(buildShapesPanel());    // 1
    m_rightStack->addWidget(buildLayersPanel());    // 2 (Krita Layers replacing 3D!)
    m_rightStack->addWidget(buildStickersPanel());  // 3
    m_rightStack->addWidget(buildTextPanel());      // 4
    m_rightStack->addWidget(buildEffectsPanel());   // 5
    m_rightStack->addWidget(buildCanvasPanel());    // 6
    m_rightStack->addWidget(buildSelectionPanel()); // 7
    m_rightStack->addWidget(buildCropPanel());      // 8

    scroll->setWidget(m_rightStack);
    v->addWidget(scroll);
    return m_rightPanelContainer;
}

QWidget* Paint3DMainWindow::buildBrushesPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(14);

    m_brushTitleLbl = new QLabel(QStringLiteral("Marker"), page);
    m_brushTitleLbl->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(m_brushTitleLbl);

    // 5 x 2 Art Tools grid matching 01-janela-inicial.png
    auto* grid = new QGridLayout();
    grid->setSpacing(6);
    for (int i = 0; i < 10; ++i) {
        auto* b = new QToolButton(page);
        b->setIcon(loadSvgIcon(QString::fromLatin1(kBrushDefs[i].svgPath), QSize(32, 32)));
        b->setIconSize(QSize(32, 32));
        b->setFixedSize(50, 50);
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setProperty("toolCard", true);
        connect(b, &QToolButton::clicked, this, [this, i]() {
            m_canvas->setToolMode(CanvasToolMode::Brush);
            m_canvas->brushSettings().preset = kBrushDefs[i].preset;
            m_thickSlider->setValue(kBrushDefs[i].defaultThick);
            refreshBrushPanelState();
        });
        m_brushBtns[i] = b;
        grid->addWidget(b, i / 5, i % 5);
    }
    v->addLayout(grid);

    // Thickness slider + numeric box (hidden when Fill Bucket is active)
    m_thickSection = new QWidget(page);
    auto* tv = new QVBoxLayout(m_thickSection);
    tv->setContentsMargins(0, 0, 0, 0);
    tv->setSpacing(6);
    auto* thickHeader = new QHBoxLayout();
    auto* thickLbl = tagI18n(new QLabel(QStringLiteral("Thickness"), m_thickSection), "Thickness", "Espessura");
    m_thickSpin = new QSpinBox(m_thickSection);
    m_thickSpin->setRange(1, 150);
    m_thickSpin->setValue(8);
    m_thickSpin->setSuffix(QStringLiteral("px"));
    m_thickSpin->setFixedWidth(74);
    m_thickSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    thickHeader->addWidget(thickLbl);
    thickHeader->addStretch();
    thickHeader->addWidget(m_thickSpin);
    tv->addLayout(thickHeader);

    m_thickSlider = new QSlider(Qt::Horizontal, m_thickSection);
    m_thickSlider->setRange(1, 150);
    m_thickSlider->setValue(8);
    tv->addWidget(m_thickSlider);
    v->addWidget(m_thickSection);

    // Fill bucket tolerance + contiguous section (shown when Fill Bucket is active)
    m_fillSection = new QWidget(page);
    m_fillSection->hide();
    auto* fv = new QVBoxLayout(m_fillSection);
    fv->setContentsMargins(0, 0, 0, 0);
    fv->setSpacing(6);
    auto* tolHeader = new QHBoxLayout();
    auto* tolLbl = tagI18n(new QLabel(QStringLiteral("Tolerance"), m_fillSection), "Tolerance", "Tolerância");
    m_fillTolSpin = new QSpinBox(m_fillSection);
    m_fillTolSpin->setRange(0, 100);
    m_fillTolSpin->setValue(18);
    m_fillTolSpin->setSuffix(QStringLiteral("%"));
    m_fillTolSpin->setFixedWidth(74);
    m_fillTolSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    tolHeader->addWidget(tolLbl);
    tolHeader->addStretch();
    tolHeader->addWidget(m_fillTolSpin);
    fv->addLayout(tolHeader);

    m_fillTolSlider = new QSlider(Qt::Horizontal, m_fillSection);
    m_fillTolSlider->setRange(0, 100);
    m_fillTolSlider->setValue(18);
    fv->addWidget(m_fillTolSlider);

    m_fillContigCheck = tagI18n(new QCheckBox(QStringLiteral("Contiguous"), m_fillSection), "Contiguous", "Contíguo");
    m_fillContigCheck->setChecked(true);
    fv->addWidget(m_fillContigCheck);
    v->addWidget(m_fillSection);

    // Opacity slider + numeric box (01-janela-inicial.png)
    auto* opHeader = new QHBoxLayout();
    auto* opLbl = tagI18n(new QLabel(QStringLiteral("Opacity"), page), "Opacity", "Opacidade");
    m_opacitySpin = new QSpinBox(page);
    m_opacitySpin->setRange(1, 100);
    m_opacitySpin->setValue(100);
    m_opacitySpin->setSuffix(QStringLiteral("%"));
    m_opacitySpin->setFixedWidth(74);
    m_opacitySpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    opHeader->addWidget(opLbl);
    opHeader->addStretch();
    opHeader->addWidget(m_opacitySpin);
    v->addLayout(opHeader);

    m_opacitySlider = new QSlider(Qt::Horizontal, page);
    m_opacitySlider->setRange(1, 100);
    m_opacitySlider->setValue(100);
    v->addWidget(m_opacitySlider);

    // Material dropdown (Matte / Gloss / Dull Metal / Polished Metal — 01-janela-inicial.png)
    m_materialCombo = new QComboBox(page);
    m_materialCombo->setMinimumHeight(34);
    m_materialCombo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    v->addWidget(m_materialCombo);

    // Active color bar + Eyedropper button (01-janela-inicial.png)
    auto* colRow = new QHBoxLayout();
    colRow->setSpacing(6);
    m_activeColorBtn = new QPushButton(page);
    m_activeColorBtn->setFixedHeight(42);
    m_activeColorBtn->setCursor(Qt::PointingHandCursor);
    m_eyedropperBtn = new QPushButton(page);
    m_eyedropperBtn->setFixedSize(56, 42);
    m_eyedropperBtn->setIconSize(QSize(22, 22));
    m_eyedropperBtn->setCheckable(true);
    m_eyedropperBtn->setCursor(Qt::PointingHandCursor);
    m_eyedropperBtn->setProperty("fluentBtn", true);
    m_eyedropperBtn->setProperty("tip_en", QStringLiteral("Eyedropper (I)"));
    m_eyedropperBtn->setProperty("tip_pt", QStringLiteral("Conta-gotas (I)"));
    colRow->addWidget(m_activeColorBtn, 1);
    colRow->addWidget(m_eyedropperBtn);
    v->addLayout(colRow);

    // Exact 3 x 6 Paint 3D color palette (01-janela-inicial.png)
    auto* palGrid = new QGridLayout();
    palGrid->setSpacing(2);
    for (int i = 0; i < 18; ++i) {
        auto* sw = new QPushButton(page);
        sw->setFixedSize(44, 38);
        sw->setCursor(Qt::PointingHandCursor);
        sw->setStyleSheet(QStringLiteral("background: %1; border: 1px solid #C8CCD2;").arg(kPaint3DPalette[i].name()));
        connect(sw, &QPushButton::clicked, this, [this, i]() { syncActiveColorUI(kPaint3DPalette[i]); });
        m_paletteBtns[i] = sw;
        palGrid->addWidget(sw, i / 6, i % 6);
    }
    v->addLayout(palGrid);

    // '+ Add color' full-width button (01-janela-inicial.png)
    m_addColorBtn = new QPushButton(QStringLiteral("+  Add color"), page);
    m_addColorBtn->setMinimumHeight(38);
    m_addColorBtn->setCursor(Qt::PointingHandCursor);
    m_addColorBtn->setProperty("fluentBtn", true);
    v->addWidget(m_addColorBtn);
    v->addStretch();

    connect(m_thickSlider, &QSlider::valueChanged, this, [this](int val) {
        m_thickSpin->blockSignals(true); m_thickSpin->setValue(val); m_thickSpin->blockSignals(false);
        m_canvas->brushSettings().thickness = val;
    });
    connect(m_thickSpin, &QSpinBox::valueChanged, this, [this](int val) {
        m_thickSlider->setValue(val);
    });
    connect(m_fillTolSlider, &QSlider::valueChanged, this, [this](int val) {
        m_fillTolSpin->blockSignals(true); m_fillTolSpin->setValue(val); m_fillTolSpin->blockSignals(false);
        m_canvas->brushSettings().fillTolerance = val;
    });
    connect(m_fillTolSpin, &QSpinBox::valueChanged, this, [this](int val) {
        m_fillTolSlider->setValue(val);
    });
    connect(m_fillContigCheck, &QCheckBox::toggled, this, [this](bool on) {
        m_canvas->brushSettings().fillContiguous = on;
    });
    connect(m_opacitySlider, &QSlider::valueChanged, this, [this](int val) {
        m_opacitySpin->blockSignals(true); m_opacitySpin->setValue(val); m_opacitySpin->blockSignals(false);
        m_canvas->brushSettings().opacity = val / 100.0;
    });
    connect(m_opacitySpin, &QSpinBox::valueChanged, this, [this](int val) {
        m_opacitySlider->setValue(val);
    });
    connect(m_materialCombo, &QComboBox::currentIndexChanged, this, [this](int idx) {
        m_canvas->brushSettings().finish = static_cast<krita_engine::MaterialFinish>(std::clamp(idx, 0, 3));
    });
    auto openColorPicker = [this]() {
        Paint3DColorDialog dlg(m_activeColor, m_dark, m_pt, this);
        if (dlg.exec() == QDialog::Accepted)
            syncActiveColorUI(dlg.selectedColor());
    };
    connect(m_activeColorBtn, &QPushButton::clicked, this, openColorPicker);
    connect(m_addColorBtn, &QPushButton::clicked, this, openColorPicker);
    connect(m_eyedropperBtn, &QPushButton::clicked, this, [this](bool on) {
        m_canvas->setToolMode(on ? CanvasToolMode::Eyedropper : CanvasToolMode::Brush);
    });

    return page;
}

QWidget* Paint3DMainWindow::buildShapesPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(12);

    auto* heading = tagI18n(new QLabel(QStringLiteral("2D shapes"), page), "2D shapes", "Formas 2D");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Line and curve"), page), "Line and curve", "Linha e curva"));
    auto* curveRow = new QHBoxLayout();
    curveRow->setSpacing(6);
    for (auto kind : krita_engine::lineAndCurveKinds()) {
        auto* b = new QToolButton(page);
        b->setProperty("shapeKind", int(kind));
        b->setIconSize(QSize(28, 28));
        b->setFixedSize(50, 44);
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setProperty("toolCard", true);
        connect(b, &QToolButton::clicked, this, [this, kind, b]() {
            for (auto* sb : m_shapeBtns) sb->setChecked(sb == b);
            m_canvas->setToolMode(CanvasToolMode::Shape2D);
            m_canvas->setShapeKind(kind);
        });
        m_shapeBtns.push_back(b);
        curveRow->addWidget(b);
    }
    curveRow->addStretch();
    v->addLayout(curveRow);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("2D shapes"), page), "2D shapes", "Formas 2D"));
    auto* sGrid = new QGridLayout();
    sGrid->setSpacing(6);
    const auto closed = krita_engine::closedShape2DKinds();
    for (int i = 0; i < closed.size(); ++i) {
        auto kind = closed[i];
        auto* b = new QToolButton(page);
        b->setProperty("shapeKind", int(kind));
        b->setIconSize(QSize(28, 28));
        b->setFixedSize(50, 44);
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setProperty("toolCard", true);
        connect(b, &QToolButton::clicked, this, [this, kind, b]() {
            for (auto* sb : m_shapeBtns) sb->setChecked(sb == b);
            m_canvas->setToolMode(CanvasToolMode::Shape2D);
            m_canvas->setShapeKind(kind);
        });
        m_shapeBtns.push_back(b);
        sGrid->addWidget(b, i / 5, i % 5);
    }
    v->addLayout(sGrid);

    // Shape Fill / Stroke styling (clean 2-row layout so Portuguese labels never clip)
    auto* fillRow = new QHBoxLayout();
    m_shapeFillCheck = tagI18n(new QCheckBox(QStringLiteral("Fill"), page), "Fill", "Preenchimento");
    m_shapeFillColorBtn = new QPushButton(page);
    m_shapeFillColorBtn->setFixedSize(56, 26);
    fillRow->addWidget(m_shapeFillCheck);
    fillRow->addStretch();
    fillRow->addWidget(m_shapeFillColorBtn);
    v->addLayout(fillRow);

    auto* strokeRow = new QHBoxLayout();
    m_shapeStrokeCheck = tagI18n(new QCheckBox(QStringLiteral("Outline"), page), "Outline", "Contorno");
    m_shapeStrokeCheck->setChecked(true);
    m_shapeStrokeColorBtn = new QPushButton(page);
    m_shapeStrokeColorBtn->setFixedSize(56, 26);
    strokeRow->addWidget(m_shapeStrokeCheck);
    strokeRow->addStretch();
    strokeRow->addWidget(m_shapeStrokeColorBtn);
    v->addLayout(strokeRow);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Line thickness"), page), "Line thickness", "Espessura da linha"));
    m_shapeThickSlider = new QSlider(Qt::Horizontal, page);
    m_shapeThickSlider->setRange(1, 48);
    m_shapeThickSlider->setValue(4);
    v->addWidget(m_shapeThickSlider);

    // Active shape quick actions (visible while shape is floating)
    m_shapeActiveControls = new QWidget(page);
    m_shapeActiveControls->hide();
    auto* actLay = new QGridLayout(m_shapeActiveControls);
    actLay->setContentsMargins(0, 4, 0, 0);
    actLay->setSpacing(6);
    auto* btnRot    = tagI18n(new QPushButton(QStringLiteral("Rotate 90°"), m_shapeActiveControls), "Rotate 90°", "Rodar 90°");
    auto* btnFlipH  = tagI18n(new QPushButton(QStringLiteral("Flip H"), m_shapeActiveControls), "Flip H", "Inverter H");
    auto* btnCommit = tagI18n(new QPushButton(QStringLiteral("Done (Enter)"), m_shapeActiveControls), "Done (Enter)", "Concluir (Enter)");
    auto* btnCancel = tagI18n(new QPushButton(QStringLiteral("Cancel"), m_shapeActiveControls), "Cancel", "Cancelar");
    for (auto* b : {btnRot, btnFlipH, btnCommit, btnCancel}) b->setProperty("fluentBtn", true);
    actLay->addWidget(btnRot, 0, 0);
    actLay->addWidget(btnFlipH, 0, 1);
    actLay->addWidget(btnCommit, 1, 0);
    actLay->addWidget(btnCancel, 1, 1);
    v->addWidget(m_shapeActiveControls);
    v->addStretch();

    connect(m_shapeFillCheck, &QCheckBox::toggled, this, [this](bool on) {
        m_canvas->shapeStyle().hasFill = on; m_canvas->update();
    });
    connect(m_shapeStrokeCheck, &QCheckBox::toggled, this, [this](bool on) {
        m_canvas->shapeStyle().hasStroke = on; m_canvas->update();
    });
    connect(m_shapeThickSlider, &QSlider::valueChanged, this, [this](int val) {
        m_canvas->shapeStyle().strokeWidth = val; m_canvas->update();
    });
    connect(m_shapeFillColorBtn, &QPushButton::clicked, this, [this]() {
        Paint3DColorDialog dlg(m_canvas->shapeStyle().fillColor, m_dark, m_pt, this);
        if (dlg.exec() == QDialog::Accepted) {
            m_canvas->shapeStyle().fillColor = dlg.selectedColor();
            m_shapeFillColorBtn->setStyleSheet(QStringLiteral("background:%1; border:1px solid #999;").arg(dlg.selectedColor().name()));
            m_canvas->update();
        }
    });
    connect(m_shapeStrokeColorBtn, &QPushButton::clicked, this, [this]() {
        Paint3DColorDialog dlg(m_canvas->shapeStyle().strokeColor, m_dark, m_pt, this);
        if (dlg.exec() == QDialog::Accepted) {
            m_canvas->shapeStyle().strokeColor = dlg.selectedColor();
            m_shapeStrokeColorBtn->setStyleSheet(QStringLiteral("background:%1; border:1px solid #999;").arg(dlg.selectedColor().name()));
            m_canvas->update();
        }
    });
    connect(btnRot, &QPushButton::clicked, this, [this]() { m_canvas->rotateActiveShape(90.0); });
    connect(btnFlipH, &QPushButton::clicked, this, [this]() { m_canvas->flipActiveShape(true); });
    connect(btnCommit, &QPushButton::clicked, this, [this]() { m_canvas->commitActiveShape(); });
    connect(btnCancel, &QPushButton::clicked, this, [this]() { m_canvas->cancelActiveShape(); });

    // Select default Circle button initially so user sees active 2D shape
    if (m_shapeBtns.size() > 4) m_shapeBtns[4]->setChecked(true);

    return page;
}

QWidget* Paint3DMainWindow::buildLayersPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(10);

    auto* heading = tagI18n(new QLabel(QStringLiteral("Layers"), page), "Layers", "Camadas");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    // Top layer action bar
    auto* bar = new QGridLayout();
    bar->setSpacing(6);
    auto* btnAdd   = tagI18n(new QPushButton(QStringLiteral("+ New"), page), "+ New", "+ Nova");
    auto* btnDup   = tagI18n(new QPushButton(QStringLiteral("Duplicate"), page), "Duplicate", "Duplicar");
    auto* btnMerge = tagI18n(new QPushButton(QStringLiteral("Merge Down"), page), "Merge Down", "Unir abaixo");
    auto* btnUp    = tagI18n(new QPushButton(QStringLiteral("▲ Up"), page), "▲ Up", "▲ Subir");
    auto* btnDown  = tagI18n(new QPushButton(QStringLiteral("▼ Down"), page), "▼ Down", "▼ Descer");
    auto* btnDel   = tagI18n(new QPushButton(QStringLiteral("Delete"), page), "Delete", "Eliminar");
    for (auto* b : {btnAdd, btnDup, btnMerge, btnUp, btnDown, btnDel}) {
        b->setProperty("fluentBtn", true);
        b->setMinimumHeight(30);
    }
    bar->addWidget(btnAdd, 0, 0);
    bar->addWidget(btnDup, 0, 1);
    bar->addWidget(btnMerge, 0, 2);
    bar->addWidget(btnUp, 1, 0);
    bar->addWidget(btnDown, 1, 1);
    bar->addWidget(btnDel, 1, 2);
    v->addLayout(bar);

    // Blend Mode selector
    v->addWidget(tagI18n(new QLabel(QStringLiteral("Blend mode"), page), "Blend mode", "Modo de mistura"));
    m_blendModeCombo = new QComboBox(page);
    m_blendModeCombo->setMinimumHeight(32);
    m_blendModeCombo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    for (auto bm : krita_engine::allBlendModes()) {
        m_blendModeCombo->addItem(krita_engine::blendModeDisplayName(bm, m_pt), int(bm));
    }
    v->addWidget(m_blendModeCombo);

    // Active layer opacity
    m_layerOpacityLbl = new QLabel(QStringLiteral("Layer opacity: 100%"), page);
    v->addWidget(m_layerOpacityLbl);
    m_layerOpacitySlider = new QSlider(Qt::Horizontal, page);
    m_layerOpacitySlider->setRange(0, 100);
    m_layerOpacitySlider->setValue(100);
    v->addWidget(m_layerOpacitySlider);

    // Layer stack list (top layer first)
    m_layersList = new QListWidget(page);
    m_layersList->setIconSize(QSize(44, 30));
    m_layersList->setMinimumHeight(230);
    v->addWidget(m_layersList, 1);

    auto* btnFlat = tagI18n(new QPushButton(QStringLiteral("Flatten All Layers"), page), "Flatten All Layers", "Achatar camadas");
    btnFlat->setProperty("fluentBtn", true);
    btnFlat->setMinimumHeight(32);
    v->addWidget(btnFlat);

    connect(btnAdd, &QPushButton::clicked, this, [this]() { m_doc->addLayer(); });
    connect(btnDup, &QPushButton::clicked, this, [this]() { m_doc->duplicateLayer(m_doc->activeLayerIndex()); });
    connect(btnMerge, &QPushButton::clicked, this, [this]() { m_doc->mergeDown(m_doc->activeLayerIndex()); });
    connect(btnUp, &QPushButton::clicked, this, [this]() {
        int i = m_doc->activeLayerIndex();
        m_doc->moveLayer(i, i + 1);
    });
    connect(btnDown, &QPushButton::clicked, this, [this]() {
        int i = m_doc->activeLayerIndex();
        m_doc->moveLayer(i, i - 1);
    });
    connect(btnDel, &QPushButton::clicked, this, &Paint3DMainWindow::deleteActiveLayer);
    connect(btnFlat, &QPushButton::clicked, this, [this]() { m_doc->flattenAll(); });

    // Pressing Delete or Backspace while a layer is selected in the Layers list deletes it immediately!
    auto* delLayerSc = new QShortcut(QKeySequence(Qt::Key_Delete), m_layersList);
    delLayerSc->setContext(Qt::WidgetWithChildrenShortcut);
    connect(delLayerSc, &QShortcut::activated, this, &Paint3DMainWindow::deleteActiveLayer);
    auto* bsLayerSc = new QShortcut(QKeySequence(Qt::Key_Backspace), m_layersList);
    bsLayerSc->setContext(Qt::WidgetWithChildrenShortcut);
    connect(bsLayerSc, &QShortcut::activated, this, &Paint3DMainWindow::deleteActiveLayer);

    connect(m_blendModeCombo, &QComboBox::currentIndexChanged, this, [this](int idx) {
        if (m_syncingLayers || idx < 0) return;
        auto bm = static_cast<krita_engine::BlendMode>(m_blendModeCombo->itemData(idx).toInt());
        m_doc->setLayerBlendMode(m_doc->activeLayerIndex(), bm);
    });
    connect(m_layerOpacitySlider, &QSlider::valueChanged, this, [this](int val) {
        m_layerOpacityLbl->setText(QStringLiteral("%1: %2%")
            .arg(m_pt ? QStringLiteral("Opacidade da camada") : QStringLiteral("Layer opacity")).arg(val));
        if (m_syncingLayers) return;
        m_doc->setLayerOpacity(m_doc->activeLayerIndex(), val / 100.0);
    });
    connect(m_layersList, &QListWidget::currentRowChanged, this, [this](int row) {
        if (m_syncingLayers || row < 0) return;
        int docIdx = m_doc->layerCount() - 1 - row;
        m_doc->setActiveLayerIndex(docIdx);
    });
    connect(m_layersList, &QListWidget::itemChanged, this, [this](QListWidgetItem* item) {
        if (m_syncingLayers || !item) return;
        int docIdx = item->data(Qt::UserRole).toInt();
        m_doc->setLayerVisible(docIdx, item->checkState() == Qt::Checked);
    });
    connect(m_layersList, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        if (!item) return;
        int docIdx = item->data(Qt::UserRole).toInt();
        if (auto* l = m_doc->layerAt(docIdx)) {
            bool ok = false;
            QString name = QInputDialog::getText(this,
                m_pt ? QStringLiteral("Mudar nome da camada") : QStringLiteral("Rename layer"),
                m_pt ? QStringLiteral("Nome:") : QStringLiteral("Name:"),
                QLineEdit::Normal, l->name, &ok);
            if (ok && !name.trimmed().isEmpty())
                m_doc->renameLayer(docIdx, name);
        }
    });

    return page;
}

QWidget* Paint3DMainWindow::buildStickersPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(12);

    auto* heading = tagI18n(new QLabel(QStringLiteral("Stickers"), page), "Stickers", "Autocolantes");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    // Paint 3D 3 sub-tabs: Stickers / Textures / Custom (09-painel-stickers.png)
    auto* tabRow = new QHBoxLayout();
    const char* labelsEn[3] = {"Stickers", "Textures", "Custom"};
    const char* labelsPt[3] = {"Autocol.", "Texturas", "Meus"};
    for (int i = 0; i < 3; ++i) {
        auto* b = tagI18n(new QPushButton(QString::fromUtf8(labelsEn[i]), page), labelsEn[i], labelsPt[i]);
        b->setCheckable(true);
        b->setChecked(i == 0);
        b->setMinimumHeight(34);
        b->setProperty("fluentBtn", true);
        connect(b, &QPushButton::clicked, this, [this, i]() {
            m_stickerCat = static_cast<krita_engine::StickerCategory>(i);
            for (int k = 0; k < 3; ++k) m_stickerTabBtns[k]->setChecked(k == i);
            refreshStickersGrid();
        });
        m_stickerTabBtns[i] = b;
        tabRow->addWidget(b);
    }
    v->addLayout(tabRow);

    auto* btnAddCustom = tagI18n(new QPushButton(QStringLiteral("+  Add sticker (PNG / JPG)"), page),
                                 "+  Add sticker (PNG / JPG)", "+  Adicionar autocolante (PNG / JPG)");
    btnAddCustom->setProperty("fluentBtn", true);
    btnAddCustom->setMinimumHeight(34);
    connect(btnAddCustom, &QPushButton::clicked, this, [this]() {
        QString fn = QFileDialog::getOpenFileName(this,
            m_pt ? QStringLiteral("Importar autocolante") : QStringLiteral("Import Sticker"), QString(),
            QStringLiteral("Images (*.png *.jpg *.jpeg *.webp *.svg)"));
        if (!fn.isEmpty()) {
            krita_engine::KritaStickerLibrary::instance().importCustomSticker(fn);
            m_stickerCat = krita_engine::StickerCategory::Custom;
            for (int k = 0; k < 3; ++k) m_stickerTabBtns[k]->setChecked(k == 2);
            refreshStickersGrid();
        }
    });
    v->addWidget(btnAddCustom);

    m_stickersGridHost = new QWidget(page);
    new QGridLayout(m_stickersGridHost);
    v->addWidget(m_stickersGridHost);

    // Floating sticker active controls
    m_stickerActiveBar = new QWidget(page);
    m_stickerActiveBar->hide();
    auto* sv = new QVBoxLayout(m_stickerActiveBar);
    sv->setContentsMargins(0, 6, 0, 0);
    sv->setSpacing(8);
    sv->addWidget(tagI18n(new QLabel(QStringLiteral("Sticker opacity"), m_stickerActiveBar), "Sticker opacity", "Opacidade do autocolante"));
    m_stickerOpacitySlider = new QSlider(Qt::Horizontal, m_stickerActiveBar);
    m_stickerOpacitySlider->setRange(10, 100);
    m_stickerOpacitySlider->setValue(100);
    sv->addWidget(m_stickerOpacitySlider);

    auto* actRow = new QGridLayout();
    auto* btnStamp  = tagI18n(new QPushButton(QStringLiteral("Stamp"), m_stickerActiveBar), "Stamp", "Carimbar");
    auto* btnDone   = tagI18n(new QPushButton(QStringLiteral("Done"), m_stickerActiveBar), "Done", "Concluir");
    auto* btnRot    = tagI18n(new QPushButton(QStringLiteral("Rotate 90°"), m_stickerActiveBar), "Rotate 90°", "Rodar 90°");
    auto* btnCancel = tagI18n(new QPushButton(QStringLiteral("Cancel"), m_stickerActiveBar), "Cancel", "Cancelar");
    for (auto* b : {btnStamp, btnDone, btnRot, btnCancel}) b->setProperty("fluentBtn", true);
    actRow->addWidget(btnStamp, 0, 0);
    actRow->addWidget(btnDone, 0, 1);
    actRow->addWidget(btnRot, 1, 0);
    actRow->addWidget(btnCancel, 1, 1);
    sv->addLayout(actRow);
    v->addWidget(m_stickerActiveBar);
    v->addStretch();

    connect(m_stickerOpacitySlider, &QSlider::valueChanged, this, [this](int val) { m_canvas->setStickerOpacity(val / 100.0); });
    connect(btnStamp, &QPushButton::clicked, this, [this]() { m_canvas->stampActiveSticker(true); });
    connect(btnDone, &QPushButton::clicked, this, [this]() { m_canvas->stampActiveSticker(false); });
    connect(btnRot, &QPushButton::clicked, this, [this]() { m_canvas->rotateActiveSticker(90.0); });
    connect(btnCancel, &QPushButton::clicked, this, [this]() { m_canvas->cancelActiveSticker(); });

    return page;
}

QWidget* Paint3DMainWindow::buildTextPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(12);

    auto* heading = tagI18n(new QLabel(QStringLiteral("2D Text"), page), "2D Text", "Texto 2D");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    auto* hint = tagI18n(new QLabel(QStringLiteral("Click anywhere on the canvas to place a text box."), page),
                         "Click anywhere on the canvas to place a text box.",
                         "Clica em qualquer ponto da tela para colocar uma caixa de texto.");
    hint->setWordWrap(true);
    v->addWidget(hint);

    // Font family combo (10-painel-texto.png)
    m_fontCombo = new QComboBox(page);
    m_fontCombo->setMinimumHeight(34);
    m_fontCombo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    m_fontCombo->setMinimumContentsLength(12);
    const QStringList families = QFontDatabase::families();
    m_fontCombo->addItems(families);
    int libIdx = m_fontCombo->findText(QStringLiteral("Liberation Sans"));
    if (libIdx >= 0) m_fontCombo->setCurrentIndex(libIdx);
    v->addWidget(m_fontCombo);

    // Font size + color swatch row (10-painel-texto.png)
    auto* sizeRow = new QHBoxLayout();
    m_fontSizeCombo = new QComboBox(page);
    m_fontSizeCombo->setMinimumHeight(34);
    for (int sz : {12, 16, 20, 24, 32, 40, 48, 64, 72, 96, 128})
        m_fontSizeCombo->addItem(QString::number(sz), sz);
    m_fontSizeCombo->setCurrentText(QStringLiteral("48"));
    m_textColorBtn = new QPushButton(page);
    m_textColorBtn->setFixedSize(40, 34);
    m_textColorBtn->setStyleSheet(QStringLiteral("background: #111111; border: 1px solid #999;"));
    sizeRow->addWidget(m_fontSizeCombo, 1);
    sizeRow->addWidget(m_textColorBtn);
    v->addLayout(sizeRow);

    // B / I / U toggle row (10-painel-texto.png)
    auto* styleRow = new QHBoxLayout();
    m_btnBold = new QPushButton(QStringLiteral("B"), page);
    m_btnItalic = new QPushButton(QStringLiteral("I"), page);
    m_btnUnderline = new QPushButton(QStringLiteral("U"), page);
    m_btnBold->setStyleSheet(QStringLiteral("font-weight: bold; font-size: 15px;"));
    m_btnItalic->setStyleSheet(QStringLiteral("font-style: italic; font-size: 15px;"));
    m_btnUnderline->setStyleSheet(QStringLiteral("text-decoration: underline; font-size: 15px;"));
    for (auto* b : {m_btnBold, m_btnItalic, m_btnUnderline}) {
        b->setCheckable(true);
        b->setMinimumHeight(38);
        b->setProperty("fluentBtn", true);
        styleRow->addWidget(b);
    }
    v->addLayout(styleRow);

    // Alignment row (Left / Center / Right — 10-painel-texto.png)
    auto* alignRow = new QHBoxLayout();
    m_btnAlignL = tagI18n(new QPushButton(QStringLiteral("≡ L"), page), "≡ L", "≡ E");
    m_btnAlignC = tagI18n(new QPushButton(QStringLiteral("≡ C"), page), "≡ C", "≡ C");
    m_btnAlignR = tagI18n(new QPushButton(QStringLiteral("≡ R"), page), "≡ R", "≡ D");
    m_btnAlignL->setProperty("tip_en", QStringLiteral("Align left"));
    m_btnAlignL->setProperty("tip_pt", QStringLiteral("Alinhar à esquerda"));
    m_btnAlignC->setProperty("tip_en", QStringLiteral("Align center"));
    m_btnAlignC->setProperty("tip_pt", QStringLiteral("Centrar"));
    m_btnAlignR->setProperty("tip_en", QStringLiteral("Align right"));
    m_btnAlignR->setProperty("tip_pt", QStringLiteral("Alinhar à direita"));
    for (auto* b : {m_btnAlignL, m_btnAlignC, m_btnAlignR}) {
        b->setCheckable(true);
        b->setMinimumHeight(36);
        b->setProperty("fluentBtn", true);
        alignRow->addWidget(b);
    }
    m_btnAlignL->setChecked(true);
    v->addLayout(alignRow);

    auto* textBgRow = new QHBoxLayout();
    m_textBgCheck = tagI18n(new QCheckBox(QStringLiteral("Background fill"), page),
                            "Background fill", "Preenchimento do fundo");
    m_textBgColorBtn = new QPushButton(page);
    m_textBgColorBtn->setFixedSize(44, 28);
    m_textBgColorBtn->setCursor(Qt::PointingHandCursor);
    m_textBgColorBtn->setStyleSheet(QStringLiteral("background: #FFFFFF; border: 1px solid #999;"));
    m_textBgColorBtn->setProperty("tip_en", QStringLiteral("Background fill color"));
    m_textBgColorBtn->setProperty("tip_pt", QStringLiteral("Cor de preenchimento do fundo"));
    textBgRow->addWidget(m_textBgCheck);
    textBgRow->addStretch();
    textBgRow->addWidget(m_textBgColorBtn);
    v->addLayout(textBgRow);

    auto* commitRow = new QHBoxLayout();
    auto* btnApplyText  = tagI18n(new QPushButton(QStringLiteral("Commit Text"), page), "Commit Text", "Aplicar texto");
    auto* btnCancelText = tagI18n(new QPushButton(QStringLiteral("Cancel"), page), "Cancel", "Cancelar");
    btnApplyText->setProperty("fluentBtn", true);
    btnCancelText->setProperty("fluentBtn", true);
    commitRow->addWidget(btnApplyText);
    commitRow->addWidget(btnCancelText);
    v->addLayout(commitRow);
    v->addStretch();

    auto syncText = [this]() {
        m_canvas->textStyle().fontFamily = m_fontCombo->currentText();
        m_canvas->textStyle().fontSize = m_fontSizeCombo->currentData().toInt();
        m_canvas->textStyle().bold = m_btnBold->isChecked();
        m_canvas->textStyle().italic = m_btnItalic->isChecked();
        m_canvas->textStyle().underline = m_btnUnderline->isChecked();
        m_canvas->textStyle().backgroundFill = m_textBgCheck->isChecked();
        m_canvas->applyTextStyleToEditor();
    };
    connect(m_fontCombo, &QComboBox::currentTextChanged, this, syncText);
    connect(m_fontSizeCombo, &QComboBox::currentIndexChanged, this, syncText);
    connect(m_btnBold, &QPushButton::toggled, this, syncText);
    connect(m_btnItalic, &QPushButton::toggled, this, syncText);
    connect(m_btnUnderline, &QPushButton::toggled, this, syncText);
    connect(m_textBgCheck, &QCheckBox::toggled, this, syncText);
    connect(m_btnAlignL, &QPushButton::clicked, this, [this]() {
        m_btnAlignL->setChecked(true); m_btnAlignC->setChecked(false); m_btnAlignR->setChecked(false);
        m_canvas->textStyle().alignment = Qt::AlignLeft; m_canvas->applyTextStyleToEditor();
    });
    connect(m_btnAlignC, &QPushButton::clicked, this, [this]() {
        m_btnAlignL->setChecked(false); m_btnAlignC->setChecked(true); m_btnAlignR->setChecked(false);
        m_canvas->textStyle().alignment = Qt::AlignHCenter; m_canvas->applyTextStyleToEditor();
    });
    connect(m_btnAlignR, &QPushButton::clicked, this, [this]() {
        m_btnAlignL->setChecked(false); m_btnAlignC->setChecked(false); m_btnAlignR->setChecked(true);
        m_canvas->textStyle().alignment = Qt::AlignRight; m_canvas->applyTextStyleToEditor();
    });
    connect(m_textColorBtn, &QPushButton::clicked, this, [this]() {
        Paint3DColorDialog dlg(m_canvas->textStyle().color, m_dark, m_pt, this);
        if (dlg.exec() == QDialog::Accepted) {
            m_canvas->textStyle().color = dlg.selectedColor();
            m_textColorBtn->setStyleSheet(QStringLiteral("background:%1; border:1px solid #999;").arg(dlg.selectedColor().name()));
            m_canvas->applyTextStyleToEditor();
        }
    });
    connect(m_textBgColorBtn, &QPushButton::clicked, this, [this]() {
        Paint3DColorDialog dlg(m_canvas->textStyle().backgroundColor, m_dark, m_pt, this);
        if (dlg.exec() == QDialog::Accepted) {
            m_canvas->textStyle().backgroundColor = dlg.selectedColor();
            m_textBgColorBtn->setStyleSheet(QStringLiteral("background:%1; border:1px solid #999;").arg(dlg.selectedColor().name()));
            if (!m_textBgCheck->isChecked()) m_textBgCheck->setChecked(true);
            m_canvas->applyTextStyleToEditor();
        }
    });
    connect(btnApplyText, &QPushButton::clicked, this, [this]() { m_canvas->commitTextBox(); });
    connect(btnCancelText, &QPushButton::clicked, this, [this]() { m_canvas->cancelTextBox(); });

    return page;
}

QWidget* Paint3DMainWindow::buildEffectsPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 14, 20, 14);
    v->setSpacing(9);

    auto* heading = tagI18n(new QLabel(QStringLiteral("Effects"), page), "Effects", "Efeitos");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    m_effectNameLbl = new QLabel(QStringLiteral("Filter: Default"), page);
    v->addWidget(m_effectNameLbl);

    // Exact 5-column circular filter grid matching 11-painel-efeitos.png
    auto* cGrid = new QGridLayout();
    cGrid->setSpacing(10);
    const auto& presets = krita_engine::allEffectPresets();
    auto refreshEffectRings = [this]() {
        const auto& ps = krita_engine::allEffectPresets();
        for (int k = 0; k < m_effectCircleBtns.size() && k < ps.size(); ++k) {
            bool active = (k == m_selectedEffectIdx);
            m_effectCircleBtns[k]->setStyleSheet(QStringLiteral(
                "QPushButton { background: %1; border: %2px solid %3; border-radius: 19px; }"
                "QPushButton:hover { border: 2px solid #0067B8; }")
                .arg(ps[k].swatchColor.name(),
                     active ? QStringLiteral("3") : QStringLiteral("2"),
                     active ? QStringLiteral("#0067B8") : QStringLiteral("#99A0AA")));
        }
    };
    for (int i = 0; i < presets.size(); ++i) {
        auto* btn = new QPushButton(page);
        btn->setFixedSize(38, 38);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setToolTip(m_pt ? presets[i].namePt : presets[i].nameEn);
        connect(btn, &QPushButton::clicked, this, [this, i, refreshEffectRings]() {
            m_selectedEffectIdx = i;
            refreshEffectRings();
            const auto& ps = krita_engine::allEffectPresets();
            m_effectNameLbl->setText(QStringLiteral("%1: %2")
                .arg(m_pt ? QStringLiteral("Filtro") : QStringLiteral("Filter"),
                     m_pt ? ps[i].namePt : ps[i].nameEn));
            m_canvas->setEffectPreview(m_selectedEffectIdx, m_effectIntensitySlider->value() / 100.0,
                                       m_lightWheel->angleDeg(), m_lightWheel->strength());
        });
        m_effectCircleBtns.push_back(btn);
        cGrid->addWidget(btn, i / 5, i % 5);
    }
    refreshEffectRings();
    v->addLayout(cGrid);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Light wheel"), page), "Light wheel", "Roda de luzes"));
    m_lightWheel = new LightWheelWidget(page);
    v->addWidget(m_lightWheel, 0, Qt::AlignHCenter);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Intensity"), page), "Intensity", "Intensidade"));
    m_effectIntensitySlider = new QSlider(Qt::Horizontal, page);
    m_effectIntensitySlider->setRange(10, 100);
    m_effectIntensitySlider->setValue(100);
    v->addWidget(m_effectIntensitySlider);

    auto* applyRow = new QHBoxLayout();
    auto* btnApply = tagI18n(new QPushButton(QStringLiteral("Apply"), page), "Apply", "Aplicar");
    auto* btnReset = tagI18n(new QPushButton(QStringLiteral("Reset"), page), "Reset", "Repor");
    btnApply->setProperty("accentBtn", true);
    btnReset->setProperty("fluentBtn", true);
    btnApply->setMinimumHeight(34);
    btnReset->setMinimumHeight(34);
    applyRow->addWidget(btnApply);
    applyRow->addWidget(btnReset);
    v->addLayout(applyRow);

    // Blur & Sharpen
    v->addSpacing(8);
    v->addWidget(tagI18n(new QLabel(QStringLiteral("Blur / Sharpen radius"), page),
                         "Blur / Sharpen radius", "Raio de desfoque / nitidez"));
    m_blurRadiusSlider = new QSlider(Qt::Horizontal, page);
    m_blurRadiusSlider->setRange(1, 12);
    m_blurRadiusSlider->setValue(3);
    v->addWidget(m_blurRadiusSlider);

    auto* kRow = new QHBoxLayout();
    auto* btnBlur  = tagI18n(new QPushButton(QStringLiteral("Gaussian Blur"), page), "Gaussian Blur", "Desfoque gaussiano");
    auto* btnSharp = tagI18n(new QPushButton(QStringLiteral("Sharpen"), page), "Sharpen", "Nitidez");
    btnBlur->setProperty("fluentBtn", true);
    btnSharp->setProperty("fluentBtn", true);
    btnBlur->setMinimumHeight(32);
    btnSharp->setMinimumHeight(32);
    kRow->addWidget(btnBlur);
    kRow->addWidget(btnSharp);
    v->addLayout(kRow);
    v->addStretch();

    connect(m_lightWheel, &LightWheelWidget::lightChanged, this, [this](qreal ang, qreal str) {
        m_canvas->setEffectPreview(m_selectedEffectIdx, m_effectIntensitySlider->value() / 100.0, ang, str);
    });
    connect(m_effectIntensitySlider, &QSlider::valueChanged, this, [this](int val) {
        m_canvas->setEffectPreview(m_selectedEffectIdx, val / 100.0, m_lightWheel->angleDeg(), m_lightWheel->strength());
    });
    connect(btnApply, &QPushButton::clicked, this, [this]() { m_canvas->applyEffectPreview(); });
    connect(btnReset, &QPushButton::clicked, this, [this, refreshEffectRings]() {
        m_selectedEffectIdx = 0;
        refreshEffectRings();
        const auto& ps = krita_engine::allEffectPresets();
        if (!ps.isEmpty()) {
            m_effectNameLbl->setText(QStringLiteral("%1: %2")
                .arg(m_pt ? QStringLiteral("Filtro") : QStringLiteral("Filter"),
                     m_pt ? ps[0].namePt : ps[0].nameEn));
        }
        m_lightWheel->reset();
        m_canvas->clearEffectPreview();
    });
    connect(btnBlur, &QPushButton::clicked, this, [this]() {
        m_canvas->applyBlurOrSharpen(false, m_blurRadiusSlider->value());
    });
    connect(btnSharp, &QPushButton::clicked, this, [this]() {
        m_canvas->applyBlurOrSharpen(true, m_blurRadiusSlider->value());
    });

    return page;
}

QWidget* Paint3DMainWindow::buildCanvasPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(14);

    auto* heading = tagI18n(new QLabel(QStringLiteral("Canvas"), page), "Canvas", "Tela");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    // Exact switches matching 12-painel-tela.png
    auto* showRow = new QHBoxLayout();
    m_swShowCanvas = new FluentSwitch(true, page);
    showRow->addWidget(m_swShowCanvas);
    showRow->addSpacing(10);
    showRow->addWidget(tagI18n(new QLabel(QStringLiteral("Show canvas"), page), "Show canvas", "Mostrar tela"));
    showRow->addStretch();
    v->addLayout(showRow);

    auto* transRow = new QHBoxLayout();
    m_swTransparent = new FluentSwitch(false, page);
    transRow->addWidget(m_swTransparent);
    transRow->addSpacing(10);
    transRow->addWidget(tagI18n(new QLabel(QStringLiteral("Transparent canvas"), page), "Transparent canvas", "Tela transparente"));
    transRow->addStretch();
    v->addLayout(transRow);

    v->addSpacing(6);
    v->addWidget(tagI18n(new QLabel(QStringLiteral("Resize canvas"), page), "Resize canvas", "Redimensionar tela"));

    auto* dimRow = new QHBoxLayout();
    m_canvasWSpin = new QSpinBox(page);
    m_canvasWSpin->setRange(1, 8192);
    m_canvasWSpin->setValue(m_doc->width());
    m_canvasWSpin->setSuffix(QStringLiteral("px"));
    m_canvasWSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_canvasHSpin = new QSpinBox(page);
    m_canvasHSpin->setRange(1, 8192);
    m_canvasHSpin->setValue(m_doc->height());
    m_canvasHSpin->setSuffix(QStringLiteral("px"));
    m_canvasHSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    dimRow->addWidget(m_canvasWSpin);
    dimRow->addWidget(m_canvasHSpin);
    v->addLayout(dimRow);

    m_canvasLockRatio = tagI18n(new QCheckBox(QStringLiteral("Lock aspect ratio"), page), "Lock aspect ratio", "Bloquear proporção");
    m_canvasLockRatio->setChecked(true);
    m_canvasResample = tagI18n(new QCheckBox(QStringLiteral("Resize image with canvas"), page), "Resize image with canvas", "Redimensionar imagem com tela");
    m_canvasResample->setChecked(true);
    auto* gridCheck = tagI18n(new QCheckBox(QStringLiteral("Show pixel grid (high zoom)"), page), "Show pixel grid (high zoom)", "Mostrar grelha de píxeis");
    v->addWidget(m_canvasLockRatio);
    v->addWidget(m_canvasResample);
    v->addWidget(gridCheck);

    auto* btnApplySize = tagI18n(new QPushButton(QStringLiteral("Apply Size"), page), "Apply Size", "Aplicar tamanho");
    btnApplySize->setProperty("accentBtn", true);
    btnApplySize->setMinimumHeight(34);
    v->addWidget(btnApplySize);

    v->addSpacing(8);
    v->addWidget(tagI18n(new QLabel(QStringLiteral("Rotate and flip"), page), "Rotate and flip", "Rodar e inverter"));
    auto* tfRow = new QHBoxLayout();
    auto* bCCW = new QPushButton(QStringLiteral("↺ 90°"), page);
    auto* bCW  = new QPushButton(QStringLiteral("↻ 90°"), page);
    auto* bFH  = new QPushButton(QStringLiteral("⇄"), page);
    auto* bFV  = new QPushButton(QStringLiteral("⇅"), page);
    for (auto* b : {bCCW, bCW, bFH, bFV}) {
        b->setProperty("fluentBtn", true);
        b->setMinimumHeight(38);
        tfRow->addWidget(b);
    }
    v->addLayout(tfRow);
    v->addStretch();

    connect(m_swShowCanvas, &FluentSwitch::toggled, this, [this](bool on) { m_doc->setShowCanvas(on); });
    connect(m_swTransparent, &FluentSwitch::toggled, this, [this](bool on) { m_doc->setTransparentCanvas(on); });
    connect(gridCheck, &QCheckBox::toggled, this, [this](bool on) { m_canvas->setPixelGridVisible(on); });
    connect(m_canvasWSpin, &QSpinBox::valueChanged, this, [this](int w) {
        if (m_syncingCanvasDims || !m_canvasLockRatio->isChecked()) return;
        m_syncingCanvasDims = true;
        double ratio = double(m_doc->height()) / std::max(1, m_doc->width());
        m_canvasHSpin->setValue(std::clamp(int(std::lround(w * ratio)), 1, 8192));
        m_syncingCanvasDims = false;
    });
    connect(m_canvasHSpin, &QSpinBox::valueChanged, this, [this](int h) {
        if (m_syncingCanvasDims || !m_canvasLockRatio->isChecked()) return;
        m_syncingCanvasDims = true;
        double ratio = double(m_doc->width()) / std::max(1, m_doc->height());
        m_canvasWSpin->setValue(std::clamp(int(std::lround(h * ratio)), 1, 8192));
        m_syncingCanvasDims = false;
    });
    connect(btnApplySize, &QPushButton::clicked, this, [this]() {
        m_doc->resizeCanvas(m_canvasWSpin->value(), m_canvasHSpin->value(), m_canvasResample->isChecked());
    });
    connect(bCCW, &QPushButton::clicked, this, [this]() { m_doc->rotate90(false); });
    connect(bCW,  &QPushButton::clicked, this, [this]() { m_doc->rotate90(true); });
    connect(bFH,  &QPushButton::clicked, this, [this]() { m_doc->flipCanvas(true); });
    connect(bFV,  &QPushButton::clicked, this, [this]() { m_doc->flipCanvas(false); });

    return page;
}

QWidget* Paint3DMainWindow::buildSelectionPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(12);

    auto* heading = tagI18n(new QLabel(QStringLiteral("2D Selection"), page), "2D Selection", "Seleção 2D");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    m_selDimsLbl = new QLabel(QStringLiteral("0 × 0 px"), page);
    v->addWidget(m_selDimsLbl);

    auto* btnMakeSticker = tagI18n(new QPushButton(QStringLiteral("Make sticker"), page), "Make sticker", "Criar autocolante");
    btnMakeSticker->setProperty("fluentBtn", true);
    btnMakeSticker->setMinimumHeight(40);
    v->addWidget(btnMakeSticker);

    auto* selRow = new QHBoxLayout();
    auto* btnAll     = tagI18n(new QPushButton(QStringLiteral("Select all"), page), "Select all", "Selecionar tudo");
    auto* btnCropSel = tagI18n(new QPushButton(QStringLiteral("Crop"), page), "Crop", "Recortar");
    btnAll->setProperty("fluentBtn", true); btnAll->setMinimumHeight(38);
    btnCropSel->setProperty("fluentBtn", true); btnCropSel->setMinimumHeight(38);
    selRow->addWidget(btnAll);
    selRow->addWidget(btnCropSel);
    v->addLayout(selRow);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Edit"), page), "Edit", "Editar"));
    auto* edRow = new QHBoxLayout();
    auto* bCut   = tagI18n(new QPushButton(QStringLiteral("Cut"), page), "Cut", "Cortar");
    auto* bCopy  = tagI18n(new QPushButton(QStringLiteral("Copy"), page), "Copy", "Copiar");
    auto* bPaste = tagI18n(new QPushButton(QStringLiteral("Paste"), page), "Paste", "Colar");
    auto* bDel   = tagI18n(new QPushButton(QStringLiteral("Del"), page), "Del", "Apagar");
    for (auto* b : {bCut, bCopy, bPaste, bDel}) { b->setProperty("fluentBtn", true); b->setMinimumHeight(34); b->setMinimumWidth(52); edRow->addWidget(b); }
    v->addLayout(edRow);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Rotate and flip"), page), "Rotate and flip", "Rodar e inverter"));
    auto* tfRow = new QHBoxLayout();
    auto* bCCW = new QPushButton(QStringLiteral("↺"), page);
    auto* bCW  = new QPushButton(QStringLiteral("↻"), page);
    auto* bFH  = new QPushButton(QStringLiteral("⇄"), page);
    auto* bFV  = new QPushButton(QStringLiteral("⇅"), page);
    for (auto* b : {bCCW, bCW, bFH, bFV}) { b->setProperty("fluentBtn", true); b->setMinimumHeight(38); tfRow->addWidget(b); }
    v->addLayout(tfRow);
    v->addStretch();

    connect(btnMakeSticker, &QPushButton::clicked, this, [this]() {
        QImage img = m_canvas->extractSelectionImage();
        if (!img.isNull()) {
            krita_engine::KritaStickerLibrary::instance().addCustomStickerImage(QStringLiteral("selection"), img);
            refreshStickersGrid();
            selectTopTab(3);
        }
    });
    connect(btnAll, &QPushButton::clicked, this, [this]() { m_canvas->selectAll(); });
    connect(btnCropSel, &QPushButton::clicked, this, [this]() {
        QRect r = m_canvas->selectionRect();
        m_canvas->clearSelection();
        m_doc->cropCanvas(r);
    });
    connect(bCut, &QPushButton::clicked, this, [this]() { m_canvas->cutSelection(); });
    connect(bCopy, &QPushButton::clicked, this, [this]() { m_canvas->copySelection(); });
    connect(bPaste, &QPushButton::clicked, this, [this]() { m_canvas->pasteFromClipboard(); });
    connect(bDel, &QPushButton::clicked, this, [this]() { m_canvas->deleteSelection(); });
    connect(bCCW, &QPushButton::clicked, this, [this]() { m_canvas->rotateSelection90(false); });
    connect(bCW,  &QPushButton::clicked, this, [this]() { m_canvas->rotateSelection90(true); });
    connect(bFH,  &QPushButton::clicked, this, [this]() { m_canvas->flipSelection(true); });
    connect(bFV,  &QPushButton::clicked, this, [this]() { m_canvas->flipSelection(false); });

    return page;
}

QWidget* Paint3DMainWindow::buildCropPanel()
{
    auto* page = new QWidget();
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(12);

    auto* heading = tagI18n(new QLabel(QStringLiteral("Crop"), page), "Crop", "Recortar");
    heading->setObjectName(QStringLiteral("panelHeading"));
    v->addWidget(heading);

    v->addWidget(tagI18n(new QLabel(QStringLiteral("Choose framing"), page), "Choose framing", "Escolher enquadramento"));
    auto* ratioGrid = new QGridLayout();
    ratioGrid->setSpacing(6);
    const QPair<QString, qreal> ratios[] = {
        {"16:9", 16.0/9.0}, {"5:3", 5.0/3.0}, {"3:2", 3.0/2.0},
        {"4:3", 4.0/3.0}, {"1:1", 1.0}, {"9:16", 9.0/16.0}, {"Custom", 0.0}
    };
    for (int i = 0; i < 7; ++i) {
        auto* b = new QPushButton(ratios[i].first, page);
        if (i == 6) tagI18n(b, "Custom", "Personalizado");
        b->setProperty("fluentBtn", true);
        b->setMinimumHeight(40);
        qreal r = ratios[i].second;
        connect(b, &QPushButton::clicked, this, [this, r]() { m_canvas->setCropAspectRatio(r); });
        ratioGrid->addWidget(b, i / 3, i % 3);
    }
    v->addLayout(ratioGrid);

    auto* dimRow = new QHBoxLayout();
    m_cropWSpin = new QSpinBox(page); m_cropWSpin->setRange(1, 8192); m_cropWSpin->setSuffix(QStringLiteral("px")); m_cropWSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_cropHSpin = new QSpinBox(page); m_cropHSpin->setRange(1, 8192); m_cropHSpin->setSuffix(QStringLiteral("px")); m_cropHSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    dimRow->addWidget(m_cropWSpin);
    dimRow->addWidget(m_cropHSpin);
    v->addLayout(dimRow);

    auto* actRow = new QHBoxLayout();
    auto* btnCancel = tagI18n(new QPushButton(QStringLiteral("Cancel"), page), "Cancel", "Cancelar");
    auto* btnDone   = tagI18n(new QPushButton(QStringLiteral("Done"), page), "Done", "Concluído");
    btnCancel->setProperty("fluentBtn", true); btnCancel->setMinimumHeight(36);
    btnDone->setProperty("accentBtn", true);   btnDone->setMinimumHeight(36);
    actRow->addWidget(btnCancel);
    actRow->addWidget(btnDone);
    v->addLayout(actRow);
    v->addStretch();

    auto onCropSpin = [this]() {
        if (m_syncingCrop) return;
        m_canvas->setCropRectSize(m_cropWSpin->value(), m_cropHSpin->value());
    };
    connect(m_cropWSpin, &QSpinBox::valueChanged, this, onCropSpin);
    connect(m_cropHSpin, &QSpinBox::valueChanged, this, onCropSpin);
    connect(btnCancel, &QPushButton::clicked, this, [this]() {
        m_canvas->cancelCrop();
        m_btnCrop->setChecked(false);
        m_rightStack->setCurrentIndex(m_activeTab);
    });
    connect(btnDone, &QPushButton::clicked, this, [this]() {
        m_canvas->applyCrop();
        m_btnCrop->setChecked(false);
        m_rightStack->setCurrentIndex(m_activeTab);
    });

    return page;
}

QWidget* Paint3DMainWindow::buildStatusBarWidget()
{
    m_statusWidget = new QWidget(this);
    m_statusWidget->setObjectName(QStringLiteral("statusBarWidget"));
    m_statusWidget->setFixedHeight(26);

    auto* h = new QHBoxLayout(m_statusWidget);
    h->setContentsMargins(14, 0, 14, 0);
    h->setSpacing(24);

    m_statusCoordLbl = new QLabel(QStringLiteral("--, -- px"), m_statusWidget);
    m_statusDimLbl   = new QLabel(QStringLiteral("%1 × %2 px").arg(m_doc->width()).arg(m_doc->height()), m_statusWidget);
    m_statusLayerLbl = new QLabel(QStringLiteral("Layer: Layer 1"), m_statusWidget);

    h->addWidget(m_statusCoordLbl);
    h->addWidget(m_statusDimLbl);
    h->addStretch();
    h->addWidget(m_statusLayerLbl);
    return m_statusWidget;
}

void Paint3DMainWindow::selectTopTab(int idx)
{
    m_activeTab = std::clamp(idx, 0, 6);
    for (int i = 0; i < 7; ++i) m_tabBtns[i]->setChecked(i == m_activeTab);
    for (auto* b : {m_btnSelect, m_btnLasso, m_btnCrop, m_btnMagic}) b->setChecked(false);

    m_rightPanelContainer->setVisible(true);
    m_rightStack->setCurrentIndex(m_activeTab);

    switch (m_activeTab) {
    case 0: m_canvas->setToolMode(CanvasToolMode::Brush); break;
    case 1: m_canvas->setToolMode(CanvasToolMode::Shape2D); break;
    case 2: m_canvas->setToolMode(CanvasToolMode::Brush); refreshLayersList(); break;
    case 3: m_canvas->setToolMode(CanvasToolMode::Sticker); refreshStickersGrid(); break;
    case 4: m_canvas->setToolMode(CanvasToolMode::Text2D); break;
    case 5: m_canvas->setToolMode(CanvasToolMode::Effects); break;
    case 6: m_canvas->setToolMode(CanvasToolMode::CanvasEdit); break;
    }
    refreshBrushPanelState();
}

void Paint3DMainWindow::setDarkMode(bool dark)
{
    if (m_dark == dark) return;
    m_dark = dark;
    if (qEnvironmentVariableIsEmpty("GOLDEN_DUMP_DIR")) {
        QSettings(QStringLiteral("GoldenPaint"), QStringLiteral("GoldenPaint"))
            .setValue(QStringLiteral("darkMode"), m_dark);
    }
    m_canvas->setDarkMode(m_dark);
    m_lightWheel->setDarkMode(m_dark);
    m_swShowCanvas->setDarkMode(m_dark);
    m_swTransparent->setDarkMode(m_dark);
    m_menuOverlay->setThemeAndLang(m_dark, m_pt);
    applyThemeStyles();
}

void Paint3DMainWindow::setPortuguese(bool pt)
{
    if (m_pt == pt) return;
    m_pt = pt;
    if (qEnvironmentVariableIsEmpty("GOLDEN_DUMP_DIR")) {
        QSettings(QStringLiteral("GoldenPaint"), QStringLiteral("GoldenPaint"))
            .setValue(QStringLiteral("langPt"), m_pt);
    }
    m_menuOverlay->setThemeAndLang(m_dark, m_pt);
    retranslateUi();
}

void Paint3DMainWindow::applyThemeStyles()
{
    const QString topBg     = m_dark ? QStringLiteral("#1E2127") : QStringLiteral("#363941");
    const QString topHover  = m_dark ? QStringLiteral("#2D323D") : QStringLiteral("#464A54");
    const QString subBg     = m_dark ? QStringLiteral("#252931") : QStringLiteral("#F5F6F8");
    const QString subHover  = m_dark ? QStringLiteral("#323844") : QStringLiteral("#E5E8EE");
    const QString subCheck  = m_dark ? QStringLiteral("#2B3B5E") : QStringLiteral("#D8DCF0");
    const QString panelBg   = m_dark ? QStringLiteral("#23272E") : QStringLiteral("#F3F4F6");
    const QString cardBg    = m_dark ? QStringLiteral("#2B303A") : QStringLiteral("#FFFFFF");
    const QString textMain  = m_dark ? QStringLiteral("#FFFFFF") : QStringLiteral("#222222");
    const QString textSub   = m_dark ? QStringLiteral("#E2E8F0") : QStringLiteral("#4A525A");
    const QString heading   = m_dark ? QStringLiteral("#7AC3FA") : QStringLiteral("#0067B8");
    const QString border    = m_dark ? QStringLiteral("#3D4554") : QStringLiteral("#D1D5DB");
    const QString inputBg   = m_dark ? QStringLiteral("#1B1F26") : QStringLiteral("#FFFFFF");
    const QString statusBg  = m_dark ? QStringLiteral("#1E2228") : QStringLiteral("#ECEEF1");
    const QString trackCol  = m_dark ? QStringLiteral("#464F5E") : QStringLiteral("#C4C9D0");

    // Override system KDE/GTK dark palette so Light Mode stays 100% crisp and readable everywhere!
    if (qApp) {
        QPalette pal;
        if (m_dark) {
            pal.setColor(QPalette::Window, QColor(0x23, 0x27, 0x2E));
            pal.setColor(QPalette::WindowText, Qt::white);
            pal.setColor(QPalette::Base, QColor(0x1B, 0x1F, 0x26));
            pal.setColor(QPalette::AlternateBase, QColor(0x2B, 0x30, 0x3A));
            pal.setColor(QPalette::Text, Qt::white);
            pal.setColor(QPalette::Button, QColor(0x2B, 0x30, 0x3A));
            pal.setColor(QPalette::ButtonText, Qt::white);
            pal.setColor(QPalette::Highlight, QColor(0x00, 0x67, 0xB8));
            pal.setColor(QPalette::HighlightedText, Qt::white);
        } else {
            pal.setColor(QPalette::Window, QColor(0xF3, 0xF4, 0xF6));
            pal.setColor(QPalette::WindowText, QColor(0x22, 0x22, 0x22));
            pal.setColor(QPalette::Base, Qt::white);
            pal.setColor(QPalette::AlternateBase, QColor(0xF5, 0xF6, 0xF8));
            pal.setColor(QPalette::Text, QColor(0x22, 0x22, 0x22));
            pal.setColor(QPalette::Button, Qt::white);
            pal.setColor(QPalette::ButtonText, QColor(0x22, 0x22, 0x22));
            pal.setColor(QPalette::Highlight, QColor(0x00, 0x67, 0xB8));
            pal.setColor(QPalette::HighlightedText, Qt::white);
        }
        qApp->setPalette(pal);
    }

    // Paint 3D's exact vibrant blue-to-purple vertical active tab gradient!
    const QString activeTabGrad = QStringLiteral(
        "qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #1B7CE6, stop:1 #5B3DD6)");

    setStyleSheet(QStringLiteral(
        "QWidget { font-family: 'Liberation Sans', 'Segoe UI', sans-serif; color: %1; }"
        "QToolTip { background: #262B34; color: #FFFFFF; border: 1px solid #4E586B; border-radius: 0px; padding: 4px 8px; font-size: 12px; }"
        "QMessageBox, QInputDialog, QDialog { background: %9; color: %1; }"
        "QMessageBox QLabel, QInputDialog QLabel { color: %1; }"
        "QMessageBox QPushButton, QDialogButtonBox QPushButton, QInputDialog QPushButton { background: %11; color: %1; border: 1px solid %6; border-radius: 0px; padding: 6px 18px; min-width: 72px; font-size: 13px; }"
        "QMessageBox QPushButton:hover, QDialogButtonBox QPushButton:hover, QInputDialog QPushButton:hover { background: %7; border-color: #0067B8; }"
        "QInputDialog QLineEdit { background: %12; color: %1; border: 1px solid %6; border-radius: 0px; padding: 5px 8px; }"
        "QWidget#topBar { background: %2; }"
        "QToolButton[topBtn=\"true\"] { background: transparent; color: #FFFFFF; border: none; border-radius: 0px; padding: 4px 6px; font-size: 11px; }"
        "QToolButton[topBtn=\"true\"]:hover { background: %3; }"
        "QToolButton[topTab=\"true\"]:checked { background: %4; color: #FFFFFF; font-weight: 500; }"
        "QToolButton[topBtn=\"true\"]:disabled { color: #8A92A0; }"
        "QWidget#historyBar { background: %2; color: #FFFFFF; border-top: 1px solid #484D58; }"
        "QWidget#historyBar QLabel { color: #FFFFFF; font-size: 12px; }"
        "QWidget#subBar { background: %5; border-bottom: 1px solid %6; }"
        "QToolButton[subBtn=\"true\"] { background: transparent; color: %1; border: none; border-radius: 0px; padding: 0 12px; font-size: 13px; }"
        "QToolButton[subBtn=\"true\"]:hover { background: %7; }"
        "QToolButton[subBtn=\"true\"]:checked { background: %8; color: %1; font-weight: 500; }"
        "QPushButton[zoomBtn=\"true\"] { background: transparent; color: %1; border: none; border-radius: 0px; font-size: 14px; }"
        "QPushButton[zoomBtn=\"true\"]:hover { background: %7; }"
        "QWidget#rightPanel, QScrollArea, QStackedWidget { background: %9; }"
        "QWidget#rightPanel { border-left: 1px solid %6; }"
        "QLabel#panelHeading { color: %10; font-size: 18px; font-weight: 500; }"
        "QCheckBox { color: %1; spacing: 8px; }"
        "QCheckBox::indicator { width: 16px; height: 16px; border: 1.5px solid %6; border-radius: 0px; background: %12; }"
        "QCheckBox::indicator:hover { border-color: #0067B8; }"
        "QCheckBox::indicator:checked { background: #0067B8; border-color: #0067B8; image: url(:/icons/brancos/check.svg); }"
        "QToolButton[toolCard=\"true\"] { background: %11; border: 1px solid %6; border-radius: 0px; }"
        "QToolButton[toolCard=\"true\"]:hover { border-color: #0067B8; background: %7; }"
        "QToolButton[toolCard=\"true\"]:checked { border: 2px solid #0067B8; background: %8; }"
        "QPushButton[fluentBtn=\"true\"] { background: %11; color: %1; border: 1px solid %6; border-radius: 0px; padding: 5px 10px; font-size: 13px; }"
        "QPushButton[fluentBtn=\"true\"]:hover { background: %7; border-color: #0067B8; }"
        "QPushButton[fluentBtn=\"true\"]:checked { background: %8; color: %1; border: 1.5px solid #0067B8; }"
        "QPushButton[accentBtn=\"true\"] { background: #0067B8; color: #FFFFFF; border: none; border-radius: 0px; padding: 6px 14px; font-size: 13px; }"
        "QPushButton[accentBtn=\"true\"]:hover { background: #005A9E; }"
        "QSpinBox, QComboBox { background: %12; color: %1; border: 1px solid %6; border-radius: 0px; padding: 4px 8px; font-size: 13px; }"
        "QComboBox QAbstractItemView { background: %12; color: %1; border: 1px solid %6; border-radius: 0px; selection-background-color: #0067B8; selection-color: #FFFFFF; }"
        "QListWidget { background: %11; color: %1; border: 1px solid %6; border-radius: 0px; font-size: 13px; }"
        "QListWidget::item { padding: 6px; border-bottom: 1px solid %6; color: %1; }"
        "QListWidget::item:selected { background: %8; color: %1; }"
        "QListWidget::indicator { width: 16px; height: 16px; border: 1.5px solid %6; border-radius: 0px; background: %12; }"
        "QListWidget::indicator:checked { background: #0067B8; border-color: #0067B8; image: url(:/icons/brancos/check.svg); }"
        "QSlider::groove:horizontal { height: 2px; background: %13; border-radius: 0px; }"
        "QSlider::sub-page:horizontal { height: 2px; background: #0067B8; border-radius: 0px; }"
        "QSlider::handle:horizontal { width: 8px; height: 22px; margin: -10px 0; background: #0067B8; border-radius: 4px; }"
        "QSlider::handle:horizontal:hover { background: #005A9E; }"
        "QWidget#statusBarWidget { background: %14; border-top: 1px solid %6; }"
        "QWidget#statusBarWidget QLabel { color: %15; font-size: 12px; }"
        "QScrollBar:vertical { width: 6px; background: transparent; margin: 0; }"
        "QScrollBar::handle:vertical { background: %13; border-radius: 0px; min-height: 24px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
    ).arg(textMain, topBg, topHover, activeTabGrad, subBg, border, subHover,
          subCheck, panelBg, heading, cardBg, inputBg, trackCol, statusBg, textSub));

    // Crisp theme-aware icons for Sub-bar tools (Select, Lasso, Crop, Magic Select) + Eyedropper Pipette
    const QColor subIconCol = m_dark ? QColor(0xFF, 0xFF, 0xFF) : QColor(0x22, 0x2A, 0x38);
    if (m_eyedropperBtn) {
        m_eyedropperBtn->setIcon(renderGlyphIcon(QStringLiteral(
            "<path d='M2 22l1-1h3l9-9'/><path d='M3 21v-3l9-9'/><path d='M15 6l3-3a2.12 2.12 0 0 1 3 3l-3 3'/><path d='M12 4l8 8'/>"),
            subIconCol, QSize(20, 20)));
    }
    m_btnSelect->setIcon(renderGlyphIcon(QStringLiteral(
        "<rect x='4' y='4' width='16' height='16' stroke-dasharray='3 3'/>"), subIconCol, QSize(18, 18)));
    m_btnLasso->setIcon(renderGlyphIcon(QStringLiteral(
        "<path d='M7 14c-3 0-4.5-2-4.5-4.5C2.5 6 6.5 4 12 4s9.5 2 9.5 5.5S17.5 15 12 15c-1.8 0-3.5-.3-5-1z'/><circle cx='7' cy='15.5' r='2'/><path d='M6 17.5c-1 1.2-1 2.5 0 3.5'/>"), subIconCol, QSize(18, 18)));
    m_btnCrop->setIcon(renderGlyphIcon(QStringLiteral(
        "<path d='M6.13 1L6 16a2 2 0 0 0 2 2h15'/><path d='M1 6.13L16 6a2 2 0 0 1 2 2v15'/>"), subIconCol, QSize(18, 18)));
    m_btnMagic->setIcon(renderGlyphIcon(QStringLiteral(
        "<path d='M15 4l5 5L8 21l-5-5L15 4z'/><line x1='12' y1='7' x2='17' y2='12'/><path d='M5 3v4M3 5h4M19 15v4M17 17h4'/>"), subIconCol, QSize(18, 18)));

    // Re-render vector icons for Shapes panel with current theme contrast
    for (auto* b : m_shapeBtns) {
        auto kind = static_cast<krita_engine::Shape2DKind>(b->property("shapeKind").toInt());
        b->setIcon(renderShapeIcon(kind, m_dark));
    }
}

void Paint3DMainWindow::retranslateUi()
{
    const char* tabsEn[7] = {"Brushes", "2D shapes", "Layers", "Stickers", "Text", "Effects", "Canvas"};
    const char* tabsPt[7] = {"Pincéis", "Formas 2D", "Camadas", "Autocolantes", "Texto", "Efeitos", "Tela"};
    for (int i = 0; i < 7; ++i)
        m_tabBtns[i]->setText(QString::fromUtf8(m_pt ? tabsPt[i] : tabsEn[i]));

    m_btnMenu->setText(QStringLiteral("Menu"));
    m_btnPaste->setText(m_pt ? QStringLiteral("Colar") : QStringLiteral("Paste"));
    m_btnUndo->setText(m_pt ? QStringLiteral("Anular") : QStringLiteral("Undo"));
    m_btnHistory->setText(m_pt ? QStringLiteral("História") : QStringLiteral("History"));
    m_btnRedo->setText(m_pt ? QStringLiteral("Refazer") : QStringLiteral("Redo"));

    m_btnSelect->setText(m_pt ? QStringLiteral("Selecionar") : QStringLiteral("Select"));
    m_btnLasso->setText(m_pt ? QStringLiteral("Laço") : QStringLiteral("Lasso"));
    m_btnCrop->setText(m_pt ? QStringLiteral("Recortar") : QStringLiteral("Crop"));
    m_btnMagic->setText(m_pt ? QStringLiteral("Seleção mágica") : QStringLiteral("Magic select"));
    m_addColorBtn->setText(m_pt ? QStringLiteral("+  Adicionar cor") : QStringLiteral("+  Add color"));

    // Auto-retranslate every tagged QLabel, QPushButton, QCheckBox, and tooltip across all 9 panels
    const char* propKey = m_pt ? "i18n_pt" : "i18n_en";
    const char* tipKey  = m_pt ? "tip_pt"  : "tip_en";
    for (auto* w : findChildren<QLabel*>()) {
        QVariant v = w->property(propKey);
        if (v.isValid()) w->setText(v.toString());
    }
    for (auto* w : findChildren<QAbstractButton*>()) {
        QVariant v = w->property(propKey);
        if (v.isValid()) w->setText(v.toString());
        QVariant t = w->property(tipKey);
        if (t.isValid()) w->setToolTip(t.toString());
    }

    // Shape button tooltips
    for (auto* b : m_shapeBtns) {
        auto kind = static_cast<krita_engine::Shape2DKind>(b->property("shapeKind").toInt());
        b->setToolTip(krita_engine::shape2DName(kind, m_pt));
    }

    // Effect presets label & tooltips
    const auto& ps = krita_engine::allEffectPresets();
    for (int i = 0; i < m_effectCircleBtns.size() && i < ps.size(); ++i)
        m_effectCircleBtns[i]->setToolTip(m_pt ? ps[i].namePt : ps[i].nameEn);
    if (m_selectedEffectIdx >= 0 && m_selectedEffectIdx < ps.size()) {
        m_effectNameLbl->setText(QStringLiteral("%1: %2")
            .arg(m_pt ? QStringLiteral("Filtro") : QStringLiteral("Filter"),
                 m_pt ? ps[m_selectedEffectIdx].namePt : ps[m_selectedEffectIdx].nameEn));
    }

    // Material finish combo
    int matIdx = m_materialCombo->currentIndex();
    m_materialCombo->blockSignals(true);
    m_materialCombo->clear();
    if (m_pt)
        m_materialCombo->addItems({QStringLiteral("Mate"), QStringLiteral("Brilhante"), QStringLiteral("Metal baço"), QStringLiteral("Metal polido")});
    else
        m_materialCombo->addItems({QStringLiteral("Matte"), QStringLiteral("Gloss"), QStringLiteral("Dull metal"), QStringLiteral("Polished metal")});
    m_materialCombo->setCurrentIndex(std::max(0, matIdx));
    m_materialCombo->blockSignals(false);

    // Blend mode combo
    int bmIdx = m_blendModeCombo->currentIndex();
    m_blendModeCombo->blockSignals(true);
    m_blendModeCombo->clear();
    for (auto bm : krita_engine::allBlendModes())
        m_blendModeCombo->addItem(krita_engine::blendModeDisplayName(bm, m_pt), int(bm));
    m_blendModeCombo->setCurrentIndex(std::max(0, bmIdx));
    m_blendModeCombo->blockSignals(false);

    m_menuOverlay->setThemeAndLang(m_dark, m_pt);
    refreshBrushPanelState();
    refreshLayersList();
    refreshHistoryBar();
    updateWindowTitle();
}

void Paint3DMainWindow::refreshBrushPanelState()
{
    auto cur = m_canvas->brushSettings().preset;
    bool isFill = (cur == krita_engine::BrushPreset::FillBucket);
    if (m_thickSection) m_thickSection->setVisible(!isFill);
    if (m_fillSection)  m_fillSection->setVisible(isFill);

    for (int i = 0; i < 10; ++i) {
        bool active = (kBrushDefs[i].preset == cur && m_canvas->toolMode() == CanvasToolMode::Brush);
        m_brushBtns[i]->setChecked(active);
        m_brushBtns[i]->setToolTip(QString::fromUtf8(m_pt ? kBrushDefs[i].namePt : kBrushDefs[i].nameEn));
        if (active) {
            m_brushTitleLbl->setText(QString::fromUtf8(m_pt ? kBrushDefs[i].namePt : kBrushDefs[i].nameEn));
        }
    }
    m_eyedropperBtn->setChecked(m_canvas->toolMode() == CanvasToolMode::Eyedropper);
}

void Paint3DMainWindow::refreshLayersList()
{
    m_syncingLayers = true;
    m_layersList->clear();
    for (int i = m_doc->layerCount() - 1; i >= 0; --i) {
        const auto* l = m_doc->layerAt(i);
        auto* item = new QListWidgetItem(l->name);
        item->setData(Qt::UserRole, i);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(l->visible ? Qt::Checked : Qt::Unchecked);

        QPixmap thumb(44, 30);
        thumb.fill(Qt::white);
        QPainter tp(&thumb);
        tp.drawImage(thumb.rect(), l->image);
        tp.setPen(QColor(0xA0, 0xA6, 0xB0));
        tp.drawRect(thumb.rect().adjusted(0, 0, -1, -1));
        item->setIcon(QIcon(thumb));
        m_layersList->addItem(item);
        if (i == m_doc->activeLayerIndex()) {
            m_layersList->setCurrentItem(item);
            m_layerOpacitySlider->setValue(int(std::lround(l->opacity * 100.0)));
            m_layerOpacityLbl->setText(QStringLiteral("%1: %2%")
                .arg(m_pt ? QStringLiteral("Opacidade da camada") : QStringLiteral("Layer opacity"))
                .arg(int(std::lround(l->opacity * 100.0))));
            int bmIdx = m_blendModeCombo->findData(int(l->blendMode));
            if (bmIdx >= 0) m_blendModeCombo->setCurrentIndex(bmIdx);
            m_statusLayerLbl->setText(QStringLiteral("%1: %2")
                .arg(m_pt ? QStringLiteral("Camada") : QStringLiteral("Layer"), l->name));
        }
    }
    m_syncingLayers = false;
}

void Paint3DMainWindow::refreshStickersGrid()
{
    auto* grid = qobject_cast<QGridLayout*>(m_stickersGridHost->layout());
    if (!grid) return;
    while (QLayoutItem* item = grid->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->setParent(nullptr);
            w->deleteLater();
        }
        delete item;
    }
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(6);

    const auto items = krita_engine::KritaStickerLibrary::instance().itemsForCategory(m_stickerCat);
    for (int i = 0; i < items.size(); ++i) {
        auto* btn = new QToolButton(m_stickersGridHost);
        btn->setIcon(QIcon(QPixmap::fromImage(items[i].image)));
        btn->setIconSize(QSize(52, 52));
        btn->setFixedSize(62, 62);
        btn->setToolTip(items[i].name);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setProperty("toolCard", true);
        QImage img = items[i].image;
        connect(btn, &QToolButton::clicked, this, [this, img]() {
            m_canvas->startStickerPlacement(img);
        });
        grid->addWidget(btn, i / 4, i % 4);
    }
}

void Paint3DMainWindow::refreshHistoryBar()
{
    if (!m_historySlider) return;
    m_historySlider->blockSignals(true);
    m_historySlider->setRange(0, std::max(0, m_doc->historyCount() - 1));
    m_historySlider->setValue(std::max(0, m_doc->historyIndex()));
    m_historySlider->blockSignals(false);
    m_historyLabel->setText(QStringLiteral("%1 (%2/%3): %4")
        .arg(m_pt ? QStringLiteral("História") : QStringLiteral("History"))
        .arg(m_doc->historyIndex() + 1)
        .arg(m_doc->historyCount())
        .arg(m_doc->historyLabel(m_doc->historyIndex())));
}

void Paint3DMainWindow::refreshUndoRedoButtons()
{
    m_btnUndo->setEnabled(m_doc->canUndo());
    m_btnRedo->setEnabled(m_doc->canRedo());
}

void Paint3DMainWindow::syncActiveColorUI(const QColor& c)
{
    m_activeColor = c;
    m_canvas->setActiveColor(c);
    m_activeColorBtn->setStyleSheet(QStringLiteral("background: %1; border: 1px solid #999;").arg(c.name()));
    m_shapeFillColorBtn->setStyleSheet(QStringLiteral("background: %1; border: 1px solid #999;").arg(c.name()));
    m_shapeStrokeColorBtn->setStyleSheet(QStringLiteral("background: %1; border: 1px solid #999;").arg(c.name()));
    m_textColorBtn->setStyleSheet(QStringLiteral("background: %1; border: 1px solid #999;").arg(c.name()));
}

void Paint3DMainWindow::updateWindowTitle()
{
    QString name = m_doc->filePath().isEmpty()
        ? (m_pt ? QStringLiteral("Sem título") : QStringLiteral("Untitled"))
        : QFileInfo(m_doc->filePath()).fileName();
    if (m_doc->isModified()) name += QStringLiteral("*");
    setWindowTitle(name + QStringLiteral(" - Golden Paint"));
}

void Paint3DMainWindow::openMenuOverlay()
{
    m_canvas->commitAllOverlays();
    m_menuOverlay->setThemeAndLang(m_dark, m_pt);
    m_menuOverlay->refreshRecentFiles(m_recentFiles);
    m_menuOverlay->setGeometry(rect());
    m_menuOverlay->raise();
    m_menuOverlay->show();
}

void Paint3DMainWindow::closeMenuOverlay()
{
    m_menuOverlay->hide();
}

void Paint3DMainWindow::actionNew()
{
    m_canvas->commitAllOverlays();
    if (!confirmDiscardUnsaved()) return;
    m_doc->reset(1120, 680, false);
    m_canvas->fitToWindow();
}

void Paint3DMainWindow::actionOpen()
{
    if (!confirmDiscardUnsaved()) return;
    QString fn = QFileDialog::getOpenFileName(this,
        m_pt ? QStringLiteral("Abrir projeto ou imagem") : QStringLiteral("Open project or image"),
        QString(),
        QStringLiteral("All Supported (*.ora *.png *.jpg *.jpeg *.webp *.bmp *.tif *.tiff);;OpenRaster (*.ora);;Images (*.png *.jpg *.webp *.bmp)"));
    if (!fn.isEmpty()) actionOpenPath(fn);
}

void Paint3DMainWindow::actionOpenPath(const QString& path)
{
    QString err;
    if (!krita_engine::KritaOraIO::loadImage(*m_doc, path, &err)) {
        QMessageBox::warning(this, QStringLiteral("Golden Paint"), err);
        return;
    }
    m_recentFiles.removeAll(path);
    m_recentFiles.prepend(path);
    while (m_recentFiles.size() > 12) m_recentFiles.removeLast();
    QSettings(QStringLiteral("GoldenPaint"), QStringLiteral("GoldenPaint"))
        .setValue(QStringLiteral("recentFiles"), m_recentFiles);
    m_canvas->fitToWindow();
}

void Paint3DMainWindow::actionInsertImage()
{
    QString fn = QFileDialog::getOpenFileName(this,
        m_pt ? QStringLiteral("Inserir imagem") : QStringLiteral("Insert image"),
        QString(), QStringLiteral("Images (*.png *.jpg *.jpeg *.webp *.bmp)"));
    if (fn.isEmpty()) return;
    QImage img(fn);
    if (!img.isNull()) m_canvas->startStickerPlacement(img);
}

void Paint3DMainWindow::actionSave()
{
    m_canvas->commitAllOverlays();
    if (m_doc->filePath().isEmpty()) {
        actionSaveAsOra();
        return;
    }
    QString err;
    bool ok = m_doc->filePath().endsWith(QLatin1String(".ora"), Qt::CaseInsensitive)
        ? krita_engine::KritaOraIO::saveOra(*m_doc, m_doc->filePath(), &err)
        : krita_engine::KritaOraIO::exportImage(*m_doc, m_doc->filePath(),
              QFileInfo(m_doc->filePath()).suffix(), 94, false, &err);
    if (ok) m_doc->setModified(false);
    else QMessageBox::warning(this, QStringLiteral("Golden Paint"), err);
}

void Paint3DMainWindow::actionSaveAsOra()
{
    m_canvas->commitAllOverlays();
    QString fn = QFileDialog::getSaveFileName(this,
        m_pt ? QStringLiteral("Guardar projeto OpenRaster (.ora)") : QStringLiteral("Save OpenRaster Project (.ora)"),
        QStringLiteral("project.ora"), QStringLiteral("OpenRaster (*.ora)"));
    if (fn.isEmpty()) return;
    if (!fn.endsWith(QLatin1String(".ora"), Qt::CaseInsensitive)) fn += QStringLiteral(".ora");
    QString err;
    if (krita_engine::KritaOraIO::saveOra(*m_doc, fn, &err)) {
        m_doc->setFilePath(fn);
        m_doc->setModified(false);
    } else {
        QMessageBox::warning(this, QStringLiteral("Golden Paint"), err);
    }
}

void Paint3DMainWindow::actionExportImage()
{
    m_canvas->commitAllOverlays();
    QString fn = QFileDialog::getSaveFileName(this,
        m_pt ? QStringLiteral("Exportar imagem") : QStringLiteral("Export image"),
        QStringLiteral("image.png"),
        QStringLiteral("PNG (*.png);;JPEG (*.jpg);;WebP (*.webp);;BMP (*.bmp);;TIFF (*.tif)"));
    if (fn.isEmpty()) return;
    QString fmt = QFileInfo(fn).suffix();
    if (fmt.isEmpty()) { fmt = QStringLiteral("png"); fn += QStringLiteral(".png"); }
    QString err;
    if (!krita_engine::KritaOraIO::exportImage(*m_doc, fn, fmt, 94, false, &err))
        QMessageBox::warning(this, QStringLiteral("Golden Paint"), err);
}

void Paint3DMainWindow::actionPrint()
{
    m_canvas->commitAllOverlays();
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dlg(&printer, this);
    if (dlg.exec() == QDialog::Accepted) {
        QPainter p(&printer);
        QImage img = m_doc->composite();
        QRect pageRect = printer.pageLayout().paintRectPixels(printer.resolution());
        QSize scaled = img.size().scaled(pageRect.size(), Qt::KeepAspectRatio);
        p.drawImage(QRect(pageRect.topLeft(), scaled), img);
    }
}

void Paint3DMainWindow::resizeEvent(QResizeEvent* ev)
{
    QMainWindow::resizeEvent(ev);
    if (m_menuOverlay && m_menuOverlay->isVisible())
        m_menuOverlay->setGeometry(rect());
}

void Paint3DMainWindow::keyPressEvent(QKeyEvent* ev)
{
    if (ev->key() == Qt::Key_Escape && m_menuOverlay->isVisible()) {
        closeMenuOverlay();
        return;
    }
    // Forward Enter / Escape / Delete to canvas even when focus is on a right-panel button or slider!
    QWidget* fw = QApplication::focusWidget();
    const bool inTextField = fw && fw->isVisible() && (qobject_cast<QLineEdit*>(fw) ||
                                    qobject_cast<QTextEdit*>(fw) ||
                                    qobject_cast<QPlainTextEdit*>(fw) ||
                                    qobject_cast<QAbstractSpinBox*>(fw));
    if (!inTextField && !m_menuOverlay->isVisible()) {
        if (ev->key() == Qt::Key_Return || ev->key() == Qt::Key_Enter) {
            if (m_canvas->toolMode() == CanvasToolMode::Crop) { m_canvas->applyCrop(); return; }
            if (m_canvas->hasActiveShape()) { m_canvas->commitActiveShape(); return; }
            if (m_canvas->hasActiveSticker()) { m_canvas->stampActiveSticker(false); return; }
        } else if (ev->key() == Qt::Key_Escape) {
            if (m_canvas->toolMode() == CanvasToolMode::Crop) { m_canvas->cancelCrop(); return; }
            if (m_canvas->hasActiveShape()) { m_canvas->cancelActiveShape(); return; }
            if (m_canvas->hasActiveSticker()) { m_canvas->cancelActiveSticker(); return; }
            if (m_canvas->hasActiveTextBox()) { m_canvas->cancelTextBox(); return; }
            if (m_canvas->hasSelection()) { m_canvas->clearSelection(); return; }
        } else if (ev->key() == Qt::Key_Delete && fw != m_layersList) {
            if (m_canvas->hasActiveShape()) { m_canvas->cancelActiveShape(); return; }
            if (m_canvas->hasActiveSticker()) { m_canvas->cancelActiveSticker(); return; }
            if (m_canvas->hasSelection()) { m_canvas->deleteSelection(); return; }
        }
    }
    QMainWindow::keyPressEvent(ev);
}

void Paint3DMainWindow::closeEvent(QCloseEvent* ev)
{
    if (qEnvironmentVariableIsEmpty("GOLDEN_DUMP_DIR") && !confirmDiscardUnsaved()) {
        ev->ignore();
        return;
    }
    QMainWindow::closeEvent(ev);
}

} // namespace ui
