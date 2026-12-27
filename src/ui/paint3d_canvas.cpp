// Golden Paint - Interactive Paint 3D Canvas powered by Krita Engine

#include "paint3d_canvas.h"
#include "krita_engine/krita_filters.h"

#include <QApplication>
#include <QClipboard>
#include <QKeyEvent>
#include <QLinearGradient>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QTabletEvent>
#include <QTextDocument>
#include <QTextOption>
#include <QTransform>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace ui {

namespace {

constexpr double kPi = 3.14159265358979323846;

QPixmap make2x2CheckerPixmap(bool dark)
{
    QImage tile(2, 2, QImage::Format_RGB32);
    QRgb c1 = dark ? qRgb(0x36, 0x3C, 0x48) : qRgb(0xFF, 0xFF, 0xFF);
    QRgb c2 = dark ? qRgb(0x26, 0x2B, 0x34) : qRgb(0xCC, 0xD1, 0xD9);
    tile.setPixel(0, 0, c1);
    tile.setPixel(1, 1, c1);
    tile.setPixel(1, 0, c2);
    tile.setPixel(0, 1, c2);
    return QPixmap::fromImage(tile);
}

} // anonymous namespace

Paint3DCanvas::Paint3DCanvas(krita_engine::KritaDocument* doc, QWidget* parent)
    : QWidget(parent)
    , m_doc(doc)
{
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_OpaquePaintEvent, true);

    connect(m_doc, &krita_engine::KritaDocument::documentChanged, this, [this](const QRect&) {
        m_compositeDirty = true;
        if (m_effectPreviewActive)
            setEffectPreview(m_effectPresetIdx, m_effectIntensity, m_effectLightAngle, m_effectLightStrength);
        update();
    });
    connect(m_doc, &krita_engine::KritaDocument::canvasSizeChanged, this, [this](int, int) {
        m_compositeDirty = true;
        m_cropRect = QRectF(0, 0, m_doc->width(), m_doc->height());
        fitToWindow();
        update();
    });

    m_cropRect = QRectF(0, 0, m_doc->width(), m_doc->height());
}

void Paint3DCanvas::setDarkMode(bool dark)
{
    m_darkMode = dark;
    update();
}

qreal Paint3DCanvas::minZoom() const
{
    if (!m_doc || width() <= 40 || height() <= 40) return kMinZoom;
    qreal zx = (width() - 64.0) / std::max(1, m_doc->width());
    qreal zy = (height() - 64.0) / std::max(1, m_doc->height());
    qreal fit = std::min(zx, zy);
    return std::clamp(std::min<qreal>(kMinZoom, fit * 0.5), 0.02, kMinZoom);
}

qreal Paint3DCanvas::maxZoom() const
{
    // Dynamic max zoom: allow zooming until 1 single canvas pixel fills ~90% of the canvas viewport!
    qreal vpMin = (width() > 64 && height() > 64) ? qreal(std::min(width(), height())) : 600.0;
    return std::clamp(vpMin * 0.90, 64.0, 2000.0);
}

void Paint3DCanvas::setZoom(qreal z)
{
    qreal clamped = std::clamp(z, minZoom(), maxZoom());
    if (std::fabs(m_zoom - clamped) < 1e-5) return;
    m_zoom = clamped;
    repositionTextEditor();
    emit zoomChanged(m_zoom);
    update();
}

void Paint3DCanvas::zoomAtWidgetPos(qreal newZoom, const QPointF& widgetPos)
{
    qreal clamped = std::clamp(newZoom, minZoom(), maxZoom());
    if (std::fabs(m_zoom - clamped) < 1e-5) return;
    QPointF canvasBefore = widgetToCanvas(widgetPos);
    m_zoom = clamped;
    QPointF widgetAfter = canvasToWidget(canvasBefore);
    m_panOffset += (widgetPos - widgetAfter);
    repositionTextEditor();
    emit zoomChanged(m_zoom);
    update();
}

void Paint3DCanvas::fitToWindow()
{
    if (!m_doc || width() <= 40 || height() <= 40) return;
    qreal pad = 64.0;
    qreal zx = (width() - pad) / std::max(1, m_doc->width());
    qreal zy = (height() - pad) / std::max(1, m_doc->height());
    qreal fit = std::min(zx, zy);
    // Small canvases (< 300px, e.g. 16x16 / 32x32 / 64x64) zoom IN so they fill ~80% of the viewport!
    // Normal/large canvases cap at 100% when fitting.
    qreal target = (std::min(m_doc->width(), m_doc->height()) < 300)
        ? (fit * 0.82)
        : std::min(fit, 1.0);
    m_zoom = std::clamp(target, minZoom(), maxZoom());
    m_panOffset = QPointF(0, 0);
    repositionTextEditor();
    emit zoomChanged(m_zoom);
    update();
}

void Paint3DCanvas::setPixelGridVisible(bool visible)
{
    m_showPixelGrid = visible;
    update();
}

void Paint3DCanvas::setToolMode(CanvasToolMode mode)
{
    if (m_mode == mode) return;
    const bool wasSelection = (m_mode == CanvasToolMode::SelectRect ||
                               m_mode == CanvasToolMode::SelectLasso ||
                               m_mode == CanvasToolMode::MagicSelect);
    const bool isSelection  = (mode == CanvasToolMode::SelectRect ||
                               mode == CanvasToolMode::SelectLasso ||
                               mode == CanvasToolMode::MagicSelect);
    if (wasSelection && !isSelection && (m_selectionActive || m_selectionDraggingNew)) {
        m_selectionDraggingNew = false;
        clearSelection();
    }
    if (m_mode == CanvasToolMode::Shape2D && mode != CanvasToolMode::Shape2D)
        commitActiveShape();
    if (m_mode == CanvasToolMode::Sticker && mode != CanvasToolMode::Sticker)
        stampActiveSticker(false);
    if (m_mode == CanvasToolMode::Text2D && mode != CanvasToolMode::Text2D)
        commitTextBox();
    if (m_mode == CanvasToolMode::Effects && mode != CanvasToolMode::Effects)
        clearEffectPreview();

    m_mode = mode;
    if (m_mode == CanvasToolMode::Crop) {
        startCrop();
    }
    update();
}

void Paint3DCanvas::setActiveColor(const QColor& c)
{
    m_brush.color = c;
    m_shapeStyle.strokeColor = c;
    m_shapeStyle.fillColor = c;
    m_textStyle.color = c;
    applyTextStyleToEditor();
    update();
}

void Paint3DCanvas::setShapeKind(krita_engine::Shape2DKind kind)
{
    if (m_shapeActive && m_shapeKind != kind)
        commitActiveShape();
    m_shapeKind = kind;
    update();
}

void Paint3DCanvas::commitActiveShape()
{
    if (!m_shapeActive) return;
    if (auto* layer = m_doc->activeLayer()) {
        if (!layer->locked) {
            layer->image.detach();
            QPainter p(&layer->image);
            krita_engine::paintShape2D(p, m_shapeKind, m_shapeRect, m_shapeStyle, m_curvePts);
            m_doc->pushHistory(QStringLiteral("2D Shape"));
            m_doc->notifyContentChanged();
        }
    }
    m_shapeActive = false;
    m_curvePts.clear();
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::cancelActiveShape()
{
    m_shapeActive = false;
    m_curvePts.clear();
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::rotateActiveShape(qreal deltaDeg)
{
    if (!m_shapeActive) return;
    m_shapeStyle.rotationDeg = std::fmod(m_shapeStyle.rotationDeg + deltaDeg, 360.0);
    update();
}

void Paint3DCanvas::flipActiveShape(bool horizontal)
{
    if (!m_shapeActive) return;
    if (horizontal) m_shapeStyle.flipH = !m_shapeStyle.flipH;
    else m_shapeStyle.flipV = !m_shapeStyle.flipV;
    update();
}

void Paint3DCanvas::startStickerPlacement(const QImage& img)
{
    if (img.isNull()) return;
    commitAllOverlays();
    m_mode = CanvasToolMode::Sticker;
    m_stickerImage = img.convertToFormat(QImage::Format_RGBA8888);
    // Safe scaling for ANY canvas size (including tiny 16x16 / 32x32 canvases — no clamp UB!)
    qreal maxW = std::max<qreal>(4.0, m_doc->width() * 0.60);
    qreal maxH = std::max<qreal>(4.0, m_doc->height() * 0.60);
    qreal scale = std::min({1.0, maxW / std::max(1, img.width()), maxH / std::max(1, img.height())});
    qreal targetW = std::max<qreal>(2.0, img.width() * scale);
    qreal targetH = std::max<qreal>(2.0, img.height() * scale);
    m_stickerRect = QRectF((m_doc->width() - targetW) * 0.5,
                           (m_doc->height() - targetH) * 0.5,
                           targetW, targetH);
    m_stickerRot = 0.0;
    m_stickerFlipH = false;
    m_stickerFlipV = false;
    m_stickerActive = true;
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::stampActiveSticker(bool keepActive)
{
    if (!m_stickerActive || m_stickerImage.isNull()) return;
    if (auto* layer = m_doc->activeLayer()) {
        if (!layer->locked) {
            layer->image.detach();
            QPainter p(&layer->image);
            p.setRenderHint(QPainter::SmoothPixmapTransform, true);
            p.setRenderHint(QPainter::Antialiasing, true);
            p.setOpacity(m_stickerOpacity);
            QPointF c = m_stickerRect.center();
            p.translate(c);
            p.rotate(m_stickerRot);
            p.scale(m_stickerFlipH ? -1.0 : 1.0, m_stickerFlipV ? -1.0 : 1.0);
            p.translate(-c);
            p.drawImage(m_stickerRect, m_stickerImage);
            m_doc->pushHistory(QStringLiteral("Stamp Sticker"));
            m_doc->notifyContentChanged();
        }
    }
    if (!keepActive) {
        m_stickerActive = false;
        emit activeOverlayChanged();
    } else {
        qreal step = std::clamp(std::min(m_doc->width(), m_doc->height()) * 0.06, 1.0, 24.0);
        m_stickerRect.translate(step, step);
    }
    update();
}

void Paint3DCanvas::cancelActiveSticker()
{
    m_stickerActive = false;
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::setStickerOpacity(qreal opacity)
{
    m_stickerOpacity = std::clamp(opacity, 0.05, 1.0);
    update();
}

void Paint3DCanvas::rotateActiveSticker(qreal deltaDeg)
{
    if (!m_stickerActive) return;
    m_stickerRot = std::fmod(m_stickerRot + deltaDeg, 360.0);
    update();
}

void Paint3DCanvas::flipActiveSticker(bool horizontal)
{
    if (!m_stickerActive) return;
    if (horizontal) m_stickerFlipH = !m_stickerFlipH;
    else m_stickerFlipV = !m_stickerFlipV;
    update();
}

void Paint3DCanvas::beginTextBoxAt(const QPointF& canvasPos)
{
    commitTextBox();
    m_textActive = true;
    qreal docW = std::max<qreal>(8.0, m_doc->width());
    qreal docH = std::max<qreal>(8.0, m_doc->height());
    qreal w = std::clamp(docW * 0.65, 8.0, 340.0);
    qreal h = std::clamp(std::max<qreal>(docH * 0.35, m_textStyle.fontSize * 1.6), 8.0, std::min<qreal>(docH, 160.0));
    qreal x = std::clamp(canvasPos.x(), 0.0, std::max<qreal>(0.0, docW - w));
    qreal y = std::clamp(canvasPos.y(), 0.0, std::max<qreal>(0.0, docH - h));
    m_textRect = QRectF(x, y, w, h);
    if (!m_textEdit) {
        m_textEdit = new QTextEdit(this);
        m_textEdit->setFrameStyle(QFrame::NoFrame);
        m_textEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_textEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_textEdit->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        m_textEdit->document()->setDocumentMargin(0.0);
        m_textEdit->viewport()->setAutoFillBackground(false);
        m_textEdit->installEventFilter(this);
    }
    m_textEdit->clear();
    applyTextStyleToEditor();
    repositionTextEditor();
    m_textEdit->show();
    m_textEdit->setFocus();
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::setTextBoxRect(const QRectF& r)
{
    if (!m_textActive) return;
    m_textRect = QRectF(r.left(), r.top(), std::max<qreal>(6.0, r.width()), std::max<qreal>(6.0, r.height()));
    repositionTextEditor();
    update();
}

void Paint3DCanvas::applyTextStyleToEditor()
{
    if (!m_textEdit) return;
    // Exact pixel-size font matching commitTextBox() 1-to-1 (WYSIWYG!)
    QFont f(m_textStyle.fontFamily);
    f.setPixelSize(std::max(6, int(std::lround(m_textStyle.fontSize * m_zoom))));
    f.setBold(m_textStyle.bold);
    f.setItalic(m_textStyle.italic);
    f.setUnderline(m_textStyle.underline);
    m_textEdit->document()->setDocumentMargin(0.0);
    m_textEdit->document()->setDefaultFont(f);
    m_textEdit->setFont(f);

    QTextOption opt = m_textEdit->document()->defaultTextOption();
    opt.setAlignment(m_textStyle.alignment);
    opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    m_textEdit->document()->setDefaultTextOption(opt);
    m_textEdit->setAlignment(m_textStyle.alignment);

    QString bg = m_textStyle.backgroundFill ? m_textStyle.backgroundColor.name() : QStringLiteral("transparent");
    m_textEdit->setStyleSheet(QStringLiteral(
        "QTextEdit { background: %1; color: %2; border: none; padding: 0px; margin: 0px; }")
        .arg(bg, m_textStyle.color.name()));
}

void Paint3DCanvas::repositionTextEditor()
{
    if (!m_textEdit || !m_textActive) return;
    QPointF tl = canvasToWidget(m_textRect.topLeft());
    QPointF br = canvasToWidget(m_textRect.bottomRight());
    QRect geom(QRectF(tl, br).toRect());
    m_textEdit->setGeometry(geom);
    applyTextStyleToEditor();
}

void Paint3DCanvas::commitTextBox()
{
    if (!m_textActive || !m_textEdit) return;
    QString text = m_textEdit->toPlainText();
    m_textEdit->hide();
    m_textActive = false;
    setFocus();

    if (!text.trimmed().isEmpty()) {
        if (auto* layer = m_doc->activeLayer()) {
            if (!layer->locked) {
                layer->image.detach();
                QPainter p(&layer->image);
                p.setRenderHint(QPainter::TextAntialiasing, true);
                p.setRenderHint(QPainter::Antialiasing, true);
                if (m_textStyle.backgroundFill) {
                    p.fillRect(m_textRect, m_textStyle.backgroundColor);
                }

                // Render with QTextDocument using IDENTICAL pixel font & zero margin -> 100% WYSIWYG!
                QTextDocument doc;
                doc.setDocumentMargin(0.0);
                QFont f(m_textStyle.fontFamily);
                f.setPixelSize(std::max(6, m_textStyle.fontSize));
                f.setBold(m_textStyle.bold);
                f.setItalic(m_textStyle.italic);
                f.setUnderline(m_textStyle.underline);
                doc.setDefaultFont(f);
                QTextOption opt;
                opt.setAlignment(m_textStyle.alignment);
                opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
                doc.setDefaultTextOption(opt);
                doc.setTextWidth(std::max<qreal>(1.0, m_textRect.width()));
                doc.setDefaultStyleSheet(QStringLiteral("* { color: %1; }").arg(m_textStyle.color.name()));
                doc.setHtml(QStringLiteral("<div style='color:%1; white-space:pre-wrap;'>%2</div>")
                    .arg(m_textStyle.color.name(), text.toHtmlEscaped()));

                p.save();
                p.translate(m_textRect.topLeft());
                p.setClipRect(QRectF(0, 0, m_textRect.width(), m_textRect.height()));
                doc.drawContents(&p, QRectF(0, 0, m_textRect.width(), m_textRect.height()));
                p.restore();

                m_doc->pushHistory(QStringLiteral("Insert Text"));
                m_doc->notifyContentChanged();
            }
        }
    }
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::cancelTextBox()
{
    if (m_textEdit) m_textEdit->hide();
    m_textActive = false;
    setFocus();
    emit activeOverlayChanged();
    update();
}

void Paint3DCanvas::selectAll()
{
    commitFloatingSelection();
    m_selectionActive = true;
    m_selectionRect = QRectF(0, 0, m_doc->width(), m_doc->height());
    m_selectionMask = QImage();
    m_selectionRot = 0.0;
    emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
    update();
}

void Paint3DCanvas::clearSelection()
{
    commitFloatingSelection();
    m_selectionActive = false;
    m_selectionRect = QRectF();
    m_selectionMask = QImage();
    m_lassoPts.clear();
    m_selectionRot = 0.0;
    emit selectionStateChanged(false, QRect());
    update();
}

void Paint3DCanvas::discardFloatingSelection()
{
    if (!m_selectionFloating) return;
    m_selectionFloating = false;
    m_floatingImage = QImage();
    m_selectionActive = false;
    m_selectionRect = QRectF();
    m_selectionMask = QImage();
    m_selectionRot = 0.0;
    emit selectionStateChanged(false, QRect());
    update();
}

void Paint3DCanvas::liftSelectionToFloating()
{
    if (!m_selectionActive || m_selectionFloating) return;
    auto* layer = m_doc->activeLayer();
    if (!layer || layer->locked) return;

    QRect r = m_selectionRect.toAlignedRect().intersected(QRect(0, 0, m_doc->width(), m_doc->height()));
    if (r.isEmpty()) return;

    layer->image.detach();
    m_floatingImage = QImage(r.size(), QImage::Format_RGBA8888);
    m_floatingImage.fill(Qt::transparent);

    for (int y = 0; y < r.height(); ++y) {
        uint8_t* srcRow = layer->image.scanLine(r.top() + y) + r.left() * 4;
        uint8_t* dstRow = m_floatingImage.scanLine(y);
        for (int x = 0; x < r.width(); ++x) {
            bool in = m_selectionMask.isNull() ||
                      m_selectionMask.constScanLine(r.top() + y)[r.left() + x] > 127;
            if (in) {
                std::memcpy(dstRow + x * 4, srcRow + x * 4, 4);
                srcRow[x*4+0] = srcRow[x*4+1] = srcRow[x*4+2] = srcRow[x*4+3] = 0;
            }
        }
    }
    m_selectionRect = r;
    m_selectionFloating = true;
    m_compositeDirty = true;
    update();
}

void Paint3DCanvas::commitFloatingSelection()
{
    if (!m_selectionFloating || m_floatingImage.isNull()) return;
    if (auto* layer = m_doc->activeLayer()) {
        if (!layer->locked) {
            layer->image.detach();
            QPainter p(&layer->image);
            // Crisp nearest-neighbor scaling when enlarging or unrotated (no blurry filter!)
            bool smooth = (std::fabs(std::fmod(m_selectionRot, 90.0)) > 0.01) ||
                          (m_selectionRect.width() < m_floatingImage.width() * 0.99 &&
                           m_selectionRect.height() < m_floatingImage.height() * 0.99);
            p.setRenderHint(QPainter::SmoothPixmapTransform, smooth);
            QPointF c = m_selectionRect.center();
            p.translate(c);
            p.rotate(m_selectionRot);
            p.translate(-c);
            p.drawImage(m_selectionRect, m_floatingImage);
            m_doc->pushHistory(QStringLiteral("Transform Selection"));
            m_doc->notifyContentChanged();
        }
    }
    m_selectionFloating = false;
    m_floatingImage = QImage();
    m_selectionRot = 0.0;
    update();
}

QImage Paint3DCanvas::extractSelectionImage() const
{
    if (!m_selectionActive) return {};
    if (m_selectionFloating && !m_floatingImage.isNull())
        return m_floatingImage;
    const auto* layer = m_doc->activeLayer();
    if (!layer) return {};
    QRect r = m_selectionRect.toAlignedRect().intersected(QRect(0, 0, m_doc->width(), m_doc->height()));
    if (r.isEmpty()) return {};
    QImage out(r.size(), QImage::Format_RGBA8888);
    out.fill(Qt::transparent);
    for (int y = 0; y < r.height(); ++y) {
        const uint8_t* s = layer->image.constScanLine(r.top() + y) + r.left() * 4;
        uint8_t* d = out.scanLine(y);
        for (int x = 0; x < r.width(); ++x) {
            bool in = m_selectionMask.isNull() ||
                      m_selectionMask.constScanLine(r.top() + y)[r.left() + x] > 127;
            if (in) std::memcpy(d + x * 4, s + x * 4, 4);
        }
    }
    return out;
}

void Paint3DCanvas::copySelection()
{
    QImage img = m_selectionActive ? extractSelectionImage() : m_doc->composite();
    if (!img.isNull())
        QApplication::clipboard()->setImage(img);
}

void Paint3DCanvas::cutSelection()
{
    if (!m_selectionActive) return;
    copySelection();
    deleteSelection();
}

void Paint3DCanvas::deleteSelection()
{
    if (!m_selectionActive) return;
    if (m_selectionFloating) {
        m_selectionFloating = false;
        m_floatingImage = QImage();
        m_doc->pushHistory(QStringLiteral("Delete Selection"));
        m_doc->notifyContentChanged();
    } else if (auto* layer = m_doc->activeLayer()) {
        if (!layer->locked) {
            QRect r = m_selectionRect.toAlignedRect().intersected(QRect(0, 0, m_doc->width(), m_doc->height()));
            layer->image.detach();
            for (int y = r.top(); y <= r.bottom(); ++y) {
                uint8_t* row = layer->image.scanLine(y);
                for (int x = r.left(); x <= r.right(); ++x) {
                    if (m_selectionMask.isNull() || m_selectionMask.constScanLine(y)[x] > 127) {
                        row[x*4+0] = row[x*4+1] = row[x*4+2] = row[x*4+3] = 0;
                    }
                }
            }
            m_doc->pushHistory(QStringLiteral("Delete Selection"));
            m_doc->notifyContentChanged();
        }
    }
    clearSelection();
}

void Paint3DCanvas::pasteFromClipboard()
{
    QImage img = QApplication::clipboard()->image();
    if (img.isNull()) return;
    commitAllOverlays();
    m_mode = CanvasToolMode::SelectRect;
    m_floatingImage = img.convertToFormat(QImage::Format_RGBA8888);
    qreal x = std::max(0.0, (m_doc->width() - img.width()) * 0.5);
    qreal y = std::max(0.0, (m_doc->height() - img.height()) * 0.5);
    m_selectionRect = QRectF(x, y, img.width(), img.height());
    m_selectionActive = true;
    m_selectionFloating = true;
    m_selectionRot = 0.0;
    emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
    update();
}

void Paint3DCanvas::rotateSelection90(bool cw)
{
    if (!m_selectionActive) return;
    liftSelectionToFloating();
    if (m_floatingImage.isNull()) return;
    QTransform tf;
    tf.rotate(cw ? 90.0 : -90.0);
    m_floatingImage = m_floatingImage.transformed(tf, Qt::FastTransformation);
    QPointF c = m_selectionRect.center();
    qreal newW = m_selectionRect.height();
    qreal newH = m_selectionRect.width();
    m_selectionRect = QRectF(c.x() - newW * 0.5, c.y() - newH * 0.5, newW, newH);
    emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
    update();
}

void Paint3DCanvas::flipSelection(bool horizontal)
{
    if (!m_selectionActive) return;
    liftSelectionToFloating();
    if (m_floatingImage.isNull()) return;
#if QT_VERSION >= QT_VERSION_CHECK(6, 9, 0)
    m_floatingImage = m_floatingImage.flipped(horizontal ? Qt::Horizontal : Qt::Vertical);
#else
    m_floatingImage = m_floatingImage.mirrored(horizontal, !horizontal);
#endif
    update();
}

void Paint3DCanvas::startCrop()
{
    m_cropRect = QRectF(0, 0, m_doc->width(), m_doc->height());
    m_cropAspect = 0.0;
    emit cropRectChanged(m_cropRect.toAlignedRect());
    update();
}

void Paint3DCanvas::setCropAspectRatio(qreal ratio)
{
    m_cropAspect = ratio;
    if (ratio > 0.01) {
        qreal cw = m_cropRect.width();
        qreal ch = cw / ratio;
        if (ch > m_doc->height()) {
            ch = m_doc->height();
            cw = ch * ratio;
        }
        QPointF c = m_cropRect.center();
        m_cropRect = QRectF(c.x() - cw * 0.5, c.y() - ch * 0.5, cw, ch)
                         .intersected(QRectF(0, 0, m_doc->width(), m_doc->height()));
        emit cropRectChanged(m_cropRect.toAlignedRect());
        update();
    }
}

void Paint3DCanvas::setCropRectSize(int w, int h)
{
    w = std::clamp(w, 1, m_doc->width());
    h = std::clamp(h, 1, m_doc->height());
    QPointF c = m_cropRect.center();
    qreal x = std::clamp(c.x() - w * 0.5, 0.0, qreal(m_doc->width() - w));
    qreal y = std::clamp(c.y() - h * 0.5, 0.0, qreal(m_doc->height() - h));
    m_cropRect = QRectF(x, y, w, h);
    emit cropRectChanged(m_cropRect.toAlignedRect());
    update();
}

void Paint3DCanvas::applyCrop()
{
    QRect r = m_cropRect.toAlignedRect().intersected(QRect(0, 0, m_doc->width(), m_doc->height()));
    if (!r.isEmpty())
        m_doc->cropCanvas(r);
    m_mode = CanvasToolMode::Brush;
    emit cropModeEnded();
    update();
}

void Paint3DCanvas::cancelCrop()
{
    m_mode = CanvasToolMode::Brush;
    emit cropModeEnded();
    update();
}

void Paint3DCanvas::setEffectPreview(int presetIdx, qreal intensity, qreal lightAngleDeg, qreal lightStrength)
{
    m_effectPresetIdx = presetIdx;
    m_effectIntensity = intensity;
    m_effectLightAngle = lightAngleDeg;
    m_effectLightStrength = lightStrength;
    m_effectPreviewActive = (presetIdx != 0 || lightStrength > 0.001);
    if (m_effectPreviewActive) {
        rebuildComposite();
        m_effectPreviewImage = krita_engine::applyPaint3DEffect(
            m_cachedComposite, presetIdx, intensity, lightAngleDeg, lightStrength);
    }
    update();
}

void Paint3DCanvas::applyEffectPreview()
{
    if (!m_effectPreviewActive) return;
    if (auto* layer = m_doc->activeLayer()) {
        if (!layer->locked) {
            layer->image = krita_engine::applyPaint3DEffect(
                layer->image, m_effectPresetIdx, m_effectIntensity,
                m_effectLightAngle, m_effectLightStrength);
            m_doc->pushHistory(QStringLiteral("Apply Effect"));
            m_doc->notifyContentChanged();
        }
    }
    clearEffectPreview();
}

void Paint3DCanvas::clearEffectPreview()
{
    m_effectPreviewActive = false;
    m_effectPreviewImage = QImage();
    update();
}

void Paint3DCanvas::applyBlurOrSharpen(bool sharpen, double radius)
{
    auto* layer = m_doc->activeLayer();
    if (!layer || layer->locked) return;
    layer->image = sharpen
        ? krita_engine::applyKritaUnsharpMask(layer->image, radius, 1.5)
        : krita_engine::applyKritaGaussianBlur(layer->image, radius);
    m_doc->pushHistory(sharpen ? QStringLiteral("Sharpen") : QStringLiteral("Gaussian Blur"));
    m_doc->notifyContentChanged();
}

void Paint3DCanvas::commitAllOverlays()
{
    commitActiveShape();
    stampActiveSticker(false);
    commitTextBox();
    commitFloatingSelection();
}

void Paint3DCanvas::discardAllTransientOverlays()
{
    if (m_shapeActive) cancelActiveShape();
    if (m_stickerActive) cancelActiveSticker();
    if (m_textActive) cancelTextBox();
    discardFloatingSelection();
}

bool Paint3DCanvas::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_textEdit && event->type() == QEvent::KeyPress && m_textActive) {
        auto* ke = static_cast<QKeyEvent*>(event);
        if (ke->key() == Qt::Key_Escape) {
            cancelTextBox();
            return true;
        }
        if ((ke->key() == Qt::Key_Return || ke->key() == Qt::Key_Enter) &&
            (ke->modifiers() & Qt::ControlModifier)) {
            commitTextBox();
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}

void Paint3DCanvas::rebuildComposite()
{
    if (!m_compositeDirty) return;
    m_cachedComposite = m_doc->composite();
    m_compositeDirty = false;
}

QRectF Paint3DCanvas::canvasWidgetRect() const
{
    qreal cw = m_doc->width() * m_zoom;
    qreal ch = m_doc->height() * m_zoom;
    qreal cx = (width() - cw) * 0.5 + m_panOffset.x();
    qreal cy = (height() - ch) * 0.5 + m_panOffset.y();
    return QRectF(cx, cy, cw, ch);
}

QPointF Paint3DCanvas::widgetToCanvas(const QPointF& wp) const
{
    QRectF r = canvasWidgetRect();
    return QPointF((wp.x() - r.left()) / m_zoom, (wp.y() - r.top()) / m_zoom);
}

QPointF Paint3DCanvas::canvasToWidget(const QPointF& cp) const
{
    QRectF r = canvasWidgetRect();
    return QPointF(r.left() + cp.x() * m_zoom, r.top() + cp.y() * m_zoom);
}

Paint3DCanvas::HandleId Paint3DCanvas::hitTestBoxHandles(
    const QPointF& widgetPt, const QRectF& canvasBox, qreal rotDeg, bool withRotate) const
{
    QPointF tl = canvasToWidget(canvasBox.topLeft());
    QPointF br = canvasToWidget(canvasBox.bottomRight());
    QRectF wr(tl, br);
    QPointF c = wr.center();

    // Unrotate mouse point around box center
    QTransform inv;
    inv.translate(c.x(), c.y());
    inv.rotate(-rotDeg);
    inv.translate(-c.x(), -c.y());
    QPointF p = inv.map(widgetPt);

    constexpr qreal hr = 15.0;
    const QPointF pts[8] = {
        wr.topLeft(), QPointF(wr.center().x(), wr.top()), wr.topRight(),
        QPointF(wr.right(), wr.center().y()), wr.bottomRight(),
        QPointF(wr.center().x(), wr.bottom()), wr.bottomLeft(),
        QPointF(wr.left(), wr.center().y())
    };
    int bestIdx = -1;
    qreal bestDist = hr + 1.0;
    for (int i = 0; i < 8; ++i) {
        qreal d = QLineF(p, pts[i]).length();
        if (d <= hr && d < bestDist) {
            bestDist = d;
            bestIdx = i;
        }
    }
    if (bestIdx >= 0) return static_cast<HandleId>(bestIdx);

    if (withRotate) {
        QPointF rotPt(wr.center().x(), wr.top() - 28.0);
        if (QLineF(p, rotPt).length() <= 18.0)
            return HandleRotate;
    }
    // Slight 4px outer grace margin makes small selections much easier to grab and drag
    if (wr.adjusted(-4, -4, 4, 4).contains(p))
        return HandleMove;
    return HandleNone;
}

Paint3DCanvas::HandleId Paint3DCanvas::hitTestTextBoxHandles(const QPointF& widgetPt) const
{
    if (!m_textActive) return HandleNone;
    QPointF tl = canvasToWidget(m_textRect.topLeft());
    QPointF br = canvasToWidget(m_textRect.bottomRight());
    QRectF wr(tl, br);

    constexpr qreal hr = 15.0;
    const QPointF pts[8] = {
        wr.topLeft(), QPointF(wr.center().x(), wr.top()), wr.topRight(),
        QPointF(wr.right(), wr.center().y()), wr.bottomRight(),
        QPointF(wr.center().x(), wr.bottom()), wr.bottomLeft(),
        QPointF(wr.left(), wr.center().y())
    };
    int bestIdx = -1;
    qreal bestDist = hr + 1.0;
    for (int i = 0; i < 8; ++i) {
        qreal d = QLineF(widgetPt, pts[i]).length();
        if (d <= hr && d < bestDist) {
            bestDist = d;
            bestIdx = i;
        }
    }
    if (bestIdx >= 0) return static_cast<HandleId>(bestIdx);

    // Top move grip bar above the text box + outer 10px border frame
    QRectF moveBar(wr.left(), wr.top() - 24.0, std::max<qreal>(wr.width(), 72.0), 24.0);
    if (moveBar.contains(widgetPt))
        return HandleMove;
    if (wr.adjusted(-10, -10, 10, 10).contains(widgetPt) && !wr.adjusted(4, 4, -4, -4).contains(widgetPt))
        return HandleMove;
    return HandleNone;
}

void Paint3DCanvas::drawTransformOverlay(QPainter& p, const QRectF& canvasBox, qreal rotDeg,
                                         bool withRotate, bool circleHandles, HandleId hoverH) const
{
    QPointF tl = canvasToWidget(canvasBox.topLeft());
    QPointF br = canvasToWidget(canvasBox.bottomRight());
    QRectF wr(tl, br);
    QPointF c = wr.center();

    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    p.translate(c);
    p.rotate(rotDeg);
    p.translate(-c);

    // High-contrast dual-stroke dashed frame (visible over both light and dark pixels)
    p.setPen(QPen(Qt::white, 2.0, Qt::SolidLine));
    p.setBrush(Qt::NoBrush);
    p.drawRect(wr);
    p.setPen(QPen(QColor(0x00, 0x67, 0xB8), 1.6, Qt::DashLine));
    p.drawRect(wr);

    const QPointF pts[8] = {
        wr.topLeft(), QPointF(wr.center().x(), wr.top()), wr.topRight(),
        QPointF(wr.right(), wr.center().y()), wr.bottomRight(),
        QPointF(wr.center().x(), wr.bottom()), wr.bottomLeft(),
        QPointF(wr.left(), wr.center().y())
    };
    const bool compact = (wr.width() < 34.0 || wr.height() < 34.0);
    for (int i = 0; i < 8; ++i) {
        // Hide mid-edge handles on very compact boxes so they don't cover the content
        if (compact && (i == 1 || i == 3 || i == 5 || i == 7)) continue;
        bool hl = (hoverH == static_cast<HandleId>(i));
        p.setPen(QPen(hl ? QColor(0x00, 0x5A, 0x9E) : QColor(0x1E, 0x29, 0x3B), hl ? 2.2 : 1.5));
        p.setBrush(hl ? QColor(0x00, 0x67, 0xB8) : Qt::white);
        qreal rad = compact ? (hl ? 4.5 : 3.5) : (hl ? 6.0 : 5.5);
        if (circleHandles)
            p.drawEllipse(pts[i], compact ? 4.5 : (hl ? 8.0 : 7.0), compact ? 4.5 : (hl ? 8.0 : 7.0));
        else
            p.drawRect(QRectF(pts[i].x() - rad, pts[i].y() - rad, rad * 2.0, rad * 2.0));
    }

    // Paint 3D top rotation knob (exact look from 13-selecao-retangular.png)
    if (withRotate) {
        bool hl = (hoverH == HandleRotate);
        QPointF rotPt(wr.center().x(), wr.top() - 28.0);
        p.setPen(QPen(QColor(0x1E, 0x29, 0x3B), 1.6));
        p.drawLine(QPointF(wr.center().x(), wr.top()), QPointF(rotPt.x(), rotPt.y() + 13.0));
        p.setBrush(hl ? QColor(0x00, 0x67, 0xB8) : Qt::white);
        p.drawEllipse(rotPt, 13.0, 13.0);
        p.setPen(QPen(hl ? Qt::white : QColor(0x1E, 0x29, 0x3B), 1.8));
        p.drawArc(QRectF(rotPt.x() - 6.0, rotPt.y() - 6.0, 12.0, 12.0), 40 * 16, 260 * 16);
    }
    p.restore();
}

void Paint3DCanvas::resizeBoxByHandle(QRectF& box, HandleId h, const QPointF& deltaWorld,
                                      qreal aspectRatio, qreal rotDeg)
{
    QRectF r = box;
    if (h == HandleMove) {
        r.translate(deltaWorld);
        box = r;
        return;
    }

    // Transform drag delta into the box's local unrotated space so rotated handles track naturally
    QPointF delta = deltaWorld;
    if (std::fabs(rotDeg) > 0.01) {
        qreal rad = -rotDeg * kPi / 180.0;
        qreal ca = std::cos(rad), sa = std::sin(rad);
        delta = QPointF(deltaWorld.x() * ca - deltaWorld.y() * sa,
                        deltaWorld.x() * sa + deltaWorld.y() * ca);
    }

    constexpr qreal kMinSz = 1.0;
    qreal left = r.left(), top = r.top(), right = r.right(), bottom = r.bottom();
    switch (h) {
    case HandleTL: left = std::min(right - kMinSz, left + delta.x()); top = std::min(bottom - kMinSz, top + delta.y()); break;
    case HandleT:  top  = std::min(bottom - kMinSz, top + delta.y()); break;
    case HandleTR: right = std::max(left + kMinSz, right + delta.x()); top = std::min(bottom - kMinSz, top + delta.y()); break;
    case HandleR:  right = std::max(left + kMinSz, right + delta.x()); break;
    case HandleBR: right = std::max(left + kMinSz, right + delta.x()); bottom = std::max(top + kMinSz, bottom + delta.y()); break;
    case HandleB:  bottom = std::max(top + kMinSz, bottom + delta.y()); break;
    case HandleBL: left = std::min(right - kMinSz, left + delta.x()); bottom = std::max(top + kMinSz, bottom + delta.y()); break;
    case HandleL:  left = std::min(right - kMinSz, left + delta.x()); break;
    default: break;
    }
    r = QRectF(QPointF(left, top), QPointF(right, bottom));
    if (aspectRatio > 0.01) {
        qreal targetH = std::max(kMinSz, r.width() / aspectRatio);
        if (h == HandleTL || h == HandleT || h == HandleTR)
            r.setTop(r.bottom() - targetH);
        else
            r.setBottom(r.top() + targetH);
    }
    box = r;
}

void Paint3DCanvas::updateHoverHandleAndCursor(const QPointF& widgetPos)
{
    if (m_panning || m_spacePan) return;

    HandleId h = HandleNone;
    if (m_mode == CanvasToolMode::Crop) {
        h = hitTestBoxHandles(widgetPos, m_cropRect, 0.0, false);
    } else if (m_mode == CanvasToolMode::CanvasEdit) {
        QRectF box = m_canvasResizing ? m_canvasPreviewRect : QRectF(0, 0, m_doc->width(), m_doc->height());
        h = hitTestBoxHandles(widgetPos, box, 0.0, false);
        if (h == HandleMove) h = HandleNone;
    } else if (m_textActive) {
        h = hitTestTextBoxHandles(widgetPos);
    } else if (m_stickerActive) {
        h = hitTestBoxHandles(widgetPos, m_stickerRect, m_stickerRot, true);
    } else if (m_shapeActive && krita_engine::isCurveShape(m_shapeKind)) {
        for (const auto& pt : m_curvePts) {
            if (QLineF(widgetPos, canvasToWidget(pt)).length() <= 12.0) {
                setCursor(Qt::PointingHandCursor);
                return;
            }
        }
    } else if (m_shapeActive && !krita_engine::isCurveShape(m_shapeKind)) {
        h = hitTestBoxHandles(widgetPos, m_shapeRect, m_shapeStyle.rotationDeg, true);
    } else if (m_selectionActive) {
        h = hitTestBoxHandles(widgetPos, m_selectionRect, m_selectionRot, true);
    }

    if (h != m_hoveredHandle) {
        m_hoveredHandle = h;
        update();
    }

    switch (h) {
    case HandleTL: case HandleBR: setCursor(Qt::SizeFDiagCursor); break;
    case HandleTR: case HandleBL: setCursor(Qt::SizeBDiagCursor); break;
    case HandleT:  case HandleB:  setCursor(Qt::SizeVerCursor); break;
    case HandleL:  case HandleR:  setCursor(Qt::SizeHorCursor); break;
    case HandleRotate:            setCursor(Qt::PointingHandCursor); break;
    case HandleMove:              setCursor(Qt::SizeAllCursor); break;
    default:
        if (m_mode == CanvasToolMode::Eyedropper || m_mode == CanvasToolMode::SelectRect ||
            m_mode == CanvasToolMode::SelectLasso || m_mode == CanvasToolMode::MagicSelect ||
            m_mode == CanvasToolMode::Shape2D) {
            setCursor(Qt::CrossCursor);
        } else if (m_mode == CanvasToolMode::Text2D) {
            setCursor(Qt::IBeamCursor);
        } else {
            unsetCursor();
        }
        break;
    }
}

void Paint3DCanvas::paintEvent(QPaintEvent*)
{
    rebuildComposite();

    QPainter p(this);
    // Paint 3D Studio Backdrop (matches 01-janela-inicial.png subtle floor horizon!)
    if (m_darkMode) {
        QLinearGradient bg(0, 0, 0, height());
        bg.setColorAt(0.0, QColor(0x19, 0x1D, 0x24));
        bg.setColorAt(0.84, QColor(0x16, 0x19, 0x1F));
        bg.setColorAt(0.92, QColor(0x22, 0x27, 0x30));
        bg.setColorAt(1.0, QColor(0x17, 0x1A, 0x20));
        p.fillRect(rect(), bg);
    } else {
        QLinearGradient bg(0, 0, 0, height());
        bg.setColorAt(0.0, QColor(0xB4, 0xB7, 0xB5));
        bg.setColorAt(0.82, QColor(0xB5, 0xB8, 0xB6));
        bg.setColorAt(0.91, QColor(0xD2, 0xD4, 0xD3));
        bg.setColorAt(1.0, QColor(0xB9, 0xBC, 0xBA));
        p.fillRect(rect(), bg);
    }

    QRectF cr = canvasWidgetRect();

    // Soft studio drop shadow around canvas
    p.save();
    for (int i = 5; i >= 1; --i) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, m_darkMode ? (18 - i * 2) : (14 - i * 2)));
        p.drawRect(cr.adjusted(-i, -i + 2, i, i + 3));
    }
    p.restore();

    // 1-real-canvas-pixel transparency checkerboard (every transparent canvas pixel = 1 solid cell!)
    if (m_doc->transparentCanvas() || !m_doc->showCanvas()) {
        int cellCanvasPx = 1;
        while (cellCanvasPx * m_zoom < 4.0 && cellCanvasPx < 16)
            cellCanvasPx *= 2;
        QBrush checkerBrush(make2x2CheckerPixmap(m_darkMode));
        QTransform tf;
        tf.translate(cr.left(), cr.top());
        tf.scale(m_zoom * cellCanvasPx, m_zoom * cellCanvasPx);
        checkerBrush.setTransform(tf);
        p.save();
        p.setRenderHint(QPainter::SmoothPixmapTransform, false);
        p.fillRect(cr.intersected(QRectF(rect())), checkerBrush);
        p.restore();
    }

    // Draw composite canvas (crisp nearest-neighbor at >=100% zoom so pixels are NEVER blurred!)
    p.setRenderHint(QPainter::SmoothPixmapTransform, m_zoom < 1.0);
    const QImage& displayImg = m_effectPreviewActive ? m_effectPreviewImage : m_cachedComposite;
    if (m_doc->showCanvas()) {
        p.drawImage(cr, displayImg);
    }

    // Subtle canvas hairline border
    p.setPen(QPen(m_darkMode ? QColor(0x4A, 0x52, 0x62) : QColor(0x9A, 0x9E, 0xA2), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRect(cr);

    // Optional high-zoom pixel grid (only iterates visible pixel range — instant even at 60000% zoom!)
    if (m_showPixelGrid && m_zoom >= 6.0) {
        int xStart = std::max(1, int(std::floor((0.0 - cr.left()) / m_zoom)));
        int xEnd   = std::min(m_doc->width() - 1, int(std::ceil((width() - cr.left()) / m_zoom)));
        int yStart = std::max(1, int(std::floor((0.0 - cr.top()) / m_zoom)));
        int yEnd   = std::min(m_doc->height() - 1, int(std::ceil((height() - cr.top()) / m_zoom)));
        qreal topY = std::max<qreal>(0.0, cr.top());
        qreal botY = std::min<qreal>(height(), cr.bottom());
        qreal leftX = std::max<qreal>(0.0, cr.left());
        qreal rightX = std::min<qreal>(width(), cr.right());
        p.setPen(QPen(QColor(128, 128, 128, 95), 1.0));
        for (int x = xStart; x <= xEnd; ++x) {
            qreal wx = cr.left() + x * m_zoom;
            p.drawLine(QPointF(wx, topY), QPointF(wx, botY));
        }
        for (int y = yStart; y <= yEnd; ++y) {
            qreal wy = cr.top() + y * m_zoom;
            p.drawLine(QPointF(leftX, wy), QPointF(rightX, wy));
        }
    }

    // Active floating selection image (CRISP nearest-neighbor when enlarged — zero blur!)
    if (m_selectionActive && m_selectionFloating && !m_floatingImage.isNull()) {
        p.save();
        bool smooth = (std::fabs(std::fmod(m_selectionRot, 90.0)) > 0.01) ||
                      (m_selectionRect.width() < m_floatingImage.width() * 0.99 &&
                       m_selectionRect.height() < m_floatingImage.height() * 0.99);
        p.setRenderHint(QPainter::SmoothPixmapTransform, smooth);
        QRectF wr(canvasToWidget(m_selectionRect.topLeft()), canvasToWidget(m_selectionRect.bottomRight()));
        QPointF c = wr.center();
        p.translate(c);
        p.rotate(m_selectionRot);
        p.translate(-c);
        p.drawImage(wr, m_floatingImage);
        p.restore();
    }

    // Active floating 2D shape preview (WYSIWYG rasterized onto canvas pixel grid at high zoom, crisp & clipped to canvas!)
    if (m_shapeActive) {
        if (m_doc->width() <= 2048 && m_doc->height() <= 2048) {
            QImage previewBuf(m_doc->width(), m_doc->height(), QImage::Format_RGBA8888);
            previewBuf.fill(Qt::transparent);
            {
                QPainter sp(&previewBuf);
                krita_engine::paintShape2D(sp, m_shapeKind, m_shapeRect, m_shapeStyle, m_curvePts);
            }
            p.save();
            p.setRenderHint(QPainter::SmoothPixmapTransform, m_zoom < 1.0);
            p.drawImage(cr, previewBuf);
            p.restore();
        } else {
            p.save();
            p.setClipRect(cr);
            p.translate(cr.topLeft());
            p.scale(m_zoom, m_zoom);
            krita_engine::paintShape2D(p, m_shapeKind, m_shapeRect, m_shapeStyle, m_curvePts);
            p.restore();
        }

        if (krita_engine::isCurveShape(m_shapeKind)) {
            // Draw draggable control points for curves
            p.setRenderHint(QPainter::Antialiasing, true);
            p.setPen(QPen(QColor(0x00, 0x67, 0xB8), 1.5));
            p.setBrush(Qt::white);
            for (const auto& pt : m_curvePts) {
                p.drawEllipse(canvasToWidget(pt), 6.0, 6.0);
            }
        } else {
            drawTransformOverlay(p, m_shapeRect, m_shapeStyle.rotationDeg, true, false,
                                 m_activeHandle != HandleNone ? m_activeHandle : m_hoveredHandle);
        }
    }

    // Active floating sticker preview
    if (m_stickerActive && !m_stickerImage.isNull()) {
        p.save();
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.setOpacity(m_stickerOpacity);
        QRectF wr(canvasToWidget(m_stickerRect.topLeft()), canvasToWidget(m_stickerRect.bottomRight()));
        QPointF c = wr.center();
        p.translate(c);
        p.rotate(m_stickerRot);
        p.scale(m_stickerFlipH ? -1.0 : 1.0, m_stickerFlipV ? -1.0 : 1.0);
        p.translate(-c);
        p.drawImage(wr, m_stickerImage);
        p.restore();
        drawTransformOverlay(p, m_stickerRect, m_stickerRot, true, false,
                             m_activeHandle != HandleNone ? m_activeHandle : m_hoveredHandle);
    }

    // Active selection overlay (matches 13-selecao-retangular.png)
    if (m_selectionActive && m_mode != CanvasToolMode::Crop) {
        drawTransformOverlay(p, m_selectionRect, m_selectionRot, true, false,
                             m_activeHandle != HandleNone ? m_activeHandle : m_hoveredHandle);
    }

    // Live Rect selection marquee WHILE dragging (so user sees EXACTLY what they are selecting!)
    if (m_selectionDraggingNew && m_mode == CanvasToolMode::SelectRect) {
        QRectF sr = m_selectionRect;
        if (m_zoom >= 2.0) {
            sr = QRectF(std::floor(sr.left()), std::floor(sr.top()),
                        std::max<qreal>(1.0, std::ceil(sr.right()) - std::floor(sr.left())),
                        std::max<qreal>(1.0, std::ceil(sr.bottom()) - std::floor(sr.top())));
        }
        sr = sr.intersected(QRectF(0, 0, m_doc->width(), m_doc->height()));
        if (!sr.isEmpty()) {
            QRectF wr(canvasToWidget(sr.topLeft()), canvasToWidget(sr.bottomRight()));
            p.save();
            p.setBrush(QColor(0x00, 0x67, 0xB8, 36));
            p.setPen(QPen(Qt::white, 2.0, Qt::SolidLine));
            p.drawRect(wr);
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(QColor(0x00, 0x67, 0xB8), 1.6, Qt::DashLine));
            p.drawRect(wr);
            p.restore();
        }
    }

    // Active Lasso polygon while dragging
    if (m_selectionDraggingNew && m_mode == CanvasToolMode::SelectLasso && m_lassoPts.size() > 1) {
        p.save();
        p.setBrush(QColor(0x00, 0x67, 0xB8, 30));
        p.setPen(QPen(Qt::white, 2.0, Qt::SolidLine));
        QPolygonF poly;
        for (const auto& pt : m_lassoPts) poly << canvasToWidget(pt);
        p.drawPolyline(poly);
        p.setPen(QPen(QColor(0x00, 0x67, 0xB8), 1.5, Qt::DashLine));
        p.drawPolyline(poly);
        p.restore();
    }

    // Crop mode overlay (matches 17-recorte-tela.png: dark scrim + 8 white circular handles)
    if (m_mode == CanvasToolMode::Crop) {
        QRectF wr(canvasToWidget(m_cropRect.topLeft()), canvasToWidget(m_cropRect.bottomRight()));
        QPainterPath scrim;
        scrim.addRect(rect());
        QPainterPath hole;
        hole.addRect(wr);
        p.fillPath(scrim.subtracted(hole), QColor(0x18, 0x1C, 0x24, 175));
        drawTransformOverlay(p, m_cropRect, 0.0, false, true,
                             m_activeHandle != HandleNone ? m_activeHandle : m_hoveredHandle);
    }

    // Canvas tab perimeter handles (matches 12-painel-tela.png)
    if (m_mode == CanvasToolMode::CanvasEdit) {
        QRectF box = m_canvasResizing ? m_canvasPreviewRect : QRectF(0, 0, m_doc->width(), m_doc->height());
        drawTransformOverlay(p, box, 0.0, false, false,
                             m_activeHandle != HandleNone ? m_activeHandle : m_hoveredHandle);
    }

    // Active 2D Text Box movable & resizable frame + top drag bar
    if (m_textActive) {
        QRectF wr(canvasToWidget(m_textRect.topLeft()), canvasToWidget(m_textRect.bottomRight()));
        p.save();
        p.setRenderHint(QPainter::Antialiasing, true);
        // Top move grip bar (sharp Windows 10 style)
        QRectF gripBar(wr.left(), wr.top() - 22.0, std::min<qreal>(std::max<qreal>(wr.width(), 72.0), 110.0), 20.0);
        p.setPen(Qt::NoPen);
        p.setBrush((m_activeHandle == HandleMove || m_hoveredHandle == HandleMove)
                       ? QColor(0x00, 0x5A, 0x9E) : QColor(0x00, 0x67, 0xB8));
        p.drawRect(gripBar);
        // 3 white grip dots inside move bar
        p.setBrush(Qt::white);
        qreal gcy = gripBar.center().y();
        qreal gcx = gripBar.center().x();
        for (int dx : {-10, 0, 10})
            p.drawEllipse(QPointF(gcx + dx, gcy), 2.2, 2.2);
        p.restore();
        drawTransformOverlay(p, m_textRect, 0.0, false, false,
                             m_activeHandle != HandleNone ? m_activeHandle : m_hoveredHandle);
    }

    // Live Brush cursor preview (Aseprite exact integer square for PixelPen, crisp ring for other brushes)
    if (m_hoverInside && !m_panning && m_mode == CanvasToolMode::Brush &&
        m_brush.preset != krita_engine::BrushPreset::FillBucket) {
        p.save();
        if (m_brush.preset == krita_engine::BrushPreset::PixelPen) {
            int sz = std::max(1, m_brush.thickness);
            int half = sz / 2;
            int px = int(std::floor(m_hoverCanvasPos.x())) - half;
            int py = int(std::floor(m_hoverCanvasPos.y())) - half;
            QRectF pixelRect(canvasToWidget(QPointF(px, py)),
                             canvasToWidget(QPointF(px + sz, py + sz)));
            p.setRenderHint(QPainter::Antialiasing, false);
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(Qt::black, 1.0));
            p.drawRect(pixelRect);
            p.setPen(QPen(Qt::white, 1.0));
            p.drawRect(pixelRect.adjusted(1.0, 1.0, -1.0, -1.0));
        } else {
            p.setRenderHint(QPainter::Antialiasing, true);
            QPointF wc = canvasToWidget(m_hoverCanvasPos);
            qreal rad = std::max(2.0, m_brush.thickness * 0.5 * m_zoom);
            p.setPen(QPen(QColor(0, 0, 0, 180), 1.2));
            p.setBrush(Qt::NoBrush);
            p.drawEllipse(wc, rad, rad);
            p.setPen(QPen(QColor(255, 255, 255, 200), 1.0));
            p.drawEllipse(wc, rad + 1.0, rad + 1.0);
        }
        p.restore();
    }
}

void Paint3DCanvas::mousePressEvent(QMouseEvent* ev)
{
    setFocus();
    if (ev->button() == Qt::MiddleButton || (m_spacePan && ev->button() == Qt::LeftButton)) {
        m_panning = true;
        m_panLastWidgetPos = ev->position();
        setCursor(Qt::ClosedHandCursor);
        return;
    }

    if (ev->button() != Qt::LeftButton) return;
    QPointF cp = widgetToCanvas(ev->position());

    // Alt-click anywhere picks color (Eyedropper shortcut)
    if ((ev->modifiers() & Qt::AltModifier) || m_mode == CanvasToolMode::Eyedropper) {
        QPoint ip(int(std::floor(cp.x())), int(std::floor(cp.y())));
        if (QRect(0, 0, m_doc->width(), m_doc->height()).contains(ip)) {
            rebuildComposite();
            QColor picked = m_cachedComposite.pixelColor(ip);
            setActiveColor(picked);
            emit colorPicked(picked);
        }
        return;
    }

    // Canvas perimeter resize handles (12-painel-tela.png)
    if (m_mode == CanvasToolMode::CanvasEdit) {
        QRectF box(0, 0, m_doc->width(), m_doc->height());
        HandleId h = hitTestBoxHandles(ev->position(), box, 0.0, false);
        if (h >= HandleTL && h <= HandleL) {
            m_canvasResizing = true;
            m_activeHandle = h;
            m_dragStartCanvas = cp;
            m_dragStartRect = box;
            m_canvasPreviewRect = box;
        }
        return;
    }

    // Crop handles
    if (m_mode == CanvasToolMode::Crop) {
        m_activeHandle = hitTestBoxHandles(ev->position(), m_cropRect, 0.0, false);
        m_dragStartCanvas = cp;
        m_dragStartRect = m_cropRect;
        return;
    }

    // Text 2D (movable + resizable handles while writing!)
    if (m_mode == CanvasToolMode::Text2D) {
        if (m_textActive) {
            HandleId th = hitTestTextBoxHandles(ev->position());
            if (th != HandleNone) {
                m_activeHandle = th;
                m_dragStartCanvas = cp;
                m_dragStartRect = m_textRect;
                return;
            }
            QPointF tl = canvasToWidget(m_textRect.topLeft());
            QPointF br = canvasToWidget(m_textRect.bottomRight());
            if (!QRectF(tl, br).contains(ev->position()))
                commitTextBox();
        } else {
            beginTextBoxAt(cp);
        }
        return;
    }

    // Active Sticker handles
    if (m_stickerActive) {
        m_activeHandle = hitTestBoxHandles(ev->position(), m_stickerRect, m_stickerRot, true);
        if (m_activeHandle != HandleNone) {
            m_dragStartCanvas = cp;
            m_dragStartRect = m_stickerRect;
            m_dragStartRot = m_stickerRot;
        } else {
            stampActiveSticker(false);
        }
        return;
    }

    // 2D Shapes & Curves
    if (m_mode == CanvasToolMode::Shape2D) {
        if (m_shapeActive && krita_engine::isCurveShape(m_shapeKind)) {
            for (int i = 0; i < m_curvePts.size(); ++i) {
                if (QLineF(ev->position(), canvasToWidget(m_curvePts[i])).length() <= 11.0) {
                    m_draggingCurvePt = i;
                    return;
                }
            }
            commitActiveShape();
        } else if (m_shapeActive) {
            m_activeHandle = hitTestBoxHandles(ev->position(), m_shapeRect, m_shapeStyle.rotationDeg, true);
            if (m_activeHandle != HandleNone) {
                m_dragStartCanvas = cp;
                m_dragStartRect = m_shapeRect;
                m_dragStartRot = m_shapeStyle.rotationDeg;
                return;
            }
            commitActiveShape();
        }

        // Start dragging a new shape or curve
        m_shapeActive = true;
        m_shapeDraggingNew = true;
        m_dragStartCanvas = cp;
        m_shapeRect = QRectF(cp, QSizeF(1, 1));
        m_shapeStyle.rotationDeg = 0.0;
        m_shapeStyle.flipH = false;
        m_shapeStyle.flipV = false;
        if (krita_engine::isCurveShape(m_shapeKind)) {
            int n = krita_engine::curveControlPointCount(m_shapeKind);
            m_curvePts.fill(cp, n);
        }
        emit activeOverlayChanged();
        update();
        return;
    }

    // Selection tools
    if (m_mode == CanvasToolMode::SelectRect || m_mode == CanvasToolMode::SelectLasso ||
        m_mode == CanvasToolMode::MagicSelect) {
        if (m_selectionActive) {
            m_activeHandle = hitTestBoxHandles(ev->position(), m_selectionRect, m_selectionRot, true);
            if (m_activeHandle != HandleNone) {
                liftSelectionToFloating();
                m_dragStartCanvas = cp;
                m_dragStartRect = m_selectionRect;
                m_dragStartRot = m_selectionRot;
                return;
            }
            clearSelection();
        }
        if (m_mode == CanvasToolMode::MagicSelect) {
            // Real scanline flood-select on active layer around clicked pixel
            QPoint seed(int(std::floor(cp.x())), int(std::floor(cp.y())));
            if (QRect(0, 0, m_doc->width(), m_doc->height()).contains(seed)) {
                rebuildComposite();
                const QImage& src = m_cachedComposite;
                const int W = src.width(), H = src.height();
                const uint8_t* sp0 = src.constScanLine(seed.y()) + seed.x() * 4;
                const int r0 = sp0[0], g0 = sp0[1], b0 = sp0[2], a0 = sp0[3];
                const int tol = 32;
                m_selectionMask = QImage(W, H, QImage::Format_Grayscale8);
                m_selectionMask.fill(0);
                QVector<QPoint> stack;
                stack.reserve(4096);
                stack.push_back(seed);
                int minX = W, minY = H, maxX = -1, maxY = -1;
                while (!stack.isEmpty()) {
                    QPoint pt = stack.takeLast();
                    int x = pt.x(), y = pt.y();
                    if (x < 0 || y < 0 || x >= W || y >= H) continue;
                    if (m_selectionMask.constScanLine(y)[x] != 0) continue;
                    const uint8_t* p = src.constScanLine(y) + x * 4;
                    if (std::abs(int(p[0]) - r0) > tol || std::abs(int(p[1]) - g0) > tol ||
                        std::abs(int(p[2]) - b0) > tol || std::abs(int(p[3]) - a0) > tol)
                        continue;
                    m_selectionMask.scanLine(y)[x] = 255;
                    minX = std::min(minX, x); maxX = std::max(maxX, x);
                    minY = std::min(minY, y); maxY = std::max(maxY, y);
                    if (x > 0) stack.push_back(QPoint(x - 1, y));
                    if (x + 1 < W) stack.push_back(QPoint(x + 1, y));
                    if (y > 0) stack.push_back(QPoint(x, y - 1));
                    if (y + 1 < H) stack.push_back(QPoint(x, y + 1));
                }
                if (maxX >= minX && maxY >= minY) {
                    m_selectionRect = QRectF(minX, minY, maxX - minX + 1, maxY - minY + 1);
                    m_selectionActive = true;
                    emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
                    update();
                }
            }
            return;
        }
        m_selectionDraggingNew = true;
        m_dragStartCanvas = cp;
        m_selectionRect = QRectF(cp, QSizeF(1, 1));
        m_lassoPts.clear();
        m_lassoPts.push_back(cp);
        return;
    }

    // Brushes / Fill Bucket
    if (m_mode == CanvasToolMode::Brush) {
        auto* layer = m_doc->activeLayer();
        if (!layer || layer->locked) return;
        layer->image.detach();

        if (m_brush.preset == krita_engine::BrushPreset::FillBucket) {
            QPoint ip(int(std::floor(cp.x())), int(std::floor(cp.y())));
            QRect dirty = krita_engine::KritaBrushEngine::floodFill(
                layer->image, ip, m_brush.color, m_brush.opacity,
                m_brush.fillTolerance, m_brush.fillContiguous,
                m_selectionActive && !m_selectionMask.isNull() ? &m_selectionMask : nullptr);
            if (!dirty.isEmpty()) {
                m_doc->pushHistory(QStringLiteral("Fill"));
                m_doc->notifyContentChanged(dirty);
            }
            return;
        }

        m_drawingStroke = true;
        m_brushEngine.beginStroke(layer->image, cp, 1.0, m_brush,
            m_selectionActive && !m_selectionMask.isNull() ? &m_selectionMask : nullptr);
        m_compositeDirty = true;
        update();
    }
}

void Paint3DCanvas::mouseMoveEvent(QMouseEvent* ev)
{
    QPointF cp = widgetToCanvas(ev->position());
    m_hoverCanvasPos = cp;
    bool inside = QRectF(0, 0, m_doc->width(), m_doc->height()).contains(cp);
    m_hoverInside = inside;
    emit cursorCanvasPosChanged(QPoint(int(std::floor(cp.x())), int(std::floor(cp.y()))), inside);

    if (m_panning) {
        m_panOffset += (ev->position() - m_panLastWidgetPos);
        m_panLastWidgetPos = ev->position();
        repositionTextEditor();
        update();
        return;
    }

    // Canvas perimeter drag
    if (m_canvasResizing && m_activeHandle != HandleNone) {
        QRectF r = m_dragStartRect;
        resizeBoxByHandle(r, m_activeHandle, cp - m_dragStartCanvas, 0.0);
        m_canvasPreviewRect = r;
        update();
        return;
    }

    // Text 2D box drag / resize live while typing
    if (m_textActive && m_activeHandle != HandleNone) {
        QRectF r = m_dragStartRect;
        resizeBoxByHandle(r, m_activeHandle, cp - m_dragStartCanvas, 0.0, 0.0);
        if (r.width() < 6.0) r.setWidth(6.0);
        if (r.height() < 6.0) r.setHeight(6.0);
        m_textRect = r;
        repositionTextEditor();
        update();
        return;
    }

    // Crop drag (clamps move position cleanly inside canvas without shrinking!)
    if (m_mode == CanvasToolMode::Crop && m_activeHandle != HandleNone) {
        QRectF r = m_dragStartRect;
        if (m_activeHandle == HandleMove) {
            r.translate(cp - m_dragStartCanvas);
            qreal nx = std::clamp(r.left(), 0.0, std::max<qreal>(0.0, m_doc->width() - r.width()));
            qreal ny = std::clamp(r.top(), 0.0, std::max<qreal>(0.0, m_doc->height() - r.height()));
            m_cropRect = QRectF(nx, ny, r.width(), r.height());
        } else {
            resizeBoxByHandle(r, m_activeHandle, cp - m_dragStartCanvas, m_cropAspect);
            m_cropRect = r.intersected(QRectF(0, 0, m_doc->width(), m_doc->height()));
        }
        emit cropRectChanged(m_cropRect.toAlignedRect());
        update();
        return;
    }

    // Sticker drag/rotate
    if (m_stickerActive && m_activeHandle != HandleNone) {
        if (m_activeHandle == HandleRotate) {
            QPointF c = m_stickerRect.center();
            qreal a0 = std::atan2(m_dragStartCanvas.y() - c.y(), m_dragStartCanvas.x() - c.x());
            qreal a1 = std::atan2(cp.y() - c.y(), cp.x() - c.x());
            m_stickerRot = m_dragStartRot + (a1 - a0) * 180.0 / kPi;
        } else {
            m_stickerRect = m_dragStartRect;
            resizeBoxByHandle(m_stickerRect, m_activeHandle, cp - m_dragStartCanvas, 0.0, m_stickerRot);
        }
        update();
        return;
    }

    // Curve control point drag
    if (m_shapeActive && m_draggingCurvePt >= 0 && m_draggingCurvePt < m_curvePts.size()) {
        m_curvePts[m_draggingCurvePt] = cp;
        update();
        return;
    }

    // Shape drag
    if (m_shapeActive) {
        if (m_shapeDraggingNew) {
            if (krita_engine::isCurveShape(m_shapeKind)) {
                int n = m_curvePts.size();
                qreal dragLen = QLineF(m_dragStartCanvas, cp).length();
                qreal bend = std::clamp(dragLen * 0.25, 1.5, 35.0);
                for (int i = 0; i < n; ++i) {
                    qreal t = (n > 1) ? qreal(i) / (n - 1) : 0.0;
                    QPointF pt = m_dragStartCanvas + (cp - m_dragStartCanvas) * t;
                    if (n >= 3 && i > 0 && i < n - 1)
                        pt.ry() += ((i % 2 == 1) ? -bend : bend);
                    m_curvePts[i] = pt;
                }
            } else {
                QPointF p1 = cp;
                if (ev->modifiers() & Qt::ShiftModifier) {
                    qreal d = std::max(std::fabs(cp.x() - m_dragStartCanvas.x()),
                                       std::fabs(cp.y() - m_dragStartCanvas.y()));
                    p1 = QPointF(m_dragStartCanvas.x() + (cp.x() >= m_dragStartCanvas.x() ? d : -d),
                                 m_dragStartCanvas.y() + (cp.y() >= m_dragStartCanvas.y() ? d : -d));
                }
                m_shapeRect = QRectF(m_dragStartCanvas, p1).normalized();
            }
            update();
            return;
        } else if (m_activeHandle != HandleNone) {
            if (m_activeHandle == HandleRotate) {
                QPointF c = m_shapeRect.center();
                qreal a0 = std::atan2(m_dragStartCanvas.y() - c.y(), m_dragStartCanvas.x() - c.x());
                qreal a1 = std::atan2(cp.y() - c.y(), cp.x() - c.x());
                m_shapeStyle.rotationDeg = m_dragStartRot + (a1 - a0) * 180.0 / kPi;
            } else {
                m_shapeRect = m_dragStartRect;
                resizeBoxByHandle(m_shapeRect, m_activeHandle, cp - m_dragStartCanvas, 0.0, m_shapeStyle.rotationDeg);
            }
            update();
            return;
        }
    }

    // Selection drag
    if (m_selectionDraggingNew) {
        if (m_mode == CanvasToolMode::SelectLasso) {
            m_lassoPts.push_back(cp);
        } else {
            m_selectionRect = QRectF(m_dragStartCanvas, cp).normalized();
        }
        update();
        return;
    }
    if (m_selectionActive && m_activeHandle != HandleNone) {
        if (m_activeHandle == HandleRotate) {
            QPointF c = m_selectionRect.center();
            qreal a0 = std::atan2(m_dragStartCanvas.y() - c.y(), m_dragStartCanvas.x() - c.x());
            qreal a1 = std::atan2(cp.y() - c.y(), cp.x() - c.x());
            m_selectionRot = m_dragStartRot + (a1 - a0) * 180.0 / kPi;
        } else {
            m_selectionRect = m_dragStartRect;
            resizeBoxByHandle(m_selectionRect, m_activeHandle, cp - m_dragStartCanvas, 0.0, m_selectionRot);
        }
        emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
        update();
        return;
    }

    // Brush stroke
    if (m_drawingStroke) {
        if (auto* layer = m_doc->activeLayer()) {
            QRect dirty = m_brushEngine.strokeTo(layer->image, cp, 1.0, m_brush,
                m_selectionActive && !m_selectionMask.isNull() ? &m_selectionMask : nullptr);
            if (!dirty.isEmpty()) {
                m_compositeDirty = true;
                update();
            }
        }
        return;
    }

    updateHoverHandleAndCursor(ev->position());
    update();
}

void Paint3DCanvas::mouseReleaseEvent(QMouseEvent* ev)
{
    if (m_panning) {
        m_panning = false;
        unsetCursor();
        return;
    }

    if (m_drawingStroke && ev->button() == Qt::LeftButton) {
        m_drawingStroke = false;
        m_brushEngine.endStroke();
        m_doc->pushHistory(QStringLiteral("Brush Stroke"));
        m_doc->notifyContentChanged();
        return;
    }

    if (m_selectionDraggingNew) {
        m_selectionDraggingNew = false;
        if (m_mode == CanvasToolMode::SelectLasso && m_lassoPts.size() >= 3) {
            QPolygonF poly(m_lassoPts);
            QRectF br = poly.boundingRect().intersected(QRectF(0, 0, m_doc->width(), m_doc->height()));
            if (br.width() >= 1.0 && br.height() >= 1.0) {
                m_selectionMask = QImage(m_doc->width(), m_doc->height(), QImage::Format_Grayscale8);
                m_selectionMask.fill(0);
                QPainter mp(&m_selectionMask);
                mp.setBrush(Qt::white);
                mp.setPen(Qt::NoPen);
                mp.drawPolygon(poly);
                m_selectionRect = br;
                m_selectionActive = true;
                emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
            }
        } else {
            // Snap rect selection to integer pixels when zoomed in so 1x1 single-pixel selection works cleanly!
            QRectF sr = m_selectionRect;
            if (m_zoom >= 2.0) {
                sr = QRectF(std::floor(sr.left()), std::floor(sr.top()),
                            std::max<qreal>(1.0, std::ceil(sr.right()) - std::floor(sr.left())),
                            std::max<qreal>(1.0, std::ceil(sr.bottom()) - std::floor(sr.top())));
            }
            m_selectionRect = sr.intersected(QRectF(0, 0, m_doc->width(), m_doc->height()));
            if (m_selectionRect.width() >= 1.0 && m_selectionRect.height() >= 1.0) {
                m_selectionMask = QImage();
                m_selectionActive = true;
                emit selectionStateChanged(true, m_selectionRect.toAlignedRect());
            }
        }
        update();
        return;
    }

    if (m_canvasResizing) {
        m_canvasResizing = false;
        m_activeHandle = HandleNone;
        int nw = std::clamp(int(std::lround(m_canvasPreviewRect.width())), 1, 8192);
        int nh = std::clamp(int(std::lround(m_canvasPreviewRect.height())), 1, 8192);
        if (nw != m_doc->width() || nh != m_doc->height())
            m_doc->resizeCanvas(nw, nh, false);
        update();
        return;
    }

    // Click-to-place default size when user clicks without dragging far in 2D Shape mode
    if (m_shapeDraggingNew && m_shapeActive) {
        if (!krita_engine::isCurveShape(m_shapeKind)) {
            if (m_shapeRect.width() < 2.0 && m_shapeRect.height() < 2.0) {
                qreal sz = std::clamp(std::min(m_doc->width(), m_doc->height()) * 0.45, 4.0, 220.0);
                qreal cx = std::clamp(m_dragStartCanvas.x(), sz * 0.5, std::max<qreal>(sz * 0.5, m_doc->width() - sz * 0.5));
                qreal cy = std::clamp(m_dragStartCanvas.y(), sz * 0.5, std::max<qreal>(sz * 0.5, m_doc->height() - sz * 0.5));
                m_shapeRect = QRectF(cx - sz * 0.5, cy - sz * 0.5, sz, sz);
            }
        } else if (m_curvePts.size() >= 2 && QLineF(m_curvePts.first(), m_curvePts.last()).length() < 2.0) {
            qreal sz = std::clamp(std::min(m_doc->width(), m_doc->height()) * 0.5, 4.0, 220.0);
            QPointF a(std::max<qreal>(1.0, m_dragStartCanvas.x() - sz * 0.5), m_dragStartCanvas.y());
            QPointF b(std::min<qreal>(m_doc->width() - 1.0, m_dragStartCanvas.x() + sz * 0.5), m_dragStartCanvas.y());
            int n = m_curvePts.size();
            qreal bend = std::clamp(sz * 0.25, 1.5, 35.0);
            for (int i = 0; i < n; ++i) {
                qreal t = qreal(i) / (n - 1);
                QPointF pt = a + (b - a) * t;
                if (n >= 3 && i > 0 && i < n - 1)
                    pt.ry() += ((i % 2 == 1) ? -bend : bend);
                m_curvePts[i] = pt;
            }
        }
    }

    m_shapeDraggingNew = false;
    m_draggingCurvePt = -1;
    m_activeHandle = HandleNone;
    update();
}

void Paint3DCanvas::wheelEvent(QWheelEvent* ev)
{
    qreal delta = ev->angleDelta().y();
    if (std::fabs(delta) < 1.0) return;
    qreal factor = (delta > 0) ? 1.15 : (1.0 / 1.15);
    zoomAtWidgetPos(m_zoom * factor, ev->position());
    ev->accept();
}

void Paint3DCanvas::tabletEvent(QTabletEvent* ev)
{
    if (m_mode != CanvasToolMode::Brush) {
        ev->ignore();
        return;
    }
    auto* layer = m_doc->activeLayer();
    if (!layer || layer->locked) return;

    QPointF cp = widgetToCanvas(ev->position());
    qreal pressure = std::clamp(ev->pressure(), 0.1, 1.0);
    if (ev->type() == QEvent::TabletPress) {
        layer->image.detach();
        m_drawingStroke = true;
        m_brushEngine.beginStroke(layer->image, cp, pressure, m_brush);
        m_compositeDirty = true;
        update();
        ev->accept();
    } else if (ev->type() == QEvent::TabletMove && m_drawingStroke) {
        m_brushEngine.strokeTo(layer->image, cp, pressure, m_brush);
        m_compositeDirty = true;
        update();
        ev->accept();
    } else if (ev->type() == QEvent::TabletRelease && m_drawingStroke) {
        m_drawingStroke = false;
        m_brushEngine.endStroke();
        m_doc->pushHistory(QStringLiteral("Stylus Stroke"));
        m_doc->notifyContentChanged();
        ev->accept();
    }
}

void Paint3DCanvas::keyPressEvent(QKeyEvent* ev)
{
    if (ev->key() == Qt::Key_Space && !ev->isAutoRepeat()) {
        m_spacePan = true;
        setCursor(Qt::OpenHandCursor);
        return;
    }
    if (ev->key() == Qt::Key_Return || ev->key() == Qt::Key_Enter) {
        if (m_mode == CanvasToolMode::Crop) { applyCrop(); return; }
        if (m_shapeActive) { commitActiveShape(); return; }
        if (m_stickerActive) { stampActiveSticker(false); return; }
        if (m_selectionFloating) { commitFloatingSelection(); return; }
    }
    if (ev->key() == Qt::Key_Escape) {
        if (m_mode == CanvasToolMode::Crop) { cancelCrop(); return; }
        if (m_shapeActive) { cancelActiveShape(); return; }
        if (m_stickerActive) { cancelActiveSticker(); return; }
        if (m_textActive) { cancelTextBox(); return; }
        if (m_selectionActive) { clearSelection(); return; }
    }
    if (ev->key() == Qt::Key_Delete || ev->key() == Qt::Key_Backspace) {
        if (m_shapeActive) { cancelActiveShape(); return; }
        if (m_stickerActive) { cancelActiveSticker(); return; }
        if (m_selectionActive) { deleteSelection(); return; }
    }
    QWidget::keyPressEvent(ev);
}

void Paint3DCanvas::keyReleaseEvent(QKeyEvent* ev)
{
    if (ev->key() == Qt::Key_Space && !ev->isAutoRepeat()) {
        m_spacePan = false;
        if (!m_panning) unsetCursor();
        return;
    }
    QWidget::keyReleaseEvent(ev);
}

void Paint3DCanvas::resizeEvent(QResizeEvent* ev)
{
    QWidget::resizeEvent(ev);
    qreal clamped = std::clamp(m_zoom, minZoom(), maxZoom());
    m_zoom = clamped;
    emit zoomChanged(m_zoom);
    repositionTextEditor();
}

void Paint3DCanvas::leaveEvent(QEvent*)
{
    m_hoverInside = false;
    emit cursorCanvasPosChanged(QPoint(), false);
    update();
}

} // namespace ui
