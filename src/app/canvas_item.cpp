#include "ora_io.h"
#include "canvas_item.h"
#include <QQuickWindow>
static bool isBrushTool(int tool) {
    return tool == GoldenCanvasItem::BrushTool ||
           (tool >= GoldenCanvasItem::MarkerTool && tool <= GoldenCanvasItem::SprayCanTool);
}

static golden::BrushType brushTypeForTool(int tool) {
    switch (tool) {
    case GoldenCanvasItem::MarkerTool: return golden::BrushType::Marker;
    case GoldenCanvasItem::CalligraphyTool: return golden::BrushType::Calligraphy;
    case GoldenCanvasItem::OilBrushTool: return golden::BrushType::OilBrush;
    case GoldenCanvasItem::WatercolorTool: return golden::BrushType::Watercolor;
    case GoldenCanvasItem::PixelPenTool: return golden::BrushType::PixelPen;
    case GoldenCanvasItem::GraphitePencilTool: return golden::BrushType::GraphitePencil;
    case GoldenCanvasItem::CrayonTool: return golden::BrushType::Crayon;
    case GoldenCanvasItem::SprayCanTool: return golden::BrushType::SprayCan;
    case GoldenCanvasItem::BrushTool:
    default:
        return golden::BrushType::SimpleBrush;
    }
}

#include "image_io.h"

#include <QAbstractTextDocumentLayout>
#include <QBuffer>
#include <QClipboard>
#include <QCursor>
#include <QDateTime>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QImageReader>
#include <QImageWriter>
#include <QMimeData>
#include <QPainter>
#include <QPrintDialog>
#include <QPrinter>
#ifdef GOLDEN_HAS_QTSVG
#include <QSvgRenderer>
#endif
#include <QPalette>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>
#include <QPointingDevice>
#include <QTabletEvent>
#include <QTextDocument>
#include <QTextOption>
#include <QUrl>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <optional>

namespace {
QString s_customStickersDirOverride;
QString s_settingsFileOverride;
QString s_recoveryDirOverride;
constexpr int kBuiltinPaletteCount = 18;

int textFontPixelSizeForPt(int pt) {
    return std::max(6, static_cast<int>(std::lround(static_cast<double>(std::clamp(pt, 6, 200)) * 96.0 / 72.0)));
}

bool isEphemeralSettingsEnabled() {
    const QString val = qEnvironmentVariable("GOLDEN_EPHEMERAL_SETTINGS").trimmed().toLower();
    return !val.isEmpty() && val != QStringLiteral("0") && val != QStringLiteral("false");
}

QPointF rotatePointAround(const QPointF& pt, const QPointF& pivot, qreal degrees) {
    if (std::abs(degrees) <= 1e-4) {
        return pt;
    }
    const qreal rad = degrees * 3.14159265358979323846 / 180.0;
    const qreal c = std::cos(rad);
    const qreal s = std::sin(rad);
    const qreal dx = pt.x() - pivot.x();
    const qreal dy = pt.y() - pivot.y();
    return QPointF(pivot.x() + dx * c - dy * s, pivot.y() + dx * s + dy * c);
}

bool isPointInRotatedRect(qreal x, qreal y, const QRect& rect, qreal rotDeg, const QPointF* customPivot = nullptr, qreal pad = 0.0) {
    if (!rect.isValid() || rect.isEmpty()) {
        return false;
    }
    QRectF rf(rect);
    if (pad > 0.0) {
        rf.adjust(-pad, -pad, pad, pad);
    }
    const QPointF pivot = customPivot ? *customPivot : QPointF(rect.x() + rect.width() * 0.5, rect.y() + rect.height() * 0.5);
    const QPointF local = rotatePointAround(QPointF(x, y), pivot, -rotDeg);
    return rf.contains(local);
}

std::unique_ptr<QSettings> openAppSettings() {
    if (!s_settingsFileOverride.isEmpty()) {
        return std::make_unique<QSettings>(s_settingsFileOverride, QSettings::IniFormat);
    }
    const QString envPath = qEnvironmentVariable("GOLDEN_SETTINGS_FILE");
    if (!envPath.isEmpty()) {
        return std::make_unique<QSettings>(envPath, QSettings::IniFormat);
    }
    if (isEphemeralSettingsEnabled()) {
        return nullptr;
    }
    return std::make_unique<QSettings>();
}

golden_app::ImageFormat exportFormatFromIndex(int formatIndex) {
    switch (formatIndex) {
    case 0: return golden_app::ImageFormat::Png;
    case 1: return golden_app::ImageFormat::Jpeg;
    case 2: return golden_app::ImageFormat::Webp;
    case 3: return golden_app::ImageFormat::Bmp;
    case 4: return golden_app::ImageFormat::Tiff;
    default: return golden_app::ImageFormat::Png;
    }
}

QString exportExtensionForIndex(int formatIndex) {
    switch (formatIndex) {
    case 0: return QStringLiteral(".png");
    case 1: return QStringLiteral(".jpg");
    case 2: return QStringLiteral(".webp");
    case 3: return QStringLiteral(".bmp");
    case 4: return QStringLiteral(".tiff");
    default: return QStringLiteral(".png");
    }
}

bool loadStickerOrExternalCanvas(const QString& rawPath, golden::Canvas& outCanvas);
} // namespace

void registerGoldenPaintTypes() {
    Q_INIT_RESOURCE(qml);
    qmlRegisterType<GoldenCanvasItem>("GoldenPaint", 1, 0, "GoldenCanvasItem");
    qmlRegisterType<GoldenViewportOverlay>("GoldenPaint", 1, 0, "GoldenViewportOverlay");
}

GoldenCanvasItem::GoldenCanvasItem(QQuickItem* parent)
    : QQuickItem(parent),
      m_layerStack(800, 600, {255, 255, 255, 255}),
      m_undoStack(m_layerStack),
      m_displayImage(800, 600, QImage::Format_RGBA8888) {
    setWidth(m_layerStack.width());
    setHeight(m_layerStack.height());
    setFlag(ItemHasContents, true);
    setAntialiasing(false);
    setSmooth(false);

    m_eraser.setUseMyPaint(false);
    m_rightEraser.setUseMyPaint(false);
    m_brush.setSize(m_brushSize);
    m_eraser.setSize(m_eraserSize);
    m_brush.setPixelPerfect(m_pixelPerfectStroke);
    m_brush.setPixelSquareTip(m_pixelSquareTip);
    m_eraser.setPixelSquareTip(m_pixelSquareTip);
    m_rightEraser.setPixelSquareTip(m_pixelSquareTip);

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

    if (qobject_cast<QGuiApplication*>(QCoreApplication::instance()) != nullptr) {
        m_textFontFamily = QFontDatabase::systemFont(QFontDatabase::GeneralFont).family();
    } else {
        m_textFontFamily = QStringLiteral("Sans Serif");
    }

    loadPersistentSettings();

    if (m_defaultCanvasWidth != 800 || m_defaultCanvasHeight != 600 || m_defaultCanvasTransparent) {
        const golden::Color bg = m_defaultCanvasTransparent ? golden::Color{0, 0, 0, 0} : golden::Color{255, 255, 255, 255};
        m_canvasTransparent = m_defaultCanvasTransparent;
        m_layerStack = golden::LayerStack(m_defaultCanvasWidth, m_defaultCanvasHeight, bg);
        m_displayImage = QImage(m_defaultCanvasWidth, m_defaultCanvasHeight, QImage::Format_RGBA8888);
        setWidth(m_layerStack.width());
        setHeight(m_layerStack.height());
    }

    resetBaseBackgroundMask(1);
    markPixelsDirty();

    connect(&m_autoSaveTimer, &QTimer::timeout, this, [this]() {
        if (m_isModified) {
            saveRecoverySnapshot();
        }
    });
    restartAutoSaveTimer();
}

int GoldenCanvasItem::canvasWidth() const {
    return m_layerStack.width();
}

int GoldenCanvasItem::canvasHeight() const {
    return m_layerStack.height();
}

qreal GoldenCanvasItem::viewportWidth() const {
    return m_viewportWidth;
}

void GoldenCanvasItem::setViewportWidth(qreal w) {
    if (w > 0.0) {
        m_lastWorkspaceWidth = w;
        if (!qFuzzyCompare(m_viewportWidth, w)) {
            m_viewportWidth = w;
            emit viewportSizeChanged();
            updateZoomLimits();
        }
    }
}

qreal GoldenCanvasItem::viewportHeight() const {
    return m_viewportHeight;
}

void GoldenCanvasItem::setViewportHeight(qreal h) {
    if (h > 0.0) {
        m_lastWorkspaceHeight = h;
        if (!qFuzzyCompare(m_viewportHeight, h)) {
            m_viewportHeight = h;
            emit viewportSizeChanged();
            updateZoomLimits();
        }
    }
}

qreal GoldenCanvasItem::minZoom() const {
    const qreal fitZ = std::min(
        m_viewportWidth / std::max(1, canvasWidth()),
        m_viewportHeight / std::max(1, canvasHeight()));
    return std::clamp(fitZ * 0.25, 0.01, 1.0);
}

qreal GoldenCanvasItem::maxZoom() const {
    const qreal minView = std::max(64.0, std::min(m_viewportWidth, m_viewportHeight));
    return std::max(16.0, std::floor(minView * 0.85));
}

void GoldenCanvasItem::updateZoomLimits() {
    emit zoomLimitsChanged();
    const qreal clamped = std::clamp(m_zoom, minZoom(), maxZoom());
    if (!qFuzzyCompare(m_zoom, clamped)) {
        m_zoom = clamped;
        emit zoomChanged();
        update();
    }
}

qreal GoldenCanvasItem::zoom() const {
    return m_zoom;
}

void GoldenCanvasItem::setZoom(qreal z) {
    const qreal clamped = std::clamp(z, minZoom(), maxZoom());
    if (!qFuzzyCompare(m_zoom, clamped)) {
        m_zoom = clamped;
        emit zoomChanged();
        update();
    }
}

bool GoldenCanvasItem::pixelGridVisible() const {
    return m_showPixelGridSetting && m_zoom >= 8.0;
}

qreal GoldenCanvasItem::panX() const {
    return m_panX;
}

void GoldenCanvasItem::setPanX(qreal x) {
    const qreal dpr = window() ? window()->devicePixelRatio() : 1.0;
    const qreal aligned = std::round(x * dpr) / dpr;
    if (!qFuzzyCompare(m_panX, aligned)) {
        m_panX = aligned;
        emit panXChanged();
    }
}

qreal GoldenCanvasItem::panY() const {
    return m_panY;
}

void GoldenCanvasItem::setPanY(qreal y) {
    const qreal dpr = window() ? window()->devicePixelRatio() : 1.0;
    const qreal aligned = std::round(y * dpr) / dpr;
    if (!qFuzzyCompare(m_panY, aligned)) {
        m_panY = aligned;
        emit panYChanged();
    }
}

bool GoldenCanvasItem::canUndo() const {
    return m_undoStack.canUndo() || m_hasFloatingSelection;
}

bool GoldenCanvasItem::canRedo() const {
    return m_hasFloatingSelection ? false : m_undoStack.canRedo();
}

int GoldenCanvasItem::historyCount() const {
    return static_cast<int>(m_undoStack.undoCount() + m_undoStack.redoCount());
}

int GoldenCanvasItem::historyIndex() const {
    return static_cast<int>(m_undoStack.undoCount());
}

int GoldenCanvasItem::currentTool() const {
    return m_tool;
}

void GoldenCanvasItem::setCurrentTool(int tool) {
    if (m_tool != tool) {
        finishInProgressInteractions(true);
        const int previousTool = m_tool;
        if (m_hasFloatingSelection) {
            commitFloatingSelection();
        }
        if (m_textBoxActive && tool != TextTool && tool != EyeDropperTool) {
            commitTextBox();
        }
        if (m_shapeBoxActive && tool != ShapeTool && tool != EyeDropperTool) {
            commitActiveShape();
        }
        if (m_stickerBoxActive && tool != StickerTool && tool != EyeDropperTool) {
            commitActiveSticker();
        }
        if (m_cropActive && tool != CropTool) {
            m_cropActive = false;
            emit cropChanged();
            update();
        }
        if (tool == EyeDropperTool && (previousTool == TextTool || previousTool == ShapeTool)) {
            m_eyeDropperReturnTool = previousTool;
        } else if (tool != EyeDropperTool) {
            m_eyeDropperReturnTool = -1;
        }
        if (tool == CropTool) {
            beginCrop();
            return;
        }
        m_tool = tool;
        if (isBrushTool(m_tool)) {
            m_brush.setType(brushTypeForTool(m_tool));
        }
        emit currentToolChanged();
    } else if (tool == CropTool && !m_cropActive) {
        beginCrop();
    }
}

QColor GoldenCanvasItem::activeColor() const {
    return QColor(m_activeColor.r, m_activeColor.g, m_activeColor.b, m_activeColor.a);
}

void GoldenCanvasItem::setActiveColor(const QColor& color) {
    const golden::Color c{
        static_cast<uint8_t>(color.red()),
        static_cast<uint8_t>(color.green()),
        static_cast<uint8_t>(color.blue()),
        static_cast<uint8_t>(color.alpha())
    };
    if (m_activeColor != c) {
        m_activeColor = c;
        m_brush.setColor(m_activeColor);
        emit activeColorChanged();
    }
}

int GoldenCanvasItem::brushSize() const {
    return m_brushSize;
}

void GoldenCanvasItem::setBrushSize(int size) {
    const int s = std::clamp(size, 1, 100);
    if (m_brushSize != s) {
        m_brushSize = s;
        m_brush.setSize(m_brushSize);
        emit brushSizeChanged();
    }
}

int GoldenCanvasItem::brushOpacity() const {
    return m_brushOpacity;
}

void GoldenCanvasItem::setBrushOpacity(int opacity) {
    const int op = std::clamp(opacity, 0, 100);
    if (m_brushOpacity != op) {
        m_brushOpacity = op;
        emit brushOpacityChanged();
    }
}

int GoldenCanvasItem::eraserSize() const {
    return m_eraserSize;
}

void GoldenCanvasItem::setEraserSize(int size) {
    const int s = std::clamp(size, 1, 100);
    if (m_eraserSize != s) {
        m_eraserSize = s;
        m_eraser.setSize(m_eraserSize);
        emit eraserSizeChanged();
    }
}

bool GoldenCanvasItem::pixelPerfectStroke() const {
    return m_pixelPerfectStroke;
}

void GoldenCanvasItem::setPixelPerfectStroke(bool enabled) {
    if (m_pixelPerfectStroke != enabled) {
        m_pixelPerfectStroke = enabled;
        m_brush.setPixelPerfect(m_pixelPerfectStroke);
        emit pixelPerfectStrokeChanged();
    }
}

bool GoldenCanvasItem::pixelSquareTip() const {
    return m_pixelSquareTip;
}

void GoldenCanvasItem::setPixelSquareTip(bool square) {
    if (m_pixelSquareTip != square) {
        m_pixelSquareTip = square;
        m_brush.setPixelSquareTip(m_pixelSquareTip);
        m_eraser.setPixelSquareTip(m_pixelSquareTip);
        m_rightEraser.setPixelSquareTip(m_pixelSquareTip);
        emit pixelSquareTipChanged();
    }
}

bool GoldenCanvasItem::shiftPressed() const {
    return m_shiftPressed;
}

void GoldenCanvasItem::setShiftPressed(bool pressed) {
    if (m_shiftPressed != pressed) {
        m_shiftPressed = pressed;
        emit shiftPressedChanged();
    }
}

int GoldenCanvasItem::fillTolerance() const {
    return m_fillTolerance;
}

void GoldenCanvasItem::setFillTolerance(int tolerance) {
    const int clamped = std::clamp(tolerance, 0, 255);
    if (m_fillTolerance != clamped) {
        m_fillTolerance = clamped;
        emit fillToleranceChanged();
    }
}

bool GoldenCanvasItem::fillContiguous() const {
    return m_fillContiguous;
}

void GoldenCanvasItem::setFillContiguous(bool contiguous) {
    if (m_fillContiguous != contiguous) {
        m_fillContiguous = contiguous;
        emit fillContiguousChanged();
    }
}

bool GoldenCanvasItem::shapePixelPerfect() const {
    return m_shapePixelPerfect;
}

void GoldenCanvasItem::setShapePixelPerfect(bool enabled) {
    if (m_shapePixelPerfect != enabled) {
        m_shapePixelPerfect = enabled;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::resampleNearestNeighbor() const {
    return m_resampleNearestNeighbor;
}

void GoldenCanvasItem::setResampleNearestNeighbor(bool enabled) {
    if (m_resampleNearestNeighbor != enabled) {
        m_resampleNearestNeighbor = enabled;
        emit resampleNearestNeighborChanged();
    }
}

QVariantList GoldenCanvasItem::paletteColors() const {
    return m_palette;
}

void GoldenCanvasItem::addColorToPalette(const QColor& color) {
    const QString hex = color.name(QColor::HexRgb).toLower();
    for (const auto& item : m_palette) {
        if (item.toString().toLower() == hex) {
            return;
        }
    }
    m_palette.append(hex);
    saveCustomPaletteToSettings();
    emit paletteColorsChanged();
}

int GoldenCanvasItem::layerCount() const {
    return static_cast<int>(m_layerStack.layerCount());
}

int GoldenCanvasItem::activeLayerIndex() const {
    return m_layerStack.activeIndex();
}

bool GoldenCanvasItem::isActiveLayerHidden() const {
    if (m_layerStack.layerCount() == 0) return false;
    return !m_layerStack.activeLayer().isVisible();
}

QString GoldenCanvasItem::activeLayerName() const {
    if (m_layerStack.layerCount() == 0) return QString();
    return QString::fromStdString(m_layerStack.activeLayer().name());
}

int GoldenCanvasItem::activeLayerOpacity() const {
    if (m_layerStack.layerCount() == 0) return 100;
    return m_layerStack.activeLayer().opacityPercent();
}

void GoldenCanvasItem::setActiveLayerOpacity(int opacityPercent) {
    setLayerOpacity(m_layerStack.activeIndex(), opacityPercent);
}

int GoldenCanvasItem::activeLayerBlendMode() const {
    if (m_layerStack.layerCount() == 0) return 0;
    return static_cast<int>(m_layerStack.activeLayer().blendMode());
}

void GoldenCanvasItem::setActiveLayerBlendMode(int blendMode) {
    setLayerBlendMode(m_layerStack.activeIndex(), blendMode);
}

namespace {

const QImage& layerThumbCheckerboard() {
    static const QImage base = []() {
        QImage img(48, 48, QImage::Format_RGBA8888);
        for (int ty = 0; ty < 48; ++ty) {
            for (int tx = 0; tx < 48; ++tx) {
                const bool even = (((tx / 6) + (ty / 6)) & 1) == 0;
                img.setPixelColor(tx, ty, even ? QColor(255, 255, 255) : QColor(228, 230, 232));
            }
        }
        return img;
    }();
    return base;
}

} // namespace

QVariantList GoldenCanvasItem::layersList() const {
    QVariantList list;
    const size_t count = m_layerStack.layerCount();
    if (m_layerThumbCache.size() != count) {
        m_layerThumbCache.assign(count, LayerThumbCacheEntry{});
    }

    for (int i = static_cast<int>(count) - 1; i >= 0; --i) {
        const size_t idx = static_cast<size_t>(i);
        const auto& layer = m_layerStack.layer(idx);
        QVariantMap map;
        map["index"] = i;
        map["visualIndex"] = static_cast<int>(count) - 1 - i;
        map["name"] = QString::fromStdString(layer.name());
        map["visible"] = layer.isVisible();
        const int opPercent = layer.opacityPercent();
        map["opacity"] = opPercent;
        map["blendMode"] = static_cast<int>(layer.blendMode());

        const bool isPt = (m_language == QStringLiteral("pt"));
        const char* modeStr = "Normal";
        switch (layer.blendMode()) {
        case golden::BlendMode::Normal: modeStr = "Normal"; break;
        case golden::BlendMode::Multiply: modeStr = isPt ? "Multiplicar" : "Multiply"; break;
        case golden::BlendMode::Screen: modeStr = isPt ? "Ecrã" : "Screen"; break;
        case golden::BlendMode::Overlay: modeStr = isPt ? "Sobrepor" : "Overlay"; break;
        case golden::BlendMode::Darken: modeStr = isPt ? "Escurecer" : "Darken"; break;
        case golden::BlendMode::Lighten: modeStr = isPt ? "Clarear" : "Lighten"; break;
        case golden::BlendMode::Difference: modeStr = isPt ? "Diferença" : "Difference"; break;
        }
        map["blendModeName"] = QString::fromUtf8(modeStr);
        map["isActive"] = (i == m_layerStack.activeIndex());

        auto& cacheEntry = m_layerThumbCache[idx];
        if (cacheEntry.dirty || cacheEntry.opacityPercent != opPercent || cacheEntry.url.isEmpty()) {
            QImage thumbImg = layerThumbCheckerboard();
            const auto& lraw = layer.canvas().rawData();
            QImage layerImg(lraw.data(), layer.canvas().width(), layer.canvas().height(),
                            layer.canvas().width() * 4, QImage::Format_RGBA8888);
            QPainter tp(&thumbImg);
            tp.setOpacity(layer.opacity());
            tp.drawImage(QRect(0, 0, 48, 48), layerImg);
            tp.end();

            QByteArray ba;
            QBuffer buffer(&ba);
            buffer.open(QIODevice::WriteOnly);
            thumbImg.save(&buffer, "PNG");
            cacheEntry.url = QStringLiteral("data:image/png;base64,") + QString::fromLatin1(ba.toBase64());
            cacheEntry.opacityPercent = opPercent;
            cacheEntry.dirty = false;
            ++m_thumbRenderCount;
        }
        map["thumbnailUrl"] = cacheEntry.url;

        list.append(map);
    }
    return list;
}

bool GoldenCanvasItem::lastStrokeRecomposedFull() const {
    return m_lastStrokeRecomposedFull;
}

QRect GoldenCanvasItem::lastUpdatedRegion() const {
    return m_lastUpdatedRegion;
}

int GoldenCanvasItem::lastCompositePixelCount() const {
    return m_lastCompositePixelCount;
}

QString GoldenCanvasItem::lastError() const {
    return m_lastError;
}

void GoldenCanvasItem::clearError() {
    if (!m_lastError.isEmpty()) {
        m_lastError.clear();
        emit lastErrorChanged();
    }
}

QString GoldenCanvasItem::localizeRuntimeMessage(const QString& message) const {
    if (message.isEmpty() || m_language != QStringLiteral("pt")) {
        return message;
    }
    static const std::pair<const char*, const char*> kExact[] = {
        {"Layer memory limit reached (1 GiB)", "Limite de memória de camadas atingido (1 GiB)"},
        {"Layer dimensions do not match stack", "Dimensões da camada incompatíveis com a pilha"},
        {"Cannot delete the only remaining layer", "Não é permitido eliminar a única camada restante"},
        {"Invalid or out-of-bounds crop rectangle", "Retângulo de recorte inválido ou fora dos limites da tela"},
        {"Invalid dimensions for resampling", "Dimensões inválidas para reamostragem"},
        {"File not found", "Ficheiro inexistente"},
        {"Empty file", "Ficheiro vazio"},
        {"Invalid dimensions", "Dimensões inválidas"},
        {"Invalid or corrupted format", "Formato inválido ou corrompido"},
        {"Failed to convert image to RGBA", "Falha ao converter a imagem para RGBA"},
        {"Invalid canvas dimensions", "Dimensões de tela inválidas"},
        {"Unknown file format", "Formato de ficheiro desconhecido"},
        {"WebP format unavailable on this system", "Formato WebP indisponível neste sistema"},
        {"TIFF format unavailable on this system", "Formato TIFF indisponível neste sistema"},
        {"Failed to prepare image for export", "Falha ao preparar a imagem para exportação"},
        {"Failed to load the selected image", "Não foi possível carregar a imagem selecionada"},
        {"Could not open the OpenRaster project", "Não foi possível abrir o projeto OpenRaster"},
        {"Could not open the image", "Não foi possível abrir a imagem"},
        {"Empty save path", "Caminho de gravação vazio"},
        {"Error saving OpenRaster file", "Erro ao guardar o ficheiro OpenRaster"},
        {"Error saving image", "Erro ao guardar a imagem"},
        {"Empty export path", "Caminho de exportação vazio"},
        {"Error exporting image", "Erro ao exportar a imagem"},
        {"Could not print the document", "Não foi possível imprimir o documento"},
        {"Empty PDF print path", "Caminho de impressão PDF vazio"},
        {"Could not export the print PDF", "Não foi possível exportar o PDF de impressão"},
        {"Could not load custom sticker", "Não foi possível carregar o autocolante próprio"},
        {"Could not load external image", "Não foi possível carregar a imagem externa"},
        {"Document size exceeds the 1 GiB memory limit", "O tamanho do documento excede o limite de memória de 1 GiB"},
        {"Corrupted PNG image", "Imagem PNG corrompida"},
        {"Invalid dimensions or empty layer stack", "Dimensões inválidas ou pilha sem camadas"},
        {"Empty destination path", "Caminho de destino vazio"},
        {"Destination path is a directory", "O caminho de destino é uma pasta"},
        {"Error creating temporary file for saving", "Erro ao criar ficheiro temporário para gravação"},
        {"ZIP archive has no entries", "Ficheiro ZIP sem entradas"},
        {"Missing mimetype entry or not at index 0", "Entrada mimetype ausente ou fora do índice 0"},
        {"mimetype entry uses a disallowed compression method", "Entrada mimetype comprimida com método não permitido"},
        {"Invalid mimetype content", "Conteúdo de mimetype inválido"},
        {"Archive contains unsafe or absolute paths", "O ficheiro contém caminhos inseguros ou absolutos"},
        {"Archive exceeds safe decompression limit", "O ficheiro excede o limite seguro de descompressão"},
        {"Missing stack.xml manifest", "Manifesto stack.xml inexistente"},
        {"Malformed XML syntax in stack.xml", "Sintaxe XML mal formada em stack.xml"},
        {"Invalid canvas dimensions in stack.xml", "Dimensões de tela inválidas em stack.xml"},
        {"No layers declared in stack.xml", "Nenhuma camada declarada em stack.xml"},
        {"Layer count exceeds the maximum limit of 64", "O número de camadas excede o limite máximo de 64"},
    };
    for (const auto& kv : kExact) {
        if (message == QLatin1String(kv.first)) {
            return QString::fromUtf8(kv.second);
        }
    }
    if (message.startsWith(QStringLiteral("Write error while saving "))) {
        return QStringLiteral("Erro de escrita ao guardar ") + message.mid(25);
    }
    if (message.startsWith(QStringLiteral("Layer file not found in archive: "))) {
        return QStringLiteral("Ficheiro de camada não encontrado: ") + message.mid(33);
    }
    return message;
}

void GoldenCanvasItem::setLastError(const QString& message) {
    const QString localized = localizeRuntimeMessage(message);
    if (m_lastError != localized) {
        m_lastError = localized;
        emit lastErrorChanged();
    }
    if (!localized.isEmpty()) {
        emit errorOccurred(localized);
    }
}

void GoldenCanvasItem::emitLayerChanges() {
    emit layersChanged();
    emit activeLayerChanged();
    emit isModifiedChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
}

void GoldenCanvasItem::markPixelsDirty() {
    ++m_pixelsRevision;
    m_displayDirty = true;
    update();
}

void GoldenCanvasItem::invalidateLayerThumbnail(int index) {
    if (index >= 0 && static_cast<size_t>(index) < m_layerThumbCache.size()) {
        m_layerThumbCache[static_cast<size_t>(index)].dirty = true;
    }
}

void GoldenCanvasItem::invalidateAllLayerThumbnails() {
    m_layerThumbCache.clear();
}

bool GoldenCanvasItem::addLayer(const QString& name) {
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    const int oldActive = m_layerStack.activeIndex();
    const std::string sName = name.isEmpty() ? ("Layer " + std::to_string(m_layerStack.layerCount() + 1)) : name.toStdString();
    if (!m_layerStack.addLayer(sName)) {
        if (!m_layerStack.lastError().empty()) {
            setLastError(QString::fromStdString(m_layerStack.lastError()));
        }
        return false;
    }
    const size_t newIdx = static_cast<size_t>(m_layerStack.activeIndex());
    if (m_layerThumbCache.size() + 1 == m_layerStack.layerCount() && newIdx <= m_layerThumbCache.size()) {
        m_layerThumbCache.insert(m_layerThumbCache.begin() + static_cast<ptrdiff_t>(newIdx), LayerThumbCacheEntry{});
    } else {
        invalidateAllLayerThumbnails();
    }
    m_undoStack.push(std::make_unique<golden::AddLayerCommand>(newIdx, m_layerStack.layer(newIdx), oldActive));

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::removeLayer(int index) {
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_layerStack.layerCount() <= 1 || index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        if (m_layerStack.layerCount() <= 1) {
            setLastError(QStringLiteral("Cannot delete the only remaining layer"));
        }
        return false;
    }
    const int oldActive = m_layerStack.activeIndex();
    const auto beforeMask = m_baseBackgroundMask;
    golden::Layer removed = m_layerStack.layer(static_cast<size_t>(index));
    if (!m_layerStack.removeLayer(static_cast<size_t>(index))) {
        if (!m_layerStack.lastError().empty()) {
            setLastError(QString::fromStdString(m_layerStack.lastError()));
        }
        return false;
    }
    if (static_cast<size_t>(index) < m_layerThumbCache.size()) {
        m_layerThumbCache.erase(m_layerThumbCache.begin() + index);
    } else {
        invalidateAllLayerThumbnails();
    }
    auto cmd = std::make_unique<golden::RemoveLayerCommand>(static_cast<size_t>(index), std::move(removed), oldActive);
    if (index == 0) {
        syncBaseBackgroundMaskFromLayer0Alpha();
        pushWithMaskSnapshot(std::move(cmd), beforeMask, m_baseBackgroundMask);
    } else {
        m_undoStack.push(std::move(cmd));
    }

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::removeActiveLayer() {
    return removeLayer(m_layerStack.activeIndex());
}

bool GoldenCanvasItem::duplicateLayer(int index) {
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const int oldActive = m_layerStack.activeIndex();
    if (!m_layerStack.duplicateLayer(static_cast<size_t>(index))) {
        if (!m_layerStack.lastError().empty()) {
            setLastError(QString::fromStdString(m_layerStack.lastError()));
        }
        return false;
    }
    const size_t newIdx = static_cast<size_t>(index + 1);
    if (m_layerThumbCache.size() + 1 == m_layerStack.layerCount() &&
        static_cast<size_t>(index) < m_layerThumbCache.size()) {
        const LayerThumbCacheEntry copy = m_layerThumbCache[static_cast<size_t>(index)];
        m_layerThumbCache.insert(m_layerThumbCache.begin() + static_cast<ptrdiff_t>(newIdx), copy);
    } else {
        invalidateAllLayerThumbnails();
    }
    m_undoStack.push(std::make_unique<golden::DuplicateLayerCommand>(newIdx, m_layerStack.layer(newIdx), oldActive));

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::duplicateActiveLayer() {
    return duplicateLayer(m_layerStack.activeIndex());
}

bool GoldenCanvasItem::moveLayerUp(int index) {
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (index < 0 || index + 1 >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const int oldActive = m_layerStack.activeIndex();
    const auto beforeMask = m_baseBackgroundMask;
    if (!m_layerStack.moveLayerUp(static_cast<size_t>(index))) {
        return false;
    }
    if (static_cast<size_t>(index + 1) < m_layerThumbCache.size()) {
        std::swap(m_layerThumbCache[static_cast<size_t>(index)], m_layerThumbCache[static_cast<size_t>(index + 1)]);
    }
    const int newActive = m_layerStack.activeIndex();
    auto cmd = std::make_unique<golden::ReorderLayerCommand>(
        static_cast<size_t>(index), static_cast<size_t>(index + 1), oldActive, newActive);
    if (index == 0) {
        syncBaseBackgroundMaskFromLayer0Alpha();
        pushWithMaskSnapshot(std::move(cmd), beforeMask, m_baseBackgroundMask);
    } else {
        m_undoStack.push(std::move(cmd));
    }

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::moveActiveLayerUp() {
    return moveLayerUp(m_layerStack.activeIndex());
}

bool GoldenCanvasItem::moveLayerDown(int index) {
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (index <= 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const int oldActive = m_layerStack.activeIndex();
    const auto beforeMask = m_baseBackgroundMask;
    if (!m_layerStack.moveLayerDown(static_cast<size_t>(index))) {
        return false;
    }
    if (static_cast<size_t>(index) < m_layerThumbCache.size()) {
        std::swap(m_layerThumbCache[static_cast<size_t>(index)], m_layerThumbCache[static_cast<size_t>(index - 1)]);
    }
    const int newActive = m_layerStack.activeIndex();
    auto cmd = std::make_unique<golden::ReorderLayerCommand>(
        static_cast<size_t>(index), static_cast<size_t>(index - 1), oldActive, newActive);
    if (index == 1) {
        syncBaseBackgroundMaskFromLayer0Alpha();
        pushWithMaskSnapshot(std::move(cmd), beforeMask, m_baseBackgroundMask);
    } else {
        m_undoStack.push(std::move(cmd));
    }

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::moveActiveLayerDown() {
    return moveLayerDown(m_layerStack.activeIndex());
}

bool GoldenCanvasItem::mergeDown(int index) {
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (index <= 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const int oldActive = m_layerStack.activeIndex();
    const auto beforeMask = m_baseBackgroundMask;
    golden::Layer bot = m_layerStack.layer(static_cast<size_t>(index - 1));
    golden::Layer top = m_layerStack.layer(static_cast<size_t>(index));
    if (!m_layerStack.mergeDown(static_cast<size_t>(index))) {
        return false;
    }
    if (static_cast<size_t>(index) < m_layerThumbCache.size()) {
        m_layerThumbCache.erase(m_layerThumbCache.begin() + index);
        invalidateLayerThumbnail(index - 1);
    } else {
        invalidateAllLayerThumbnails();
    }
    if (index == 1) {
        if (!bot.isVisible()) {
            syncBaseBackgroundMaskFromLayer0Alpha();
        } else if (top.isVisible() && top.opacity() > 0.0f) {
            markUserPaintedLayer0Rect(0, 0, m_layerStack.width(), m_layerStack.height(), top.canvas().rawData());
        }
        auto cmd = std::make_unique<golden::MergeLayerDownCommand>(
            static_cast<size_t>(index), std::move(bot), std::move(top), oldActive);
        pushWithMaskSnapshot(std::move(cmd), beforeMask, m_baseBackgroundMask);
    } else {
        m_undoStack.push(std::make_unique<golden::MergeLayerDownCommand>(
            static_cast<size_t>(index), std::move(bot), std::move(top), oldActive));
    }

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::mergeActiveDown() {
    return mergeDown(m_layerStack.activeIndex());
}

bool GoldenCanvasItem::renameLayer(int index, const QString& newName) {
    if (index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    if (newName.trimmed().isEmpty()) {
        return false;
    }
    const std::string oldName = m_layerStack.layer(static_cast<size_t>(index)).name();
    const std::string sNew = newName.toStdString();
    if (oldName == sNew) {
        return true;
    }
    m_layerStack.renameLayer(static_cast<size_t>(index), sNew);
    m_undoStack.push(std::make_unique<golden::RenameLayerCommand>(static_cast<size_t>(index), oldName, sNew));

    m_isModified = true;
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::setLayerVisibility(int index, bool visible) {
    if (index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const bool oldVis = m_layerStack.layer(static_cast<size_t>(index)).isVisible();
    if (oldVis == visible) {
        return true;
    }
    m_layerStack.setLayerVisibility(static_cast<size_t>(index), visible);
    m_undoStack.push(std::make_unique<golden::SetLayerVisibilityCommand>(static_cast<size_t>(index), oldVis, visible));

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::toggleLayerVisibility(int index) {
    if (index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const bool current = m_layerStack.layer(static_cast<size_t>(index)).isVisible();
    return setLayerVisibility(index, !current);
}

bool GoldenCanvasItem::setLayerOpacity(int index, int opacityPercent) {
    commitActiveLayerOpacity();
    if (index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const float oldOp = m_layerStack.layer(static_cast<size_t>(index)).opacity();
    const float newOp = std::clamp(static_cast<float>(opacityPercent) / 100.0f, 0.0f, 1.0f);
    if (qFuzzyCompare(oldOp, newOp)) {
        return true;
    }
    m_layerStack.setLayerOpacity(static_cast<size_t>(index), newOp);
    m_undoStack.push(std::make_unique<golden::SetLayerOpacityCommand>(static_cast<size_t>(index), oldOp, newOp));

    invalidateLayerThumbnail(index);
    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

void GoldenCanvasItem::previewActiveLayerOpacity(int opacityPercent) {
    const int idx = m_layerStack.activeIndex();
    if (idx < 0 || idx >= static_cast<int>(m_layerStack.layerCount())) {
        return;
    }
    if (m_opacityDragActive && m_opacityDragLayerIndex != idx) {
        commitActiveLayerOpacity();
    }
    if (!m_opacityDragActive) {
        m_opacityDragActive = true;
        m_opacityDragLayerIndex = idx;
        m_opacityDragInitialOpacity = m_layerStack.layer(static_cast<size_t>(idx)).opacity();
    }
    const float newOp = std::clamp(static_cast<float>(opacityPercent) / 100.0f, 0.0f, 1.0f);
    if (!qFuzzyCompare(m_layerStack.layer(static_cast<size_t>(idx)).opacity(), newOp)) {
        m_layerStack.setLayerOpacity(static_cast<size_t>(idx), newOp);
        markPixelsDirty();
        emit activeLayerChanged();
    }
}

void GoldenCanvasItem::commitActiveLayerOpacity() {
    if (!m_opacityDragActive) {
        return;
    }
    const int idx = m_opacityDragLayerIndex;
    const float initialOp = m_opacityDragInitialOpacity;
    m_opacityDragActive = false;
    m_opacityDragLayerIndex = -1;

    if (idx < 0 || idx >= static_cast<int>(m_layerStack.layerCount())) {
        return;
    }
    const float finalOp = m_layerStack.layer(static_cast<size_t>(idx)).opacity();
    if (qFuzzyCompare(initialOp, finalOp)) {
        return;
    }
    m_undoStack.push(std::make_unique<golden::SetLayerOpacityCommand>(
        static_cast<size_t>(idx), initialOp, finalOp));
    invalidateLayerThumbnail(idx);
    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
}

bool GoldenCanvasItem::setLayerBlendMode(int index, int blendMode) {
    if (index < 0 || index >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    const golden::BlendMode oldMode = m_layerStack.layer(static_cast<size_t>(index)).blendMode();
    const golden::BlendMode newMode = static_cast<golden::BlendMode>(std::clamp(blendMode, 0, 6));
    if (oldMode == newMode) {
        return true;
    }
    m_layerStack.setLayerBlendMode(static_cast<size_t>(index), newMode);
    m_undoStack.push(std::make_unique<golden::SetLayerBlendModeCommand>(static_cast<size_t>(index), oldMode, newMode));

    m_isModified = true;
    markPixelsDirty();
    emitLayerChanges();
    return true;
}

bool GoldenCanvasItem::selectLayer(int index) {
    if (index != m_layerStack.activeIndex()) {
        commitActiveLayerOpacity();
    }
    if (m_hasFloatingSelection && index != m_layerStack.activeIndex()) {
        commitFloatingSelection();
    }
    if (m_layerStack.setActiveIndex(index)) {
        if (m_effectPreset != 0) {
            markPixelsDirty();
        }
        emit activeLayerChanged();
        emit layersChanged();
        return true;
    }
    return false;
}

void GoldenCanvasItem::startStroke(qreal x, qreal y, qreal pressure) {
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    const float clampedPressure = std::clamp(static_cast<float>(pressure), 0.01f, 1.0f);
    if (!qFuzzyCompare(m_lastPressure, clampedPressure)) {
        m_lastPressure = clampedPressure;
        emit lastPressureChanged();
    }

    if (m_tool == CropTool || m_cropActive) {
        return;
    }

    if (m_tool == TextTool) {
        if (m_textBoxActive) {
            bool insideBox = m_textBoxRect.contains(ix, iy);
            if (std::abs(m_textRotation) > 1e-4) {
                const qreal cx = m_textBoxRect.x() + m_textBoxRect.width() * 0.5;
                const qreal cy = m_textBoxRect.y() + m_textBoxRect.height() * 0.5;
                const qreal rad = -m_textRotation * 3.14159265358979323846 / 180.0;
                const qreal dx = x - cx;
                const qreal dy = y - cy;
                const qreal lx = cx + dx * std::cos(rad) - dy * std::sin(rad);
                const qreal ly = cy + dx * std::sin(rad) + dy * std::cos(rad);
                insideBox = QRectF(m_textBoxRect).contains(QPointF(lx, ly));
            }
            if (!insideBox) {
                commitTextBox();
            }
            return;
        }
        if (isActiveLayerHidden()) {
            return;
        }
        beginTextBox(ix, iy);
        return;
    }

    if (m_tool == EyeDropperTool) {
        if (ix >= 0 && ix < m_layerStack.width() && iy >= 0 && iy < m_layerStack.height()) {
            const golden::Color c = golden::sampleColor(m_layerStack, {ix, iy});
            if (c.a > 0) {
                const QColor sampled(c.r, c.g, c.b, c.a);
                setActiveColor(sampled);
                emit colorSampled(sampled);
            }
        }
        if (m_eyeDropperReturnTool == TextTool || m_eyeDropperReturnTool == ShapeTool) {
            const int retTool = m_eyeDropperReturnTool;
            m_eyeDropperReturnTool = -1;
            setCurrentTool(retTool);
        }
        return;
    }

    if (m_tool == ShapeTool) {
        if (m_shapeBoxActive) {
            QPointF pivot(m_shapeBoxRect.x() + m_shapeBoxRect.width() * 0.5,
                          m_shapeBoxRect.y() + m_shapeBoxRect.height() * 0.5);
            const int cnt = shapeControlPointCount();
            if (m_shapeUseExplicitPoints && cnt >= 2) {
                pivot = (m_shapePoints[0] + m_shapePoints[cnt - 1]) * 0.5;
            }
            if (!isPointInRotatedRect(x, y, m_shapeBoxRect, m_shapeRotation, &pivot)) {
                commitActiveShape();
            }
            return;
        }
        if (isActiveLayerHidden()) {
            return;
        }
        m_isCreatingShape = true;
        m_shapeDragStart = QPoint(ix, iy);
        m_shapeRotation = 0.0;
        m_shapeFlipH = false;
        m_shapeFlipV = false;
        m_shapeUseExplicitPoints = false;
        m_shapeBoxRect = QRect(ix, iy, 1, 1);
        m_shapeBoxActive = true;
        emit shapeBoxChanged();
        markPixelsDirty();
        return;
    }

    if (m_tool == StickerTool) {
        if (m_stickerBoxActive && !isPointInRotatedRect(x, y, m_stickerBoxRect, m_stickerRotation)) {
            commitActiveSticker();
        }
        return;
    }

    if (isActiveLayerHidden()) {
        return;
    }

    if (m_tool == SelectTool) {
        m_lastPoint = {ix, iy};
        if (isPointInsideSelectionOrHandles(x, y)) {
            if (!m_hasFloatingSelection && !liftSelectionToFloating()) {
                return;
            }
            m_isMovingSelection = true;
            m_moveStartPos = QPoint(ix, iy);
            m_initialMoveRect = m_selectionRect;
            m_initialMoveLassoPolygon = m_lassoPolygon;
        } else {
            if (m_hasFloatingSelection) {
                commitFloatingSelection();
            } else {
                clearSelection();
            }
            m_isSelecting = true;
            m_selectionStartPos = QPoint(ix, iy);
        }
        return;
    }

    if (m_tool == LassoTool) {
        m_lastPoint = {ix, iy};
        bool insideLasso = false;
        if (m_hasSelection && !m_selectionRect.isEmpty()) {
            if (m_hasFloatingSelection || m_selectionMask.empty()) {
                insideLasso = isPointInRotatedRect(x, y, m_selectionRect, m_selectionRotation);
            } else if (m_selectionRect.contains(ix, iy)) {
                const size_t idx = static_cast<size_t>(iy - m_selectionRect.y()) * static_cast<size_t>(m_selectionRect.width()) +
                                   static_cast<size_t>(ix - m_selectionRect.x());
                if (idx < m_selectionMask.size() && m_selectionMask[idx] > 0) {
                    insideLasso = true;
                }
            }
        }
        if (insideLasso) {
            if (!m_hasFloatingSelection && !liftSelectionToFloating()) {
                return;
            }
            m_isMovingSelection = true;
            m_moveStartPos = QPoint(ix, iy);
            m_initialMoveRect = m_selectionRect;
            m_initialMoveLassoPolygon = m_lassoPolygon;
        } else {
            if (m_hasFloatingSelection) {
                commitFloatingSelection();
            } else {
                clearSelection();
            }
            m_isLassoSelecting = true;
            m_lassoPoints.clear();
            m_lassoPoints.push_back({ix, iy});
            emit lassoPreviewChanged();
        }
        return;
    }

    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_isRightErasing) {
        endRightErase();
    }

    m_isPainting = true;
    m_strokeStartData = m_layerStack.activeLayer().canvas().rawData();
    m_lastPoint = {ix, iy};
    m_strokeTimer.start();

    if (isBrushTool(m_tool)) {
        m_brush.setType(brushTypeForTool(m_tool));
        m_brush.setColor(m_activeColor);
        m_brush.setSize(m_brushSize);
        m_brush.setOpacity(static_cast<float>(m_brushOpacity) / 100.0f);
        m_brush.setPixelPerfect(m_pixelPerfectStroke);
        m_brush.setPixelSquareTip(m_pixelSquareTip);
        auto& activeCanvas = m_layerStack.activeLayer().canvas();
        const size_t totalPx = static_cast<size_t>(activeCanvas.width()) * static_cast<size_t>(activeCanvas.height());
        if (m_layerStack.activeIndex() == 0 && !m_canvasTransparent &&
            m_baseBackgroundMask.size() == totalPx && m_activeColor.a > 0 && m_brushOpacity > 0) {
            m_strokeTouchMask.assign(totalPx, 0);
            m_brush.setTouchedMask(&m_strokeTouchMask, activeCanvas.width(), activeCanvas.height());
        } else {
            m_strokeTouchMask.clear();
            m_brush.setTouchedMask(nullptr, 0, 0);
        }
        const golden::Rect dirty = m_brush.beginStroke(activeCanvas, m_lastPoint, clampedPressure);
        if (hasSelectionClip()) {
            clipActiveStrokeToSelection(m_strokeStartData, dirty);
        }
        const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);

        m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
        m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
        m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
        emit lastStrokeChanged();
        markPixelsDirty();
    } else if (m_tool == EraserTool) {
        m_strokeTouchMask.clear();
        m_eraser.setEraseColor(activeEraseColor());
        m_eraser.setSize(m_eraserSize);
        m_eraser.setPixelSquareTip(m_pixelSquareTip);
        const golden::Rect dirty = m_eraser.beginStroke(m_layerStack.activeLayer().canvas(), m_lastPoint, clampedPressure);
        if (hasSelectionClip()) {
            clipActiveStrokeToSelection(m_strokeStartData, dirty);
        }
        const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);

        const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
        m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
        m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
        m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
        emit lastStrokeChanged();
        markPixelsDirty();
    } else if (m_tool == FloodFillTool) {
        m_strokeTouchMask.clear();
        auto& activeCanvas = m_layerStack.activeLayer().canvas();
        if (m_layerStack.activeIndex() == 0 && !m_canvasTransparent &&
            m_activeColor.r == 255 && m_activeColor.g == 255 && m_activeColor.b == 255 && m_activeColor.a == 255) {
            markWhiteFloodFillLayer0(ix, iy, m_strokeTouchMask);
        }
        golden::Rect clipRect{m_selectionRect.x(), m_selectionRect.y(),
                              m_selectionRect.width(), m_selectionRect.height()};
        const golden::Rect* clipRectPtr = hasSelectionClip() ? &clipRect : nullptr;
        const std::vector<uint8_t>* clipMaskPtr =
            (hasSelectionClip() && !m_selectionMask.empty()) ? &m_selectionMask : nullptr;
        const golden::Rect dirty = golden::floodFill(
            activeCanvas, m_lastPoint, m_activeColor, m_fillTolerance, m_fillContiguous,
            clipRectPtr, clipMaskPtr);
        if (!dirty.isEmpty()) {
            const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
            const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
            m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
            m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
            m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
            emit lastStrokeChanged();
            markPixelsDirty();
        }
        endStroke();
    }
}

void GoldenCanvasItem::continueStroke(qreal x, qreal y, qreal pressure) {
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    const float clampedPressure = std::clamp(static_cast<float>(pressure), 0.01f, 1.0f);
    if (!qFuzzyCompare(m_lastPressure, clampedPressure)) {
        m_lastPressure = clampedPressure;
        emit lastPressureChanged();
    }

    if (m_tool == ShapeTool) {
        if (m_isCreatingShape && m_shapeBoxActive) {
            const golden::Rect r = golden::normalizeRect(m_shapeDragStart.x(), m_shapeDragStart.y(), ix, iy);
            m_shapeBoxRect = QRect(r.x, r.y, std::max(1, r.width), std::max(1, r.height));
            if (m_shapeType == static_cast<int>(golden::ShapeType::Line) ||
                m_shapeType == static_cast<int>(golden::ShapeType::ArrowLine)) {
                m_shapeFlipH = (ix < m_shapeDragStart.x());
                m_shapeFlipV = (iy > m_shapeDragStart.y());
            }
            emit shapeBoxChanged();
            markPixelsDirty();
        }
        return;
    }

    if (m_tool == SelectTool) {
        m_lastPoint = {ix, iy};
        if (m_isMovingSelection) {
            const int dx = ix - m_moveStartPos.x();
            const int dy = iy - m_moveStartPos.y();
            m_selectionRect = m_initialMoveRect.translated(dx, dy);
            if (!m_initialMoveLassoPolygon.empty()) {
                m_lassoPolygon = m_initialMoveLassoPolygon;
                for (auto& pt : m_lassoPolygon) {
                    pt.x += dx;
                    pt.y += dy;
                }
            }
            emit selectionChanged();
            markPixelsDirty();
        } else if (m_isSelecting) {
            const golden::Rect r = golden::normalizeRect(
                m_selectionStartPos.x(), m_selectionStartPos.y(), ix, iy);
            m_selectionRect = QRect(r.x, r.y, r.width, r.height);
            m_hasSelection = true;
            if (m_effectPreset != 0) {
                markPixelsDirty();
            }
            emit selectionChanged();
        }
        return;
    }

    if (m_tool == LassoTool) {
        m_lastPoint = {ix, iy};
        if (m_isMovingSelection) {
            const int dx = ix - m_moveStartPos.x();
            const int dy = iy - m_moveStartPos.y();
            m_selectionRect = m_initialMoveRect.translated(dx, dy);
            m_lassoPolygon = m_initialMoveLassoPolygon;
            for (auto& pt : m_lassoPolygon) {
                pt.x += dx;
                pt.y += dy;
            }
            emit selectionChanged();
            markPixelsDirty();
        } else if (m_isLassoSelecting) {
            if (m_lassoPoints.empty() || m_lassoPoints.back().x != ix || m_lassoPoints.back().y != iy) {
                m_lassoPoints.push_back({ix, iy});
                emit lassoPreviewChanged();
            }
        }
        return;
    }

    if (!m_isPainting || isActiveLayerHidden()) {
        return;
    }

    const golden::Point curPoint{ix, iy};
    const double dtime = m_strokeTimer.isValid()
        ? std::max(0.0001, static_cast<double>(m_strokeTimer.restart()) / 1000.0)
        : 0.016;
    golden::Rect dirty;

    if (isBrushTool(m_tool)) {
        m_brush.setType(brushTypeForTool(m_tool));
        m_brush.setColor(m_activeColor);
        m_brush.setSize(m_brushSize);
        m_brush.setOpacity(static_cast<float>(m_brushOpacity) / 100.0f);
        m_brush.setPixelPerfect(m_pixelPerfectStroke);
        m_brush.setPixelSquareTip(m_pixelSquareTip);
        auto& activeCanvas = m_layerStack.activeLayer().canvas();
        dirty = m_brush.continueStroke(activeCanvas, curPoint, dtime, clampedPressure);
    } else if (m_tool == EraserTool) {
        m_eraser.setEraseColor(activeEraseColor());
        m_eraser.setSize(m_eraserSize);
        m_eraser.setPixelSquareTip(m_pixelSquareTip);
        dirty = m_eraser.continueStroke(m_layerStack.activeLayer().canvas(), curPoint, dtime, clampedPressure);
    } else {
        return;
    }

    m_lastPoint = curPoint;
    if (hasSelectionClip()) {
        clipActiveStrokeToSelection(m_strokeStartData, dirty);
    }
    const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);

    const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
    m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
    m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
    m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
    emit lastStrokeChanged();
    markPixelsDirty();
}

void GoldenCanvasItem::endStroke() {
    if (m_tool == ShapeTool) {
        if (m_isCreatingShape) {
            m_isCreatingShape = false;
            if (m_shapeBoxActive && m_shapeBoxRect.width() < 4 && m_shapeBoxRect.height() < 4) {
                const int cw = m_layerStack.width();
                const int ch = m_layerStack.height();
                const int defW = std::min(100, std::max(16, cw));
                const int defH = std::min(80, std::max(16, ch));
                const int nx = std::clamp(m_shapeDragStart.x(), 0, std::max(0, cw - defW));
                const int ny = std::clamp(m_shapeDragStart.y(), 0, std::max(0, ch - defH));
                m_shapeBoxRect = QRect(nx, ny, defW, defH);
                m_shapeFlipH = false;
                m_shapeFlipV = false;
                emit shapeBoxChanged();
                markPixelsDirty();
            }
        }
        return;
    }

    if (m_tool == SelectTool) {
        if (m_isMovingSelection) {
            m_isMovingSelection = false;
            m_initialMoveLassoPolygon.clear();
            markPixelsDirty();
        } else if (m_isSelecting) {
            m_isSelecting = false;
            if (m_selectionRect.width() > 0 && m_selectionRect.height() > 0) {
                if (m_effectPreset != 0) {
                    markPixelsDirty();
                }
                emit selectionChanged();
            }
        }
        return;
    }

    if (m_tool == LassoTool) {
        if (m_isMovingSelection) {
            m_isMovingSelection = false;
            m_initialMoveLassoPolygon.clear();
            markPixelsDirty();
        } else if (m_isLassoSelecting) {
            m_isLassoSelecting = false;
            const auto lasso = golden::rasterizeLassoMask(m_lassoPoints, m_layerStack.width(), m_layerStack.height());
            if (!lasso.isEmpty()) {
                m_selectionRect = QRect(lasso.bounds.x, lasso.bounds.y, lasso.bounds.width, lasso.bounds.height);
                m_selectionMask = lasso.mask;
                m_lassoPolygon = m_lassoPoints;
                m_floatingOrigLassoNorm.clear();
                m_hasSelection = true;
                if (m_effectPreset != 0) {
                    markPixelsDirty();
                }
                emit selectionChanged();
            }
            m_lassoPoints.clear();
            emit lassoPreviewChanged();
        }
        return;
    }

    if (!m_isPainting) {
        return;
    }
    m_isPainting = false;

    if (!isActiveLayerHidden()) {
        golden::Rect tailDirty;
        if (isBrushTool(m_tool)) {
            tailDirty = m_brush.endStroke(m_layerStack.activeLayer().canvas());
            m_lastPaintedPoint = m_lastPoint;
            m_hasLastPaintedPoint = true;
        } else if (m_tool == EraserTool) {
            tailDirty = m_eraser.endStroke(m_layerStack.activeLayer().canvas());
            m_lastPaintedPoint = m_lastPoint;
            m_hasLastPaintedPoint = true;
        }
        if (!tailDirty.isEmpty()) {
            if (hasSelectionClip()) {
                clipActiveStrokeToSelection(m_strokeStartData, tailDirty);
            }
            const golden::Rect valid = m_layerStack.renderCompositeRegion(tailDirty);
            const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
            m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
            m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
            m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
            emit lastStrokeChanged();
            markPixelsDirty();
        }
    }
    m_brush.setTouchedMask(nullptr, 0, 0);
    if (hasSelectionClip() && !m_strokeStartData.empty()) {
        clipActiveStrokeToSelection(m_strokeStartData, {0, 0, 0, 0});
    }

    const auto strokeEndData = m_layerStack.activeLayer().canvas().rawData();
    const bool pixelsChanged = (strokeEndData != m_strokeStartData);
    std::vector<uint8_t> beforeMask;
    const size_t totalMaskPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
    const bool trackMask = (m_layerStack.activeIndex() == 0 && m_baseBackgroundMask.size() == totalMaskPx);
    if (trackMask) {
        beforeMask = m_baseBackgroundMask;
        if (m_tool == EraserTool) {
            if (pixelsChanged) {
                markErasedToBackgroundLayer0FromDiff(m_strokeStartData, strokeEndData);
            }
        } else {
            if (m_strokeTouchMask.size() == m_baseBackgroundMask.size()) {
                for (size_t i = 0; i < m_baseBackgroundMask.size(); ++i) {
                    if (m_strokeTouchMask[i] != 0) {
                        m_baseBackgroundMask[i] = 0;
                    }
                }
            }
            if (pixelsChanged) {
                markUserPaintedLayer0FromDiff(m_strokeStartData, strokeEndData);
            }
        }
    }
    m_strokeTouchMask.clear();
    m_strokeTouchMask.shrink_to_fit();

    const bool maskChanged = (trackMask && beforeMask != m_baseBackgroundMask);
    if (pixelsChanged || maskChanged) {
        std::unique_ptr<golden::Command> inner;
        if (pixelsChanged) {
            inner = std::make_unique<golden::PaintStrokeCommand>(
                m_layerStack.width(), m_layerStack.height(), m_strokeStartData, strokeEndData,
                static_cast<size_t>(m_layerStack.activeIndex()));
        }
        pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
        invalidateLayerThumbnail(m_layerStack.activeIndex());
        m_isModified = true;
        emit isModifiedChanged();
        emit canUndoChanged();
        emit canRedoChanged();
        emit historyChanged();
        emit layersChanged();
    }
    m_strokeStartData.clear();
    m_strokeStartData.shrink_to_fit();
}

void GoldenCanvasItem::strokeLineFromLast(qreal x, qreal y) {
    if (!isBrushTool(m_tool) || isActiveLayerHidden() || m_cropActive) {
        return;
    }
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    if (!m_hasLastPaintedPoint) {
        startStroke(x, y);
        endStroke();
        return;
    }

    auto& activeCanvas = m_layerStack.activeLayer().canvas();
    const auto before = activeCanvas.rawData();
    m_brush.setType(brushTypeForTool(m_tool));
    m_brush.setColor(m_activeColor);
    m_brush.setSize(m_brushSize);
    m_brush.setOpacity(static_cast<float>(m_brushOpacity) / 100.0f);
    m_brush.setPixelPerfect(m_pixelPerfectStroke);
    m_brush.setPixelSquareTip(m_pixelSquareTip);

    const size_t totalPx = static_cast<size_t>(activeCanvas.width()) * static_cast<size_t>(activeCanvas.height());
    const bool trackMask = (m_layerStack.activeIndex() == 0 && !m_canvasTransparent &&
                            m_baseBackgroundMask.size() == totalPx && m_activeColor.a > 0 && m_brushOpacity > 0);
    std::vector<uint8_t> touchMask;
    if (trackMask) {
        touchMask.assign(totalPx, 0);
        m_brush.setTouchedMask(&touchMask, activeCanvas.width(), activeCanvas.height());
    } else {
        m_brush.setTouchedMask(nullptr, 0, 0);
    }

    const golden::Point target{ix, iy};
    const golden::Rect dirty = m_brush.paintLine(activeCanvas, m_lastPaintedPoint, target);
    m_brush.setTouchedMask(nullptr, 0, 0);
    if (hasSelectionClip()) {
        golden::applySelectionClip(
            activeCanvas, before,
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
            m_selectionMask, dirty);
        if (touchMask.size() == totalPx) {
            const int cw = activeCanvas.width();
            const int ch = activeCanvas.height();
            const bool hasMask = !m_selectionMask.empty() &&
                                 m_selectionMask.size() >= static_cast<size_t>(m_selectionRect.width()) *
                                                           static_cast<size_t>(m_selectionRect.height());
            for (int ty = 0; ty < ch; ++ty) {
                for (int tx = 0; tx < cw; ++tx) {
                    const size_t tIdx = static_cast<size_t>(ty) * static_cast<size_t>(cw) + static_cast<size_t>(tx);
                    if (!touchMask[tIdx]) continue;
                    bool inside = m_selectionRect.contains(tx, ty);
                    if (inside && hasMask) {
                        const size_t mIdx = static_cast<size_t>(ty - m_selectionRect.y()) *
                                            static_cast<size_t>(m_selectionRect.width()) +
                                            static_cast<size_t>(tx - m_selectionRect.x());
                        inside = (m_selectionMask[mIdx] > 0);
                    }
                    if (!inside) {
                        touchMask[tIdx] = 0;
                    }
                }
            }
        }
    }
    m_lastPaintedPoint = target;
    m_lastPoint = target;

    if (!dirty.isEmpty()) {
        const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
        m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
        m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
        m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
        emit lastStrokeChanged();
        markPixelsDirty();
    }

    const auto after = activeCanvas.rawData();
    const bool pixelsChanged = (after != before);
    std::vector<uint8_t> beforeMask;
    if (m_layerStack.activeIndex() == 0 && m_baseBackgroundMask.size() == totalPx) {
        beforeMask = m_baseBackgroundMask;
        if (touchMask.size() == totalPx) {
            for (size_t i = 0; i < totalPx; ++i) {
                if (touchMask[i] != 0) {
                    m_baseBackgroundMask[i] = 0;
                }
            }
        }
        if (pixelsChanged) {
            markUserPaintedLayer0FromDiff(before, after);
        }
    }
    const bool maskChanged = (!beforeMask.empty() && beforeMask != m_baseBackgroundMask);
    if (pixelsChanged || maskChanged) {
        std::unique_ptr<golden::Command> inner;
        if (pixelsChanged) {
            inner = std::make_unique<golden::PaintStrokeCommand>(
                m_layerStack.width(), m_layerStack.height(), before, after,
                static_cast<size_t>(m_layerStack.activeIndex()));
        }
        pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
        invalidateLayerThumbnail(m_layerStack.activeIndex());
        m_isModified = true;
        emit isModifiedChanged();
        emit canUndoChanged();
        emit canRedoChanged();
        emit historyChanged();
        emit layersChanged();
    }
}

void GoldenCanvasItem::eraseLineFromLast(qreal x, qreal y) {
    if ((!isBrushTool(m_tool) && m_tool != EraserTool) || isActiveLayerHidden() || m_cropActive) {
        return;
    }
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    if (!m_hasLastPaintedPoint) {
        startRightErase(x, y);
        endRightErase();
        return;
    }

    const auto before = m_layerStack.activeLayer().canvas().rawData();
    m_rightEraser.setUseMyPaint(false);
    m_rightEraser.setEraseColor(activeEraseColor());
    m_rightEraser.setSize(m_tool == EraserTool ? m_eraserSize : m_brushSize);
    m_rightEraser.setPixelSquareTip(m_pixelSquareTip);

    const golden::Point target{ix, iy};
    const golden::Rect dirty = m_rightEraser.paintLine(m_layerStack.activeLayer().canvas(), m_lastPaintedPoint, target);
    if (hasSelectionClip()) {
        golden::applySelectionClip(
            m_layerStack.activeLayer().canvas(), before,
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
            m_selectionMask, dirty);
    }
    m_lastPaintedPoint = target;
    m_lastPoint = target;
    m_hasLastPaintedPoint = true;

    if (!dirty.isEmpty()) {
        const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
        const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
        m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
        m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
        m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
        emit lastStrokeChanged();
        markPixelsDirty();
    }

    const auto after = m_layerStack.activeLayer().canvas().rawData();
    if (after != before) {
        std::vector<uint8_t> beforeMask;
        if (m_layerStack.activeIndex() == 0) {
            beforeMask = m_baseBackgroundMask;
            markErasedToBackgroundLayer0FromDiff(before, after);
        }
        auto cmd = std::make_unique<golden::PaintStrokeCommand>(
            m_layerStack.width(), m_layerStack.height(), before, after, static_cast<size_t>(m_layerStack.activeIndex()));
        pushWithMaskPatch(std::move(cmd), beforeMask, m_baseBackgroundMask);
        invalidateLayerThumbnail(m_layerStack.activeIndex());
        m_isModified = true;
        emit isModifiedChanged();
        emit canUndoChanged();
        emit canRedoChanged();
        emit historyChanged();
        emit layersChanged();
    }
}

void GoldenCanvasItem::quickEyedropper(qreal x, qreal y) {
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    if (ix < 0 || ix >= m_layerStack.width() || iy < 0 || iy >= m_layerStack.height()) {
        return;
    }
    const golden::Color c = golden::sampleColor(m_layerStack, {ix, iy});
    if (c.a > 0) {
        const QColor sampled(c.r, c.g, c.b, c.a);
        setActiveColor(sampled);
        emit colorSampled(sampled);
    }
}

void GoldenCanvasItem::startRightErase(qreal x, qreal y) {
    if ((!isBrushTool(m_tool) && m_tool != EraserTool) || isActiveLayerHidden() || m_cropActive) {
        return;
    }
    if (m_isPainting) {
        endStroke();
    }
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    m_isRightErasing = true;
    m_rightEraseStartData = m_layerStack.activeLayer().canvas().rawData();
    m_rightEraser.setUseMyPaint(false);
    m_rightEraser.setEraseColor(activeEraseColor());
    m_rightEraser.setSize(m_tool == EraserTool ? m_eraserSize : m_brushSize);
    m_rightEraser.setPixelSquareTip(m_pixelSquareTip);
    m_lastPoint = {ix, iy};

    const golden::Rect dirty = m_rightEraser.beginStroke(m_layerStack.activeLayer().canvas(), {ix, iy});
    if (hasSelectionClip()) {
        golden::applySelectionClip(
            m_layerStack.activeLayer().canvas(), m_rightEraseStartData,
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
            m_selectionMask, dirty);
    }
    const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
    const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
    m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
    m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
    m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
    emit lastStrokeChanged();
    markPixelsDirty();
}

void GoldenCanvasItem::continueRightErase(qreal x, qreal y) {
    if (!m_isRightErasing || isActiveLayerHidden()) {
        return;
    }
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    m_rightEraser.setSize(m_tool == EraserTool ? m_eraserSize : m_brushSize);
    m_rightEraser.setPixelSquareTip(m_pixelSquareTip);
    m_lastPoint = {ix, iy};

    const golden::Rect dirty = m_rightEraser.continueStroke(m_layerStack.activeLayer().canvas(), {ix, iy}, 0.016);
    if (hasSelectionClip()) {
        golden::applySelectionClip(
            m_layerStack.activeLayer().canvas(), m_rightEraseStartData,
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
            m_selectionMask, dirty);
    }
    const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
    const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
    m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
    m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
    m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
    emit lastStrokeChanged();
    markPixelsDirty();
}

void GoldenCanvasItem::endRightErase() {
    if (!m_isRightErasing) {
        return;
    }
    m_isRightErasing = false;
    m_rightEraser.endStroke(m_layerStack.activeLayer().canvas());
    if (hasSelectionClip()) {
        golden::applySelectionClip(
            m_layerStack.activeLayer().canvas(), m_rightEraseStartData,
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
            m_selectionMask, {0, 0, 0, 0});
    }
    m_lastPaintedPoint = m_lastPoint;
    m_hasLastPaintedPoint = true;
    const auto after = m_layerStack.activeLayer().canvas().rawData();
    if (after != m_rightEraseStartData) {
        std::vector<uint8_t> beforeMask;
        if (m_layerStack.activeIndex() == 0) {
            beforeMask = m_baseBackgroundMask;
            markErasedToBackgroundLayer0FromDiff(m_rightEraseStartData, after);
        }
        auto cmd = std::make_unique<golden::PaintStrokeCommand>(
            m_layerStack.width(), m_layerStack.height(), m_rightEraseStartData, after, static_cast<size_t>(m_layerStack.activeIndex()));
        pushWithMaskPatch(std::move(cmd), beforeMask, m_baseBackgroundMask);
        invalidateLayerThumbnail(m_layerStack.activeIndex());
        m_isModified = true;
        emit isModifiedChanged();
        emit canUndoChanged();
        emit canRedoChanged();
        emit historyChanged();
        emit layersChanged();
    }
    m_rightEraseStartData.clear();
    m_rightEraseStartData.shrink_to_fit();
}

void GoldenCanvasItem::updateHoverPixel(qreal x, qreal y) {
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    if (!m_showCanvas || ix < 0 || iy < 0 || ix >= m_layerStack.width() || iy >= m_layerStack.height()) {
        clearHoverPixel();
        return;
    }
    if (!m_hasHoverPixel || m_hoverX != ix || m_hoverY != iy) {
        m_hasHoverPixel = true;
        m_hoverX = ix;
        m_hoverY = iy;
        emit hoverChanged();
    }
}

void GoldenCanvasItem::clearHoverPixel() {
    if (m_hasHoverPixel) {
        m_hasHoverPixel = false;
        emit hoverChanged();
    }
}

void GoldenCanvasItem::setZoomAnchored(qreal newZoom, qreal anchorX, qreal anchorY) {
    const qreal clampedZoom = std::clamp(newZoom, minZoom(), maxZoom());
    if (qFuzzyCompare(m_zoom, clampedZoom)) {
        return;
    }

    const qreal oldZoom = m_zoom;
    const qreal docX = (anchorX - m_panX) / oldZoom;
    const qreal docY = (anchorY - m_panY) / oldZoom;

    m_zoom = clampedZoom;
    m_panX = anchorX - docX * m_zoom;
    m_panY = anchorY - docY * m_zoom;

    emit zoomChanged();
    emit panXChanged();
    emit panYChanged();
    update();
}

void GoldenCanvasItem::fitToWindow(qreal workspaceWidth, qreal workspaceHeight) {
    if (workspaceWidth > 0.0 && workspaceHeight > 0.0) {
        m_lastWorkspaceWidth = workspaceWidth;
        m_lastWorkspaceHeight = workspaceHeight;
    }
    if (workspaceWidth <= 0.0 || workspaceHeight <= 0.0 || m_layerStack.width() <= 0 || m_layerStack.height() <= 0) {
        return;
    }
    const qreal scaleX = workspaceWidth / m_layerStack.width();
    const qreal scaleY = workspaceHeight / m_layerStack.height();
    const qreal targetZoom = std::clamp(std::min(scaleX, scaleY), minZoom(), maxZoom());
    m_zoom = targetZoom;
    m_panX = (workspaceWidth - m_layerStack.width() * m_zoom) / 2.0;
    m_panY = (workspaceHeight - m_layerStack.height() * m_zoom) / 2.0;

    emit zoomChanged();
    emit panXChanged();
    emit panYChanged();
    update();
}

void GoldenCanvasItem::panBy(qreal dx, qreal dy) {
    if (dx == 0.0 && dy == 0.0) {
        return;
    }
    m_panX += dx;
    m_panY += dy;
    emit panXChanged();
    emit panYChanged();
}

void GoldenCanvasItem::resetView(qreal workspaceWidth, qreal workspaceHeight) {
    if (workspaceWidth > 0.0 && workspaceHeight > 0.0) {
        m_lastWorkspaceWidth = workspaceWidth;
        m_lastWorkspaceHeight = workspaceHeight;
    }
    const qreal dpr = window() ? window()->devicePixelRatio() : 1.0;
    m_zoom = 1.0;
    m_panX = std::round(((workspaceWidth - m_layerStack.width()) / 2.0) * dpr) / dpr;
    m_panY = std::round(((workspaceHeight - m_layerStack.height()) / 2.0) * dpr) / dpr;

    emit zoomChanged();
    emit panXChanged();
    emit panYChanged();
    update();
}

int GoldenCanvasItem::canvasResizeAnchor() const {
    return m_canvasResizeAnchor;
}

void GoldenCanvasItem::setCanvasResizeAnchor(int anchor) {
    const int clamped = std::clamp(anchor, 0, 8);
    if (m_canvasResizeAnchor != clamped) {
        m_canvasResizeAnchor = clamped;
        emit canvasResizeAnchorChanged();
    }
}

bool GoldenCanvasItem::resizeCanvas(int newWidth, int newHeight) {
    return resizeOrResampleCanvas(newWidth, newHeight, false);
}

bool GoldenCanvasItem::resizeOrResampleCanvas(int newWidth, int newHeight, bool resample) {
    int offsetX = 0;
    int offsetY = 0;
    if (!resample) {
        const int col = m_canvasResizeAnchor % 3;
        const int row = m_canvasResizeAnchor / 3;
        if (col == 1) {
            offsetX = (newWidth - m_layerStack.width()) / 2;
        } else if (col == 2) {
            offsetX = newWidth - m_layerStack.width();
        }
        if (row == 1) {
            offsetY = (newHeight - m_layerStack.height()) / 2;
        } else if (row == 2) {
            offsetY = newHeight - m_layerStack.height();
        }
    }
    return resizeOrResampleCanvasWithOffset(newWidth, newHeight, resample, offsetX, offsetY);
}

bool GoldenCanvasItem::resizeOrResampleCanvasWithOffset(int newWidth, int newHeight, bool resample, int offsetX, int offsetY) {
    if (newWidth <= 0 || newHeight <= 0) {
        return false;
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    if (newWidth == m_layerStack.width() && newHeight == m_layerStack.height() &&
        (resample || (offsetX == 0 && offsetY == 0))) {
        return true;
    }

    const int oldW = m_layerStack.width();
    const int oldH = m_layerStack.height();
    std::vector<std::vector<uint8_t>> before(m_layerStack.layerCount());
    for (size_t i = 0; i < m_layerStack.layerCount(); ++i) {
        before[i] = m_layerStack.layer(i).canvas().rawData();
    }

    if (resample) {
        if (!m_layerStack.resample(newWidth, newHeight, m_resampleNearestNeighbor)) {
            if (!m_layerStack.lastError().empty()) {
                setLastError(QString::fromStdString(m_layerStack.lastError()));
            }
            return false;
        }
    } else {
        const golden::Color bg = m_canvasTransparent ? golden::Color{0, 0, 0, 0} : golden::Color{255, 255, 255, 255};
        if (!m_layerStack.resize(newWidth, newHeight, bg, offsetX, offsetY)) {
            if (!m_layerStack.lastError().empty()) {
                setLastError(QString::fromStdString(m_layerStack.lastError()));
            }
            return false;
        }
    }

    std::vector<std::vector<uint8_t>> after(m_layerStack.layerCount());
    for (size_t i = 0; i < m_layerStack.layerCount(); ++i) {
        after[i] = m_layerStack.layer(i).canvas().rawData();
    }

    const auto beforeMask = m_baseBackgroundMask;
    if (m_baseBackgroundMask.size() == static_cast<size_t>(oldW) * static_cast<size_t>(oldH)) {
        std::vector<uint8_t> nextMask(static_cast<size_t>(newWidth) * static_cast<size_t>(newHeight), 1);
        if (!resample) {
            const int srcX0 = std::max(0, -offsetX);
            const int dstX0 = std::max(0, offsetX);
            const int srcY0 = std::max(0, -offsetY);
            const int dstY0 = std::max(0, offsetY);
            const int copyW = std::min(oldW - srcX0, newWidth - dstX0);
            const int copyH = std::min(oldH - srcY0, newHeight - dstY0);
            if (copyW > 0 && copyH > 0) {
                for (int row = 0; row < copyH; ++row) {
                    std::memcpy(nextMask.data() + static_cast<size_t>(dstY0 + row) * static_cast<size_t>(newWidth) + static_cast<size_t>(dstX0),
                                m_baseBackgroundMask.data() + static_cast<size_t>(srcY0 + row) * static_cast<size_t>(oldW) + static_cast<size_t>(srcX0),
                                static_cast<size_t>(copyW));
                }
            }
        } else if (m_canvasTransparent) {
            syncBaseBackgroundMaskFromLayer0Alpha();
            nextMask.clear();
        } else if (m_resampleNearestNeighbor) {
            for (int row = 0; row < newHeight; ++row) {
                const int sy = std::min(oldH - 1, static_cast<int>((static_cast<int64_t>(row) * oldH) / newHeight));
                for (int col = 0; col < newWidth; ++col) {
                    const int sx = std::min(oldW - 1, static_cast<int>((static_cast<int64_t>(col) * oldW) / newWidth));
                    nextMask[static_cast<size_t>(row) * static_cast<size_t>(newWidth) + static_cast<size_t>(col)] =
                        m_baseBackgroundMask[static_cast<size_t>(sy) * static_cast<size_t>(oldW) + static_cast<size_t>(sx)];
                }
            }
        } else {
            const double scaleY = static_cast<double>(oldH) / static_cast<double>(newHeight);
            const double scaleX = static_cast<double>(oldW) / static_cast<double>(newWidth);
            for (int row = 0; row < newHeight; ++row) {
                int sy0 = 0;
                int sy1 = 0;
                if (newHeight < oldH) {
                    sy0 = std::clamp(static_cast<int>(std::floor(row * scaleY)), 0, oldH - 1);
                    sy1 = std::clamp(static_cast<int>(std::ceil((row + 1) * scaleY)) - 1, sy0, oldH - 1);
                } else {
                    const double fy = (row + 0.5) * scaleY - 0.5;
                    sy0 = std::clamp(static_cast<int>(std::floor(fy)), 0, oldH - 1);
                    sy1 = std::clamp(static_cast<int>(std::ceil(fy)), 0, oldH - 1);
                }
                for (int col = 0; col < newWidth; ++col) {
                    int sx0 = 0;
                    int sx1 = 0;
                    if (newWidth < oldW) {
                        sx0 = std::clamp(static_cast<int>(std::floor(col * scaleX)), 0, oldW - 1);
                        sx1 = std::clamp(static_cast<int>(std::ceil((col + 1) * scaleX)) - 1, sx0, oldW - 1);
                    } else {
                        const double fx = (col + 0.5) * scaleX - 0.5;
                        sx0 = std::clamp(static_cast<int>(std::floor(fx)), 0, oldW - 1);
                        sx1 = std::clamp(static_cast<int>(std::ceil(fx)), 0, oldW - 1);
                    }
                    uint8_t isBg = 1;
                    for (int sy = sy0; sy <= sy1 && isBg; ++sy) {
                        const size_t rowOff = static_cast<size_t>(sy) * static_cast<size_t>(oldW);
                        for (int sx = sx0; sx <= sx1; ++sx) {
                            if (m_baseBackgroundMask[rowOff + static_cast<size_t>(sx)] == 0) {
                                isBg = 0;
                                break;
                            }
                        }
                    }
                    nextMask[static_cast<size_t>(row) * static_cast<size_t>(newWidth) + static_cast<size_t>(col)] = isBg;
                }
            }
        }
        if (!nextMask.empty()) {
            m_baseBackgroundMask = std::move(nextMask);
        }
    } else {
        syncBaseBackgroundMaskFromLayer0Alpha();
    }

    const auto cmdType = resample ? golden::CanvasTransformCommand::Type::Resample
                                  : golden::CanvasTransformCommand::Type::Resize;
    auto cmd = std::make_unique<golden::CanvasTransformCommand>(
        cmdType, oldW, oldH, std::move(before), newWidth, newHeight, std::move(after));
    pushWithMaskSnapshot(std::move(cmd), beforeMask, m_baseBackgroundMask);

    clearSelection();
    m_hasLastPaintedPoint = false;
    if (m_cropActive) {
        m_cropActive = false;
        emit cropChanged();
    }

    setWidth(m_layerStack.width());
    setHeight(m_layerStack.height());
    invalidateAllLayerThumbnails();
    m_isModified = true;

    markPixelsDirty();
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    updateZoomLimits();
    emit isModifiedChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    return true;
}

void GoldenCanvasItem::rotateCanvas90(bool clockwise) {
    finishInProgressInteractions(true);
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_hasSelection) {
        clearSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    if (m_cropActive) {
        cancelCrop();
    }
    const int oldW = m_layerStack.width();
    const int oldH = m_layerStack.height();

    m_layerStack.rotate90(clockwise);
    m_hasLastPaintedPoint = false;

    const int newW = m_layerStack.width();
    const int newH = m_layerStack.height();

    auto cmdType = clockwise ? golden::CanvasTransformCommand::Type::Rotate90CW
                             : golden::CanvasTransformCommand::Type::Rotate90CCW;
    if (m_baseBackgroundMask.size() == static_cast<size_t>(oldW) * static_cast<size_t>(oldH)) {
        std::vector<uint8_t> rotMask(static_cast<size_t>(newW) * static_cast<size_t>(newH), 0);
        for (int y = 0; y < oldH; ++y) {
            for (int x = 0; x < oldW; ++x) {
                const int nx = clockwise ? (oldH - 1 - y) : y;
                const int ny = clockwise ? x : (oldW - 1 - x);
                rotMask[static_cast<size_t>(ny) * static_cast<size_t>(newW) + static_cast<size_t>(nx)] =
                    m_baseBackgroundMask[static_cast<size_t>(y) * static_cast<size_t>(oldW) + static_cast<size_t>(x)];
            }
        }
        m_baseBackgroundMask = std::move(rotMask);
    } else {
        syncBaseBackgroundMaskFromLayer0Alpha();
    }
    pushLosslessTransform(cmdType);

    setWidth(newW);
    setHeight(newH);
    invalidateAllLayerThumbnails();
    markPixelsDirty();

    emit canvasWidthChanged();
    emit canvasHeightChanged();
    updateZoomLimits();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    setIsModified(true);
}

void GoldenCanvasItem::flipCanvas(bool horizontal) {
    finishInProgressInteractions(true);
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_hasSelection) {
        clearSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    if (m_cropActive) {
        cancelCrop();
    }
    const int w = m_layerStack.width();
    const int h = m_layerStack.height();

    m_layerStack.flip(horizontal);
    m_hasLastPaintedPoint = false;

    auto cmdType = horizontal ? golden::CanvasTransformCommand::Type::FlipHorizontal
                              : golden::CanvasTransformCommand::Type::FlipVertical;
    if (m_baseBackgroundMask.size() == static_cast<size_t>(w) * static_cast<size_t>(h)) {
        std::vector<uint8_t> flipMask(m_baseBackgroundMask.size(), 0);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                const int nx = horizontal ? (w - 1 - x) : x;
                const int ny = horizontal ? y : (h - 1 - y);
                flipMask[static_cast<size_t>(ny) * static_cast<size_t>(w) + static_cast<size_t>(nx)] =
                    m_baseBackgroundMask[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)];
            }
        }
        m_baseBackgroundMask = std::move(flipMask);
    } else {
        syncBaseBackgroundMaskFromLayer0Alpha();
    }
    pushLosslessTransform(cmdType);

    invalidateAllLayerThumbnails();
    markPixelsDirty();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    setIsModified(true);
}

bool GoldenCanvasItem::hasSelection() const {
    return m_hasSelection;
}

bool GoldenCanvasItem::hasFloatingSelection() const {
    return m_hasFloatingSelection;
}

QRect GoldenCanvasItem::selectionRect() const {
    return m_selectionRect;
}

qreal GoldenCanvasItem::selectionRotation() const {
    return m_selectionRotation;
}

bool GoldenCanvasItem::selectionFlipH() const {
    return m_selectionFlipH;
}

bool GoldenCanvasItem::selectionFlipV() const {
    return m_selectionFlipV;
}

bool GoldenCanvasItem::hasSelectionClip() const {
    return m_hasSelection && !m_hasFloatingSelection && m_selectionRect.isValid() && !m_selectionRect.isEmpty();
}

bool GoldenCanvasItem::isFloatingTransformed() const {
    return m_selectionRect.width() != m_floatingW ||
           m_selectionRect.height() != m_floatingH ||
           std::abs(m_selectionRotation) > 0.001 ||
           m_selectionFlipH ||
           m_selectionFlipV;
}

golden::Rect GoldenCanvasItem::floatingDestinationBounds() const {
    if (!m_hasFloatingSelection || m_floatingW <= 0 || m_floatingH <= 0) {
        return {0, 0, 0, 0};
    }
    if (!isFloatingTransformed()) {
        return {m_selectionRect.x(), m_selectionRect.y(), m_floatingW, m_floatingH};
    }
    const double dstW = static_cast<double>(std::max(1, m_selectionRect.width()));
    const double dstH = static_cast<double>(std::max(1, m_selectionRect.height()));
    const double halfW = dstW * 0.5;
    const double halfH = dstH * 0.5;
    const double cx = static_cast<double>(m_selectionRect.x()) + halfW;
    const double cy = static_cast<double>(m_selectionRect.y()) + halfH;
    const double rad = m_selectionRotation * 3.14159265358979323846 / 180.0;
    const double extX = std::abs(halfW * std::cos(rad)) + std::abs(halfH * std::sin(rad)) + 2.0;
    const double extY = std::abs(halfW * std::sin(rad)) + std::abs(halfH * std::cos(rad)) + 2.0;
    const int x0 = static_cast<int>(std::floor(cx - extX));
    const int y0 = static_cast<int>(std::floor(cy - extY));
    const int x1 = static_cast<int>(std::ceil(cx + extX));
    const int y1 = static_cast<int>(std::ceil(cy + extY));
    return {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
}

void GoldenCanvasItem::clipActiveStrokeToSelection(const std::vector<uint8_t>& beforePixels, const golden::Rect& dirty) {
    if (!hasSelectionClip() || beforePixels.empty()) {
        return;
    }
    auto& activeCanvas = m_layerStack.activeLayer().canvas();
    const golden::Rect selRect{
        m_selectionRect.x(), m_selectionRect.y(),
        m_selectionRect.width(), m_selectionRect.height()
    };
    golden::applySelectionClip(activeCanvas, beforePixels, selRect, m_selectionMask, dirty);

    const int cw = activeCanvas.width();
    const int ch = activeCanvas.height();
    const size_t totalPx = static_cast<size_t>(std::max(0, cw)) * static_cast<size_t>(std::max(0, ch));
    if (m_strokeTouchMask.size() == totalPx) {
        const golden::Rect area = dirty.isEmpty()
            ? golden::Rect{0, 0, cw, ch}
            : golden::intersectWithCanvas(dirty, cw, ch);
        const bool hasMask = !m_selectionMask.empty() &&
                             m_selectionMask.size() >= static_cast<size_t>(selRect.width) *
                                                       static_cast<size_t>(selRect.height);
        for (int y = area.y; y < area.y + area.height; ++y) {
            for (int x = area.x; x < area.x + area.width; ++x) {
                const size_t idx = static_cast<size_t>(y) * static_cast<size_t>(cw) + static_cast<size_t>(x);
                if (!m_strokeTouchMask[idx]) continue;
                bool inside = (x >= selRect.x && x < selRect.x + selRect.width &&
                               y >= selRect.y && y < selRect.y + selRect.height);
                if (inside && hasMask) {
                    const size_t mIdx = static_cast<size_t>(y - selRect.y) * static_cast<size_t>(selRect.width) +
                                        static_cast<size_t>(x - selRect.x);
                    inside = (m_selectionMask[mIdx] > 0);
                }
                if (!inside) {
                    m_strokeTouchMask[idx] = 0;
                }
            }
        }
    }
}

bool GoldenCanvasItem::renderFloatingSelectionCanvas(golden::Canvas& outCanvas) const {
    if (!m_hasFloatingSelection || m_floatingPixels.empty() || m_floatingW <= 0 || m_floatingH <= 0) {
        return false;
    }
    if (!isFloatingTransformed()) {
        outCanvas = golden::Canvas(m_floatingW, m_floatingH, {0, 0, 0, 0});
        golden::pasteBlock(outCanvas, 0, 0, m_floatingW, m_floatingH, m_floatingPixels, false);
        return true;
    }
    const golden::Rect dstBounds = floatingDestinationBounds();
    outCanvas = golden::Canvas(dstBounds.width, dstBounds.height, {0, 0, 0, 0});
    golden::stampTransformedBuffer(
        outCanvas,
        m_floatingPixels.data(),
        m_floatingW,
        m_floatingH,
        static_cast<float>(m_selectionRect.x() - dstBounds.x),
        static_cast<float>(m_selectionRect.y() - dstBounds.y),
        static_cast<float>(std::max(1, m_selectionRect.width())),
        static_cast<float>(std::max(1, m_selectionRect.height())),
        static_cast<float>(m_selectionRotation),
        m_selectionFlipH,
        m_selectionFlipV,
        1.0f);
    return true;
}

void GoldenCanvasItem::setSelection(int x, int y, int width, int height) {
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (width <= 0 || height <= 0) {
        clearSelection();
        return;
    }
    m_selectionRect = QRect(x, y, width, height);
    m_selectionMask.clear();
    m_lassoPolygon.clear();
    m_floatingOrigLassoNorm.clear();
    m_selectionRotation = 0.0;
    m_selectionFlipH = false;
    m_selectionFlipV = false;
    m_hasSelection = true;
    if (m_effectPreset != 0) {
        markPixelsDirty();
    }
    emit selectionChanged();
}

bool GoldenCanvasItem::setLassoSelection(const QVariantList& points) {
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    std::vector<golden::Point> poly;
    poly.reserve(static_cast<size_t>(points.size()));
    for (const QVariant& v : points) {
        const QPoint pt = v.toPoint();
        poly.push_back({pt.x(), pt.y()});
    }
    const auto lasso = golden::rasterizeLassoMask(poly, m_layerStack.width(), m_layerStack.height());
    if (lasso.isEmpty()) {
        clearSelection();
        return false;
    }
    m_selectionRect = QRect(lasso.bounds.x, lasso.bounds.y, lasso.bounds.width, lasso.bounds.height);
    m_selectionMask = lasso.mask;
    m_lassoPolygon = std::move(poly);
    m_floatingOrigLassoNorm.clear();
    m_selectionRotation = 0.0;
    m_selectionFlipH = false;
    m_selectionFlipV = false;
    m_hasSelection = true;
    if (m_effectPreset != 0) {
        markPixelsDirty();
    }
    emit selectionChanged();
    return true;
}

void GoldenCanvasItem::setSelectionTransformRect(int x, int y, int width, int height) {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    if (!m_hasFloatingSelection && !liftSelectionToFloating()) {
        return;
    }
    const QRect prev = m_selectionRect;
    const QRect next(x, y, std::max(1, width), std::max(1, height));
    if (prev == next) {
        return;
    }
    m_selectionMask.clear();
    if (!m_floatingOrigLassoNorm.empty()) {
        m_lassoPolygon.resize(m_floatingOrigLassoNorm.size());
        for (size_t i = 0; i < m_floatingOrigLassoNorm.size(); ++i) {
            m_lassoPolygon[i] = {
                next.x() + static_cast<int>(std::lround(m_floatingOrigLassoNorm[i].x() * next.width())),
                next.y() + static_cast<int>(std::lround(m_floatingOrigLassoNorm[i].y() * next.height()))
            };
        }
    } else if (!m_lassoPolygon.empty() && prev.width() > 0 && prev.height() > 0) {
        const double sx = static_cast<double>(next.width()) / static_cast<double>(prev.width());
        const double sy = static_cast<double>(next.height()) / static_cast<double>(prev.height());
        for (auto& pt : m_lassoPolygon) {
            pt.x = next.x() + static_cast<int>(std::lround((pt.x - prev.x()) * sx));
            pt.y = next.y() + static_cast<int>(std::lround((pt.y - prev.y()) * sy));
        }
    }
    m_selectionRect = next;
    m_isModified = true;
    markPixelsDirty();
    emit selectionChanged();
    emit isModifiedChanged();
}

void GoldenCanvasItem::setSelectionRotation(qreal degrees) {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    qreal norm = std::fmod(degrees, 360.0);
    if (norm > 180.0) norm -= 360.0;
    if (norm < -180.0) norm += 360.0;
    if (!m_hasFloatingSelection && std::abs(norm) > 0.001 && !liftSelectionToFloating()) {
        return;
    }
    if (!qFuzzyCompare(m_selectionRotation + 1.0, norm + 1.0)) {
        if (std::abs(norm) > 0.001) {
            m_selectionMask.clear();
        }
        m_selectionRotation = norm;
        m_isModified = true;
        markPixelsDirty();
        emit selectionChanged();
        emit isModifiedChanged();
    }
}

void GoldenCanvasItem::rotateSelection90(bool clockwise) {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    if (!m_hasFloatingSelection && !liftSelectionToFloating()) {
        return;
    }
    if (std::abs(m_selectionRotation) < 0.001 && !m_floatingPixels.empty() && m_floatingW > 0 && m_floatingH > 0) {
        if (m_selectionFlipH || m_selectionFlipV) {
            std::vector<uint8_t> baked(m_floatingPixels.size(), 0);
            for (int y = 0; y < m_floatingH; ++y) {
                const int sy = m_selectionFlipV ? (m_floatingH - 1 - y) : y;
                for (int x = 0; x < m_floatingW; ++x) {
                    const int sx = m_selectionFlipH ? (m_floatingW - 1 - x) : x;
                    const size_t sOff = (static_cast<size_t>(sy) * static_cast<size_t>(m_floatingW) + static_cast<size_t>(sx)) * 4ULL;
                    const size_t dOff = (static_cast<size_t>(y) * static_cast<size_t>(m_floatingW) + static_cast<size_t>(x)) * 4ULL;
                    std::memcpy(baked.data() + dOff, m_floatingPixels.data() + sOff, 4);
                }
            }
            m_floatingPixels = std::move(baked);
            m_selectionFlipH = false;
            m_selectionFlipV = false;
        }
        m_floatingPixels = golden::rotateBlock90(m_floatingPixels, m_floatingW, m_floatingH, clockwise);
        std::swap(m_floatingW, m_floatingH);
        const QPointF center = QRectF(m_selectionRect).center();
        const int newW = m_selectionRect.height();
        const int newH = m_selectionRect.width();
        m_selectionRect = QRect(
            static_cast<int>(std::lround(center.x() - newW * 0.5)),
            static_cast<int>(std::lround(center.y() - newH * 0.5)),
            std::max(1, newW),
            std::max(1, newH));
        m_selectionMask.clear();
        m_lassoPolygon.clear();
        m_floatingOrigLassoNorm.clear();
        m_isModified = true;
        markPixelsDirty();
        emit selectionChanged();
        emit isModifiedChanged();
    } else {
        setSelectionRotation(m_selectionRotation + (clockwise ? 90.0 : -90.0));
    }
}

void GoldenCanvasItem::flipSelection(bool horizontal) {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    if (!m_hasFloatingSelection && !liftSelectionToFloating()) {
        return;
    }
    m_selectionMask.clear();
    if (horizontal) {
        m_selectionFlipH = !m_selectionFlipH;
    } else {
        m_selectionFlipV = !m_selectionFlipV;
    }
    if (!m_floatingOrigLassoNorm.empty()) {
        m_lassoPolygon.resize(m_floatingOrigLassoNorm.size());
        for (size_t i = 0; i < m_floatingOrigLassoNorm.size(); ++i) {
            if (horizontal) {
                m_floatingOrigLassoNorm[i].setX(1.0 - m_floatingOrigLassoNorm[i].x());
            } else {
                m_floatingOrigLassoNorm[i].setY(1.0 - m_floatingOrigLassoNorm[i].y());
            }
            m_lassoPolygon[i] = {
                m_selectionRect.x() + static_cast<int>(std::lround(m_floatingOrigLassoNorm[i].x() * m_selectionRect.width())),
                m_selectionRect.y() + static_cast<int>(std::lround(m_floatingOrigLassoNorm[i].y() * m_selectionRect.height()))
            };
        }
    } else if (!m_lassoPolygon.empty()) {
        for (auto& pt : m_lassoPolygon) {
            if (horizontal) {
                pt.x = m_selectionRect.x() + m_selectionRect.width() - (pt.x - m_selectionRect.x());
            } else {
                pt.y = m_selectionRect.y() + m_selectionRect.height() - (pt.y - m_selectionRect.y());
            }
        }
    }
    m_isModified = true;
    markPixelsDirty();
    emit selectionChanged();
    emit isModifiedChanged();
}

void GoldenCanvasItem::selectAll() {
    setSelection(0, 0, m_layerStack.width(), m_layerStack.height());
}

void GoldenCanvasItem::discardFloatingSelection() {
    m_hasFloatingSelection = false;
    m_floatingFromLift = false;
    m_floatingBlend = true;
    m_floatingW = 0;
    m_floatingH = 0;
    m_floatingPixels.clear();
    m_floatingLiftOrigRect = QRect();
    m_floatingLiftOrigBlock.clear();
    m_floatingLiftPreMask.clear();
    m_selectionRotation = 0.0;
    m_selectionFlipH = false;
    m_selectionFlipV = false;
    m_floatingExpandedCanvas = false;
    m_floatingPreExpandW = 0;
    m_floatingPreExpandH = 0;
    m_floatingPreExpandLayers.clear();
    m_floatingPreExpandMask.clear();
    m_isMovingSelection = false;
    m_initialMoveLassoPolygon.clear();
    m_floatingOrigLassoNorm.clear();
}

bool GoldenCanvasItem::liftSelectionToFloating() {
    if (m_hasFloatingSelection) {
        return true;
    }
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return false;
    }
    const int activeIdx = m_layerStack.activeIndex();
    if (activeIdx < 0 || activeIdx >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }
    auto& layer = m_layerStack.layer(static_cast<size_t>(activeIdx));
    if (!layer.isVisible()) {
        return false;
    }

    const golden::Rect gRect{
        m_selectionRect.x(), m_selectionRect.y(),
        m_selectionRect.width(), m_selectionRect.height()
    };
    const golden::Rect clippedOrig = golden::intersectWithCanvas(
        gRect, m_layerStack.width(), m_layerStack.height());
    if (clippedOrig.isEmpty()) {
        return false;
    }

    m_floatingLiftOrigRect = QRect(clippedOrig.x, clippedOrig.y, clippedOrig.width, clippedOrig.height);
    m_floatingLiftOrigBlock = golden::extractBlock(layer.canvas(), clippedOrig);
    m_floatingLiftPreMask = (activeIdx == 0) ? m_baseBackgroundMask : std::vector<uint8_t>{};

    const golden::Color clearCol = (activeIdx == 0 && !m_canvasTransparent)
        ? golden::Color{255, 255, 255, 255}
        : golden::Color{0, 0, 0, 0};
    if (!m_selectionMask.empty()) {
        m_floatingPixels = golden::extractMaskedBlock(layer.canvas(), gRect, m_selectionMask);
        golden::clearMaskedBlock(layer.canvas(), gRect, m_selectionMask, clearCol);
    } else {
        m_floatingPixels = golden::extractBlock(layer.canvas(), gRect);
        golden::clearBlock(layer.canvas(), gRect, clearCol);
    }
    if (activeIdx == 0) {
        markClearedRectToBackgroundLayer0(gRect, m_selectionMask);
    }

    m_floatingW = m_selectionRect.width();
    m_floatingH = m_selectionRect.height();
    m_floatingBlend = true;
    m_floatingFromLift = true;
    m_selectionRotation = 0.0;
    m_selectionFlipH = false;
    m_selectionFlipV = false;
    m_floatingExpandedCanvas = false;
    m_floatingPreExpandLayers.clear();
    m_floatingOrigLassoNorm.clear();
    if (!m_lassoPolygon.empty() && m_selectionRect.width() > 0 && m_selectionRect.height() > 0) {
        m_floatingOrigLassoNorm.reserve(m_lassoPolygon.size());
        const qreal rw = static_cast<qreal>(m_selectionRect.width());
        const qreal rh = static_cast<qreal>(m_selectionRect.height());
        for (const auto& pt : m_lassoPolygon) {
            m_floatingOrigLassoNorm.emplace_back(
                static_cast<qreal>(pt.x - m_selectionRect.x()) / rw,
                static_cast<qreal>(pt.y - m_selectionRect.y()) / rh);
        }
    }
    m_floatingLayerIndex = activeIdx;
    m_hasFloatingSelection = true;

    m_layerStack.invalidate(clippedOrig);
    invalidateLayerThumbnail(activeIdx);
    markPixelsDirty();
    emit selectionChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    return true;
}

bool GoldenCanvasItem::commitFloatingSelection() {
    if (!m_hasFloatingSelection) {
        return false;
    }

    const int targetIdx = std::clamp(m_floatingLayerIndex, 0, std::max(0, static_cast<int>(m_layerStack.layerCount()) - 1));
    auto& layer = m_layerStack.layer(static_cast<size_t>(targetIdx));
    auto& activeCanvas = layer.canvas();
    const int cw = activeCanvas.width();
    const int ch = activeCanvas.height();

    const golden::Rect clippedDst = golden::intersectWithCanvas(floatingDestinationBounds(), cw, ch);
    const golden::Rect clippedOrig = m_floatingFromLift
        ? golden::intersectWithCanvas(
              {m_floatingLiftOrigRect.x(), m_floatingLiftOrigRect.y(),
               m_floatingLiftOrigRect.width(), m_floatingLiftOrigRect.height()},
              cw, ch)
        : golden::Rect{0, 0, 0, 0};

    const golden::Rect affected = clippedOrig.unite(clippedDst);

    std::vector<uint8_t> beforePatch;
    if (!m_floatingExpandedCanvas && !affected.isEmpty()) {
        beforePatch = golden::extractBlock(activeCanvas, affected);
        if (m_floatingFromLift && !clippedOrig.isEmpty() && !m_floatingLiftOrigBlock.empty()) {
            const int offX = clippedOrig.x - affected.x;
            const int offY = clippedOrig.y - affected.y;
            const size_t copyBytes = static_cast<size_t>(clippedOrig.width) * 4ULL;
            for (int row = 0; row < clippedOrig.height; ++row) {
                const size_t srcOff = static_cast<size_t>(row) * copyBytes;
                const size_t dstOff =
                    (static_cast<size_t>(offY + row) * static_cast<size_t>(affected.width) +
                     static_cast<size_t>(offX)) * 4ULL;
                std::memcpy(beforePatch.data() + dstOff, m_floatingLiftOrigBlock.data() + srcOff, copyBytes);
            }
        }
    }

    const auto beforeMask = (m_floatingFromLift && !m_floatingLiftPreMask.empty())
        ? m_floatingLiftPreMask
        : m_baseBackgroundMask;
    if (!m_floatingPixels.empty() && m_floatingW > 0 && m_floatingH > 0) {
        if (!isFloatingTransformed()) {
            golden::pasteBlock(activeCanvas, m_selectionRect.x(), m_selectionRect.y(),
                               m_floatingW, m_floatingH, m_floatingPixels, m_floatingBlend);
            if (targetIdx == 0) {
                markUserPaintedLayer0Rect(m_selectionRect.x(), m_selectionRect.y(),
                                          m_floatingW, m_floatingH, m_floatingPixels);
            }
        } else {
            const golden::Rect stamped = golden::stampTransformedBuffer(
                activeCanvas,
                m_floatingPixels.data(),
                m_floatingW,
                m_floatingH,
                static_cast<float>(m_selectionRect.x()),
                static_cast<float>(m_selectionRect.y()),
                static_cast<float>(std::max(1, m_selectionRect.width())),
                static_cast<float>(std::max(1, m_selectionRect.height())),
                static_cast<float>(m_selectionRotation),
                m_selectionFlipH,
                m_selectionFlipV,
                1.0f);
            if (targetIdx == 0 && !stamped.isEmpty()) {
                golden::Canvas scratch(stamped.width, stamped.height, {0, 0, 0, 0});
                golden::stampTransformedBuffer(
                    scratch,
                    m_floatingPixels.data(),
                    m_floatingW,
                    m_floatingH,
                    static_cast<float>(m_selectionRect.x() - stamped.x),
                    static_cast<float>(m_selectionRect.y() - stamped.y),
                    static_cast<float>(std::max(1, m_selectionRect.width())),
                    static_cast<float>(std::max(1, m_selectionRect.height())),
                    static_cast<float>(m_selectionRotation),
                    m_selectionFlipH,
                    m_selectionFlipV,
                    1.0f);
                markUserPaintedLayer0Rect(stamped.x, stamped.y, stamped.width, stamped.height, scratch.rawData());
            }
        }
    }

    bool pushedUndo = false;
    if (m_floatingExpandedCanvas) {
        std::vector<std::vector<uint8_t>> afterLayers(m_layerStack.layerCount());
        for (size_t i = 0; i < m_layerStack.layerCount(); ++i) {
            afterLayers[i] = m_layerStack.layer(i).canvas().rawData();
        }
        auto cmd = std::make_unique<golden::CanvasTransformCommand>(
            golden::CanvasTransformCommand::Type::Resize,
            m_floatingPreExpandW, m_floatingPreExpandH, std::move(m_floatingPreExpandLayers),
            cw, ch, std::move(afterLayers));
        pushWithMaskSnapshot(std::move(cmd), std::move(m_floatingPreExpandMask), m_baseBackgroundMask);
        pushedUndo = true;
    } else if (!affected.isEmpty()) {
        auto afterPatch = golden::extractBlock(activeCanvas, affected);
        const bool pixelsChanged = (beforePatch != afterPatch);
        const bool maskChanged = (targetIdx == 0 && beforeMask != m_baseBackgroundMask);
        if (pixelsChanged || maskChanged) {
            std::unique_ptr<golden::Command> inner;
            if (pixelsChanged) {
                inner = std::make_unique<golden::PaintStrokeCommand>(
                    affected, std::move(beforePatch), std::move(afterPatch), static_cast<size_t>(targetIdx));
            }
            pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
            pushedUndo = true;
        }
    }

    const bool wasExpanded = m_floatingExpandedCanvas;
    discardFloatingSelection();
    m_hasSelection = false;
    m_selectionRect = QRect();
    m_selectionMask.clear();
    m_lassoPolygon.clear();

    if (wasExpanded || affected.isEmpty()) {
        m_layerStack.invalidate();
        invalidateAllLayerThumbnails();
    } else {
        m_layerStack.invalidate(affected);
        invalidateLayerThumbnail(targetIdx);
    }
    markPixelsDirty();
    if (pushedUndo) {
        m_isModified = true;
    }
    emit selectionChanged();
    emitLayerChanges();
    return pushedUndo;
}

void GoldenCanvasItem::cancelFloatingSelection() {
    if (!m_hasFloatingSelection) {
        return;
    }

    const bool wasExpanded = m_floatingExpandedCanvas;
    const int targetIdx = std::clamp(m_floatingLayerIndex, 0, std::max(0, static_cast<int>(m_layerStack.layerCount()) - 1));

    if (wasExpanded) {
        m_layerStack.restoreDimensions(m_floatingPreExpandW, m_floatingPreExpandH, m_floatingPreExpandLayers);
        setBaseBackgroundMaskFromUndo(m_floatingPreExpandMask);
        setWidth(m_layerStack.width());
        setHeight(m_layerStack.height());
        invalidateAllLayerThumbnails();
    } else if (m_floatingFromLift && !m_floatingLiftOrigRect.isEmpty() && !m_floatingLiftOrigBlock.empty()) {
        golden::pasteBlock(
            m_layerStack.layer(static_cast<size_t>(targetIdx)).canvas(),
            m_floatingLiftOrigRect.x(), m_floatingLiftOrigRect.y(),
            m_floatingLiftOrigRect.width(), m_floatingLiftOrigRect.height(),
            m_floatingLiftOrigBlock, false);
        if (targetIdx == 0 && !m_floatingLiftPreMask.empty()) {
            setBaseBackgroundMaskFromUndo(m_floatingLiftPreMask);
        }
        m_layerStack.invalidate({m_floatingLiftOrigRect.x(), m_floatingLiftOrigRect.y(),
                                 m_floatingLiftOrigRect.width(), m_floatingLiftOrigRect.height()});
        invalidateLayerThumbnail(targetIdx);
    }

    discardFloatingSelection();
    m_hasSelection = false;
    m_selectionRect = QRect();
    m_selectionMask.clear();
    m_lassoPolygon.clear();

    markPixelsDirty();
    if (wasExpanded) {
        emit canvasWidthChanged();
        emit canvasHeightChanged();
        updateZoomLimits();
    }
    emit selectionChanged();
    emitLayerChanges();
}

void GoldenCanvasItem::clearSelection() {
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
        return;
    }
    if (m_hasSelection || !m_selectionMask.empty() || !m_lassoPolygon.empty()) {
        m_hasSelection = false;
        m_selectionRect = QRect();
        m_selectionMask.clear();
        m_lassoPolygon.clear();
        m_floatingOrigLassoNorm.clear();
        m_selectionRotation = 0.0;
        m_selectionFlipH = false;
        m_selectionFlipV = false;
        if (m_effectPreset != 0) {
            markPixelsDirty();
        }
        emit selectionChanged();
    }
}

void GoldenCanvasItem::copySelection() {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    if (m_hasFloatingSelection && !m_floatingPixels.empty() && m_floatingW > 0 && m_floatingH > 0) {
        if (isFloatingTransformed()) {
            golden::Canvas rendered(1, 1);
            if (renderFloatingSelectionCanvas(rendered)) {
                m_internalClipboard = rendered.rawData();
                m_clipboardW = rendered.width();
                m_clipboardH = rendered.height();
                m_clipboardMasked = true;
            }
        } else {
            m_internalClipboard = m_floatingPixels;
            m_clipboardW = m_floatingW;
            m_clipboardH = m_floatingH;
            m_clipboardMasked = m_floatingBlend;
        }
        if (auto* cb = QGuiApplication::clipboard()) {
            QImage img(m_internalClipboard.data(), m_clipboardW, m_clipboardH,
                       m_clipboardW * 4, QImage::Format_RGBA8888);
            cb->setImage(img.copy());
        }
        return;
    }

    const int activeIdx = m_layerStack.activeIndex();
    if (activeIdx < 0 || activeIdx >= static_cast<int>(m_layerStack.layerCount())) {
        return;
    }
    const auto& layer = m_layerStack.layer(static_cast<size_t>(activeIdx));
    if (!layer.isVisible()) {
        return;
    }

    const golden::Rect gRect{m_selectionRect.x(), m_selectionRect.y(),
                            m_selectionRect.width(), m_selectionRect.height()};
    if (!m_selectionMask.empty()) {
        m_internalClipboard = golden::extractMaskedBlock(layer.canvas(), gRect, m_selectionMask);
        m_clipboardMasked = true;
    } else {
        m_internalClipboard = golden::extractBlock(layer.canvas(), gRect);
        m_clipboardMasked = false;
    }
    m_clipboardW = m_selectionRect.width();
    m_clipboardH = m_selectionRect.height();

    if (auto* cb = QGuiApplication::clipboard()) {
        QImage img(m_internalClipboard.data(), m_clipboardW, m_clipboardH,
                   m_clipboardW * 4, QImage::Format_RGBA8888);
        cb->setImage(img.copy());
    }
}

void GoldenCanvasItem::cutSelection() {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    if (m_hasFloatingSelection) {
        copySelection();
        m_lastCutPos = m_selectionRect.topLeft();
        deleteSelection();
        return;
    }

    const int activeIdx = m_layerStack.activeIndex();
    if (activeIdx < 0 || activeIdx >= static_cast<int>(m_layerStack.layerCount())) {
        return;
    }
    auto& layer = m_layerStack.layer(static_cast<size_t>(activeIdx));
    if (!layer.isVisible()) {
        return;
    }

    copySelection();
    m_lastCutPos = m_selectionRect.topLeft();

    const golden::Rect gRect{m_selectionRect.x(), m_selectionRect.y(),
                            m_selectionRect.width(), m_selectionRect.height()};
    const golden::Rect clipped = golden::intersectWithCanvas(gRect, layer.canvas().width(), layer.canvas().height());
    if (!clipped.isEmpty()) {
        const auto beforeBlock = golden::extractBlock(layer.canvas(), clipped);
        const std::vector<uint8_t> beforeMask = (activeIdx == 0) ? m_baseBackgroundMask : std::vector<uint8_t>{};
        const golden::Color clearCol = (activeIdx == 0 && !m_canvasTransparent)
            ? golden::Color{255, 255, 255, 255}
            : golden::Color{0, 0, 0, 0};
        if (!m_selectionMask.empty()) {
            golden::clearMaskedBlock(layer.canvas(), gRect, m_selectionMask, clearCol);
        } else {
            golden::clearBlock(layer.canvas(), gRect, clearCol);
        }
        if (activeIdx == 0) {
            markClearedRectToBackgroundLayer0(gRect, m_selectionMask);
        }
        const auto afterBlock = golden::extractBlock(layer.canvas(), clipped);
        const bool pixelsChanged = (beforeBlock != afterBlock);
        const bool maskChanged = (activeIdx == 0 && beforeMask != m_baseBackgroundMask);
        if (pixelsChanged || maskChanged) {
            std::unique_ptr<golden::Command> inner;
            if (pixelsChanged) {
                inner = std::make_unique<golden::PaintStrokeCommand>(
                    clipped, beforeBlock, afterBlock, static_cast<size_t>(activeIdx));
            }
            pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
        }
        m_layerStack.invalidate(clipped);
        invalidateLayerThumbnail(activeIdx);
    }

    clearSelection();
    markPixelsDirty();
    m_isModified = true;
    emitLayerChanges();
}

bool GoldenCanvasItem::activateFloatingPaste(int imgW, int imgH, std::vector<uint8_t> pixels, bool blend,
                                             qreal workspaceWidth, qreal workspaceHeight, bool allowSelectionAnchor) {
    if (imgW <= 0 || imgH <= 0 || pixels.size() < static_cast<size_t>(imgW) * static_cast<size_t>(imgH) * 4ULL) {
        return false;
    }
    const int activeIdx = m_layerStack.activeIndex();
    if (activeIdx < 0 || activeIdx >= static_cast<int>(m_layerStack.layerCount())) {
        return false;
    }

    finishInProgressInteractions(true);
    if (m_cropActive) {
        cancelCrop();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }

    const bool hadNonFloatingSel = !m_hasFloatingSelection && m_hasSelection && m_selectionRect.isValid();
    const QPoint anchorPos = hadNonFloatingSel ? m_selectionRect.topLeft() : QPoint(-1, -1);

    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }

    const qreal effW = workspaceWidth > 0.0 ? workspaceWidth : (m_lastWorkspaceWidth > 0.0 ? m_lastWorkspaceWidth : 1280.0);
    const qreal effH = workspaceHeight > 0.0 ? workspaceHeight : (m_lastWorkspaceHeight > 0.0 ? m_lastWorkspaceHeight : 800.0);

    const int oldW = m_layerStack.width();
    const int oldH = m_layerStack.height();
    const bool expanded = (imgW > oldW || imgH > oldH);
    std::vector<std::vector<uint8_t>> preExpandLayers;
    std::vector<uint8_t> preExpandMask;

    if (expanded) {
        const int newW = std::max(oldW, imgW);
        const int newH = std::max(oldH, imgH);
        preExpandLayers.resize(m_layerStack.layerCount());
        for (size_t i = 0; i < m_layerStack.layerCount(); ++i) {
            preExpandLayers[i] = m_layerStack.layer(i).canvas().rawData();
        }
        preExpandMask = m_baseBackgroundMask;
        const golden::Color bg = m_canvasTransparent ? golden::Color{0, 0, 0, 0} : golden::Color{255, 255, 255, 255};
        if (!m_layerStack.resize(newW, newH, bg)) {
            if (!m_layerStack.lastError().empty()) {
                setLastError(QString::fromStdString(m_layerStack.lastError()));
            }
            return false;
        }
        if (m_baseBackgroundMask.size() == static_cast<size_t>(oldW) * static_cast<size_t>(oldH)) {
            std::vector<uint8_t> expandedMask(static_cast<size_t>(newW) * static_cast<size_t>(newH), 1);
            for (int row = 0; row < oldH; ++row) {
                std::memcpy(expandedMask.data() + static_cast<size_t>(row) * static_cast<size_t>(newW),
                            m_baseBackgroundMask.data() + static_cast<size_t>(row) * static_cast<size_t>(oldW),
                            static_cast<size_t>(oldW));
            }
            m_baseBackgroundMask = std::move(expandedMask);
        } else {
            syncBaseBackgroundMaskFromLayer0Alpha();
        }
        setWidth(newW);
        setHeight(newH);
        invalidateAllLayerThumbnails();
        emit canvasWidthChanged();
        emit canvasHeightChanged();
        updateZoomLimits();
        fitToWindow(effW, effH);
    }

    auto& layer = m_layerStack.layer(static_cast<size_t>(activeIdx));
    if (!layer.isVisible()) {
        layer.setVisible(true);
        m_layerStack.invalidate();
        emit activeLayerChanged();
        emit layersChanged();
    }

    int dstX = 0;
    int dstY = 0;
    if (expanded) {
        dstX = std::max(0, (m_layerStack.width() - imgW) / 2);
        dstY = std::max(0, (m_layerStack.height() - imgH) / 2);
    } else if (allowSelectionAnchor && hadNonFloatingSel) {
        dstX = anchorPos.x();
        dstY = anchorPos.y();
    } else if (allowSelectionAnchor && m_lastCutPos.x() >= 0 && m_lastCutPos.y() >= 0) {
        dstX = m_lastCutPos.x();
        dstY = m_lastCutPos.y();
        m_lastCutPos = QPoint(-1, -1);
    } else {
        const int centerX = static_cast<int>(std::round((-m_panX + effW / 2.0) / m_zoom));
        const int centerY = static_cast<int>(std::round((-m_panY + effH / 2.0) / m_zoom));
        dstX = std::clamp(centerX - imgW / 2, 0, std::max(0, m_layerStack.width() - imgW));
        dstY = std::clamp(centerY - imgH / 2, 0, std::max(0, m_layerStack.height() - imgH));
    }

    m_floatingPixels = std::move(pixels);
    m_floatingW = imgW;
    m_floatingH = imgH;
    m_floatingBlend = blend;
    m_floatingFromLift = false;
    m_floatingLayerIndex = activeIdx;
    m_floatingExpandedCanvas = expanded;
    m_floatingPreExpandW = expanded ? oldW : 0;
    m_floatingPreExpandH = expanded ? oldH : 0;
    m_floatingPreExpandLayers = std::move(preExpandLayers);
    m_floatingPreExpandMask = std::move(preExpandMask);
    m_hasFloatingSelection = true;

    m_selectionRect = QRect(dstX, dstY, imgW, imgH);
    m_selectionMask.clear();
    m_lassoPolygon.clear();
    m_floatingOrigLassoNorm.clear();
    m_hasSelection = true;

    if (m_tool != SelectTool) {
        m_tool = SelectTool;
        emit currentToolChanged();
        emit toolChanged();
    }

    m_isModified = true;
    markPixelsDirty();
    emit selectionChanged();
    emitLayerChanges();
    return true;
}

void GoldenCanvasItem::pasteSelection(qreal workspaceWidth, qreal workspaceHeight) {
    auto* cb = QGuiApplication::clipboard();
    const QMimeData* mime = cb ? cb->mimeData() : nullptr;
    const bool hasCbImage = cb && !cb->image().isNull();

    QString localImagePath;
    if (mime) {
        if (mime->hasUrls() && !mime->urls().isEmpty() && mime->urls().first().isLocalFile()) {
            localImagePath = mime->urls().first().toLocalFile();
        } else if (mime->hasText()) {
            QString t = mime->text().trimmed();
            if (t.startsWith(QStringLiteral("file://"))) {
                localImagePath = QUrl(t).toLocalFile();
            } else if (QFileInfo::exists(t)) {
                localImagePath = t;
            }
        }
    }

    if (!localImagePath.isEmpty() && QFileInfo::exists(localImagePath)) {
        if (QImageReader::allocationLimit() > 0 && QImageReader::allocationLimit() < 512) {
            QImageReader::setAllocationLimit(512);
        }
        QImageReader reader(localImagePath);
        reader.setAutoTransform(true);
        QImage fileImg = reader.read();
        if (fileImg.isNull()) {
            fileImg.load(localImagePath);
        }
        if (!fileImg.isNull()) {
            const QImage conv = fileImg.convertToFormat(QImage::Format_RGBA8888);
            if (!conv.isNull()) {
                const int imgW = conv.width();
                const int imgH = conv.height();
                std::vector<uint8_t> blockPixels(static_cast<size_t>(imgW) * static_cast<size_t>(imgH) * 4ULL);
                const size_t rowBytes = static_cast<size_t>(imgW) * 4ULL;
                for (int r = 0; r < imgH; ++r) {
                    std::memcpy(blockPixels.data() + static_cast<size_t>(r) * rowBytes, conv.constScanLine(r), rowBytes);
                }
                activateFloatingPaste(imgW, imgH, std::move(blockPixels), true, workspaceWidth, workspaceHeight, false);
                return;
            }
        }
    }

    const bool hasCbText = mime && mime->hasText() && !mime->hasImage() && !hasCbImage;

    if (hasCbText) {
        if (isActiveLayerHidden()) {
            emit hiddenLayerActionBlocked();
            return;
        }
        finishInProgressInteractions(true);
        if (m_cropActive) {
            cancelCrop();
        }
        if (m_hasFloatingSelection) {
            commitFloatingSelection();
        }
        if (m_textBoxActive) {
            setTextContent(m_textContent + mime->text());
        } else {
            const qreal effW = workspaceWidth > 0.0 ? workspaceWidth : (m_lastWorkspaceWidth > 0.0 ? m_lastWorkspaceWidth : 1280.0);
            const qreal effH = workspaceHeight > 0.0 ? workspaceHeight : (m_lastWorkspaceHeight > 0.0 ? m_lastWorkspaceHeight : 800.0);
            const int centerX = static_cast<int>(std::round((-m_panX + effW / 2.0) / m_zoom));
            const int centerY = static_cast<int>(std::round((-m_panY + effH / 2.0) / m_zoom));
            const int boxX = std::clamp(centerX - 100, 0, std::max(0, m_layerStack.width() - 200));
            const int boxY = std::clamp(centerY - 50, 0, std::max(0, m_layerStack.height() - 100));
            if (beginTextBox(boxX, boxY)) {
                if (m_tool != TextTool) {
                    m_tool = TextTool;
                    emit currentToolChanged();
                    emit toolChanged();
                }
                setTextContent(mime->text());
                emit textBoxChanged();
                update();
            }
        }
        return;
    }

    std::vector<uint8_t> pastePixels;
    int pasteW = 0;
    int pasteH = 0;
    bool useBlend = true;

    if (hasCbImage) {
        const QImage cbImg = cb->image();
        const QImage conv = cbImg.convertToFormat(QImage::Format_RGBA8888);
        if (!conv.isNull()) {
            pasteW = conv.width();
            pasteH = conv.height();
            pastePixels.resize(static_cast<size_t>(pasteW) * static_cast<size_t>(pasteH) * 4ULL);
            const size_t rowBytes = static_cast<size_t>(pasteW) * 4ULL;
            for (int r = 0; r < pasteH; ++r) {
                std::memcpy(pastePixels.data() + static_cast<size_t>(r) * rowBytes, conv.constScanLine(r), rowBytes);
            }
            useBlend = true;
        }
    }

    if (pastePixels.empty()) {
        if (m_internalClipboard.empty() || m_clipboardW <= 0 || m_clipboardH <= 0) {
            return;
        }
        pastePixels = m_internalClipboard;
        pasteW = m_clipboardW;
        pasteH = m_clipboardH;
        useBlend = true;
    }

    activateFloatingPaste(pasteW, pasteH, std::move(pastePixels), useBlend, workspaceWidth, workspaceHeight, true);
}

bool GoldenCanvasItem::insertImageAsSelection(const QString& filePath, qreal workspaceWidth, qreal workspaceHeight) {
    QString cleanPath = filePath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }
    if (cleanPath.endsWith(QStringLiteral(".svg"), Qt::CaseInsensitive)) {
        golden::Canvas svgCanvas(1, 1);
        if (!loadStickerOrExternalCanvas(cleanPath, svgCanvas)) {
            setLastError(QStringLiteral("Failed to load the selected image"));
            return false;
        }
        return activateFloatingPaste(svgCanvas.width(), svgCanvas.height(),
                                     svgCanvas.rawData(), true, workspaceWidth, workspaceHeight, false);
    }
    if (QImageReader::allocationLimit() > 0 && QImageReader::allocationLimit() < 512) {
        QImageReader::setAllocationLimit(512);
    }
    QImageReader reader(cleanPath);
    reader.setAutoTransform(true);
    QImage img = reader.read();
    if (img.isNull()) {
        img.load(cleanPath);
    }
    if (img.isNull()) {
        setLastError(QStringLiteral("Failed to load the selected image"));
        return false;
    }
    const QImage conv = img.convertToFormat(QImage::Format_RGBA8888);
    if (conv.isNull()) {
        setLastError(QStringLiteral("Failed to convert image to RGBA"));
        return false;
    }
    const int imgW = conv.width();
    const int imgH = conv.height();
    std::vector<uint8_t> blockPixels(static_cast<size_t>(imgW) * static_cast<size_t>(imgH) * 4ULL);
    const size_t rowBytes = static_cast<size_t>(imgW) * 4ULL;
    for (int r = 0; r < imgH; ++r) {
        std::memcpy(blockPixels.data() + static_cast<size_t>(r) * rowBytes, conv.constScanLine(r), rowBytes);
    }
    return activateFloatingPaste(imgW, imgH, std::move(blockPixels), true, workspaceWidth, workspaceHeight, false);
}

void GoldenCanvasItem::deleteSelection() {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return;
    }
    if (m_hasFloatingSelection) {
        if (m_floatingFromLift && !m_floatingLiftOrigRect.isEmpty() && !m_floatingLiftOrigBlock.empty()) {
            const int targetIdx = std::clamp(m_floatingLayerIndex, 0, std::max(0, static_cast<int>(m_layerStack.layerCount()) - 1));
            auto& activeCanvas = m_layerStack.layer(static_cast<size_t>(targetIdx)).canvas();
            const golden::Rect origRect{
                m_floatingLiftOrigRect.x(), m_floatingLiftOrigRect.y(),
                m_floatingLiftOrigRect.width(), m_floatingLiftOrigRect.height()
            };
            const auto afterBlock = golden::extractBlock(activeCanvas, origRect);
            const auto beforeMask = (targetIdx == 0 && !m_floatingLiftPreMask.empty())
                ? m_floatingLiftPreMask : m_baseBackgroundMask;
            const bool pixelsChanged = (m_floatingLiftOrigBlock != afterBlock);
            const bool maskChanged = (targetIdx == 0 && beforeMask != m_baseBackgroundMask);
            if (pixelsChanged || maskChanged) {
                std::unique_ptr<golden::Command> inner;
                if (pixelsChanged) {
                    inner = std::make_unique<golden::PaintStrokeCommand>(
                        origRect, m_floatingLiftOrigBlock, afterBlock, static_cast<size_t>(targetIdx));
                }
                pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
            }
            m_layerStack.invalidate(origRect);
            invalidateLayerThumbnail(targetIdx);
        } else if (m_floatingExpandedCanvas) {
            cancelFloatingSelection();
            return;
        }
        discardFloatingSelection();
        m_hasSelection = false;
        m_selectionRect = QRect();
        m_selectionMask.clear();
        m_lassoPolygon.clear();
        markPixelsDirty();
        m_isModified = true;
        emit selectionChanged();
        emitLayerChanges();
        return;
    }

    const int activeIdx = m_layerStack.activeIndex();
    if (activeIdx < 0 || activeIdx >= static_cast<int>(m_layerStack.layerCount())) {
        return;
    }
    auto& layer = m_layerStack.layer(static_cast<size_t>(activeIdx));
    if (!layer.isVisible()) {
        return;
    }

    const golden::Rect gRect{m_selectionRect.x(), m_selectionRect.y(),
                            m_selectionRect.width(), m_selectionRect.height()};
    const golden::Rect clipped = golden::intersectWithCanvas(gRect, layer.canvas().width(), layer.canvas().height());
    if (!clipped.isEmpty()) {
        const auto beforeBlock = golden::extractBlock(layer.canvas(), clipped);
        const std::vector<uint8_t> beforeMask = (activeIdx == 0) ? m_baseBackgroundMask : std::vector<uint8_t>{};
        const golden::Color clearCol = (activeIdx == 0 && !m_canvasTransparent)
            ? golden::Color{255, 255, 255, 255}
            : golden::Color{0, 0, 0, 0};
        if (!m_selectionMask.empty()) {
            golden::clearMaskedBlock(layer.canvas(), gRect, m_selectionMask, clearCol);
        } else {
            golden::clearBlock(layer.canvas(), gRect, clearCol);
        }
        if (activeIdx == 0) {
            markClearedRectToBackgroundLayer0(gRect, m_selectionMask);
        }
        const auto afterBlock = golden::extractBlock(layer.canvas(), clipped);
        const bool pixelsChanged = (beforeBlock != afterBlock);
        const bool maskChanged = (activeIdx == 0 && beforeMask != m_baseBackgroundMask);
        if (pixelsChanged || maskChanged) {
            std::unique_ptr<golden::Command> inner;
            if (pixelsChanged) {
                inner = std::make_unique<golden::PaintStrokeCommand>(
                    clipped, beforeBlock, afterBlock, static_cast<size_t>(activeIdx));
            }
            pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
        }
        m_layerStack.invalidate(clipped);
        invalidateLayerThumbnail(activeIdx);
    }

    clearSelection();
    markPixelsDirty();
    m_isModified = true;
    emitLayerChanges();
}

void GoldenCanvasItem::moveSelection(int dx, int dy) {
    if (!m_hasSelection || m_selectionRect.isEmpty() || (dx == 0 && dy == 0)) {
        return;
    }
    if (!m_hasFloatingSelection && !liftSelectionToFloating()) {
        return;
    }

    m_selectionRect.translate(dx, dy);
    for (auto& pt : m_lassoPolygon) {
        pt.x += dx;
        pt.y += dy;
    }

    m_isModified = true;
    markPixelsDirty();
    emit selectionChanged();
    emit isModifiedChanged();
}

void GoldenCanvasItem::undo() {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        cancelFloatingSelection();
        return;
    }
    if (m_undoStack.canUndo()) {
        const int prevW = m_layerStack.width();
        const int prevH = m_layerStack.height();
        m_undoStack.undo();
        if (m_layerStack.width() != prevW || m_layerStack.height() != prevH) {
            const int curW = m_layerStack.width();
            const int curH = m_layerStack.height();
            if (m_cropActive) {
                cancelCrop();
            }
            if (m_hasSelection) {
                clearSelection();
            }
            m_hasLastPaintedPoint = false;
            setWidth(curW);
            setHeight(curH);
            if (m_baseBackgroundMask.size() != static_cast<size_t>(curW) * static_cast<size_t>(curH)) {
                syncBaseBackgroundMaskFromLayer0Alpha();
            }
            emit canvasWidthChanged();
            emit canvasHeightChanged();
            updateZoomLimits();
        }
        m_isModified = true;
        invalidateAllLayerThumbnails();
        markPixelsDirty();
        emitLayerChanges();
    }
}

void GoldenCanvasItem::redo() {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        return;
    }
    if (m_undoStack.canRedo()) {
        const int prevW = m_layerStack.width();
        const int prevH = m_layerStack.height();
        m_undoStack.redo();
        if (m_layerStack.width() != prevW || m_layerStack.height() != prevH) {
            const int curW = m_layerStack.width();
            const int curH = m_layerStack.height();
            if (m_cropActive) {
                cancelCrop();
            }
            if (m_hasSelection) {
                clearSelection();
            }
            m_hasLastPaintedPoint = false;
            setWidth(curW);
            setHeight(curH);
            if (m_baseBackgroundMask.size() != static_cast<size_t>(curW) * static_cast<size_t>(curH)) {
                syncBaseBackgroundMaskFromLayer0Alpha();
            }
            emit canvasWidthChanged();
            emit canvasHeightChanged();
            updateZoomLimits();
        }
        m_isModified = true;
        invalidateAllLayerThumbnails();
        markPixelsDirty();
        emitLayerChanges();
    }
}

void GoldenCanvasItem::goToHistoryIndex(int index) {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    const int total = historyCount();
    const int target = std::clamp(index, 0, total);
    const int current = historyIndex();
    const int diff = target - current;

    if (diff < 0) {
        for (int i = 0; i < -diff; ++i) {
            if (!m_undoStack.canUndo()) break;
            const int prevW = m_layerStack.width();
            const int prevH = m_layerStack.height();
            m_undoStack.undo();
            if (m_layerStack.width() != prevW || m_layerStack.height() != prevH) {
                const int curW = m_layerStack.width();
                const int curH = m_layerStack.height();
                if (m_cropActive) {
                    cancelCrop();
                }
                if (m_hasSelection) {
                    clearSelection();
                }
                m_hasLastPaintedPoint = false;
                setWidth(curW);
                setHeight(curH);
                if (m_baseBackgroundMask.size() != static_cast<size_t>(curW) * static_cast<size_t>(curH)) {
                    syncBaseBackgroundMaskFromLayer0Alpha();
                }
                emit canvasWidthChanged();
                emit canvasHeightChanged();
                updateZoomLimits();
            }
        }
    } else if (diff > 0) {
        for (int i = 0; i < diff; ++i) {
            if (!m_undoStack.canRedo()) break;
            const int prevW = m_layerStack.width();
            const int prevH = m_layerStack.height();
            m_undoStack.redo();
            if (m_layerStack.width() != prevW || m_layerStack.height() != prevH) {
                const int curW = m_layerStack.width();
                const int curH = m_layerStack.height();
                if (m_cropActive) {
                    cancelCrop();
                }
                if (m_hasSelection) {
                    clearSelection();
                }
                m_hasLastPaintedPoint = false;
                setWidth(curW);
                setHeight(curH);
                if (m_baseBackgroundMask.size() != static_cast<size_t>(curW) * static_cast<size_t>(curH)) {
                    syncBaseBackgroundMaskFromLayer0Alpha();
                }
                emit canvasWidthChanged();
                emit canvasHeightChanged();
                updateZoomLimits();
            }
        }
    }

    if (diff != 0) {
        m_isModified = true;
        invalidateAllLayerThumbnails();
        markPixelsDirty();
        emitLayerChanges();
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
    QString cleanPath = filePath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }

    QString err;
    if (cleanPath.endsWith(QStringLiteral(".ora"), Qt::CaseInsensitive)) {
        golden::LayerStack loadedStack(1, 1);
        if (!golden_app::loadLayerStackFromOra(loadedStack, cleanPath, &err)) {
            if (!QFileInfo::exists(cleanPath)) {
                removeRecentFile(cleanPath);
            }
            setLastError(err.isEmpty() ? QStringLiteral("Could not open the OpenRaster project") : err);
            return false;
        }
        m_layerStack = std::move(loadedStack);
        m_layerStack.invalidate();
    } else {
        golden::Canvas loadedCanvas(1, 1);
        if (!golden_app::loadCanvasFromImage(loadedCanvas, cleanPath, &err)) {
            if (!QFileInfo::exists(cleanPath)) {
                removeRecentFile(cleanPath);
            }
            setLastError(err.isEmpty() ? QStringLiteral("Could not open the image") : err);
            return false;
        }
        m_layerStack = golden::LayerStack(loadedCanvas.width(), loadedCanvas.height(), {0, 0, 0, 0});
        m_layerStack.layer(0).canvas().restore(loadedCanvas.width(), loadedCanvas.height(), loadedCanvas.rawData());
        m_layerStack.invalidate();
    }

    clearError();
    finishInProgressInteractions(false);
    m_eyeDropperReturnTool = -1;
    m_opacityDragActive = false;
    m_opacityDragLayerIndex = -1;
    discardFloatingSelection();
    cancelTextBox();
    cancelActiveShape();
    cancelActiveSticker();
    m_activeStickerCanvas = golden::Canvas(1, 1);
    resetEffectPreview();
    cancelCrop();
    clearSelection();
    m_lastCutPos = QPoint(-1, -1);
    m_hasLastPaintedPoint = false;
    m_undoStack.clear();

    const bool showChanged = !m_showCanvas;
    m_showCanvas = true;
    syncBaseBackgroundMaskFromLayer0Alpha();
    const bool hasAlphaInBase = std::any_of(m_baseBackgroundMask.begin(), m_baseBackgroundMask.end(),
                                            [](uint8_t v) { return v != 0; });
    const bool transparentChanged = (m_canvasTransparent != hasAlphaInBase);
    m_canvasTransparent = hasAlphaInBase;

    setWidth(m_layerStack.width());
    setHeight(m_layerStack.height());
    m_currentFilePath = cleanPath;
    m_isModified = false;

    m_layerStack.invalidate();
    invalidateAllLayerThumbnails();
    markPixelsDirty();
    updateDisplayImage();
    if (showChanged) {
        emit showCanvasChanged();
    }
    if (transparentChanged) {
        emit canvasTransparentChanged();
    }
    emit currentFilePathChanged();
    emit isModifiedChanged();
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    updateZoomLimits();
    emit canUndoChanged();
    emit canRedoChanged();
    emitLayerChanges();

    fitToWindow(m_lastWorkspaceWidth > 0 ? m_lastWorkspaceWidth : 1280.0,
                m_lastWorkspaceHeight > 0 ? m_lastWorkspaceHeight : 800.0);

    const QString recPath = recoveryFilePath();
    const bool isRecoveryFile = !recPath.isEmpty() &&
        QFileInfo(cleanPath).canonicalFilePath() == QFileInfo(recPath).canonicalFilePath();
    if (!isRecoveryFile) {
        addRecentFile(cleanPath);
        if (m_recoveryOwned && !m_hasRecoverySession) {
            discardRecoverySession();
        }
    }

    return true;
}

bool GoldenCanvasItem::saveFile(const QString& filePath) {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    QString target = urlToLocalPath(filePath.isEmpty() ? m_currentFilePath : filePath);
    if (target.isEmpty()) {
        setLastError(QStringLiteral("Empty save path"));
        return false;
    }

    QString err;
    const bool isOra = target.endsWith(QStringLiteral(".ora"), Qt::CaseInsensitive);

    if (isOra) {
        if (!golden_app::saveLayerStackToOra(m_layerStack, target, &err)) {
            setLastError(err.isEmpty() ? QStringLiteral("Error saving OpenRaster file") : err);
            return false;
        }
        clearError();
        m_currentFilePath = target;
        m_isModified = false;
        addRecentFile(target);
        if (m_recoveryOwned && !m_hasRecoverySession) {
            discardRecoverySession();
        }
        emit currentFilePathChanged();
        emit isModifiedChanged();
        return true;
    }

    const auto fmt = golden_app::detectFormat(target);
    if (fmt == golden_app::ImageFormat::Unknown || fmt == golden_app::ImageFormat::Ora) {
        setLastError(QStringLiteral("Unknown file format"));
        return false;
    }
    golden_app::ExportOptions saveOpts;
    saveOpts.format = fmt;
    saveOpts.quality = 90;
    saveOpts.preserveTransparency = m_canvasTransparent &&
        fmt != golden_app::ImageFormat::Jpeg &&
        fmt != golden_app::ImageFormat::Bmp;
    saveOpts.backgroundColor = {255, 255, 255, 255};
    if (!golden_app::exportCanvasToImage(m_layerStack.composite(), target, saveOpts, &err)) {
        setLastError(err.isEmpty() ? QStringLiteral("Error saving image") : err);
        return false;
    }

    clearError();
    addRecentFile(target);
    if (m_layerStack.layerCount() <= 1) {
        m_currentFilePath = target;
        m_isModified = false;
        if (m_recoveryOwned && !m_hasRecoverySession) {
            discardRecoverySession();
        }
        emit currentFilePathChanged();
        emit isModifiedChanged();
    }

    return true;
}

void GoldenCanvasItem::newDocument(int width, int height) {
    const bool useDefaults = (width <= 0 || height <= 0);
    if (useDefaults) {
        width = std::clamp(m_defaultCanvasWidth, 16, 8192);
        height = std::clamp(m_defaultCanvasHeight, 16, 8192);
    }
    const bool nextTransparent = useDefaults ? m_defaultCanvasTransparent : false;

    clearError();
    finishInProgressInteractions(false);
    m_eyeDropperReturnTool = -1;
    m_opacityDragActive = false;
    m_opacityDragLayerIndex = -1;
    discardFloatingSelection();
    cancelTextBox();
    cancelActiveShape();
    cancelActiveSticker();
    m_activeStickerCanvas = golden::Canvas(1, 1);
    resetEffectPreview();
    cancelCrop();
    clearSelection();
    m_lastCutPos = QPoint(-1, -1);
    m_hasLastPaintedPoint = false;
    const bool showChanged = !m_showCanvas;
    const bool transparentChanged = (m_canvasTransparent != nextTransparent);
    m_showCanvas = true;
    m_canvasTransparent = nextTransparent;
    const golden::Color bg = nextTransparent ? golden::Color{0, 0, 0, 0} : golden::Color{255, 255, 255, 255};
    m_layerStack = golden::LayerStack(width, height, bg);
    resetBaseBackgroundMask(1);
    m_undoStack.clear();

    setWidth(m_layerStack.width());
    setHeight(m_layerStack.height());
    m_currentFilePath.clear();
    m_isModified = false;
    if (m_recoveryOwned && !m_hasRecoverySession) {
        discardRecoverySession();
    }

    invalidateAllLayerThumbnails();
    markPixelsDirty();
    if (showChanged) {
        emit showCanvasChanged();
    }
    if (transparentChanged) {
        emit canvasTransparentChanged();
    }
    emit currentFilePathChanged();
    emit isModifiedChanged();
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    updateZoomLimits();
    emit canUndoChanged();
    emit canRedoChanged();
    emitLayerChanges();
    resetView(m_lastWorkspaceWidth > 0 ? m_lastWorkspaceWidth : 1280.0,
              m_lastWorkspaceHeight > 0 ? m_lastWorkspaceHeight : 800.0);
}

static std::shared_ptr<FileDialogProvider> s_fileDialogProvider = nullptr;

void GoldenCanvasItem::setFileDialogProvider(std::shared_ptr<FileDialogProvider> provider) {
    s_fileDialogProvider = std::move(provider);
}

std::shared_ptr<FileDialogProvider> GoldenCanvasItem::fileDialogProvider() {
    return s_fileDialogProvider;
}

QString GoldenCanvasItem::getOpenFileNameNative(const QString& title, const QString& filter) {
    const QString effectiveFilter = filter.isEmpty()
        ? QStringLiteral("Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Imagens BMP (*.bmp);;Imagens WebP (*.webp);;Imagens TIFF (*.tiff *.tif);;Todos os ficheiros (*)")
        : filter;
    if (s_fileDialogProvider) {
        return s_fileDialogProvider->getOpenFileName(title, effectiveFilter);
    }
    DefaultFileDialogProvider defaultProv;
    return defaultProv.getOpenFileName(title, effectiveFilter);
}

QString GoldenCanvasItem::getSaveFileNameNative(const QString& title, const QString& defaultName, const QString& filter) {
    if (s_fileDialogProvider) {
        return s_fileDialogProvider->getSaveFileName(title, defaultName, filter);
    }
    DefaultFileDialogProvider defaultProv;
    return defaultProv.getSaveFileName(title, defaultName, filter);
}

golden::Canvas GoldenCanvasItem::compositeWithActiveOverlays() const {
    const golden::Canvas& base = m_layerStack.composite();
    golden::Canvas preview = base;
    if (preview.width() <= 0 || preview.height() <= 0 || isActiveLayerHidden()) {
        return preview;
    }
    if (m_hasFloatingSelection && !m_floatingPixels.empty() && m_floatingW > 0 && m_floatingH > 0) {
        if (!isFloatingTransformed()) {
            golden::pasteBlock(preview, m_selectionRect.x(), m_selectionRect.y(),
                               m_floatingW, m_floatingH, m_floatingPixels, m_floatingBlend);
        } else {
            golden::stampTransformedBuffer(
                preview, m_floatingPixels.data(), m_floatingW, m_floatingH,
                static_cast<float>(m_selectionRect.x()), static_cast<float>(m_selectionRect.y()),
                static_cast<float>(std::max(1, m_selectionRect.width())),
                static_cast<float>(std::max(1, m_selectionRect.height())),
                static_cast<float>(m_selectionRotation), m_selectionFlipH, m_selectionFlipV, 1.0f);
        }
    }
    if (m_shapeBoxActive && m_shapeBoxRect.isValid()) {
        golden::stampShape(preview, currentShapeParams());
    }
    if (m_stickerBoxActive && m_stickerBoxRect.isValid() && m_stickerOpacity > 0) {
        golden::stampTransformedBuffer(
            preview, m_activeStickerCanvas.rawData().data(),
            m_activeStickerCanvas.width(), m_activeStickerCanvas.height(),
            static_cast<float>(m_stickerBoxRect.x()), static_cast<float>(m_stickerBoxRect.y()),
            static_cast<float>(std::max(1, m_stickerBoxRect.width())),
            static_cast<float>(std::max(1, m_stickerBoxRect.height())),
            static_cast<float>(m_stickerRotation), m_stickerFlipH, m_stickerFlipV,
            static_cast<float>(m_stickerOpacity) / 100.0f);
    }
    if (m_textBoxActive && m_textBoxRect.isValid() && (!m_textContent.isEmpty() || m_textOpaqueBackground)) {
        std::vector<uint8_t> rgba;
        int boxW = 0;
        int boxH = 0;
        if (renderActiveTextBoxRgba(rgba, boxW, boxH)) {
            if (std::abs(m_textRotation) <= 1e-4) {
                golden::pasteBlock(preview, m_textBoxRect.x(), m_textBoxRect.y(), boxW, boxH, rgba, true);
            } else {
                golden::stampTransformedBuffer(
                    preview, rgba.data(), boxW, boxH,
                    static_cast<float>(m_textBoxRect.x()), static_cast<float>(m_textBoxRect.y()),
                    static_cast<float>(boxW), static_cast<float>(boxH),
                    static_cast<float>(m_textRotation), false, false, 1.0f);
            }
        }
    }
    return preview;
}

QVariantMap GoldenCanvasItem::prepareExportPreview(int formatIndex, int quality, int targetWidth, int targetHeight,
                                                   bool preserveTransparency, const QColor& bgColor) const {
    QVariantMap out;
    const auto formats = QImageWriter::supportedImageFormats();
    out[QStringLiteral("webpSupported")] = formats.contains("webp");
    out[QStringLiteral("tiffSupported")] = formats.contains("tiff");

    const golden::Canvas comp = compositeWithActiveOverlays();
    if (comp.width() <= 0 || comp.height() <= 0) {
        out[QStringLiteral("previewUrl")] = QString();
        out[QStringLiteral("estimatedBytes")] = static_cast<qint64>(0);
        return out;
    }

    golden_app::ExportOptions opts;
    opts.format = exportFormatFromIndex(formatIndex);
    opts.quality = std::clamp(quality, 1, 100);
    opts.width = std::clamp((targetWidth > 0) ? targetWidth : comp.width(), 1, 8192);
    opts.height = std::clamp((targetHeight > 0) ? targetHeight : comp.height(), 1, 8192);
    opts.nearestNeighbor = m_resampleNearestNeighbor;
    opts.preserveTransparency = preserveTransparency;
    opts.backgroundColor = {
        static_cast<uint8_t>(bgColor.red()),
        static_cast<uint8_t>(bgColor.green()),
        static_cast<uint8_t>(bgColor.blue()),
        255
    };

    out[QStringLiteral("estimatedBytes")] = static_cast<qint64>(golden_app::estimateExportBytes(comp, opts));

    const QImage fullImg = golden_app::buildExportImage(comp, opts);
    if (!fullImg.isNull()) {
        const QSize thumbSize = fullImg.size().scaled(QSize(300, 200), Qt::KeepAspectRatio);
        const int pw = std::max(1, thumbSize.width());
        const int ph = std::max(1, thumbSize.height());
        QImage preview(pw, ph, QImage::Format_RGBA8888);
        for (int y = 0; y < ph; ++y) {
            for (int x = 0; x < pw; ++x) {
                const bool even = (((x / 8) + (y / 8)) & 1) == 0;
                preview.setPixelColor(x, y, even ? QColor(255, 255, 255) : QColor(228, 230, 232));
            }
        }
        QPainter p(&preview);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawImage(QRect(0, 0, pw, ph), fullImg);
        p.end();

        QByteArray ba;
        QBuffer buf(&ba);
        buf.open(QIODevice::WriteOnly);
        preview.save(&buf, "PNG");
        out[QStringLiteral("previewUrl")] = QStringLiteral("data:image/png;base64,") + QString::fromLatin1(ba.toBase64());
    } else {
        out[QStringLiteral("previewUrl")] = QString();
    }
    return out;
}

bool GoldenCanvasItem::exportImage(const QString& filePath, int formatIndex, int quality, int targetWidth, int targetHeight,
                                   bool preserveTransparency, const QColor& bgColor) {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }

    QString target = urlToLocalPath(filePath);
    if (target.isEmpty()) {
        setLastError(QStringLiteral("Empty export path"));
        return false;
    }

    const QString expectedExt = exportExtensionForIndex(formatIndex);
    const QString curSuffix = QFileInfo(target).suffix().toLower();
    static const QStringList kExportExts = {
        QStringLiteral("png"), QStringLiteral("jpg"), QStringLiteral("jpeg"),
        QStringLiteral("bmp"), QStringLiteral("webp"), QStringLiteral("tiff"), QStringLiteral("tif")
    };
    if (curSuffix.isEmpty() || !kExportExts.contains(curSuffix)) {
        while (target.endsWith(QLatin1Char('.'))) {
            target.chop(1);
        }
        target += expectedExt;
    }

    const golden::Canvas& comp = m_layerStack.composite();
    golden_app::ExportOptions opts;
    opts.format = exportFormatFromIndex(formatIndex);
    opts.quality = std::clamp(quality, 1, 100);
    opts.width = std::clamp((targetWidth > 0) ? targetWidth : comp.width(), 1, 8192);
    opts.height = std::clamp((targetHeight > 0) ? targetHeight : comp.height(), 1, 8192);
    opts.nearestNeighbor = m_resampleNearestNeighbor;
    opts.preserveTransparency = preserveTransparency;
    opts.backgroundColor = {
        static_cast<uint8_t>(bgColor.red()),
        static_cast<uint8_t>(bgColor.green()),
        static_cast<uint8_t>(bgColor.blue()),
        255
    };

    QString err;
    if (!golden_app::exportCanvasToImage(comp, target, opts, &err)) {
        setLastError(err.isEmpty() ? QStringLiteral("Error exporting image") : err);
        return false;
    }
    clearError();
    return true;
}

namespace {

bool paintCanvasToPrinter(const golden::Canvas& comp, QPrinter& printer) {
    if (comp.width() <= 0 || comp.height() <= 0) {
        return false;
    }
    golden_app::ExportOptions opts;
    opts.format = golden_app::ImageFormat::Png;
    opts.preserveTransparency = false;
    opts.backgroundColor = {255, 255, 255, 255};
    const QImage printImg = golden_app::buildExportImage(comp, opts);
    if (printImg.isNull()) {
        return false;
    }

    QPainter painter;
    if (!painter.begin(&printer)) {
        return false;
    }
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    const QRect pageRect = printer.pageLayout().paintRectPixels(printer.resolution());
    if (pageRect.width() > 0 && pageRect.height() > 0) {
        const QSize fitted = printImg.size().scaled(pageRect.size(), Qt::KeepAspectRatio);
        const int ox = (pageRect.width() - fitted.width()) / 2;
        const int oy = (pageRect.height() - fitted.height()) / 2;
        painter.drawImage(QRect(ox, oy, fitted.width(), fitted.height()), printImg);
    }
    return painter.end();
}

} // namespace

bool GoldenCanvasItem::printCanvas() {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) commitFloatingSelection();
    if (m_textBoxActive) commitTextBox();
    if (m_shapeBoxActive) commitActiveShape();
    if (m_stickerBoxActive) commitActiveSticker();

    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer);
    dialog.setWindowTitle(m_language == QStringLiteral("pt") ? QStringLiteral("Imprimir") : QStringLiteral("Print"));
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }
    if (!paintCanvasToPrinter(m_layerStack.composite(), printer)) {
        setLastError(QStringLiteral("Could not print the document"));
        return false;
    }
    clearError();
    return true;
}

bool GoldenCanvasItem::printToPdf(const QString& pdfPath) {
    finishInProgressInteractions(true);
    commitActiveLayerOpacity();
    if (m_hasFloatingSelection) commitFloatingSelection();
    if (m_textBoxActive) commitTextBox();
    if (m_shapeBoxActive) commitActiveShape();
    if (m_stickerBoxActive) commitActiveSticker();

    QString cleanPath = urlToLocalPath(pdfPath);
    if (cleanPath.isEmpty()) {
        setLastError(QStringLiteral("Empty PDF print path"));
        return false;
    }
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(cleanPath);
    if (!paintCanvasToPrinter(m_layerStack.composite(), printer)) {
        setLastError(QStringLiteral("Could not export the print PDF"));
        return false;
    }
    clearError();
    return true;
}

void GoldenCanvasItem::setSettingsFileOverride(const QString& iniPath) {
    s_settingsFileOverride = iniPath;
}

void GoldenCanvasItem::setRecoveryDirOverride(const QString& dirPath) {
    s_recoveryDirOverride = dirPath;
}

QString GoldenCanvasItem::recoveryDir() {
    if (!s_recoveryDirOverride.isEmpty()) {
        return s_recoveryDirOverride;
    }
    const QString envDir = qEnvironmentVariable("GOLDEN_RECOVERY_DIR");
    if (!envDir.isEmpty()) {
        return envDir;
    }
    if (isEphemeralSettingsEnabled()) {
        return QString();
    }
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (base.isEmpty()) {
        return QString();
    }
    return base + QStringLiteral("/recovery");
}

QString GoldenCanvasItem::recoveryFilePath() const {
    const QString dir = recoveryDir();
    if (dir.isEmpty()) {
        return QString();
    }
    return QDir(dir).filePath(QStringLiteral("autosave.ora"));
}

void GoldenCanvasItem::loadPersistentSettings() {
    auto settings = openAppSettings();
    if (!settings) {
        return;
    }
    bool okW = false;
    const int rawW = settings->value(QStringLiteral("canvas/defaultWidth"), 800).toInt(&okW);
    m_defaultCanvasWidth = okW ? std::clamp(rawW, 16, 8192) : 800;
    bool okH = false;
    const int rawH = settings->value(QStringLiteral("canvas/defaultHeight"), 600).toInt(&okH);
    m_defaultCanvasHeight = okH ? std::clamp(rawH, 16, 8192) : 600;
    m_defaultCanvasTransparent = settings->value(QStringLiteral("canvas/defaultTransparent"), false).toBool();
    m_showPixelGridSetting = settings->value(QStringLiteral("view/showPixelGrid"), true).toBool();
    m_darkMode = settings->value(QStringLiteral("view/darkMode"), false).toBool();
    const QString storedLang = settings->value(QStringLiteral("app/language"), QStringLiteral("en")).toString().trimmed().toLower();
    m_language = (storedLang == QStringLiteral("pt") || storedLang == QStringLiteral("pt-pt") || storedLang == QStringLiteral("pt_pt"))
        ? QStringLiteral("pt")
        : QStringLiteral("en");
    m_languageChosen = settings->value(QStringLiteral("app/languageChosen"), false).toBool();
    bool okAuto = false;
    const int rawAuto = settings->value(QStringLiteral("autosave/intervalSec"), 60).toInt(&okAuto);
    m_autoSaveIntervalSec = okAuto ? std::clamp(rawAuto, 0, 3600) : 60;

    const QStringList customColors = settings->value(QStringLiteral("palette/customColors")).toStringList();
    for (const QString& rawHex : customColors) {
        const QColor c(rawHex);
        if (!c.isValid()) {
            continue;
        }
        const QString hex = c.name(QColor::HexRgb).toLower();
        bool exists = false;
        for (const auto& item : m_palette) {
            if (item.toString().toLower() == hex) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            m_palette.append(hex);
        }
    }

    m_recentFiles.clear();
    const QStringList storedRecent = settings->value(QStringLiteral("files/recent")).toStringList();
    for (const QString& path : storedRecent) {
        if (!path.isEmpty() && QFileInfo::exists(path) && !m_recentFiles.contains(path)) {
            m_recentFiles.append(path);
            if (m_recentFiles.size() >= 10) {
                break;
            }
        }
    }
}

void GoldenCanvasItem::savePersistentSettings() const {
    auto settings = openAppSettings();
    if (!settings) {
        return;
    }
    settings->setValue(QStringLiteral("canvas/defaultWidth"), m_defaultCanvasWidth);
    settings->setValue(QStringLiteral("canvas/defaultHeight"), m_defaultCanvasHeight);
    settings->setValue(QStringLiteral("canvas/defaultTransparent"), m_defaultCanvasTransparent);
    settings->setValue(QStringLiteral("view/showPixelGrid"), m_showPixelGridSetting);
    settings->setValue(QStringLiteral("view/darkMode"), m_darkMode);
    settings->setValue(QStringLiteral("app/language"), m_language);
    settings->setValue(QStringLiteral("app/languageChosen"), m_languageChosen);
    settings->setValue(QStringLiteral("autosave/intervalSec"), m_autoSaveIntervalSec);
    settings->sync();
}

void GoldenCanvasItem::saveCustomPaletteToSettings() const {
    auto settings = openAppSettings();
    if (!settings) {
        return;
    }
    QStringList customColors;
    for (int i = kBuiltinPaletteCount; i < m_palette.size(); ++i) {
        customColors.append(m_palette[i].toString().toLower());
    }
    settings->setValue(QStringLiteral("palette/customColors"), customColors);
    settings->sync();
}

void GoldenCanvasItem::saveRecentFilesToSettings() const {
    auto settings = openAppSettings();
    if (!settings) {
        return;
    }
    settings->setValue(QStringLiteral("files/recent"), m_recentFiles);
    settings->sync();
}

void GoldenCanvasItem::restartAutoSaveTimer() {
    m_autoSaveTimer.stop();
    if (m_autoSaveIntervalSec > 0 && !recoveryDir().isEmpty()) {
        m_autoSaveTimer.start(m_autoSaveIntervalSec * 1000);
    }
}

QStringList GoldenCanvasItem::recentFiles() const {
    return m_recentFiles;
}

void GoldenCanvasItem::addRecentFile(const QString& filePath) {
    QString cleanPath = filePath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }
    if (cleanPath.isEmpty() || !QFileInfo::exists(cleanPath)) {
        return;
    }
    const QString absPath = QFileInfo(cleanPath).absoluteFilePath();
    m_recentFiles.removeAll(absPath);
    m_recentFiles.prepend(absPath);
    while (m_recentFiles.size() > 10) {
        m_recentFiles.removeLast();
    }
    saveRecentFilesToSettings();
    emit recentFilesChanged();
}

void GoldenCanvasItem::removeRecentFile(const QString& filePath) {
    const QString cleanPath = urlToLocalPath(filePath);
    if (cleanPath.isEmpty()) {
        return;
    }
    const QString absPath = QFileInfo(cleanPath).absoluteFilePath();
    const int before = m_recentFiles.size();
    m_recentFiles.removeAll(cleanPath);
    m_recentFiles.removeAll(absPath);
    if (m_recentFiles.size() != before) {
        saveRecentFilesToSettings();
        emit recentFilesChanged();
    }
}

void GoldenCanvasItem::clearRecentFiles() {
    if (!m_recentFiles.isEmpty()) {
        m_recentFiles.clear();
        saveRecentFilesToSettings();
        emit recentFilesChanged();
    }
}

QString GoldenCanvasItem::urlToLocalPath(const QString& rawPath) const {
    const QString trimmed = rawPath.trimmed();
    if (trimmed.isEmpty()) {
        return QString();
    }
    if (trimmed.startsWith(QStringLiteral("file://"), Qt::CaseInsensitive)) {
        QUrl url(trimmed);
        if (url.host().compare(QStringLiteral("localhost"), Qt::CaseInsensitive) == 0) {
            url.setHost(QString());
        }
        if (url.isLocalFile()) {
            return url.toLocalFile();
        }
    }
    return trimmed;
}

int GoldenCanvasItem::defaultCanvasWidth() const {
    return m_defaultCanvasWidth;
}

void GoldenCanvasItem::setDefaultCanvasWidth(int width) {
    const int clamped = std::clamp(width, 16, 8192);
    if (m_defaultCanvasWidth != clamped) {
        m_defaultCanvasWidth = clamped;
        savePersistentSettings();
        emit settingsChanged();
    }
}

int GoldenCanvasItem::defaultCanvasHeight() const {
    return m_defaultCanvasHeight;
}

void GoldenCanvasItem::setDefaultCanvasHeight(int height) {
    const int clamped = std::clamp(height, 16, 8192);
    if (m_defaultCanvasHeight != clamped) {
        m_defaultCanvasHeight = clamped;
        savePersistentSettings();
        emit settingsChanged();
    }
}

bool GoldenCanvasItem::defaultCanvasTransparent() const {
    return m_defaultCanvasTransparent;
}

void GoldenCanvasItem::setDefaultCanvasTransparent(bool transparent) {
    if (m_defaultCanvasTransparent != transparent) {
        m_defaultCanvasTransparent = transparent;
        savePersistentSettings();
        emit settingsChanged();
    }
}

bool GoldenCanvasItem::showPixelGridSetting() const {
    return m_showPixelGridSetting;
}

void GoldenCanvasItem::setShowPixelGridSetting(bool show) {
    if (m_showPixelGridSetting != show) {
        m_showPixelGridSetting = show;
        savePersistentSettings();
        emit settingsChanged();
        emit zoomChanged();
        update();
    }
}

bool GoldenCanvasItem::darkMode() const {
    return m_darkMode;
}

void GoldenCanvasItem::setDarkMode(bool dark) {
    if (m_darkMode != dark) {
        m_darkMode = dark;
        savePersistentSettings();
        emit settingsChanged();
    }
}

QString GoldenCanvasItem::language() const {
    return m_language;
}

void GoldenCanvasItem::setLanguage(const QString& lang) {
    const QString low = lang.trimmed().toLower();
    const QString normalized = (low == QStringLiteral("pt") || low == QStringLiteral("pt-pt") || low == QStringLiteral("pt_pt"))
        ? QStringLiteral("pt")
        : QStringLiteral("en");
    if (m_language != normalized) {
        m_language = normalized;
        savePersistentSettings();
        emit languageChanged();
    }
}

bool GoldenCanvasItem::languageChosen() const {
    return m_languageChosen;
}

void GoldenCanvasItem::setLanguageChosen(bool chosen) {
    if (m_languageChosen != chosen) {
        m_languageChosen = chosen;
        savePersistentSettings();
        emit languageChanged();
    }
}

int GoldenCanvasItem::autoSaveIntervalSec() const {
    return m_autoSaveIntervalSec;
}

void GoldenCanvasItem::setAutoSaveIntervalSec(int seconds) {
    const int clamped = std::clamp(seconds, 0, 3600);
    if (m_autoSaveIntervalSec != clamped) {
        m_autoSaveIntervalSec = clamped;
        savePersistentSettings();
        restartAutoSaveTimer();
        emit settingsChanged();
    }
}

void GoldenCanvasItem::resetDefaultSettings() {
    m_defaultCanvasWidth = 800;
    m_defaultCanvasHeight = 600;
    m_defaultCanvasTransparent = false;
    m_showPixelGridSetting = true;
    m_darkMode = false;
    const bool langChanged = (m_language != QStringLiteral("en"));
    m_language = QStringLiteral("en");
    m_autoSaveIntervalSec = 60;
    savePersistentSettings();
    restartAutoSaveTimer();
    emit settingsChanged();
    if (langChanged) {
        emit languageChanged();
    }
    emit zoomChanged();
    update();
}

bool GoldenCanvasItem::hasRecoverySession() const {
    return m_hasRecoverySession;
}

bool GoldenCanvasItem::saveRecoverySnapshot() {
    if (!m_isModified) {
        return false;
    }
    const QString dirPath = recoveryDir();
    if (dirPath.isEmpty()) {
        return false;
    }
    QDir dir(dirPath);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return false;
    }
    const QString finalPath = dir.filePath(QStringLiteral("autosave.ora"));
    QString err;
    bool ok = false;
    if (m_hasFloatingSelection && !m_floatingPixels.empty() && m_floatingW > 0 && m_floatingH > 0 &&
        m_layerStack.layerCount() > 0) {
        golden::LayerStack snapshotStack = m_layerStack;
        const int targetIdx = std::clamp(m_floatingLayerIndex, 0,
                                         std::max(0, static_cast<int>(snapshotStack.layerCount()) - 1));
        auto& targetCanvas = snapshotStack.layer(static_cast<size_t>(targetIdx)).canvas();
        if (!isFloatingTransformed()) {
            golden::pasteBlock(targetCanvas, m_selectionRect.x(), m_selectionRect.y(),
                               m_floatingW, m_floatingH, m_floatingPixels, m_floatingBlend);
        } else {
            golden::stampTransformedBuffer(
                targetCanvas,
                m_floatingPixels.data(),
                m_floatingW,
                m_floatingH,
                static_cast<float>(m_selectionRect.x()),
                static_cast<float>(m_selectionRect.y()),
                static_cast<float>(std::max(1, m_selectionRect.width())),
                static_cast<float>(std::max(1, m_selectionRect.height())),
                static_cast<float>(m_selectionRotation),
                m_selectionFlipH,
                m_selectionFlipV,
                1.0f);
        }
        snapshotStack.invalidate();
        ok = golden_app::saveLayerStackToOra(snapshotStack, finalPath, &err);
    } else {
        ok = golden_app::saveLayerStackToOra(m_layerStack, finalPath, &err);
    }
    if (ok) {
        m_recoveryOwned = true;
    }
    return ok;
}

bool GoldenCanvasItem::checkRecoverySession() {
    const QString recPath = recoveryFilePath();
    const QFileInfo fi(recPath);
    const bool found = !recPath.isEmpty() && fi.exists() && fi.size() > 0;
    m_recoveryOwned = !found;
    if (m_hasRecoverySession != found) {
        m_hasRecoverySession = found;
        emit recoveryChanged();
    }
    return found;
}

bool GoldenCanvasItem::restoreRecoverySession() {
    const QString recPath = recoveryFilePath();
    if (recPath.isEmpty() || !QFileInfo::exists(recPath)) {
        m_recoveryOwned = true;
        if (m_hasRecoverySession) {
            m_hasRecoverySession = false;
            emit recoveryChanged();
        }
        return false;
    }
    if (!openFile(recPath)) {
        return false;
    }
    m_currentFilePath.clear();
    m_isModified = true;
    QFile::remove(recPath);
    m_hasRecoverySession = false;
    m_recoveryOwned = true;
    emit currentFilePathChanged();
    emit isModifiedChanged();
    emit recoveryChanged();
    return true;
}

void GoldenCanvasItem::discardRecoverySession() {
    const QString recPath = recoveryFilePath();
    if (!recPath.isEmpty() && QFileInfo::exists(recPath)) {
        QFile::remove(recPath);
    }
    m_recoveryOwned = true;
    if (m_hasRecoverySession) {
        m_hasRecoverySession = false;
        emit recoveryChanged();
    }
}

void GoldenCanvasItem::clearRecoveryOnCleanExit() {
    if (m_recoveryOwned && !m_hasRecoverySession) {
        discardRecoverySession();
    }
}

void GoldenCanvasItem::itemChange(ItemChange change, const ItemChangeData& value) {
    QQuickItem::itemChange(change, value);
    if (change == ItemSceneChange) {
        if (m_tabletStrokeActive) {
            m_tabletStrokeActive = false;
            finishInProgressInteractions(true);
        }
        if (m_installedFilterWindow) {
            m_installedFilterWindow->removeEventFilter(this);
            m_installedFilterWindow = nullptr;
        }
        if (value.window) {
            m_installedFilterWindow = value.window;
            m_installedFilterWindow->installEventFilter(this);
        }
    }
}

bool GoldenCanvasItem::eventFilter(QObject* watched, QEvent* event) {
    if (watched == m_installedFilterWindow && event) {
        const QEvent::Type t = event->type();
        if (t == QEvent::TabletLeaveProximity) {
            clearHoverPixel();
        }
        if (m_tabletStrokeActive &&
            (t == QEvent::TabletRelease || t == QEvent::TabletLeaveProximity ||
             t == QEvent::FocusOut || t == QEvent::WindowDeactivate)) {
            m_tabletStrokeActive = false;
            endStroke();
            if (t == QEvent::TabletRelease) {
                auto* te = static_cast<QTabletEvent*>(event);
                const QPointF relLocal = mapFromScene(te->position());
                updateHoverPixel(std::floor(relLocal.x()), std::floor(relLocal.y()));
                te->accept();
                return true;
            }
            return false;
        }
        if (t == QEvent::TabletPress || t == QEvent::TabletMove || t == QEvent::TabletRelease) {
            const int curTool = currentTool();
            const bool isStrokeTool =
                curTool == BrushTool || curTool == EraserTool ||
                (curTool >= MarkerTool && curTool <= SprayCanTool);
            const bool blocked =
                !isVisible() || !m_showCanvas || isActiveLayerHidden() ||
                m_installedFilterWindow->property("menuOpen").toBool() ||
                m_installedFilterWindow->property("hasOpenModal").toBool() ||
                m_installedFilterWindow->property("spacePressed").toBool() ||
                !isStrokeTool || m_hasFloatingSelection || m_cropActive ||
                m_textBoxActive || m_shapeBoxActive || m_stickerBoxActive;
            if (blocked) {
                if (m_tabletStrokeActive) {
                    m_tabletStrokeActive = false;
                    endStroke();
                }
                return false;
            }
            auto* te = static_cast<QTabletEvent*>(event);
            const QPointF local = mapFromScene(te->position());
            const QInputDevice* dev = te->pointingDevice();
            const bool hasPressureCap = dev && dev->capabilities().testFlag(QInputDevice::Capability::Pressure);
            const qreal p = hasPressureCap
                ? std::clamp(static_cast<qreal>(te->pressure()), 0.01, 1.0)
                : ((te->pressure() > 0.0) ? std::clamp(static_cast<qreal>(te->pressure()), 0.01, 1.0) : 1.0);
            if (t == QEvent::TabletPress) {
                if ((te->buttons() & (Qt::RightButton | Qt::MiddleButton)) ||
                    (te->modifiers() & (Qt::AltModifier | Qt::ShiftModifier))) {
                    return false;
                }
                QQuickItem* workspaceItem = parentItem() ? parentItem()->parentItem() : nullptr;
                bool inWorkspace = true;
                bool hitOverlayChrome = false;
                if (workspaceItem) {
                    const QPointF wsPt = workspaceItem->mapFromScene(te->position());
                    inWorkspace = wsPt.x() >= 0.0 && wsPt.x() <= workspaceItem->width() &&
                                  wsPt.y() >= 0.0 && wsPt.y() <= workspaceItem->height();
                    for (QQuickItem* child : workspaceItem->childItems()) {
                        if (!child || !child->isVisible() || !child->isEnabled()) {
                            continue;
                        }
                        const QString name = child->objectName();
                        if (name == QStringLiteral("workspaceVScrollBar") ||
                            name == QStringLiteral("workspaceHScrollBar") ||
                            name == QStringLiteral("bannerHiddenLayer")) {
                            const QPointF cPt = child->mapFromScene(te->position());
                            if (child->contains(cPt)) {
                                hitOverlayChrome = true;
                                break;
                            }
                        }
                    }
                }
                if (inWorkspace && !hitOverlayChrome && local.x() >= 0.0 && local.x() <= width() &&
                    local.y() >= 0.0 && local.y() <= height()) {
                    m_tabletStrokeActive = true;
                    updateHoverPixel(std::floor(local.x()), std::floor(local.y()));
                    startStroke(std::floor(local.x()), std::floor(local.y()), p);
                    te->accept();
                    return true;
                }
            } else if (t == QEvent::TabletMove && m_tabletStrokeActive) {
                updateHoverPixel(std::floor(local.x()), std::floor(local.y()));
                continueStroke(std::floor(local.x()), std::floor(local.y()), p);
                te->accept();
                return true;
            }
        }
    }
    return QQuickItem::eventFilter(watched, event);
}

qreal GoldenCanvasItem::canvasToDeviceX(qreal x) const {
    const qreal dpr = window() ? window()->devicePixelRatio() : 1.0;
    return std::round((m_panX + x * m_zoom) * dpr) / dpr;
}

qreal GoldenCanvasItem::canvasToDeviceY(qreal y) const {
    const qreal dpr = window() ? window()->devicePixelRatio() : 1.0;
    return std::round((m_panY + y * m_zoom) * dpr) / dpr;
}

qreal GoldenCanvasItem::deviceToCanvasX(qreal sx) const {
    if (m_zoom <= 0.0) return 0.0;
    return (sx - m_panX) / m_zoom;
}

qreal GoldenCanvasItem::deviceToCanvasY(qreal sy) const {
    if (m_zoom <= 0.0) return 0.0;
    return (sy - m_panY) / m_zoom;
}

QColor GoldenCanvasItem::pixelColor(int x, int y) const {
    const auto base = m_layerStack.compositePixel(x, y);
    if (m_hasFloatingSelection && !m_floatingPixels.empty() && !isActiveLayerHidden()) {
        if (!isFloatingTransformed()) {
            if (m_selectionRect.contains(x, y)) {
                const int fx = x - m_selectionRect.x();
                const int fy = y - m_selectionRect.y();
                if (fx >= 0 && fx < m_floatingW && fy >= 0 && fy < m_floatingH) {
                    const size_t idx = (static_cast<size_t>(fy) * static_cast<size_t>(m_floatingW) + static_cast<size_t>(fx)) * 4ULL;
                    const uint8_t sr = m_floatingPixels[idx];
                    const uint8_t sg = m_floatingPixels[idx + 1];
                    const uint8_t sb = m_floatingPixels[idx + 2];
                    const uint8_t sa = m_floatingPixels[idx + 3];
                    if (sa == 255) {
                        return QColor(sr, sg, sb, 255);
                    }
                    if (sa > 0) {
                        const uint32_t invA = 255 - sa;
                        const uint32_t outA = sa + (base.a * invA + 127) / 255;
                        if (outA > 0) {
                            const uint32_t outR = (sr * sa + base.r * base.a * invA / 255) / outA;
                            const uint32_t outG = (sg * sa + base.g * base.a * invA / 255) / outA;
                            const uint32_t outB = (sb * sa + base.b * base.a * invA / 255) / outA;
                            return QColor(static_cast<int>(outR), static_cast<int>(outG), static_cast<int>(outB), static_cast<int>(outA));
                        }
                    }
                }
            }
        } else {
            const golden::Rect b = floatingDestinationBounds();
            if (x >= b.x && x < b.x + b.width && y >= b.y && y < b.y + b.height) {
                golden::Canvas cell(1, 1, base);
                golden::stampTransformedBuffer(
                    cell,
                    m_floatingPixels.data(),
                    m_floatingW,
                    m_floatingH,
                    static_cast<float>(m_selectionRect.x() - x),
                    static_cast<float>(m_selectionRect.y() - y),
                    static_cast<float>(std::max(1, m_selectionRect.width())),
                    static_cast<float>(std::max(1, m_selectionRect.height())),
                    static_cast<float>(m_selectionRotation),
                    m_selectionFlipH,
                    m_selectionFlipV,
                    1.0f);
                const golden::Color c = cell.pixel(0, 0);
                return QColor(c.r, c.g, c.b, c.a);
            }
        }
    }
    return QColor(base.r, base.g, base.b, base.a);
}

void GoldenCanvasItem::updateDisplayImage() {
    const int w = m_layerStack.width();
    const int h = m_layerStack.height();
    if (w <= 0 || h <= 0) {
        return;
    }
    if (m_displayImage.size() != QSize(w, h)) {
        m_displayImage = QImage(w, h, QImage::Format_RGBA8888);
    }

    const golden::Canvas* compCanvas = &m_layerStack.composite();
    std::optional<golden::Canvas> effCanvas;
    if (m_effectPreset != 0 && m_effectIntensity > 0 && !isActiveLayerHidden() && m_layerStack.layerCount() > 0) {
        const size_t activeIdx = static_cast<size_t>(m_layerStack.activeIndex());
        golden::Canvas filteredActive = m_layerStack.layer(activeIdx).canvas();
        const auto preset = static_cast<golden::EffectPreset>(std::clamp(m_effectPreset, 0, golden::kEffectPresetCount - 1));
        const float effStrength = static_cast<float>(m_effectIntensity) / 100.0f;
        if (hasSelectionClip()) {
            golden::applyEffectMasked(
                filteredActive, preset, effStrength,
                {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
                m_selectionMask);
        } else {
            golden::applyEffect(filteredActive, preset, effStrength);
        }
        effCanvas.emplace(w, h, golden::Color{0, 0, 0, 0});
        m_layerStack.renderCompositeWithOverride(*effCanvas, activeIdx, filteredActive);
        compCanvas = &(*effCanvas);
    }

    const uint8_t* srcRaw = compCanvas->rawData().data();
    uint8_t* dstRaw = m_displayImage.bits();
    const size_t totalPixels = static_cast<size_t>(w) * static_cast<size_t>(h);

    if (!m_canvasTransparent) {
        for (size_t i = 0; i < totalPixels; ++i) {
            const size_t idx = i * 4ULL;
            const uint8_t sa = srcRaw[idx + 3];
            if (sa == 255) {
                dstRaw[idx + 0] = srcRaw[idx + 0];
                dstRaw[idx + 1] = srcRaw[idx + 1];
                dstRaw[idx + 2] = srcRaw[idx + 2];
                dstRaw[idx + 3] = 255;
            } else if (sa == 0) {
                dstRaw[idx + 0] = 255;
                dstRaw[idx + 1] = 255;
                dstRaw[idx + 2] = 255;
                dstRaw[idx + 3] = 255;
            } else {
                const float a = sa / 255.0f;
                dstRaw[idx + 0] = static_cast<uint8_t>(std::round(srcRaw[idx + 0] * a + 255.0f * (1.0f - a)));
                dstRaw[idx + 1] = static_cast<uint8_t>(std::round(srcRaw[idx + 1] * a + 255.0f * (1.0f - a)));
                dstRaw[idx + 2] = static_cast<uint8_t>(std::round(srcRaw[idx + 2] * a + 255.0f * (1.0f - a)));
                dstRaw[idx + 3] = 255;
            }
        }
    } else {
        const int cell = std::clamp(std::min(w, h) / 16, 1, 16);
        const uint8_t colWhite = 255;
        const uint8_t colGrayR = 0xE4, colGrayG = 0xE6, colGrayB = 0xE8;

        for (int y = 0; y < h; ++y) {
            const int cy = y / cell;
            const size_t rowIdx = static_cast<size_t>(y) * static_cast<size_t>(w) * 4ULL;
            for (int x = 0; x < w; ++x) {
                const int cx = x / cell;
                const bool isWhite = ((cx + cy) % 2 == 0);
                const uint8_t bgR = isWhite ? colWhite : colGrayR;
                const uint8_t bgG = isWhite ? colWhite : colGrayG;
                const uint8_t bgB = isWhite ? colWhite : colGrayB;

                const size_t idx = rowIdx + static_cast<size_t>(x) * 4ULL;
                const uint8_t sa = srcRaw[idx + 3];
                if (sa == 255) {
                    dstRaw[idx + 0] = srcRaw[idx + 0];
                    dstRaw[idx + 1] = srcRaw[idx + 1];
                    dstRaw[idx + 2] = srcRaw[idx + 2];
                    dstRaw[idx + 3] = 255;
                } else if (sa == 0) {
                    dstRaw[idx + 0] = bgR;
                    dstRaw[idx + 1] = bgG;
                    dstRaw[idx + 2] = bgB;
                    dstRaw[idx + 3] = 255;
                } else {
                    const float a = sa / 255.0f;
                    dstRaw[idx + 0] = static_cast<uint8_t>(std::round(srcRaw[idx + 0] * a + bgR * (1.0f - a)));
                    dstRaw[idx + 1] = static_cast<uint8_t>(std::round(srcRaw[idx + 1] * a + bgG * (1.0f - a)));
                    dstRaw[idx + 2] = static_cast<uint8_t>(std::round(srcRaw[idx + 2] * a + bgB * (1.0f - a)));
                    dstRaw[idx + 3] = 255;
                }
            }
        }
    }

    const bool drawFloating = m_hasFloatingSelection && !m_floatingPixels.empty() &&
                              m_floatingW > 0 && m_floatingH > 0 && !isActiveLayerHidden();
    if ((m_shapeBoxActive && !isActiveLayerHidden() && m_shapeBoxRect.isValid()) ||
        (m_stickerBoxActive && !isActiveLayerHidden() && m_stickerBoxRect.isValid() && m_stickerOpacity > 0) ||
        drawFloating) {
        QPainter p(&m_displayImage);
        p.setRenderHint(QPainter::Antialiasing, false);

        if (m_shapeBoxActive && !isActiveLayerHidden() && m_shapeBoxRect.isValid()) {
            golden::ShapeParams sp = currentShapeParams();
            const golden::Rect pvRect = golden::intersectWithCanvas(golden::estimateShapeBounds(sp), w, h);
            if (!pvRect.isEmpty()) {
                const float ox = static_cast<float>(pvRect.x);
                const float oy = static_cast<float>(pvRect.y);
                sp.x -= ox;
                sp.y -= oy;
                if (sp.useExplicitPoints) {
                    sp.p0.x -= ox; sp.p0.y -= oy;
                    sp.p1.x -= ox; sp.p1.y -= oy;
                    sp.p2.x -= ox; sp.p2.y -= oy;
                    sp.p3.x -= ox; sp.p3.y -= oy;
                    sp.p4.x -= ox; sp.p4.y -= oy;
                }
                const auto pvRgba = golden::renderShapeToRgba(pvRect.width, pvRect.height, sp);
                if (!pvRgba.empty()) {
                    QImage pvImg(pvRgba.data(), pvRect.width, pvRect.height, pvRect.width * 4, QImage::Format_RGBA8888);
                    p.drawImage(pvRect.x, pvRect.y, pvImg);
                }
            }
        }

        if (m_stickerBoxActive && !isActiveLayerHidden() && m_stickerBoxRect.isValid() && m_stickerOpacity > 0) {
            const float sw = static_cast<float>(std::max(1, m_stickerBoxRect.width()));
            const float sh = static_cast<float>(std::max(1, m_stickerBoxRect.height()));
            const float halfDiag = 0.5f * std::hypot(sw, sh) + 4.0f;
            const float cx = static_cast<float>(m_stickerBoxRect.x()) + sw * 0.5f;
            const float cy = static_cast<float>(m_stickerBoxRect.y()) + sh * 0.5f;
            const int x0 = static_cast<int>(std::floor(cx - halfDiag));
            const int y0 = static_cast<int>(std::floor(cy - halfDiag));
            const int x1 = static_cast<int>(std::ceil(cx + halfDiag));
            const int y1 = static_cast<int>(std::ceil(cy + halfDiag));
            const golden::Rect pvRect = golden::intersectWithCanvas(
                {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)}, w, h);
            if (!pvRect.isEmpty()) {
                golden::Canvas pvCanvas(pvRect.width, pvRect.height, {0, 0, 0, 0});
                golden::stampTransformedBuffer(
                    pvCanvas,
                    m_activeStickerCanvas.rawData().data(),
                    m_activeStickerCanvas.width(),
                    m_activeStickerCanvas.height(),
                    static_cast<float>(m_stickerBoxRect.x() - pvRect.x),
                    static_cast<float>(m_stickerBoxRect.y() - pvRect.y),
                    sw,
                    sh,
                    static_cast<float>(m_stickerRotation),
                    m_stickerFlipH,
                    m_stickerFlipV,
                    static_cast<float>(m_stickerOpacity) / 100.0f);
                QImage pvImg(pvCanvas.rawData().data(), pvRect.width, pvRect.height, pvRect.width * 4, QImage::Format_RGBA8888);
                p.drawImage(pvRect.x, pvRect.y, pvImg);
            }
        }

        if (drawFloating) {
            p.setOpacity(m_layerStack.activeLayer().opacity());
            if (!isFloatingTransformed()) {
                QImage floatImg(m_floatingPixels.data(), m_floatingW, m_floatingH,
                                m_floatingW * 4, QImage::Format_RGBA8888);
                p.drawImage(m_selectionRect.topLeft(), floatImg);
            } else {
                const golden::Rect pvRect = golden::intersectWithCanvas(floatingDestinationBounds(), w, h);
                if (!pvRect.isEmpty()) {
                    golden::Canvas pvCanvas(pvRect.width, pvRect.height, {0, 0, 0, 0});
                    golden::stampTransformedBuffer(
                        pvCanvas,
                        m_floatingPixels.data(),
                        m_floatingW,
                        m_floatingH,
                        static_cast<float>(m_selectionRect.x() - pvRect.x),
                        static_cast<float>(m_selectionRect.y() - pvRect.y),
                        static_cast<float>(std::max(1, m_selectionRect.width())),
                        static_cast<float>(std::max(1, m_selectionRect.height())),
                        static_cast<float>(m_selectionRotation),
                        m_selectionFlipH,
                        m_selectionFlipV,
                        1.0f);
                    QImage pvImg(pvCanvas.rawData().data(), pvRect.width, pvRect.height, pvRect.width * 4, QImage::Format_RGBA8888);
                    p.drawImage(pvRect.x, pvRect.y, pvImg);
                }
            }
        }
        p.end();
    }

    m_displayDirty = false;
}

void GoldenCanvasItem::releaseResources() {
    m_uploadedRevision = 0;
}

QSGNode* GoldenCanvasItem::updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) {
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    if (cw <= 0 || ch <= 0 || width() <= 0 || height() <= 0) {
        delete oldNode;
        m_uploadedRevision = 0;
        return nullptr;
    }

    auto* node = static_cast<QSGSimpleTextureNode*>(oldNode);
    const bool isNewNode = (node == nullptr);
    if (isNewNode) {
        node = new QSGSimpleTextureNode();
        node->setOwnsTexture(true);
    }

    const QSGTexture::Filtering desiredFilter =
        (m_zoom >= 1.0) ? QSGTexture::Nearest : QSGTexture::Linear;

    if (isNewNode || !node->texture() || m_uploadedRevision != m_pixelsRevision) {
        if (!window()) {
            delete node;
            m_uploadedRevision = 0;
            return nullptr;
        }
        if (m_displayDirty || m_displayImage.size() != QSize(cw, ch)) {
            updateDisplayImage();
        }
        QSGTexture* texture = window()->createTextureFromImage(m_displayImage);
        if (!texture) {
            if (isNewNode || !node->texture()) {
                delete node;
                m_uploadedRevision = 0;
                return nullptr;
            }
            node->setRect(0, 0, width(), height());
            return node;
        }
        texture->setFiltering(desiredFilter);
        texture->setMipmapFiltering(QSGTexture::None);
        node->setTexture(texture);
        node->setFiltering(desiredFilter);
        m_uploadedRevision = m_pixelsRevision;
        ++m_textureUploadCount;
    } else if (node->filtering() != desiredFilter) {
        if (node->texture()) {
            node->texture()->setFiltering(desiredFilter);
        }
        node->setFiltering(desiredFilter);
    }

    node->setRect(0, 0, width(), height());
    return node;
}

QStringList GoldenCanvasItem::fontFamilies() const {
    if (qobject_cast<QGuiApplication*>(QCoreApplication::instance()) == nullptr) {
        return {m_textFontFamily};
    }
    QStringList rawFams = QFontDatabase::families(QFontDatabase::Latin);
    if (rawFams.isEmpty()) {
        rawFams = QFontDatabase::families();
    }
    QStringList fams;
    fams.reserve(rawFams.size());
    for (const QString& fam : rawFams) {
        if (fam.compare(QStringLiteral("Phosphor"), Qt::CaseInsensitive) == 0 ||
            fam.compare(QStringLiteral("PowerlineSymbols"), Qt::CaseInsensitive) == 0) {
            continue;
        }
        fams.append(fam);
    }
    if (fams.isEmpty()) {
        fams.append(QFontDatabase::systemFont(QFontDatabase::GeneralFont).family());
    }
    return fams;
}

QString GoldenCanvasItem::textFontFamily() const {
    return m_textFontFamily;
}

void GoldenCanvasItem::setTextFontFamily(const QString& family) {
    if (!family.isEmpty() && m_textFontFamily != family) {
        m_textFontFamily = family;
        refreshTextBoxHeight();
        emit textOptionsChanged();
    }
}

int GoldenCanvasItem::textFontSize() const {
    return m_textFontSize;
}

int GoldenCanvasItem::textFontPixelSize() const {
    return textFontPixelSizeForPt(m_textFontSize);
}

void GoldenCanvasItem::setTextFontSize(int pt) {
    const int clamped = std::clamp(pt, 6, 200);
    if (m_textFontSize != clamped) {
        m_textFontSize = clamped;
        refreshTextBoxHeight();
        emit textOptionsChanged();
    }
}

bool GoldenCanvasItem::textBold() const {
    return m_textBold;
}

void GoldenCanvasItem::setTextBold(bool bold) {
    if (m_textBold != bold) {
        m_textBold = bold;
        refreshTextBoxHeight();
        emit textOptionsChanged();
    }
}

bool GoldenCanvasItem::textItalic() const {
    return m_textItalic;
}

void GoldenCanvasItem::setTextItalic(bool italic) {
    if (m_textItalic != italic) {
        m_textItalic = italic;
        refreshTextBoxHeight();
        emit textOptionsChanged();
    }
}

bool GoldenCanvasItem::textUnderline() const {
    return m_textUnderline;
}

void GoldenCanvasItem::setTextUnderline(bool underline) {
    if (m_textUnderline != underline) {
        m_textUnderline = underline;
        emit textOptionsChanged();
    }
}

bool GoldenCanvasItem::textStrike() const {
    return m_textStrike;
}

void GoldenCanvasItem::setTextStrike(bool strike) {
    if (m_textStrike != strike) {
        m_textStrike = strike;
        emit textOptionsChanged();
    }
}

int GoldenCanvasItem::textAlignment() const {
    return m_textAlignment;
}

void GoldenCanvasItem::setTextAlignment(int align) {
    const int clamped = std::clamp(align, 0, 2);
    if (m_textAlignment != clamped) {
        m_textAlignment = clamped;
        emit textOptionsChanged();
    }
}

bool GoldenCanvasItem::textOpaqueBackground() const {
    return m_textOpaqueBackground;
}

void GoldenCanvasItem::setTextOpaqueBackground(bool opaque) {
    if (m_textOpaqueBackground != opaque) {
        m_textOpaqueBackground = opaque;
        emit textOptionsChanged();
    }
}

QColor GoldenCanvasItem::textBackgroundColor() const {
    return m_textBackgroundColor;
}

void GoldenCanvasItem::setTextBackgroundColor(const QColor& color) {
    const QColor opaqueColor(color.red(), color.green(), color.blue(), 255);
    if (m_textBackgroundColor != opaqueColor) {
        m_textBackgroundColor = opaqueColor;
        emit textOptionsChanged();
    }
}

qreal GoldenCanvasItem::textRotation() const {
    return m_textRotation;
}

void GoldenCanvasItem::setTextRotation(qreal degrees) {
    qreal norm = std::fmod(degrees, 360.0);
    if (norm > 180.0) norm -= 360.0;
    if (norm < -180.0) norm += 360.0;
    if (!qFuzzyCompare(m_textRotation + 1.0, norm + 1.0)) {
        m_textRotation = norm;
        emit textBoxChanged();
        update();
    }
}

bool GoldenCanvasItem::textBoxActive() const {
    return m_textBoxActive;
}

QRect GoldenCanvasItem::textBoxRect() const {
    return m_textBoxRect;
}

QString GoldenCanvasItem::textContent() const {
    return m_textContent;
}

void GoldenCanvasItem::setTextContent(const QString& content) {
    if (m_textContent != content) {
        m_textContent = content;
        refreshTextBoxHeight();
        emit textBoxChanged();
    }
}

void GoldenCanvasItem::refreshTextBoxHeight() {
    if (!m_textBoxActive) {
        return;
    }
    const int boxW = std::max(24, m_textBoxRect.width());
    QFont font(m_textFontFamily);
    font.setPixelSize(textFontPixelSizeForPt(m_textFontSize));
    font.setBold(m_textBold);
    font.setItalic(m_textItalic);
    font.setUnderline(m_textUnderline);
    font.setStrikeOut(m_textStrike);

    QTextDocument doc;
    doc.setDocumentMargin(4.0);
    doc.setDefaultFont(font);
    QTextOption opt;
    opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    doc.setDefaultTextOption(opt);
    doc.setPlainText(m_textContent.isEmpty() ? QStringLiteral("M") : m_textContent);
    doc.setTextWidth(static_cast<qreal>(boxW));

    const int minH = std::max(28, static_cast<int>(std::ceil(doc.size().height())));
    if (m_textBoxRect.height() < minH) {
        m_textBoxRect.setHeight(minH);
        emit textBoxChanged();
    }
}

bool GoldenCanvasItem::beginTextBox(int x, int y) {
    if (isActiveLayerHidden()) {
        return false;
    }
    finishInProgressInteractions(true);
    if (m_cropActive) {
        cancelCrop();
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    const int clampedX = std::clamp(x, 0, std::max(0, cw - 1));
    const int clampedY = std::clamp(y, 0, std::max(0, ch - 1));
    const int initW = std::max(24, std::min(240, cw - clampedX));
    const int initH = std::max(80, m_textFontSize * 2);

    m_textBoxRect = QRect(clampedX, clampedY, initW, initH);
    m_textRotation = 0.0;
    m_textContent.clear();
    m_textBoxActive = true;
    refreshTextBoxHeight();
    emit textBoxChanged();
    update();
    return true;
}

void GoldenCanvasItem::resizeTextBox(int newWidth, int newHeight) {
    if (!m_textBoxActive) {
        return;
    }
    const int w = std::max(24, newWidth);
    QFont font(m_textFontFamily);
    font.setPixelSize(textFontPixelSizeForPt(m_textFontSize));
    font.setBold(m_textBold);
    font.setItalic(m_textItalic);
    font.setUnderline(m_textUnderline);
    font.setStrikeOut(m_textStrike);

    QTextDocument doc;
    doc.setDocumentMargin(4.0);
    doc.setDefaultFont(font);
    QTextOption opt;
    opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    doc.setDefaultTextOption(opt);
    doc.setPlainText(m_textContent.isEmpty() ? QStringLiteral("M") : m_textContent);
    doc.setTextWidth(static_cast<qreal>(w));

    const int docH = static_cast<int>(std::ceil(doc.size().height()));
    const int h = (newHeight > 0) ? std::max({28, newHeight, docH}) : std::max(28, docH);
    m_textBoxRect.setSize(QSize(w, h));
    emit textBoxChanged();
    update();
}

void GoldenCanvasItem::resizeTextBoxFromRightEdge(int newWidth) {
    if (!m_textBoxActive) {
        return;
    }
    const int w = std::max(24, newWidth);
    QFont font(m_textFontFamily);
    font.setPixelSize(textFontPixelSizeForPt(m_textFontSize));
    font.setBold(m_textBold);
    font.setItalic(m_textItalic);
    font.setUnderline(m_textUnderline);
    font.setStrikeOut(m_textStrike);

    QTextDocument doc;
    doc.setDocumentMargin(4.0);
    doc.setDefaultFont(font);
    QTextOption opt;
    opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    doc.setDefaultTextOption(opt);
    doc.setPlainText(m_textContent.isEmpty() ? QStringLiteral("M") : m_textContent);
    doc.setTextWidth(static_cast<qreal>(w));

    const int newH = std::max(28, static_cast<int>(std::ceil(doc.size().height())));
    const QRect oldRect = m_textBoxRect;
    if (std::abs(m_textRotation) <= 1e-4) {
        m_textBoxRect.setSize(QSize(w, newH));
    } else {
        const qreal rad = m_textRotation * 3.14159265358979323846 / 180.0;
        const qreal c = std::cos(rad);
        const qreal s = std::sin(rad);
        const qreal oldCx = oldRect.x() + oldRect.width() * 0.5;
        const qreal oldCy = oldRect.y() + oldRect.height() * 0.5;
        const qreal oldHalfW = oldRect.width() * 0.5;
        const qreal oldHalfH = oldRect.height() * 0.5;
        const qreal tlX = oldCx + (-oldHalfW) * c - (-oldHalfH) * s;
        const qreal tlY = oldCy + (-oldHalfW) * s + (-oldHalfH) * c;

        const qreal newHalfW = w * 0.5;
        const qreal newHalfH = newH * 0.5;
        const qreal newCx = tlX + newHalfW * c - newHalfH * s;
        const qreal newCy = tlY + newHalfW * s + newHalfH * c;
        m_textBoxRect = QRect(
            static_cast<int>(std::lround(newCx - newHalfW)),
            static_cast<int>(std::lround(newCy - newHalfH)),
            w, newH);
    }
    emit textBoxChanged();
    update();
}

void GoldenCanvasItem::moveTextBox(int x, int y) {
    if (!m_textBoxActive) {
        return;
    }
    const QPoint nextTopLeft(x, y);
    if (m_textBoxRect.topLeft() != nextTopLeft) {
        m_textBoxRect.moveTopLeft(nextTopLeft);
        emit textBoxChanged();
        update();
    }
}

bool GoldenCanvasItem::renderActiveTextBoxRgba(std::vector<uint8_t>& outRgba, int& outW, int& outH) const {
    const int boxW = std::max(1, m_textBoxRect.width());
    QFont font(m_textFontFamily);
    font.setPixelSize(textFontPixelSizeForPt(m_textFontSize));
    font.setBold(m_textBold);
    font.setItalic(m_textItalic);
    font.setUnderline(m_textUnderline);
    font.setStrikeOut(m_textStrike);

    QTextDocument doc;
    doc.setDocumentMargin(4.0);
    doc.setDefaultFont(font);
    QTextOption opt;
    if (m_textAlignment == 1) {
        opt.setAlignment(Qt::AlignHCenter);
    } else if (m_textAlignment == 2) {
        opt.setAlignment(Qt::AlignRight);
    } else {
        opt.setAlignment(Qt::AlignLeft);
    }
    opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    doc.setDefaultTextOption(opt);
    doc.setPlainText(m_textContent);
    doc.setTextWidth(static_cast<qreal>(boxW));

    const int docH = static_cast<int>(std::ceil(doc.size().height()));
    const int boxH = std::max({1, m_textBoxRect.height(), docH});

    QImage textImg(boxW, boxH, QImage::Format_RGBA8888);
    if (textImg.isNull()) {
        return false;
    }
    textImg.setDevicePixelRatio(1.0);
    textImg.setDotsPerMeterX(3780);
    textImg.setDotsPerMeterY(3780);
    const QColor bgFill(m_textBackgroundColor.red(), m_textBackgroundColor.green(), m_textBackgroundColor.blue(), 255);
    textImg.fill(m_textOpaqueBackground ? bgFill : QColor(0, 0, 0, 0));

    {
        QPainter tp(&textImg);
        tp.setRenderHint(QPainter::TextAntialiasing, true);
        QAbstractTextDocumentLayout::PaintContext ctx;
        ctx.palette.setColor(QPalette::Text, activeColor());
        doc.documentLayout()->draw(&tp, ctx);
    }

    outRgba.resize(static_cast<size_t>(boxW) * static_cast<size_t>(boxH) * 4ULL);
    for (int row = 0; row < boxH; ++row) {
        std::memcpy(outRgba.data() + static_cast<size_t>(row) * static_cast<size_t>(boxW) * 4ULL,
                    textImg.constScanLine(row),
                    static_cast<size_t>(boxW) * 4ULL);
    }
    outW = boxW;
    outH = boxH;
    return true;
}

void GoldenCanvasItem::cancelTextBox() {
    if (!m_textBoxActive && m_textContent.isEmpty()) {
        return;
    }
    m_textBoxActive = false;
    m_textRotation = 0.0;
    m_textContent.clear();
    emit textBoxChanged();
    update();
}

bool GoldenCanvasItem::commitTextBox() {
    if (!m_textBoxActive) {
        return false;
    }
    if (isActiveLayerHidden()) {
        emit hiddenLayerActionBlocked();
        return false;
    }
    if (m_textContent.isEmpty() && !m_textOpaqueBackground) {
        cancelTextBox();
        return false;
    }

    const int boxX = m_textBoxRect.x();
    const int boxY = m_textBoxRect.y();
    std::vector<uint8_t> rgba;
    int boxW = 0;
    int boxH = 0;
    if (!renderActiveTextBoxRgba(rgba, boxW, boxH)) {
        cancelTextBox();
        return false;
    }

    auto& activeCanvas = m_layerStack.activeLayer().canvas();
    const bool rotated = std::abs(m_textRotation) > 1e-4;
    golden::Rect estRect{boxX, boxY, boxW, boxH};
    if (rotated) {
        const double halfW = static_cast<double>(boxW) * 0.5;
        const double halfH = static_cast<double>(boxH) * 0.5;
        const double cx = static_cast<double>(boxX) + halfW;
        const double cy = static_cast<double>(boxY) + halfH;
        const double rad = m_textRotation * (3.14159265358979323846 / 180.0);
        const double extX = std::abs(halfW * std::cos(rad)) + std::abs(halfH * std::sin(rad)) + 2.0;
        const double extY = std::abs(halfW * std::sin(rad)) + std::abs(halfH * std::cos(rad)) + 2.0;
        const int x0 = static_cast<int>(std::floor(cx - extX));
        const int y0 = static_cast<int>(std::floor(cy - extY));
        const int x1 = static_cast<int>(std::ceil(cx + extX));
        const int y1 = static_cast<int>(std::ceil(cy + extY));
        estRect = {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
    }
    const golden::Rect targetRect = golden::intersectWithCanvas(
        estRect, activeCanvas.width(), activeCanvas.height());

    bool committed = false;
    if (targetRect.width > 0 && targetRect.height > 0) {
        const auto before = golden::extractBlock(activeCanvas, targetRect);
        const auto beforeMask = (m_layerStack.activeIndex() == 0) ? m_baseBackgroundMask : std::vector<uint8_t>{};
        if (!rotated) {
            golden::pasteBlock(activeCanvas, boxX, boxY, boxW, boxH, rgba, true);
            if (m_layerStack.activeIndex() == 0) {
                markUserPaintedLayer0Rect(boxX, boxY, boxW, boxH, rgba);
            }
        } else {
            golden::stampTransformedBuffer(
                activeCanvas, rgba.data(), boxW, boxH,
                static_cast<float>(boxX), static_cast<float>(boxY),
                static_cast<float>(boxW), static_cast<float>(boxH),
                static_cast<float>(m_textRotation), false, false, 1.0f);
            if (m_layerStack.activeIndex() == 0) {
                golden::Canvas scratch(targetRect.width, targetRect.height, {0, 0, 0, 0});
                golden::stampTransformedBuffer(
                    scratch, rgba.data(), boxW, boxH,
                    static_cast<float>(boxX - targetRect.x), static_cast<float>(boxY - targetRect.y),
                    static_cast<float>(boxW), static_cast<float>(boxH),
                    static_cast<float>(m_textRotation), false, false, 1.0f);
                markUserPaintedLayer0Rect(targetRect.x, targetRect.y, targetRect.width, targetRect.height, scratch.rawData());
            }
        }
        const auto after = golden::extractBlock(activeCanvas, targetRect);
        const bool pixelsChanged = (before != after);
        const bool maskChanged = (m_layerStack.activeIndex() == 0 && beforeMask != m_baseBackgroundMask);
        if (pixelsChanged || maskChanged) {
            std::unique_ptr<golden::Command> inner;
            if (pixelsChanged) {
                inner = std::make_unique<golden::PaintStrokeCommand>(
                    targetRect, before, after, static_cast<size_t>(m_layerStack.activeIndex()));
            }
            pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);
            const golden::Rect valid = m_layerStack.renderCompositeRegion(targetRect);
            const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
            m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
            m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
            m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
            invalidateLayerThumbnail(m_layerStack.activeIndex());
            m_isModified = true;
            emit lastStrokeChanged();
            emit isModifiedChanged();
            emit canUndoChanged();
            emit canRedoChanged();
            emit historyChanged();
            emit layersChanged();
            committed = true;
        }
    }

    m_textBoxActive = false;
    m_textRotation = 0.0;
    m_textContent.clear();
    emit textBoxChanged();
    markPixelsDirty();
    return committed;
}

bool GoldenCanvasItem::cropActive() const {
    return m_cropActive;
}

QRect GoldenCanvasItem::cropRect() const {
    return m_cropRect;
}

bool GoldenCanvasItem::showCanvas() const {
    return m_showCanvas;
}

void GoldenCanvasItem::setShowCanvas(bool show) {
    if (m_showCanvas != show) {
        m_showCanvas = show;
        if (!m_showCanvas) {
            clearHoverPixel();
        }
        emit showCanvasChanged();
        update();
    }
}

bool GoldenCanvasItem::canvasTransparent() const {
    return m_canvasTransparent;
}

class ToggleCanvasTransparentCommand : public golden::Command {
public:
    ToggleCanvasTransparentCommand(GoldenCanvasItem* owner, bool oldTransparent, bool newTransparent,
                                   std::vector<uint8_t> bgMask)
        : m_owner(owner),
          m_oldTransparent(oldTransparent),
          m_newTransparent(newTransparent),
          m_bgMask(std::move(bgMask)) {}

    void undo(golden::LayerStack& stack) override {
        applyState(stack, m_oldTransparent);
    }

    void redo(golden::LayerStack& stack) override {
        applyState(stack, m_newTransparent);
    }

    size_t memorySize() const override {
        return sizeof(*this) + m_bgMask.size();
    }

private:
    void applyState(golden::LayerStack& stack, bool transparent) {
        if (stack.layerCount() > 0) {
            auto& pixels = stack.layer(0).canvas().rawData();
            const size_t totalPx = static_cast<size_t>(stack.width()) * static_cast<size_t>(stack.height());
            if (m_bgMask.size() == totalPx && pixels.size() == totalPx * 4ULL) {
                const uint8_t val = transparent ? 0 : 255;
                for (size_t i = 0; i < totalPx; ++i) {
                    if (m_bgMask[i] == 1) {
                        pixels[i * 4ULL + 0] = val;
                        pixels[i * 4ULL + 1] = val;
                        pixels[i * 4ULL + 2] = val;
                        pixels[i * 4ULL + 3] = val;
                    }
                }
                stack.invalidate();
            }
        }
        if (m_owner) {
            m_owner->syncCanvasTransparentFromUndo(transparent, m_bgMask);
        }
    }

    QPointer<GoldenCanvasItem> m_owner;
    bool m_oldTransparent{false};
    bool m_newTransparent{false};
    std::vector<uint8_t> m_bgMask;
};

class MaskSnapshotCommand : public golden::Command {
public:
    MaskSnapshotCommand(GoldenCanvasItem* owner,
                        std::unique_ptr<golden::Command> inner,
                        std::vector<uint8_t> beforeMask,
                        std::vector<uint8_t> afterMask)
        : m_owner(owner),
          m_inner(std::move(inner)),
          m_beforeMask(std::move(beforeMask)),
          m_afterMask(std::move(afterMask)) {}

    void undo(golden::LayerStack& stack) override {
        if (m_inner) {
            m_inner->undo(stack);
        }
        if (m_owner) {
            m_owner->setBaseBackgroundMaskFromUndo(m_beforeMask);
        }
    }

    void redo(golden::LayerStack& stack) override {
        if (m_inner) {
            m_inner->redo(stack);
        }
        if (m_owner) {
            m_owner->setBaseBackgroundMaskFromUndo(m_afterMask);
        }
    }

    size_t memorySize() const override {
        return sizeof(*this) + (m_inner ? m_inner->memorySize() : 0) + m_beforeMask.size() + m_afterMask.size();
    }

private:
    QPointer<GoldenCanvasItem> m_owner;
    std::unique_ptr<golden::Command> m_inner;
    std::vector<uint8_t> m_beforeMask;
    std::vector<uint8_t> m_afterMask;
};

class MaskPatchCommand : public golden::Command {
public:
    MaskPatchCommand(GoldenCanvasItem* owner,
                     std::unique_ptr<golden::Command> inner,
                     golden::Rect rect,
                     std::vector<uint8_t> beforePatch,
                     std::vector<uint8_t> afterPatch)
        : m_owner(owner),
          m_inner(std::move(inner)),
          m_rect(rect),
          m_beforePatch(std::move(beforePatch)),
          m_afterPatch(std::move(afterPatch)) {}

    void undo(golden::LayerStack& stack) override {
        if (m_inner) {
            m_inner->undo(stack);
        }
        if (m_owner) {
            m_owner->applyMaskPatchFromUndo(m_rect, m_beforePatch);
        }
    }

    void redo(golden::LayerStack& stack) override {
        if (m_inner) {
            m_inner->redo(stack);
        }
        if (m_owner) {
            m_owner->applyMaskPatchFromUndo(m_rect, m_afterPatch);
        }
    }

    size_t memorySize() const override {
        return sizeof(*this) + (m_inner ? m_inner->memorySize() : 0) + m_beforePatch.size() + m_afterPatch.size();
    }

private:
    QPointer<GoldenCanvasItem> m_owner;
    std::unique_ptr<golden::Command> m_inner;
    golden::Rect m_rect;
    std::vector<uint8_t> m_beforePatch;
    std::vector<uint8_t> m_afterPatch;
};

class MaskLosslessTransformCommand : public golden::Command {
public:
    MaskLosslessTransformCommand(GoldenCanvasItem* owner,
                                 std::unique_ptr<golden::Command> inner,
                                 golden::CanvasTransformCommand::Type type)
        : m_owner(owner),
          m_inner(std::move(inner)),
          m_type(type) {}

    void undo(golden::LayerStack& stack) override {
        if (m_inner) {
            m_inner->undo(stack);
        }
        if (m_owner) {
            m_owner->applyMaskTransformFromUndo(static_cast<int>(m_type), true);
        }
    }

    void redo(golden::LayerStack& stack) override {
        if (m_inner) {
            m_inner->redo(stack);
        }
        if (m_owner) {
            m_owner->applyMaskTransformFromUndo(static_cast<int>(m_type), false);
        }
    }

    size_t memorySize() const override {
        return sizeof(*this) + (m_inner ? m_inner->memorySize() : 0);
    }

private:
    QPointer<GoldenCanvasItem> m_owner;
    std::unique_ptr<golden::Command> m_inner;
    golden::CanvasTransformCommand::Type m_type;
};

void GoldenCanvasItem::setBaseBackgroundMaskFromUndo(const std::vector<uint8_t>& bgMask) {
    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    if (bgMask.size() == totalPx) {
        m_baseBackgroundMask = bgMask;
    } else {
        syncBaseBackgroundMaskFromLayer0Alpha();
    }
}

void GoldenCanvasItem::applyMaskTransformFromUndo(int transformType, bool isUndo) {
    const auto type = static_cast<golden::CanvasTransformCommand::Type>(transformType);
    const int newW = m_layerStack.width();
    const int newH = m_layerStack.height();
    const size_t totalPx = static_cast<size_t>(std::max(0, newW)) * static_cast<size_t>(std::max(0, newH));
    if (m_baseBackgroundMask.size() != totalPx || newW <= 0 || newH <= 0) {
        syncBaseBackgroundMaskFromLayer0Alpha();
        return;
    }
    if (type == golden::CanvasTransformCommand::Type::Rotate90CW ||
        type == golden::CanvasTransformCommand::Type::Rotate90CCW) {
        const bool cw = (type == golden::CanvasTransformCommand::Type::Rotate90CW) ? !isUndo : isUndo;
        const int oldW = newH;
        const int oldH = newW;
        std::vector<uint8_t> rotMask(totalPx, 0);
        for (int y = 0; y < oldH; ++y) {
            for (int x = 0; x < oldW; ++x) {
                const int nx = cw ? (oldH - 1 - y) : y;
                const int ny = cw ? x : (oldW - 1 - x);
                rotMask[static_cast<size_t>(ny) * static_cast<size_t>(newW) + static_cast<size_t>(nx)] =
                    m_baseBackgroundMask[static_cast<size_t>(y) * static_cast<size_t>(oldW) + static_cast<size_t>(x)];
            }
        }
        m_baseBackgroundMask = std::move(rotMask);
    } else if (type == golden::CanvasTransformCommand::Type::FlipHorizontal ||
               type == golden::CanvasTransformCommand::Type::FlipVertical) {
        const bool horiz = (type == golden::CanvasTransformCommand::Type::FlipHorizontal);
        std::vector<uint8_t> flipMask(totalPx, 0);
        for (int y = 0; y < newH; ++y) {
            for (int x = 0; x < newW; ++x) {
                const int nx = horiz ? (newW - 1 - x) : x;
                const int ny = horiz ? y : (newH - 1 - y);
                flipMask[static_cast<size_t>(ny) * static_cast<size_t>(newW) + static_cast<size_t>(nx)] =
                    m_baseBackgroundMask[static_cast<size_t>(y) * static_cast<size_t>(newW) + static_cast<size_t>(x)];
            }
        }
        m_baseBackgroundMask = std::move(flipMask);
    }
}

void GoldenCanvasItem::applyMaskPatchFromUndo(const golden::Rect& rect, const std::vector<uint8_t>& patch) {
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    const size_t totalPx = static_cast<size_t>(std::max(0, cw)) * static_cast<size_t>(std::max(0, ch));
    if (rect.isEmpty() || m_baseBackgroundMask.size() != totalPx ||
        patch.size() < static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height)) {
        return;
    }
    const int x0 = std::max(0, rect.x);
    const int y0 = std::max(0, rect.y);
    const int x1 = std::min(cw, rect.x + rect.width);
    const int y1 = std::min(ch, rect.y + rect.height);
    for (int py = y0; py < y1; ++py) {
        const size_t dstOff = static_cast<size_t>(py) * static_cast<size_t>(cw) + static_cast<size_t>(x0);
        const size_t srcOff = static_cast<size_t>(py - rect.y) * static_cast<size_t>(rect.width) +
                              static_cast<size_t>(x0 - rect.x);
        std::memcpy(m_baseBackgroundMask.data() + dstOff, patch.data() + srcOff, static_cast<size_t>(x1 - x0));
    }
}

void GoldenCanvasItem::pushWithMaskPatch(std::unique_ptr<golden::Command> inner,
                                         const std::vector<uint8_t>& beforeMask,
                                         const std::vector<uint8_t>& afterMask) {
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    const size_t totalPx = static_cast<size_t>(std::max(0, cw)) * static_cast<size_t>(std::max(0, ch));
    if (beforeMask.size() != totalPx || afterMask.size() != totalPx || beforeMask == afterMask) {
        if (inner) {
            m_undoStack.push(std::move(inner));
        }
        return;
    }

    int minX = cw;
    int minY = ch;
    int maxX = -1;
    int maxY = -1;
    for (int y = 0; y < ch; ++y) {
        const size_t rowOff = static_cast<size_t>(y) * static_cast<size_t>(cw);
        for (int x = 0; x < cw; ++x) {
            if (beforeMask[rowOff + static_cast<size_t>(x)] != afterMask[rowOff + static_cast<size_t>(x)]) {
                minX = std::min(minX, x);
                minY = std::min(minY, y);
                maxX = std::max(maxX, x);
                maxY = std::max(maxY, y);
            }
        }
    }
    if (maxX < minX || maxY < minY) {
        if (inner) {
            m_undoStack.push(std::move(inner));
        }
        return;
    }

    const golden::Rect rect{minX, minY, maxX - minX + 1, maxY - minY + 1};
    const size_t patchSize = static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height);
    std::vector<uint8_t> beforePatch(patchSize);
    std::vector<uint8_t> afterPatch(patchSize);
    for (int row = 0; row < rect.height; ++row) {
        const size_t srcOff = static_cast<size_t>(rect.y + row) * static_cast<size_t>(cw) + static_cast<size_t>(rect.x);
        const size_t dstOff = static_cast<size_t>(row) * static_cast<size_t>(rect.width);
        std::memcpy(beforePatch.data() + dstOff, beforeMask.data() + srcOff, static_cast<size_t>(rect.width));
        std::memcpy(afterPatch.data() + dstOff, afterMask.data() + srcOff, static_cast<size_t>(rect.width));
    }

    m_undoStack.push(std::make_unique<MaskPatchCommand>(
        this, std::move(inner), rect, std::move(beforePatch), std::move(afterPatch)));
}

void GoldenCanvasItem::pushWithMaskSnapshot(std::unique_ptr<golden::Command> inner,
                                            std::vector<uint8_t> beforeMask,
                                            std::vector<uint8_t> afterMask) {
    m_undoStack.push(std::make_unique<MaskSnapshotCommand>(
        this, std::move(inner), std::move(beforeMask), std::move(afterMask)));
}

void GoldenCanvasItem::pushLosslessTransform(golden::CanvasTransformCommand::Type type) {
    m_undoStack.push(std::make_unique<MaskLosslessTransformCommand>(
        this, std::make_unique<golden::CanvasTransformCommand>(type), type));
}

bool GoldenCanvasItem::markWhiteFloodFillLayer0(int startX, int startY, std::vector<uint8_t>& outTouchMask) {
    if (m_layerStack.layerCount() == 0) {
        return false;
    }
    const auto& canvas = m_layerStack.layer(0).canvas();
    const int width = canvas.width();
    const int height = canvas.height();
    if (startX < 0 || startX >= width || startY < 0 || startY >= height) {
        return false;
    }
    const size_t totalPx = static_cast<size_t>(width) * static_cast<size_t>(height);
    if (m_baseBackgroundMask.size() != totalPx) {
        return false;
    }

    const auto& raw = canvas.rawData();
    const golden::Color target = canvas.pixel(startX, startY);
    const int tol = std::clamp(m_fillTolerance, 0, 255);
    const bool useClip = hasSelectionClip();
    const bool useClipMask = useClip && !m_selectionMask.empty() &&
                             m_selectionMask.size() >= static_cast<size_t>(m_selectionRect.width()) *
                                                       static_cast<size_t>(m_selectionRect.height());
    auto inClip = [&](int x, int y) -> bool {
        if (!useClip) return true;
        if (!m_selectionRect.contains(x, y)) return false;
        if (!useClipMask) return true;
        const size_t mIdx = static_cast<size_t>(y - m_selectionRect.y()) * static_cast<size_t>(m_selectionRect.width()) +
                            static_cast<size_t>(x - m_selectionRect.x());
        return m_selectionMask[mIdx] > 0;
    };
    if (!inClip(startX, startY)) {
        return false;
    }
    auto matches = [&](int x, int y) -> bool {
        if (!inClip(x, y)) return false;
        const size_t off = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4ULL;
        const int dr = std::abs(static_cast<int>(raw[off]) - static_cast<int>(target.r));
        const int dg = std::abs(static_cast<int>(raw[off + 1]) - static_cast<int>(target.g));
        const int db = std::abs(static_cast<int>(raw[off + 2]) - static_cast<int>(target.b));
        const int da = std::abs(static_cast<int>(raw[off + 3]) - static_cast<int>(target.a));
        return std::max({dr, dg, db, da}) <= tol;
    };

    outTouchMask.assign(totalPx, 0);
    bool touchedAny = false;

    if (!m_fillContiguous) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (matches(x, y)) {
                    const size_t idx = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
                    outTouchMask[idx] = 1;
                    if (m_baseBackgroundMask[idx] == 1) {
                        touchedAny = true;
                    }
                }
            }
        }
        return touchedAny;
    }

    std::vector<uint8_t> visited(totalPx, 0);
    auto canVisit = [&](int x, int y) -> bool {
        const size_t idx = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
        return !visited[idx] && matches(x, y);
    };

    struct Span { int l, r, y; };
    std::vector<Span> spans;
    spans.reserve(256);

    auto scanSpan = [&](int x, int y) {
        int lx = x;
        while (lx > 0 && canVisit(lx - 1, y)) --lx;
        int rx = x;
        while (rx + 1 < width && canVisit(rx + 1, y)) ++rx;
        for (int fx = lx; fx <= rx; ++fx) {
            const size_t idx = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(fx);
            visited[idx] = 1;
            outTouchMask[idx] = 1;
            if (m_baseBackgroundMask[idx] == 1) {
                touchedAny = true;
            }
        }
        spans.push_back({lx, rx, y});
    };

    if (!canVisit(startX, startY)) {
        return false;
    }
    scanSpan(startX, startY);

    while (!spans.empty()) {
        const Span sp = spans.back();
        spans.pop_back();
        const int nextY[2] = {sp.y - 1, sp.y + 1};
        for (int ny : nextY) {
            if (ny < 0 || ny >= height) continue;
            for (int x = sp.l; x <= sp.r; ++x) {
                if (canVisit(x, ny)) {
                    scanSpan(x, ny);
                }
            }
        }
    }
    return touchedAny;
}

void GoldenCanvasItem::resetBaseBackgroundMask(uint8_t fillVal) {
    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    m_baseBackgroundMask.assign(totalPx, fillVal);
}

void GoldenCanvasItem::syncBaseBackgroundMaskFromLayer0Alpha() {
    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    m_baseBackgroundMask.assign(totalPx, 0);
    if (m_layerStack.layerCount() == 0) {
        return;
    }
    const auto& raw = m_layerStack.layer(0).canvas().rawData();
    if (raw.size() != totalPx * 4ULL) {
        return;
    }
    for (size_t i = 0; i < totalPx; ++i) {
        m_baseBackgroundMask[i] = (raw[i * 4ULL + 3] == 0) ? 1 : 0;
    }
}

void GoldenCanvasItem::markUserPaintedLayer0FromDiff(const std::vector<uint8_t>& before,
                                                     const std::vector<uint8_t>& after) {
    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    if (m_baseBackgroundMask.size() != totalPx || before.size() != totalPx * 4ULL || after.size() != totalPx * 4ULL) {
        return;
    }
    for (size_t i = 0; i < totalPx; ++i) {
        const size_t off = i * 4ULL;
        if (after[off + 3] > 0 &&
            (before[off] != after[off] || before[off + 1] != after[off + 1] ||
             before[off + 2] != after[off + 2] || before[off + 3] != after[off + 3])) {
            m_baseBackgroundMask[i] = 0;
        }
    }
}

void GoldenCanvasItem::markUserPaintedLayer0Rect(int x, int y, int w, int h, const std::vector<uint8_t>& rgba) {
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    const size_t totalPx = static_cast<size_t>(std::max(0, cw)) * static_cast<size_t>(std::max(0, ch));
    if (w <= 0 || h <= 0 || m_baseBackgroundMask.size() != totalPx ||
        rgba.size() < static_cast<size_t>(w) * static_cast<size_t>(h) * 4ULL) {
        return;
    }
    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min(cw, x + w);
    const int y1 = std::min(ch, y + h);
    for (int py = y0; py < y1; ++py) {
        const int sy = py - y;
        for (int px = x0; px < x1; ++px) {
            const int sx = px - x;
            const size_t sIdx = (static_cast<size_t>(sy) * static_cast<size_t>(w) + static_cast<size_t>(sx)) * 4ULL;
            if (rgba[sIdx + 3] > 0) {
                m_baseBackgroundMask[static_cast<size_t>(py) * static_cast<size_t>(cw) + static_cast<size_t>(px)] = 0;
            }
        }
    }
}

void GoldenCanvasItem::markErasedToBackgroundLayer0FromDiff(const std::vector<uint8_t>& before,
                                                             const std::vector<uint8_t>& after) {
    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    if (m_baseBackgroundMask.size() != totalPx || before.size() != totalPx * 4ULL || after.size() != totalPx * 4ULL) {
        return;
    }
    for (size_t i = 0; i < totalPx; ++i) {
        const size_t off = i * 4ULL;
        const bool isBgAfter = m_canvasTransparent
            ? (after[off + 3] == 0)
            : (after[off] == 255 && after[off + 1] == 255 && after[off + 2] == 255 && after[off + 3] == 255);
        if (isBgAfter &&
            (before[off] != after[off] || before[off + 1] != after[off + 1] ||
             before[off + 2] != after[off + 2] || before[off + 3] != after[off + 3])) {
            m_baseBackgroundMask[i] = 1;
        }
    }
}

void GoldenCanvasItem::markClearedRectToBackgroundLayer0(const golden::Rect& rect, const std::vector<uint8_t>& mask) {
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    const size_t totalPx = static_cast<size_t>(std::max(0, cw)) * static_cast<size_t>(std::max(0, ch));
    if (rect.width <= 0 || rect.height <= 0 || m_baseBackgroundMask.size() != totalPx) {
        return;
    }
    const golden::Rect clipped = golden::intersectWithCanvas(rect, cw, ch);
    if (clipped.isEmpty()) {
        return;
    }
    const bool useMask = mask.size() >= static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height);
    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            if (useMask) {
                const size_t mIdx = static_cast<size_t>(y - rect.y) * static_cast<size_t>(rect.width) +
                                    static_cast<size_t>(x - rect.x);
                if (mask[mIdx] < 255) {
                    continue;
                }
            }
            m_baseBackgroundMask[static_cast<size_t>(y) * static_cast<size_t>(cw) + static_cast<size_t>(x)] = 1;
        }
    }
}

golden::Color GoldenCanvasItem::activeEraseColor() const {
    return (m_layerStack.activeIndex() == 0 && !m_canvasTransparent)
        ? golden::Color{255, 255, 255, 255}
        : golden::Color{0, 0, 0, 0};
}

void GoldenCanvasItem::finishInProgressInteractions(bool commitStroke) {
    m_tabletStrokeActive = false;
    if (m_isPainting) {
        if (commitStroke) {
            endStroke();
        } else {
            m_isPainting = false;
            m_brush.abortStroke();
            m_brush.setTouchedMask(nullptr, 0, 0);
            m_strokeStartData.clear();
            m_strokeStartData.shrink_to_fit();
            m_strokeTouchMask.clear();
            m_strokeTouchMask.shrink_to_fit();
        }
    }
    if (m_isRightErasing) {
        if (commitStroke) {
            endRightErase();
        } else {
            m_isRightErasing = false;
            m_rightEraseStartData.clear();
            m_rightEraseStartData.shrink_to_fit();
        }
    }
    m_isCreatingShape = false;
    m_isSelecting = false;
    m_isMovingSelection = false;
    m_initialMoveLassoPolygon.clear();
    if (m_isLassoSelecting || !m_lassoPoints.empty()) {
        m_isLassoSelecting = false;
        m_lassoPoints.clear();
        emit lassoPreviewChanged();
    }
}

bool GoldenCanvasItem::isPointInsideSelectionOrHandles(qreal x, qreal y) const {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return false;
    }
    const QPointF pivot(m_selectionRect.x() + m_selectionRect.width() * 0.5,
                        m_selectionRect.y() + m_selectionRect.height() * 0.5);
    const QPointF local = rotatePointAround(QPointF(x, y), pivot, -m_selectionRotation);
    const int ix = static_cast<int>(std::floor(local.x()));
    const int iy = static_cast<int>(std::floor(local.y()));
    if (m_selectionRect.contains(ix, iy)) {
        return true;
    }
    if (!m_lassoPolygon.empty()) {
        return false;
    }
    const qreal halfC = std::max<qreal>(1.0, 5.0 / std::max<qreal>(0.01, m_zoom) + 0.5);
    const QRectF r(m_selectionRect);
    const QPointF handles[8] = {
        r.topLeft(), r.topRight(), r.bottomLeft(), r.bottomRight(),
        QPointF(r.center().x(), r.top()), QPointF(r.center().x(), r.bottom()),
        QPointF(r.left(), r.center().y()), QPointF(r.right(), r.center().y())
    };
    const qreal px = local.x() + 0.5;
    const qreal py = local.y() + 0.5;
    for (const auto& hp : handles) {
        if (std::abs(px - hp.x()) <= halfC && std::abs(py - hp.y()) <= halfC) {
            return true;
        }
    }
    return false;
}

void GoldenCanvasItem::syncCanvasTransparentFromUndo(bool transparent, const std::vector<uint8_t>& bgMask) {
    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    if (bgMask.size() == totalPx) {
        m_baseBackgroundMask = bgMask;
    }
    if (m_canvasTransparent != transparent) {
        m_canvasTransparent = transparent;
        emit canvasTransparentChanged();
    }
}

void GoldenCanvasItem::setCanvasTransparent(bool transparent) {
    if (m_canvasTransparent == transparent) {
        return;
    }
    const bool oldTransparent = m_canvasTransparent;
    m_canvasTransparent = transparent;

    const size_t totalPx = static_cast<size_t>(std::max(0, m_layerStack.width())) *
                           static_cast<size_t>(std::max(0, m_layerStack.height()));
    if (m_baseBackgroundMask.size() != totalPx) {
        syncBaseBackgroundMaskFromLayer0Alpha();
    }

    if (m_layerStack.layerCount() > 0) {
        auto& pixels = m_layerStack.layer(0).canvas().rawData();
        if (pixels.size() == totalPx * 4ULL) {
            const uint8_t val = transparent ? 0 : 255;
            for (size_t i = 0; i < totalPx; ++i) {
                if (m_baseBackgroundMask[i] == 1) {
                    pixels[i * 4ULL + 0] = val;
                    pixels[i * 4ULL + 1] = val;
                    pixels[i * 4ULL + 2] = val;
                    pixels[i * 4ULL + 3] = val;
                }
            }
        }
        m_layerStack.invalidate();
        invalidateLayerThumbnail(0);
    }

    m_undoStack.push(std::make_unique<ToggleCanvasTransparentCommand>(
        this, oldTransparent, transparent, m_baseBackgroundMask));
    m_isModified = true;
    emit canvasTransparentChanged();
    emit isModifiedChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    markPixelsDirty();
}

int GoldenCanvasItem::cropAspectPreset() const {
    return m_cropAspectPreset;
}

bool GoldenCanvasItem::cropLockAspect() const {
    return m_cropLockAspect;
}

qreal GoldenCanvasItem::activeCropAspectRatio() const {
    switch (m_cropAspectPreset) {
    case 1:
        return static_cast<qreal>(std::max(1, m_layerStack.width())) /
               static_cast<qreal>(std::max(1, m_layerStack.height()));
    case 2: return 1.0;
    case 3: return 4.0 / 3.0;
    case 4: return 3.0 / 2.0;
    case 5: return 16.0 / 9.0;
    case 6: return 9.0 / 16.0;
    case 7: return 2.0 / 3.0;
    default:
        return (m_cropCustomRatio > 0.0) ? m_cropCustomRatio : 1.0;
    }
}

void GoldenCanvasItem::setCropAspectPreset(int preset) {
    const int clamped = std::clamp(preset, 0, 7);
    const bool nextLock = (clamped != 0);
    const bool changed = (m_cropAspectPreset != clamped) || (m_cropLockAspect != nextLock);
    m_cropAspectPreset = clamped;
    m_cropLockAspect = nextLock;

    if (m_cropActive && clamped != 0) {
        const int cw = std::max(1, m_layerStack.width());
        const int ch = std::max(1, m_layerStack.height());
        const qreal ratio = activeCropAspectRatio();
        int w = cw;
        int h = ch;
        if (static_cast<qreal>(cw) / static_cast<qreal>(ch) >= ratio) {
            h = ch;
            w = std::clamp(static_cast<int>(std::lround(static_cast<qreal>(h) * ratio)), 1, cw);
        } else {
            w = cw;
            h = std::clamp(static_cast<int>(std::lround(static_cast<qreal>(w) / ratio)), 1, ch);
        }
        const int x = (cw - w) / 2;
        const int y = (ch - h) / 2;
        m_cropRect = QRect(x, y, w, h);
        emit cropChanged();
        update();
        return;
    }
    if (changed) {
        emit cropChanged();
    }
}

void GoldenCanvasItem::setCropLockAspect(bool lock) {
    if (lock) {
        if (m_cropAspectPreset == 0 && m_cropRect.width() > 0 && m_cropRect.height() > 0) {
            m_cropCustomRatio = static_cast<qreal>(m_cropRect.width()) / static_cast<qreal>(m_cropRect.height());
        }
        if (!m_cropLockAspect) {
            m_cropLockAspect = true;
            emit cropChanged();
        }
    } else {
        const bool changed = m_cropLockAspect || (m_cropAspectPreset != 0);
        m_cropLockAspect = false;
        m_cropAspectPreset = 0;
        if (changed) {
            emit cropChanged();
        }
    }
}

void GoldenCanvasItem::beginCrop() {
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    QRect initial(0, 0, cw, ch);
    if (m_hasSelection && m_selectionRect.isValid()) {
        const golden::Rect r = golden::intersectWithCanvas(
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()}, cw, ch);
        if (r.width > 0 && r.height > 0) {
            initial = QRect(r.x, r.y, r.width, r.height);
        }
    }
    m_cropRect = initial;
    m_cropAspectPreset = 0;
    m_cropLockAspect = false;
    m_cropCustomRatio = (initial.height() > 0)
        ? (static_cast<qreal>(initial.width()) / static_cast<qreal>(initial.height()))
        : 1.0;
    m_cropActive = true;
    if (m_tool != CropTool) {
        m_tool = CropTool;
        emit currentToolChanged();
    }
    emit cropChanged();
    update();
}

void GoldenCanvasItem::setCropRect(int x, int y, int width, int height) {
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    if (cw <= 0 || ch <= 0) {
        return;
    }
    const int cx = std::clamp(x, 0, cw - 1);
    const int cy = std::clamp(y, 0, ch - 1);
    const int maxW = cw - cx;
    const int maxH = ch - cy;
    const int w = std::clamp(width, 1, maxW);
    const int h = std::clamp(height, 1, maxH);
    const QRect next(cx, cy, w, h);
    if (m_cropRect != next) {
        m_cropRect = next;
        emit cropChanged();
        update();
    }
}

void GoldenCanvasItem::setCropDimensions(int width, int height, bool widthEdited) {
    if (!m_cropActive) {
        return;
    }
    const int cw = std::max(1, m_layerStack.width());
    const int ch = std::max(1, m_layerStack.height());
    if (!m_cropLockAspect) {
        const int w = std::clamp(width, 1, cw);
        const int h = std::clamp(height, 1, ch);
        const int x = std::clamp(m_cropRect.x(), 0, cw - w);
        const int y = std::clamp(m_cropRect.y(), 0, ch - h);
        setCropRect(x, y, w, h);
        return;
    }

    const qreal ratio = activeCropAspectRatio();
    int w = std::clamp(width, 1, cw);
    int h = std::clamp(height, 1, ch);
    if (widthEdited) {
        h = std::max(1, static_cast<int>(std::lround(static_cast<qreal>(w) / ratio)));
        if (h > ch) {
            h = ch;
            w = std::clamp(static_cast<int>(std::lround(static_cast<qreal>(h) * ratio)), 1, cw);
        }
    } else {
        w = std::max(1, static_cast<int>(std::lround(static_cast<qreal>(h) * ratio)));
        if (w > cw) {
            w = cw;
            h = std::clamp(static_cast<int>(std::lround(static_cast<qreal>(w) / ratio)), 1, ch);
        }
    }
    const int x = std::clamp(m_cropRect.x(), 0, cw - w);
    const int y = std::clamp(m_cropRect.y(), 0, ch - h);
    setCropRect(x, y, w, h);
}

void GoldenCanvasItem::resizeCropHandle(int modeX, int modeY, int canvasX, int canvasY, const QRect& startRect) {
    if (!m_cropActive) {
        return;
    }
    const int cw = std::max(1, m_layerStack.width());
    const int ch = std::max(1, m_layerStack.height());
    const int left0 = startRect.x();
    const int top0 = startRect.y();
    const int right0 = startRect.x() + startRect.width();
    const int bottom0 = startRect.y() + startRect.height();

    if (!m_cropLockAspect) {
        int nx = left0;
        int ny = top0;
        int nw = startRect.width();
        int nh = startRect.height();

        if (modeX == -1) {
            nx = std::clamp(canvasX, 0, right0 - 1);
            nw = right0 - nx;
        } else if (modeX == 1) {
            const int newRight = std::clamp(canvasX, left0 + 1, cw);
            nw = newRight - left0;
        }

        if (modeY == -1) {
            ny = std::clamp(canvasY, 0, bottom0 - 1);
            nh = bottom0 - ny;
        } else if (modeY == 1) {
            const int newBottom = std::clamp(canvasY, top0 + 1, ch);
            nh = newBottom - top0;
        }

        setCropRect(nx, ny, nw, nh);
        return;
    }

    const qreal ratio = activeCropAspectRatio();
    if (modeX != 0 && modeY != 0) {
        const int anchorX = (modeX == -1) ? right0 : left0;
        const int anchorY = (modeY == -1) ? bottom0 : top0;
        const int maxW = (modeX == -1) ? anchorX : (cw - anchorX);
        const int maxH = (modeY == -1) ? anchorY : (ch - anchorY);

        const int rawW = (modeX == -1) ? (anchorX - std::clamp(canvasX, 0, anchorX - 1))
                                       : (std::clamp(canvasX, anchorX + 1, cw) - anchorX);
        const int rawH = (modeY == -1) ? (anchorY - std::clamp(canvasY, 0, anchorY - 1))
                                       : (std::clamp(canvasY, anchorY + 1, ch) - anchorY);

        qreal targetW = static_cast<qreal>(std::max(1, rawW));
        qreal targetH = targetW / ratio;
        if (std::abs(rawH - startRect.height()) > std::abs(rawW - startRect.width())) {
            targetH = static_cast<qreal>(std::max(1, rawH));
            targetW = targetH * ratio;
        }

        if (targetW > maxW) {
            targetW = static_cast<qreal>(maxW);
            targetH = targetW / ratio;
        }
        if (targetH > maxH) {
            targetH = static_cast<qreal>(maxH);
            targetW = targetH * ratio;
        }

        const int nw = std::clamp(static_cast<int>(std::lround(targetW)), 1, std::max(1, maxW));
        const int nh = std::clamp(static_cast<int>(std::lround(targetH)), 1, std::max(1, maxH));
        const int nx = (modeX == -1) ? (anchorX - nw) : anchorX;
        const int ny = (modeY == -1) ? (anchorY - nh) : anchorY;
        setCropRect(nx, ny, nw, nh);
        return;
    }

    if (modeX != 0) {
        const int anchorX = (modeX == -1) ? right0 : left0;
        const int maxW = (modeX == -1) ? anchorX : (cw - anchorX);
        const int rawW = (modeX == -1) ? (anchorX - std::clamp(canvasX, 0, anchorX - 1))
                                       : (std::clamp(canvasX, anchorX + 1, cw) - anchorX);
        qreal targetW = std::min<qreal>(static_cast<qreal>(std::max(1, rawW)), static_cast<qreal>(maxW));
        qreal targetH = targetW / ratio;
        if (targetH > ch) {
            targetH = static_cast<qreal>(ch);
            targetW = targetH * ratio;
        }
        const int nw = std::clamp(static_cast<int>(std::lround(targetW)), 1, std::max(1, maxW));
        const int nh = std::clamp(static_cast<int>(std::lround(targetH)), 1, ch);
        const int nx = (modeX == -1) ? (anchorX - nw) : anchorX;
        const int centerY = top0 + startRect.height() / 2;
        const int ny = std::clamp(centerY - nh / 2, 0, ch - nh);
        setCropRect(nx, ny, nw, nh);
        return;
    }

    if (modeY != 0) {
        const int anchorY = (modeY == -1) ? bottom0 : top0;
        const int maxH = (modeY == -1) ? anchorY : (ch - anchorY);
        const int rawH = (modeY == -1) ? (anchorY - std::clamp(canvasY, 0, anchorY - 1))
                                       : (std::clamp(canvasY, anchorY + 1, ch) - anchorY);
        qreal targetH = std::min<qreal>(static_cast<qreal>(std::max(1, rawH)), static_cast<qreal>(maxH));
        qreal targetW = targetH * ratio;
        if (targetW > cw) {
            targetW = static_cast<qreal>(cw);
            targetH = targetW / ratio;
        }
        const int nw = std::clamp(static_cast<int>(std::lround(targetW)), 1, cw);
        const int nh = std::clamp(static_cast<int>(std::lround(targetH)), 1, std::max(1, maxH));
        const int centerX = left0 + startRect.width() / 2;
        const int nx = std::clamp(centerX - nw / 2, 0, cw - nw);
        const int ny = (modeY == -1) ? (anchorY - nh) : anchorY;
        setCropRect(nx, ny, nw, nh);
    }
}


bool GoldenCanvasItem::applyCrop() {
    finishInProgressInteractions(true);
    if (!m_cropActive) {
        return false;
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    const int oldW = m_layerStack.width();
    const int oldH = m_layerStack.height();
    const golden::Rect r{m_cropRect.x(), m_cropRect.y(), m_cropRect.width(), m_cropRect.height()};

    std::vector<std::vector<uint8_t>> before(m_layerStack.layerCount());
    for (size_t i = 0; i < m_layerStack.layerCount(); ++i) {
        before[i] = m_layerStack.layer(i).canvas().rawData();
    }

    if (!m_layerStack.crop(r)) {
        if (!m_layerStack.lastError().empty()) {
            setLastError(QString::fromStdString(m_layerStack.lastError()));
        }
        return false;
    }

    const bool changed = (r.x != 0 || r.y != 0 || r.width != oldW || r.height != oldH);
    if (changed) {
        const auto beforeMask = m_baseBackgroundMask;
        if (m_baseBackgroundMask.size() == static_cast<size_t>(oldW) * static_cast<size_t>(oldH)) {
            std::vector<uint8_t> croppedMask(static_cast<size_t>(r.width) * static_cast<size_t>(r.height), 0);
            for (int row = 0; row < r.height; ++row) {
                std::memcpy(croppedMask.data() + static_cast<size_t>(row) * static_cast<size_t>(r.width),
                            m_baseBackgroundMask.data() + static_cast<size_t>(r.y + row) * static_cast<size_t>(oldW) + static_cast<size_t>(r.x),
                            static_cast<size_t>(r.width));
            }
            m_baseBackgroundMask = std::move(croppedMask);
        } else {
            syncBaseBackgroundMaskFromLayer0Alpha();
        }
        std::vector<std::vector<uint8_t>> after(m_layerStack.layerCount());
        for (size_t i = 0; i < m_layerStack.layerCount(); ++i) {
            after[i] = m_layerStack.layer(i).canvas().rawData();
        }
        auto cmd = std::make_unique<golden::CanvasTransformCommand>(
            golden::CanvasTransformCommand::Type::Crop,
            oldW, oldH, std::move(before),
            m_layerStack.width(), m_layerStack.height(), std::move(after));
        pushWithMaskSnapshot(std::move(cmd), beforeMask, m_baseBackgroundMask);
        m_isModified = true;
        emit isModifiedChanged();
    }

    m_cropActive = false;
    m_hasLastPaintedPoint = false;
    clearSelection();
    if (m_tool == CropTool) {
        m_tool = MarkerTool;
        emit currentToolChanged();
    }

    setWidth(m_layerStack.width());
    setHeight(m_layerStack.height());
    invalidateAllLayerThumbnails();
    markPixelsDirty();

    emit cropChanged();
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    updateZoomLimits();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    return true;
}

void GoldenCanvasItem::cancelCrop() {
    const bool wasActive = m_cropActive;
    m_cropActive = false;
    if (m_tool == CropTool) {
        m_tool = MarkerTool;
        emit currentToolChanged();
    }
    if (wasActive) {
        emit cropChanged();
        update();
    }
}

bool GoldenCanvasItem::cropToSelection() {
    if (!m_hasSelection || m_selectionRect.isEmpty()) {
        return false;
    }
    QRect savedSelection = m_selectionRect;
    if (m_hasFloatingSelection && isFloatingTransformed()) {
        const golden::Rect bounds = floatingDestinationBounds();
        savedSelection = QRect(bounds.x, bounds.y, bounds.width, bounds.height);
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    const golden::Rect r = golden::intersectWithCanvas(
        {savedSelection.x(), savedSelection.y(), savedSelection.width(), savedSelection.height()},
        m_layerStack.width(), m_layerStack.height());
    if (r.width <= 0 || r.height <= 0) {
        return false;
    }
    m_cropRect = QRect(r.x, r.y, r.width, r.height);
    m_cropActive = true;
    return applyCrop();
}


int GoldenCanvasItem::shapeType() const {
    return m_shapeType;
}

void GoldenCanvasItem::setShapeType(int type) {
    const int clamped = std::clamp(type, 0, static_cast<int>(golden::ShapeType::CloudSpeechBubble));
    if (m_shapeType != clamped) {
        m_shapeType = clamped;
        m_shapeUseExplicitPoints = false;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            emit shapeBoxChanged();
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::shapeIsOpen() const {
    return golden::isOpenLineOrCurve(
        static_cast<golden::ShapeType>(std::clamp(m_shapeType, 0, static_cast<int>(golden::ShapeType::CloudSpeechBubble))));
}

bool GoldenCanvasItem::shapeHasStroke() const {
    return m_shapeHasStroke;
}

void GoldenCanvasItem::setShapeHasStroke(bool enabled) {
    if (m_shapeHasStroke != enabled) {
        m_shapeHasStroke = enabled;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

int GoldenCanvasItem::shapeStrokeWidth() const {
    return m_shapeStrokeWidth;
}

void GoldenCanvasItem::setShapeStrokeWidth(int width) {
    const int clamped = std::clamp(width, 1, 100);
    if (m_shapeStrokeWidth != clamped) {
        m_shapeStrokeWidth = clamped;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

QColor GoldenCanvasItem::shapeStrokeColor() const {
    return QColor(m_shapeStrokeColor.r, m_shapeStrokeColor.g, m_shapeStrokeColor.b, m_shapeStrokeColor.a);
}

void GoldenCanvasItem::setShapeStrokeColor(const QColor& color) {
    const golden::Color c{
        static_cast<uint8_t>(color.red()),
        static_cast<uint8_t>(color.green()),
        static_cast<uint8_t>(color.blue()),
        static_cast<uint8_t>(color.alpha())
    };
    if (m_shapeStrokeColor != c) {
        m_shapeStrokeColor = c;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

int GoldenCanvasItem::shapeStrokeOpacity() const {
    return m_shapeStrokeOpacity;
}

void GoldenCanvasItem::setShapeStrokeOpacity(int opacity) {
    const int clamped = std::clamp(opacity, 0, 100);
    if (m_shapeStrokeOpacity != clamped) {
        m_shapeStrokeOpacity = clamped;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::shapeHasFill() const {
    return m_shapeHasFill;
}

void GoldenCanvasItem::setShapeHasFill(bool enabled) {
    if (m_shapeHasFill != enabled) {
        m_shapeHasFill = enabled;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

QColor GoldenCanvasItem::shapeFillColor() const {
    return QColor(m_shapeFillColor.r, m_shapeFillColor.g, m_shapeFillColor.b, m_shapeFillColor.a);
}

void GoldenCanvasItem::setShapeFillColor(const QColor& color) {
    const golden::Color c{
        static_cast<uint8_t>(color.red()),
        static_cast<uint8_t>(color.green()),
        static_cast<uint8_t>(color.blue()),
        static_cast<uint8_t>(color.alpha())
    };
    if (m_shapeFillColor != c) {
        m_shapeFillColor = c;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

int GoldenCanvasItem::shapeFillOpacity() const {
    return m_shapeFillOpacity;
}

void GoldenCanvasItem::setShapeFillOpacity(int opacity) {
    const int clamped = std::clamp(opacity, 0, 100);
    if (m_shapeFillOpacity != clamped) {
        m_shapeFillOpacity = clamped;
        emit shapeOptionsChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

qreal GoldenCanvasItem::shapeRotation() const {
    return m_shapeRotation;
}

void GoldenCanvasItem::setShapeRotation(qreal degrees) {
    qreal norm = std::fmod(degrees, 360.0);
    if (norm > 180.0) norm -= 360.0;
    if (norm < -180.0) norm += 360.0;
    if (!qFuzzyCompare(m_shapeRotation + 1.0, norm + 1.0)) {
        m_shapeRotation = norm;
        emit shapeBoxChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::shapeFlipH() const {
    return m_shapeFlipH;
}

void GoldenCanvasItem::setShapeFlipH(bool flip) {
    if (m_shapeFlipH != flip) {
        m_shapeFlipH = flip;
        const int cnt = shapeControlPointCount();
        if (m_shapeBoxActive && cnt > 0) {
            const bool wasExplicit = m_shapeUseExplicitPoints;
            if (!m_shapeUseExplicitPoints) {
                initDefaultCurvePointsFromBox();
                m_shapeUseExplicitPoints = true;
            }
            if (std::abs(m_shapeRotation) > 1e-4) {
                const QPointF oldPivot = wasExplicit
                    ? ((m_shapePoints[0] + m_shapePoints[cnt - 1]) * 0.5)
                    : QPointF(m_shapeBoxRect.x() + m_shapeBoxRect.width() * 0.5,
                              m_shapeBoxRect.y() + m_shapeBoxRect.height() * 0.5);
                for (int i = 0; i < cnt; ++i) {
                    m_shapePoints[i] = rotatePointAround(m_shapePoints[i], oldPivot, m_shapeRotation);
                }
                m_shapeRotation = 0.0;
            }
            qreal minX = m_shapePoints[0].x();
            qreal maxX = minX;
            for (int i = 1; i < cnt; ++i) {
                minX = std::min(minX, m_shapePoints[i].x());
                maxX = std::max(maxX, m_shapePoints[i].x());
            }
            const qreal cx = (minX + maxX) * 0.5;
            for (int i = 0; i < cnt; ++i) {
                m_shapePoints[i].setX(cx - (m_shapePoints[i].x() - cx));
            }
            qreal minY = m_shapePoints[0].y();
            qreal maxY = minY;
            for (int i = 1; i < cnt; ++i) {
                minY = std::min(minY, m_shapePoints[i].y());
                maxY = std::max(maxY, m_shapePoints[i].y());
            }
            const int bx = static_cast<int>(std::floor(minX));
            const int by = static_cast<int>(std::floor(minY));
            m_shapeBoxRect = QRect(bx, by, std::max(1, static_cast<int>(std::ceil(maxX)) - bx),
                                   std::max(1, static_cast<int>(std::ceil(maxY)) - by));
        }
        emit shapeBoxChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::shapeFlipV() const {
    return m_shapeFlipV;
}

void GoldenCanvasItem::setShapeFlipV(bool flip) {
    if (m_shapeFlipV != flip) {
        m_shapeFlipV = flip;
        const int cnt = shapeControlPointCount();
        if (m_shapeBoxActive && cnt > 0) {
            const bool wasExplicit = m_shapeUseExplicitPoints;
            if (!m_shapeUseExplicitPoints) {
                initDefaultCurvePointsFromBox();
                m_shapeUseExplicitPoints = true;
            }
            if (std::abs(m_shapeRotation) > 1e-4) {
                const QPointF oldPivot = wasExplicit
                    ? ((m_shapePoints[0] + m_shapePoints[cnt - 1]) * 0.5)
                    : QPointF(m_shapeBoxRect.x() + m_shapeBoxRect.width() * 0.5,
                              m_shapeBoxRect.y() + m_shapeBoxRect.height() * 0.5);
                for (int i = 0; i < cnt; ++i) {
                    m_shapePoints[i] = rotatePointAround(m_shapePoints[i], oldPivot, m_shapeRotation);
                }
                m_shapeRotation = 0.0;
            }
            qreal minY = m_shapePoints[0].y();
            qreal maxY = minY;
            for (int i = 1; i < cnt; ++i) {
                minY = std::min(minY, m_shapePoints[i].y());
                maxY = std::max(maxY, m_shapePoints[i].y());
            }
            const qreal cy = (minY + maxY) * 0.5;
            for (int i = 0; i < cnt; ++i) {
                m_shapePoints[i].setY(cy - (m_shapePoints[i].y() - cy));
            }
            qreal minX = m_shapePoints[0].x();
            qreal maxX = minX;
            for (int i = 1; i < cnt; ++i) {
                minX = std::min(minX, m_shapePoints[i].x());
                maxX = std::max(maxX, m_shapePoints[i].x());
            }
            const int bx = static_cast<int>(std::floor(minX));
            const int by = static_cast<int>(std::floor(minY));
            m_shapeBoxRect = QRect(bx, by, std::max(1, static_cast<int>(std::ceil(maxX)) - bx),
                                   std::max(1, static_cast<int>(std::ceil(maxY)) - by));
        }
        emit shapeBoxChanged();
        if (m_shapeBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::shapeBoxActive() const {
    return m_shapeBoxActive;
}

QRect GoldenCanvasItem::shapeBoxRect() const {
    return m_shapeBoxRect;
}

int GoldenCanvasItem::shapeControlPointCount() const {
    if (m_shapeType == static_cast<int>(golden::ShapeType::QuadraticCurve)) {
        return 3;
    }
    if (m_shapeType == static_cast<int>(golden::ShapeType::CubicCurve)) {
        return 4;
    }
    if (m_shapeType == static_cast<int>(golden::ShapeType::FivePointCurve)) {
        return 5;
    }
    return 0;
}

void GoldenCanvasItem::initDefaultCurvePointsFromBox() {
    const qreal x = static_cast<qreal>(m_shapeBoxRect.x());
    const qreal y = static_cast<qreal>(m_shapeBoxRect.y());
    const qreal w = static_cast<qreal>(std::max(1, m_shapeBoxRect.width()));
    const qreal h = static_cast<qreal>(std::max(1, m_shapeBoxRect.height()));
    if (m_shapeType == static_cast<int>(golden::ShapeType::QuadraticCurve)) {
        m_shapePoints[0] = QPointF(x, y + h);
        m_shapePoints[1] = QPointF(x + w * 0.5, y);
        m_shapePoints[2] = QPointF(x + w, y + h);
        m_shapePoints[3] = m_shapePoints[2];
        m_shapePoints[4] = m_shapePoints[2];
    } else if (m_shapeType == static_cast<int>(golden::ShapeType::CubicCurve)) {
        m_shapePoints[0] = QPointF(x, y + h * 0.5);
        m_shapePoints[1] = QPointF(x + w * 0.33, y);
        m_shapePoints[2] = QPointF(x + w * 0.67, y + h);
        m_shapePoints[3] = QPointF(x + w, y + h * 0.5);
        m_shapePoints[4] = m_shapePoints[3];
    } else if (m_shapeType == static_cast<int>(golden::ShapeType::FivePointCurve)) {
        m_shapePoints[0] = QPointF(x, y + h * 0.5);
        m_shapePoints[1] = QPointF(x + w * 0.25, y);
        m_shapePoints[2] = QPointF(x + w * 0.50, y + h * 0.5);
        m_shapePoints[3] = QPointF(x + w * 0.75, y + h);
        m_shapePoints[4] = QPointF(x + w, y + h * 0.5);
    }
}

bool GoldenCanvasItem::shapeUseExplicitPoints() const {
    return m_shapeUseExplicitPoints;
}

QVariantList GoldenCanvasItem::shapeControlPoints() const {
    QVariantList out;
    const int cnt = shapeControlPointCount();
    if (!m_shapeBoxActive || cnt == 0) {
        return out;
    }
    if (m_shapeUseExplicitPoints) {
        for (int i = 0; i < cnt; ++i) {
            out.append(m_shapePoints[i]);
        }
        return out;
    }
    const qreal x = static_cast<qreal>(m_shapeBoxRect.x());
    const qreal y = static_cast<qreal>(m_shapeBoxRect.y());
    const qreal w = static_cast<qreal>(std::max(1, m_shapeBoxRect.width()));
    const qreal h = static_cast<qreal>(std::max(1, m_shapeBoxRect.height()));
    if (cnt == 3) {
        out.append(QPointF(x, y + h));
        out.append(QPointF(x + w * 0.5, y));
        out.append(QPointF(x + w, y + h));
    } else if (cnt == 4) {
        out.append(QPointF(x, y + h * 0.5));
        out.append(QPointF(x + w * 0.33, y));
        out.append(QPointF(x + w * 0.67, y + h));
        out.append(QPointF(x + w, y + h * 0.5));
    } else if (cnt == 5) {
        out.append(QPointF(x, y + h * 0.5));
        out.append(QPointF(x + w * 0.25, y));
        out.append(QPointF(x + w * 0.50, y + h * 0.5));
        out.append(QPointF(x + w * 0.75, y + h));
        out.append(QPointF(x + w, y + h * 0.5));
    }
    return out;
}

golden::ShapeParams GoldenCanvasItem::currentShapeParams() const {
    golden::ShapeParams p;
    p.type = static_cast<golden::ShapeType>(
        std::clamp(m_shapeType, 0, static_cast<int>(golden::ShapeType::CloudSpeechBubble)));
    p.x = static_cast<float>(m_shapeBoxRect.x());
    p.y = static_cast<float>(m_shapeBoxRect.y());
    p.width = static_cast<float>(std::max(1, m_shapeBoxRect.width()));
    p.height = static_cast<float>(std::max(1, m_shapeBoxRect.height()));
    if (m_shapeUseExplicitPoints && shapeControlPointCount() > 0) {
        p.useExplicitPoints = true;
        p.p0 = {static_cast<float>(m_shapePoints[0].x()), static_cast<float>(m_shapePoints[0].y())};
        p.p1 = {static_cast<float>(m_shapePoints[1].x()), static_cast<float>(m_shapePoints[1].y())};
        p.p2 = {static_cast<float>(m_shapePoints[2].x()), static_cast<float>(m_shapePoints[2].y())};
        p.p3 = {static_cast<float>(m_shapePoints[3].x()), static_cast<float>(m_shapePoints[3].y())};
        p.p4 = {static_cast<float>(m_shapePoints[4].x()), static_cast<float>(m_shapePoints[4].y())};
    }
    p.hasStroke = m_shapeHasStroke;
    p.strokeColor = m_shapeStrokeColor;
    p.strokeOpacity = static_cast<float>(m_shapeStrokeOpacity) / 100.0f;
    p.strokeWidth = static_cast<float>(m_shapeStrokeWidth);
    p.hasFill = m_shapeHasFill;
    p.fillColor = m_shapeFillColor;
    p.fillOpacity = static_cast<float>(m_shapeFillOpacity) / 100.0f;
    p.rotationDeg = static_cast<float>(m_shapeRotation);
    p.pixelPerfect = m_shapePixelPerfect;
    const bool curveFlipBaked = p.useExplicitPoints && shapeControlPointCount() > 0;
    p.flipHorizontal = m_shapeFlipH && !curveFlipBaked;
    p.flipVertical = m_shapeFlipV && !curveFlipBaked;
    return p;
}

bool GoldenCanvasItem::beginShapeBox(int x, int y, int width, int height) {
    if (isActiveLayerHidden()) {
        return false;
    }
    finishInProgressInteractions(true);
    if (m_cropActive) {
        cancelCrop();
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }
    const int cw = m_layerStack.width();
    const int ch = m_layerStack.height();
    const int minDim = shapeIsOpen() ? 1 : 4;
    const int w = std::max(minDim, width);
    const int h = std::max(minDim, height);
    const int cx = std::clamp(x, -w + 1, std::max(0, cw - 1));
    const int cy = std::clamp(y, -h + 1, std::max(0, ch - 1));
    m_shapeBoxRect = QRect(cx, cy, w, h);
    m_shapeRotation = 0.0;
    m_shapeFlipH = false;
    m_shapeFlipV = false;
    m_shapeUseExplicitPoints = false;
    m_shapeBoxActive = true;
    if (m_tool != ShapeTool) {
        m_tool = ShapeTool;
        emit currentToolChanged();
    }
    emit shapeBoxChanged();
    markPixelsDirty();
    return true;
}

void GoldenCanvasItem::setShapeBoxRect(int x, int y, int width, int height) {
    if (!m_shapeBoxActive) {
        return;
    }
    const int minDim = shapeIsOpen() ? 1 : 4;
    const int w = std::max(minDim, width);
    const int h = std::max(minDim, height);
    const QRect next(x, y, w, h);
    if (m_shapeBoxRect != next) {
        if (m_shapeUseExplicitPoints) {
            const int cnt = shapeControlPointCount();
            const qreal oldW = static_cast<qreal>(std::max(1, m_shapeBoxRect.width()));
            const qreal oldH = static_cast<qreal>(std::max(1, m_shapeBoxRect.height()));
            for (int i = 0; i < cnt; ++i) {
                const qreal relX = (m_shapePoints[i].x() - m_shapeBoxRect.x()) / oldW;
                const qreal relY = (m_shapePoints[i].y() - m_shapeBoxRect.y()) / oldH;
                m_shapePoints[i] = QPointF(next.x() + relX * next.width(), next.y() + relY * next.height());
            }
        }
        m_shapeBoxRect = next;
        emit shapeBoxChanged();
        markPixelsDirty();
    }
}

void GoldenCanvasItem::setShapeControlPoint(int index, qreal x, qreal y) {
    const int cnt = shapeControlPointCount();
    if (!m_shapeBoxActive || index < 0 || index >= cnt) {
        return;
    }
    const bool wasExplicit = m_shapeUseExplicitPoints;
    if (!m_shapeUseExplicitPoints) {
        initDefaultCurvePointsFromBox();
        m_shapeUseExplicitPoints = true;
    }
    QPointF targetPt(x, y);
    if (std::abs(m_shapeRotation) > 1e-4) {
        const QPointF oldPivot = wasExplicit
            ? ((m_shapePoints[0] + m_shapePoints[cnt - 1]) * 0.5)
            : QPointF(m_shapeBoxRect.x() + m_shapeBoxRect.width() * 0.5,
                      m_shapeBoxRect.y() + m_shapeBoxRect.height() * 0.5);
        for (int i = 0; i < cnt; ++i) {
            m_shapePoints[i] = rotatePointAround(m_shapePoints[i], oldPivot, m_shapeRotation);
        }
        targetPt = rotatePointAround(targetPt, oldPivot, m_shapeRotation);
        m_shapeRotation = 0.0;
    }
    m_shapePoints[index] = targetPt;

    qreal minX = m_shapePoints[0].x();
    qreal minY = m_shapePoints[0].y();
    qreal maxX = minX;
    qreal maxY = minY;
    for (int i = 1; i < cnt; ++i) {
        minX = std::min(minX, m_shapePoints[i].x());
        minY = std::min(minY, m_shapePoints[i].y());
        maxX = std::max(maxX, m_shapePoints[i].x());
        maxY = std::max(maxY, m_shapePoints[i].y());
    }
    const int bx = static_cast<int>(std::floor(minX));
    const int by = static_cast<int>(std::floor(minY));
    const int bw = std::max(1, static_cast<int>(std::ceil(maxX)) - bx);
    const int bh = std::max(1, static_cast<int>(std::ceil(maxY)) - by);
    m_shapeBoxRect = QRect(bx, by, bw, bh);

    emit shapeBoxChanged();
    markPixelsDirty();
}

bool GoldenCanvasItem::stampActiveShape() {
    if (!m_shapeBoxActive || isActiveLayerHidden()) {
        return false;
    }
    auto& activeCanvas = m_layerStack.activeLayer().canvas();
    const golden::ShapeParams sp = currentShapeParams();
    const auto beforeFull = activeCanvas.rawData();
    const auto beforeMask = (m_layerStack.activeIndex() == 0) ? m_baseBackgroundMask : std::vector<uint8_t>{};
    const golden::Rect dirty = golden::stampShape(activeCanvas, sp);
    if (dirty.isEmpty()) {
        return false;
    }
    const auto afterFull = activeCanvas.rawData();
    const bool pixelsChanged = (beforeFull != afterFull);
    if (m_layerStack.activeIndex() == 0) {
        if (!m_canvasTransparent) {
            golden::Canvas scratch(dirty.width, dirty.height, {0, 0, 0, 0});
            golden::ShapeParams shifted = sp;
            shifted.x -= static_cast<float>(dirty.x);
            shifted.y -= static_cast<float>(dirty.y);
            shifted.p0.x -= static_cast<float>(dirty.x);
            shifted.p0.y -= static_cast<float>(dirty.y);
            shifted.p1.x -= static_cast<float>(dirty.x);
            shifted.p1.y -= static_cast<float>(dirty.y);
            shifted.p2.x -= static_cast<float>(dirty.x);
            shifted.p2.y -= static_cast<float>(dirty.y);
            shifted.p3.x -= static_cast<float>(dirty.x);
            shifted.p3.y -= static_cast<float>(dirty.y);
            shifted.p4.x -= static_cast<float>(dirty.x);
            shifted.p4.y -= static_cast<float>(dirty.y);
            golden::stampShape(scratch, shifted);
            markUserPaintedLayer0Rect(dirty.x, dirty.y, dirty.width, dirty.height, scratch.rawData());
        } else if (pixelsChanged) {
            markUserPaintedLayer0FromDiff(beforeFull, afterFull);
        }
    }
    const bool maskChanged = (m_layerStack.activeIndex() == 0 && beforeMask != m_baseBackgroundMask);
    if (!pixelsChanged && !maskChanged) {
        return false;
    }

    std::unique_ptr<golden::Command> inner;
    if (pixelsChanged) {
        inner = std::make_unique<golden::PaintStrokeCommand>(
            activeCanvas.width(), activeCanvas.height(), beforeFull, afterFull,
            static_cast<size_t>(m_layerStack.activeIndex()));
    }
    pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);

    const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
    const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
    m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
    m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
    m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
    invalidateLayerThumbnail(m_layerStack.activeIndex());
    m_isModified = true;

    emit lastStrokeChanged();
    emit isModifiedChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    markPixelsDirty();
    return true;
}

bool GoldenCanvasItem::commitActiveShape() {
    if (!m_shapeBoxActive) {
        return false;
    }
    if (isActiveLayerHidden()) {
        emit hiddenLayerActionBlocked();
        return false;
    }
    const bool stamped = stampActiveShape();
    m_shapeBoxActive = false;
    m_isCreatingShape = false;
    m_shapeUseExplicitPoints = false;
    m_shapeRotation = 0.0;
    m_shapeFlipH = false;
    m_shapeFlipV = false;
    emit shapeBoxChanged();
    markPixelsDirty();
    return stamped;
}

void GoldenCanvasItem::cancelActiveShape() {
    if (!m_shapeBoxActive && !m_isCreatingShape) {
        return;
    }
    m_shapeBoxActive = false;
    m_isCreatingShape = false;
    m_shapeUseExplicitPoints = false;
    m_shapeRotation = 0.0;
    m_shapeFlipH = false;
    m_shapeFlipV = false;
    emit shapeBoxChanged();
    markPixelsDirty();
}

bool GoldenCanvasItem::copyActiveShape() {
    if (!m_shapeBoxActive || !m_shapeBoxRect.isValid()) {
        return false;
    }
    golden::ShapeParams sp = currentShapeParams();
    const golden::Rect bounds = golden::estimateShapeBounds(sp);
    if (bounds.isEmpty() || bounds.width > 8192 || bounds.height > 8192) {
        return false;
    }
    const float ox = static_cast<float>(bounds.x);
    const float oy = static_cast<float>(bounds.y);
    sp.x -= ox;
    sp.y -= oy;
    if (sp.useExplicitPoints) {
        sp.p0.x -= ox; sp.p0.y -= oy;
        sp.p1.x -= ox; sp.p1.y -= oy;
        sp.p2.x -= ox; sp.p2.y -= oy;
        sp.p3.x -= ox; sp.p3.y -= oy;
        sp.p4.x -= ox; sp.p4.y -= oy;
    }
    const auto rgba = golden::renderShapeToRgba(bounds.width, bounds.height, sp);
    if (rgba.empty()) {
        return false;
    }
    int minX = bounds.width;
    int minY = bounds.height;
    int maxX = -1;
    int maxY = -1;
    for (int y = 0; y < bounds.height; ++y) {
        const size_t rowOff = static_cast<size_t>(y) * static_cast<size_t>(bounds.width) * 4ULL;
        for (int x = 0; x < bounds.width; ++x) {
            if (rgba[rowOff + static_cast<size_t>(x) * 4ULL + 3ULL] > 0) {
                minX = std::min(minX, x);
                minY = std::min(minY, y);
                maxX = std::max(maxX, x);
                maxY = std::max(maxY, y);
            }
        }
    }
    if (maxX < minX || maxY < minY) {
        return false;
    }
    const int cropW = maxX - minX + 1;
    const int cropH = maxY - minY + 1;
    std::vector<uint8_t> tight(static_cast<size_t>(cropW) * static_cast<size_t>(cropH) * 4ULL, 0);
    for (int y = 0; y < cropH; ++y) {
        const size_t srcOff = (static_cast<size_t>(minY + y) * static_cast<size_t>(bounds.width) + static_cast<size_t>(minX)) * 4ULL;
        const size_t dstOff = static_cast<size_t>(y) * static_cast<size_t>(cropW) * 4ULL;
        std::memcpy(tight.data() + dstOff, rgba.data() + srcOff, static_cast<size_t>(cropW) * 4ULL);
    }
    m_internalClipboard = std::move(tight);
    m_clipboardW = cropW;
    m_clipboardH = cropH;
    m_clipboardMasked = true;
    m_lastCutPos = QPoint(-1, -1);
    if (auto* cb = QGuiApplication::clipboard()) {
        QImage img(m_internalClipboard.data(), m_clipboardW, m_clipboardH,
                   m_clipboardW * 4, QImage::Format_RGBA8888);
        cb->setImage(img.copy());
    }
    return true;
}

bool GoldenCanvasItem::cutActiveShape() {
    if (!m_shapeBoxActive || !m_shapeBoxRect.isValid()) {
        return false;
    }
    const QRect origBox = m_shapeBoxRect;
    if (!copyActiveShape()) {
        return false;
    }
    m_lastCutPos = QPoint(
        std::clamp(origBox.x(), 0, std::max(0, m_layerStack.width() - m_clipboardW)),
        std::clamp(origBox.y(), 0, std::max(0, m_layerStack.height() - m_clipboardH)));
    cancelActiveShape();
    return true;
}

namespace {

QString makeThumbnailDataUrl(const golden::Canvas& src, bool fullBleed) {
    QImage thumb(64, 64, QImage::Format_RGBA8888);
    for (int y = 0; y < 64; ++y) {
        for (int x = 0; x < 64; ++x) {
            const bool even = (((x / 8) + (y / 8)) & 1) == 0;
            thumb.setPixelColor(x, y, even ? QColor("#F8F9FA") : QColor("#EAECEF"));
        }
    }
    QImage srcImg(src.rawData().data(), src.width(), src.height(), src.width() * 4, QImage::Format_RGBA8888);
    QPainter p(&thumb);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    if (fullBleed) {
        p.drawImage(QRect(0, 0, 64, 64), srcImg);
    } else {
        const QSize scaled = srcImg.size().scaled(QSize(54, 54), Qt::KeepAspectRatio);
        const int ox = (64 - scaled.width()) / 2;
        const int oy = (64 - scaled.height()) / 2;
        p.drawImage(QRect(ox, oy, scaled.width(), scaled.height()), srcImg);
    }
    p.end();

    QByteArray ba;
    QBuffer buf(&ba);
    buf.open(QIODevice::WriteOnly);
    thumb.save(&buf, "PNG");
    return QStringLiteral("data:image/png;base64,") + QString::fromLatin1(ba.toBase64());
}

bool loadStickerOrExternalCanvas(const QString& rawPath, golden::Canvas& outCanvas) {
    QString path = rawPath.trimmed();
    if (path.startsWith(QStringLiteral("file://"))) {
        path = QUrl(path).toLocalFile();
    }
    if (path.isEmpty()) {
        return false;
    }

    const bool isResource = path.startsWith(QStringLiteral(":/"));
    if (!isResource) {
        const QFileInfo fi(path);
        if (!fi.exists() || fi.size() <= 0) {
            return false;
        }
    }

    if (path.endsWith(QStringLiteral(".svg"), Qt::CaseInsensitive)) {
#ifdef GOLDEN_HAS_QTSVG
        QSvgRenderer renderer(path);
        if (!renderer.isValid()) {
            return false;
        }
        QSize sz = renderer.defaultSize();
        if (!sz.isValid() || sz.width() <= 0 || sz.height() <= 0) {
            sz = QSize(128, 128);
        }
        if (sz.width() > 2048 || sz.height() > 2048) {
            sz.scale(QSize(2048, 2048), Qt::KeepAspectRatio);
        }
        QImage rendered(std::max(1, sz.width()), std::max(1, sz.height()), QImage::Format_RGBA8888_Premultiplied);
        rendered.fill(Qt::transparent);
        QPainter painter(&rendered);
        renderer.render(&painter);
        painter.end();

        const QImage rgba = rendered.convertToFormat(QImage::Format_RGBA8888);
        if (rgba.isNull()) {
            return false;
        }
        golden::Canvas c(rgba.width(), rgba.height(), {0, 0, 0, 0});
        for (int y = 0; y < rgba.height(); ++y) {
            std::memcpy(c.rawData().data() + static_cast<size_t>(y) * static_cast<size_t>(rgba.width()) * 4ULL,
                        rgba.constScanLine(y),
                        static_cast<size_t>(rgba.width()) * 4ULL);
        }
        outCanvas = std::move(c);
        return true;
#else
        QImageReader reader(path);
        if (!reader.canRead()) {
            return false;
        }
        if (!reader.size().isValid()) {
            reader.setScaledSize(QSize(128, 128));
        }
        const QImage img = reader.read().convertToFormat(QImage::Format_RGBA8888);
        if (img.isNull()) {
            return false;
        }
        golden::Canvas c(img.width(), img.height(), {0, 0, 0, 0});
        for (int y = 0; y < img.height(); ++y) {
            std::memcpy(c.rawData().data() + static_cast<size_t>(y) * static_cast<size_t>(img.width()) * 4ULL,
                        img.constScanLine(y),
                        static_cast<size_t>(img.width()) * 4ULL);
        }
        outCanvas = std::move(c);
        return true;
#endif
    }

    if (isResource) {
        const QImage img = QImage(path).convertToFormat(QImage::Format_RGBA8888);
        if (img.isNull()) {
            return false;
        }
        golden::Canvas c(img.width(), img.height(), {0, 0, 0, 0});
        for (int y = 0; y < img.height(); ++y) {
            std::memcpy(c.rawData().data() + static_cast<size_t>(y) * static_cast<size_t>(img.width()) * 4ULL,
                        img.constScanLine(y),
                        static_cast<size_t>(img.width()) * 4ULL);
        }
        outCanvas = std::move(c);
        return true;
    }

    return golden_app::loadCanvasFromImage(outCanvas, path);
}

} // namespace

void GoldenCanvasItem::ensureStickerCatalogLoaded() const {
    if (m_stickerCatalogInitialized) {
        return;
    }
    m_stickerCatalogInitialized = true;

    struct BuiltinSvg {
        const char* name;
        const char* resPath;
    };
    static constexpr BuiltinSvg kBuiltins[12] = {
        {"Star", ":/assets/stickers/emoji_u2b50.svg"},
        {"Heart", ":/assets/stickers/emoji_u2764.svg"},
        {"Sun", ":/assets/stickers/emoji_u2600.svg"},
        {"Cloud", ":/assets/stickers/emoji_u2601.svg"},
        {"Rainbow", ":/assets/stickers/emoji_u1f308.svg"},
        {"Flower", ":/assets/stickers/emoji_u1f338.svg"},
        {"Flame", ":/assets/stickers/emoji_u1f525.svg"},
        {"Rocket", ":/assets/stickers/emoji_u1f680.svg"},
        {"Idea", ":/assets/stickers/emoji_u1f4a1.svg"},
        {"Music", ":/assets/stickers/emoji_u1f3b5.svg"},
        {"Smile", ":/assets/stickers/emoji_u1f600.svg"},
        {"Sunglasses", ":/assets/stickers/emoji_u1f60e.svg"}
    };

    m_figurativeStickers.reserve(12);
    for (const auto& item : kBuiltins) {
        golden::Canvas c(128, 128, {0, 0, 0, 0});
        if (loadStickerOrExternalCanvas(QString::fromUtf8(item.resPath), c)) {
            StickerEntry entry;
            entry.name = QString::fromUtf8(item.name);
            entry.thumbnailUrl = makeThumbnailDataUrl(c, false);
            entry.image = std::move(c);
            m_figurativeStickers.push_back(std::move(entry));
        }
    }

    struct BuiltinTex {
        const char* name;
        golden::ProceduralTexture type;
    };
    static constexpr BuiltinTex kTextures[6] = {
        {"Wood", golden::ProceduralTexture::Wood},
        {"Stone", golden::ProceduralTexture::Stone},
        {"Fabric", golden::ProceduralTexture::Fabric},
        {"Paper", golden::ProceduralTexture::Paper},
        {"Grid", golden::ProceduralTexture::Grid},
        {"Dots", golden::ProceduralTexture::Dots}
    };

    m_textureStickers.reserve(6);
    for (const auto& tex : kTextures) {
        golden::Canvas c = golden::generateProceduralTexture(tex.type, 128, 128);
        StickerEntry entry;
        entry.name = QString::fromUtf8(tex.name);
        entry.thumbnailUrl = makeThumbnailDataUrl(c, true);
        entry.image = std::move(c);
        m_textureStickers.push_back(std::move(entry));
    }

    const QString customDirPath = customStickersDir();
    if (!customDirPath.isEmpty()) {
        QDir dir(customDirPath);
        if (dir.exists()) {
            const QFileInfoList files = dir.entryInfoList(
                QStringList{QStringLiteral("*.png")}, QDir::Files, QDir::Name);
            for (const QFileInfo& fi : files) {
                golden::Canvas c(1, 1, {0, 0, 0, 0});
                if (loadStickerOrExternalCanvas(fi.absoluteFilePath(), c)) {
                    StickerEntry entry;
                    entry.name = fi.completeBaseName();
                    if (entry.name.isEmpty()) {
                        entry.name = QStringLiteral("Custom");
                    }
                    entry.filePath = fi.absoluteFilePath();
                    entry.thumbnailUrl = makeThumbnailDataUrl(c, false);
                    entry.image = std::move(c);
                    m_customStickers.push_back(std::move(entry));
                }
            }
        }
    }
}

void GoldenCanvasItem::setCustomStickersDirOverride(const QString& dirPath) {
    s_customStickersDirOverride = dirPath;
}

QString GoldenCanvasItem::customStickersDir() {
    if (!s_customStickersDirOverride.isEmpty()) {
        return s_customStickersDirOverride;
    }
    const QString envDir = qEnvironmentVariable("GOLDEN_CUSTOM_STICKERS_DIR");
    if (!envDir.isEmpty()) {
        return envDir;
    }
    if (isEphemeralSettingsEnabled()) {
        return QString();
    }
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (base.isEmpty()) {
        return QString();
    }
    return base + QStringLiteral("/custom_stickers");
}

namespace {

QString sanitizeStickerFileName(const QString& rawName) {
    QString out = rawName.trimmed();
    out.replace(QLatin1Char('/'), QLatin1Char('_'));
    out.replace(QLatin1Char('\\'), QLatin1Char('_'));
    out.replace(QLatin1Char('\0'), QLatin1Char('_'));
    while (out.startsWith(QLatin1Char('.'))) {
        out.remove(0, 1);
    }
    if (out.isEmpty()) {
        out = QStringLiteral("sticker");
    }
    return out;
}

QString saveCustomStickerPng(const QString& name, const golden::Canvas& canvas) {
    const QString dirPath = GoldenCanvasItem::customStickersDir();
    if (dirPath.isEmpty() || canvas.width() <= 0 || canvas.height() <= 0) {
        return QString();
    }
    QDir dir(dirPath);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return QString();
    }
    const QString safeBase = sanitizeStickerFileName(name);
    QString fullPath = dir.filePath(safeBase + QStringLiteral(".png"));
    int suffix = 2;
    while (QFileInfo::exists(fullPath)) {
        fullPath = dir.filePath(QStringLiteral("%1_%2.png").arg(safeBase).arg(suffix++));
    }
    const QImage img(canvas.rawData().data(), canvas.width(), canvas.height(),
                     canvas.width() * 4, QImage::Format_RGBA8888);
    if (!img.save(fullPath, "PNG")) {
        return QString();
    }
    return fullPath;
}

} // namespace

int GoldenCanvasItem::stickerCategory() const {
    return m_stickerCategory;
}

void GoldenCanvasItem::setStickerCategory(int category) {
    const int clamped = std::clamp(category, 0, 2);
    if (m_stickerCategory != clamped) {
        m_stickerCategory = clamped;
        emit stickerCatalogChanged();
    }
}

QVariantList GoldenCanvasItem::stickerCatalog() const {
    ensureStickerCatalogLoaded();
    const std::vector<StickerEntry>* src = &m_figurativeStickers;
    if (m_stickerCategory == 1) {
        src = &m_textureStickers;
    } else if (m_stickerCategory == 2) {
        src = &m_customStickers;
    }

    QVariantList out;
    for (size_t i = 0; i < src->size(); ++i) {
        QVariantMap m;
        m[QStringLiteral("index")] = static_cast<int>(i);
        m[QStringLiteral("name")] = (*src)[i].name;
        m[QStringLiteral("thumbnailUrl")] = (*src)[i].thumbnailUrl;
        out.append(m);
    }
    return out;
}

bool GoldenCanvasItem::stickerBoxActive() const {
    return m_stickerBoxActive;
}

QRect GoldenCanvasItem::stickerBoxRect() const {
    return m_stickerBoxRect;
}

qreal GoldenCanvasItem::stickerRotation() const {
    return m_stickerRotation;
}

void GoldenCanvasItem::setStickerRotation(qreal degrees) {
    qreal norm = std::fmod(degrees, 360.0);
    if (norm > 180.0) norm -= 360.0;
    if (norm < -180.0) norm += 360.0;
    if (!qFuzzyCompare(m_stickerRotation + 1.0, norm + 1.0)) {
        m_stickerRotation = norm;
        emit stickerBoxChanged();
        if (m_stickerBoxActive) {
            markPixelsDirty();
        }
    }
}

int GoldenCanvasItem::stickerOpacity() const {
    return m_stickerOpacity;
}

void GoldenCanvasItem::setStickerOpacity(int opacity) {
    const int clamped = std::clamp(opacity, 0, 100);
    if (m_stickerOpacity != clamped) {
        m_stickerOpacity = clamped;
        emit stickerBoxChanged();
        if (m_stickerBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::stickerFlipH() const {
    return m_stickerFlipH;
}

void GoldenCanvasItem::setStickerFlipH(bool flip) {
    if (m_stickerFlipH != flip) {
        m_stickerFlipH = flip;
        emit stickerBoxChanged();
        if (m_stickerBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::stickerFlipV() const {
    return m_stickerFlipV;
}

void GoldenCanvasItem::setStickerFlipV(bool flip) {
    if (m_stickerFlipV != flip) {
        m_stickerFlipV = flip;
        emit stickerBoxChanged();
        if (m_stickerBoxActive) {
            markPixelsDirty();
        }
    }
}

bool GoldenCanvasItem::activateStickerCanvas(const golden::Canvas& src) {
    if (isActiveLayerHidden() || src.width() <= 0 || src.height() <= 0) {
        return false;
    }
    finishInProgressInteractions(true);
    if (m_cropActive) {
        cancelCrop();
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    if (m_textBoxActive) {
        commitTextBox();
    }
    if (m_shapeBoxActive) {
        commitActiveShape();
    }
    if (m_stickerBoxActive) {
        commitActiveSticker();
    }

    m_activeStickerCanvas = src;
    const int cw = std::max(1, m_layerStack.width());
    const int ch = std::max(1, m_layerStack.height());

    int boxW = src.width();
    int boxH = src.height();
    const int maxW = std::max(4, (cw * 3) / 4);
    const int maxH = std::max(4, (ch * 3) / 4);
    if (boxW > maxW || boxH > maxH) {
        const QSize fitted = QSize(boxW, boxH).scaled(QSize(maxW, maxH), Qt::KeepAspectRatio);
        boxW = std::max(4, fitted.width());
        boxH = std::max(4, fitted.height());
    }
    boxW = std::min(cw, std::max(1, boxW));
    boxH = std::min(ch, std::max(1, boxH));

    const int bx = (cw - boxW) / 2;
    const int by = (ch - boxH) / 2;

    m_stickerBoxRect = QRect(bx, by, boxW, boxH);
    m_stickerRotation = 0.0;
    m_stickerOpacity = 100;
    m_stickerFlipH = false;
    m_stickerFlipV = false;
    m_stickerBoxActive = true;
    if (m_tool != StickerTool) {
        m_tool = StickerTool;
        emit currentToolChanged();
    }
    emit stickerBoxChanged();
    markPixelsDirty();
    return true;
}

bool GoldenCanvasItem::selectCatalogSticker(int index) {
    ensureStickerCatalogLoaded();
    const std::vector<StickerEntry>* src = &m_figurativeStickers;
    if (m_stickerCategory == 1) {
        src = &m_textureStickers;
    } else if (m_stickerCategory == 2) {
        src = &m_customStickers;
    }
    if (index < 0 || index >= static_cast<int>(src->size())) {
        return false;
    }
    return activateStickerCanvas((*src)[static_cast<size_t>(index)].image);
}

bool GoldenCanvasItem::addCustomSticker(const QString& filePath) {
    ensureStickerCatalogLoaded();
    golden::Canvas loaded(1, 1);
    if (!loadStickerOrExternalCanvas(filePath, loaded)) {
        setLastError(QStringLiteral("Could not load custom sticker"));
        return false;
    }
    const QString localPath = urlToLocalPath(filePath);
    StickerEntry entry;
    entry.name = QFileInfo(localPath.isEmpty() ? filePath : localPath).completeBaseName();
    if (entry.name.isEmpty()) {
        entry.name = QStringLiteral("Custom");
    }
    entry.filePath = saveCustomStickerPng(entry.name, loaded);
    entry.thumbnailUrl = makeThumbnailDataUrl(loaded, false);
    entry.image = loaded;
    m_customStickers.push_back(std::move(entry));
    m_stickerCategory = 2;
    emit stickerCatalogChanged();
    return activateStickerCanvas(loaded);
}

bool GoldenCanvasItem::removeCustomSticker(int index) {
    ensureStickerCatalogLoaded();
    if (index < 0 || index >= static_cast<int>(m_customStickers.size())) {
        return false;
    }
    const QString path = m_customStickers[static_cast<size_t>(index)].filePath;
    if (!path.isEmpty() && QFileInfo::exists(path)) {
        QFile::remove(path);
    }
    m_customStickers.erase(m_customStickers.begin() + index);
    emit stickerCatalogChanged();
    return true;
}

bool GoldenCanvasItem::createStickerFromSelection() {
    if (!m_hasSelection || m_selectionRect.isEmpty() || isActiveLayerHidden()) {
        return false;
    }

    golden::Canvas stickerCanvas(1, 1, {0, 0, 0, 0});
    if (m_hasFloatingSelection && !m_floatingPixels.empty() && m_floatingW > 0 && m_floatingH > 0) {
        if (!renderFloatingSelectionCanvas(stickerCanvas)) {
            return false;
        }
    } else {
        const int activeIdx = m_layerStack.activeIndex();
        if (activeIdx < 0 || activeIdx >= static_cast<int>(m_layerStack.layerCount())) {
            return false;
        }
        const auto& activeCanvas = m_layerStack.layer(static_cast<size_t>(activeIdx)).canvas();
        const golden::Rect gRect{
            m_selectionRect.x(), m_selectionRect.y(),
            m_selectionRect.width(), m_selectionRect.height()
        };
        const auto block = !m_selectionMask.empty()
            ? golden::extractMaskedBlock(activeCanvas, gRect, m_selectionMask)
            : golden::extractBlock(activeCanvas, gRect);
        if (block.empty()) {
            return false;
        }
        stickerCanvas = golden::Canvas(gRect.width, gRect.height, {0, 0, 0, 0});
        golden::pasteBlock(stickerCanvas, 0, 0, gRect.width, gRect.height, block, false);
    }

    if (stickerCanvas.width() <= 0 || stickerCanvas.height() <= 0) {
        return false;
    }

    ensureStickerCatalogLoaded();
    StickerEntry entry;
    entry.name = QStringLiteral("Sticker %1").arg(m_customStickers.size() + 1);
    entry.filePath = saveCustomStickerPng(entry.name, stickerCanvas);
    entry.thumbnailUrl = makeThumbnailDataUrl(stickerCanvas, false);
    entry.image = stickerCanvas;
    m_customStickers.push_back(std::move(entry));
    m_stickerCategory = 2;
    emit stickerCatalogChanged();

    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    } else {
        clearSelection();
    }
    return activateStickerCanvas(stickerCanvas);
}

bool GoldenCanvasItem::insertExternalImage(const QString& filePath) {
    golden::Canvas loaded(1, 1);
    if (!loadStickerOrExternalCanvas(filePath, loaded)) {
        setLastError(QStringLiteral("Could not load external image"));
        return false;
    }
    return activateStickerCanvas(loaded);
}

void GoldenCanvasItem::setStickerBoxRect(int x, int y, int width, int height) {
    if (!m_stickerBoxActive) {
        return;
    }
    const int w = std::max(1, width);
    const int h = std::max(1, height);
    const QRect next(x, y, w, h);
    if (m_stickerBoxRect != next) {
        m_stickerBoxRect = next;
        emit stickerBoxChanged();
        markPixelsDirty();
    }
}

bool GoldenCanvasItem::stampActiveSticker() {
    if (!m_stickerBoxActive || isActiveLayerHidden() || m_stickerOpacity <= 0) {
        return false;
    }
    auto& activeCanvas = m_layerStack.activeLayer().canvas();
    const auto beforeFull = activeCanvas.rawData();
    const auto beforeMask = (m_layerStack.activeIndex() == 0) ? m_baseBackgroundMask : std::vector<uint8_t>{};
    const float dstX = static_cast<float>(m_stickerBoxRect.x());
    const float dstY = static_cast<float>(m_stickerBoxRect.y());
    const float dstW = static_cast<float>(std::max(1, m_stickerBoxRect.width()));
    const float dstH = static_cast<float>(std::max(1, m_stickerBoxRect.height()));
    const float rot = static_cast<float>(m_stickerRotation);
    const float op = static_cast<float>(m_stickerOpacity) / 100.0f;
    const golden::Rect dirty = golden::stampTransformedBuffer(
        activeCanvas,
        m_activeStickerCanvas.rawData().data(),
        m_activeStickerCanvas.width(),
        m_activeStickerCanvas.height(),
        dstX, dstY, dstW, dstH, rot, m_stickerFlipH, m_stickerFlipV, op);
    if (dirty.isEmpty()) {
        return false;
    }
    const auto afterFull = activeCanvas.rawData();
    const bool pixelsChanged = (beforeFull != afterFull);
    if (m_layerStack.activeIndex() == 0) {
        if (!m_canvasTransparent) {
            golden::Canvas scratch(dirty.width, dirty.height, {0, 0, 0, 0});
            golden::stampTransformedBuffer(
                scratch,
                m_activeStickerCanvas.rawData().data(),
                m_activeStickerCanvas.width(),
                m_activeStickerCanvas.height(),
                dstX - static_cast<float>(dirty.x),
                dstY - static_cast<float>(dirty.y),
                dstW, dstH, rot, m_stickerFlipH, m_stickerFlipV, op);
            markUserPaintedLayer0Rect(dirty.x, dirty.y, dirty.width, dirty.height, scratch.rawData());
        } else if (pixelsChanged) {
            markUserPaintedLayer0FromDiff(beforeFull, afterFull);
        }
    }
    const bool maskChanged = (m_layerStack.activeIndex() == 0 && beforeMask != m_baseBackgroundMask);
    if (!pixelsChanged && !maskChanged) {
        return false;
    }

    std::unique_ptr<golden::Command> inner;
    if (pixelsChanged) {
        inner = std::make_unique<golden::PaintStrokeCommand>(
            activeCanvas.width(), activeCanvas.height(), beforeFull, afterFull,
            static_cast<size_t>(m_layerStack.activeIndex()));
    }
    pushWithMaskPatch(std::move(inner), beforeMask, m_baseBackgroundMask);

    const golden::Rect valid = m_layerStack.renderCompositeRegion(dirty);
    const size_t totalPx = static_cast<size_t>(m_layerStack.width()) * static_cast<size_t>(m_layerStack.height());
    m_lastStrokeRecomposedFull = (m_layerStack.lastCompositePixelCount() == totalPx);
    m_lastUpdatedRegion = QRect(valid.x, valid.y, valid.width, valid.height);
    m_lastCompositePixelCount = static_cast<int>(m_layerStack.lastCompositePixelCount());
    invalidateLayerThumbnail(m_layerStack.activeIndex());
    m_isModified = true;

    emit lastStrokeChanged();
    emit isModifiedChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    markPixelsDirty();
    return true;
}

bool GoldenCanvasItem::commitActiveSticker() {
    if (!m_stickerBoxActive) {
        return false;
    }
    if (isActiveLayerHidden()) {
        emit hiddenLayerActionBlocked();
        return false;
    }
    const bool stamped = stampActiveSticker();
    m_stickerBoxActive = false;
    m_stickerRotation = 0.0;
    m_stickerFlipH = false;
    m_stickerFlipV = false;
    m_stickerOpacity = 100;
    m_activeStickerCanvas = golden::Canvas(1, 1);
    emit stickerBoxChanged();
    markPixelsDirty();
    return stamped;
}

void GoldenCanvasItem::cancelActiveSticker() {
    if (!m_stickerBoxActive) {
        return;
    }
    m_stickerBoxActive = false;
    m_stickerRotation = 0.0;
    m_stickerFlipH = false;
    m_stickerFlipV = false;
    m_stickerOpacity = 100;
    m_activeStickerCanvas = golden::Canvas(1, 1);
    emit stickerBoxChanged();
    markPixelsDirty();
}

int GoldenCanvasItem::effectPreset() const {
    return m_effectPreset;
}

void GoldenCanvasItem::setEffectPreset(int preset) {
    const int clamped = std::clamp(preset, 0, golden::kEffectPresetCount - 1);
    if (m_effectPreset != clamped) {
        m_effectPreset = clamped;
        emit effectOptionsChanged();
        markPixelsDirty();
    }
}

int GoldenCanvasItem::effectIntensity() const {
    return m_effectIntensity;
}

void GoldenCanvasItem::setEffectIntensity(int intensity) {
    const int clamped = std::clamp(intensity, 0, 100);
    if (m_effectIntensity != clamped) {
        m_effectIntensity = clamped;
        emit effectOptionsChanged();
        if (m_effectPreset != 0) {
            markPixelsDirty();
        }
    }
}

QVariantList GoldenCanvasItem::effectPresetsList() const {
    if (!m_effectPresetsCache.isEmpty()) {
        return m_effectPresetsCache;
    }

    golden::Canvas sample(48, 48, {255, 255, 255, 255});
    for (int y = 0; y < 48; ++y) {
        for (int x = 0; x < 48; ++x) {
            const uint8_t r = static_cast<uint8_t>((x * 255) / 47);
            const uint8_t g = static_cast<uint8_t>(((47 - y) * 220) / 47 + 20);
            const uint8_t b = static_cast<uint8_t>(((47 - x + y) * 255) / 94);
            sample.setPixel(x, y, {r, g, b, 255});
        }
    }

    for (int i = 0; i < golden::kEffectPresetCount; ++i) {
        const auto preset = static_cast<golden::EffectPreset>(i);
        golden::Canvas filtered = sample;
        golden::applyEffect(filtered, preset, 1.0f);

        QImage img(filtered.rawData().data(), 48, 48, 48 * 4, QImage::Format_RGBA8888);
        QByteArray ba;
        QBuffer buf(&ba);
        buf.open(QIODevice::WriteOnly);
        img.save(&buf, "PNG");

        QVariantMap item;
        item[QStringLiteral("index")] = i;
        item[QStringLiteral("name")] = QString::fromUtf8(golden::effectPresetName(preset));
        item[QStringLiteral("previewUrl")] = QStringLiteral("data:image/png;base64,") + QString::fromLatin1(ba.toBase64());
        m_effectPresetsCache.append(item);
    }

    return m_effectPresetsCache;
}

QColor GoldenCanvasItem::previewPixelColor(int x, int y) const {
    if (m_effectPreset == 0 || m_effectIntensity <= 0 || isActiveLayerHidden() || m_layerStack.layerCount() == 0) {
        const golden::Color base = m_layerStack.compositePixel(x, y);
        return QColor(base.r, base.g, base.b, base.a);
    }
    float localIntensity = static_cast<float>(m_effectIntensity) / 100.0f;
    if (hasSelectionClip()) {
        if (!m_selectionRect.contains(x, y)) {
            const golden::Color base = m_layerStack.compositePixel(x, y);
            return QColor(base.r, base.g, base.b, base.a);
        }
        if (!m_selectionMask.empty() &&
            m_selectionMask.size() >= static_cast<size_t>(m_selectionRect.width()) *
                                      static_cast<size_t>(m_selectionRect.height())) {
            const size_t mIdx = static_cast<size_t>(y - m_selectionRect.y()) *
                                static_cast<size_t>(m_selectionRect.width()) +
                                static_cast<size_t>(x - m_selectionRect.x());
            const uint8_t m = m_selectionMask[mIdx];
            if (m == 0) {
                const golden::Color base = m_layerStack.compositePixel(x, y);
                return QColor(base.r, base.g, base.b, base.a);
            }
            localIntensity *= (static_cast<float>(m) / 255.0f);
        }
    }
    const size_t activeIdx = static_cast<size_t>(m_layerStack.activeIndex());
    const golden::Color activePx = m_layerStack.layer(activeIdx).canvas().pixel(x, y);
    const auto preset = static_cast<golden::EffectPreset>(std::clamp(m_effectPreset, 0, golden::kEffectPresetCount - 1));
    const golden::Color filtered = golden::applyEffectColor(activePx, preset, localIntensity);
    const golden::Color out = m_layerStack.compositePixelWithOverride(x, y, activeIdx, filtered);
    return QColor(out.r, out.g, out.b, out.a);
}

bool GoldenCanvasItem::applyActiveEffect() {
    if (isActiveLayerHidden()) {
        return false;
    }
    if (m_hasFloatingSelection) {
        commitFloatingSelection();
    }
    const auto preset = static_cast<golden::EffectPreset>(std::clamp(m_effectPreset, 0, golden::kEffectPresetCount - 1));
    if (preset == golden::EffectPreset::Normal || m_effectIntensity <= 0) {
        return false;
    }

    auto& activeCanvas = m_layerStack.activeLayer().canvas();
    const auto beforeFull = activeCanvas.rawData();
    const float strength = static_cast<float>(m_effectIntensity) / 100.0f;
    if (hasSelectionClip()) {
        golden::applyEffectMasked(
            activeCanvas, preset, strength,
            {m_selectionRect.x(), m_selectionRect.y(), m_selectionRect.width(), m_selectionRect.height()},
            m_selectionMask);
    } else {
        golden::applyEffect(activeCanvas, preset, strength);
    }
    const auto afterFull = activeCanvas.rawData();
    if (beforeFull == afterFull) {
        return false;
    }
    std::vector<uint8_t> beforeMask;
    if (m_layerStack.activeIndex() == 0) {
        beforeMask = m_baseBackgroundMask;
        markUserPaintedLayer0FromDiff(beforeFull, afterFull);
    }

    auto cmd = std::make_unique<golden::PaintStrokeCommand>(
        activeCanvas.width(), activeCanvas.height(), beforeFull, afterFull,
        static_cast<size_t>(m_layerStack.activeIndex()));
    pushWithMaskPatch(std::move(cmd), beforeMask, m_baseBackgroundMask);

    m_effectPreset = 0;
    m_layerStack.invalidate();
    invalidateLayerThumbnail(m_layerStack.activeIndex());
    m_isModified = true;

    emit effectOptionsChanged();
    emit isModifiedChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    emit historyChanged();
    emit layersChanged();
    markPixelsDirty();
    return true;
}

void GoldenCanvasItem::resetEffectPreview() {
    if (m_effectPreset != 0) {
        m_effectPreset = 0;
        emit effectOptionsChanged();
        markPixelsDirty();
    }
}

GoldenViewportOverlay::GoldenViewportOverlay(QQuickItem* parent)
    : QQuickPaintedItem(parent) {
    setAntialiasing(false);
    setSmooth(false);
    setMipmap(false);
}

GoldenCanvasItem* GoldenViewportOverlay::canvas() const {
    return m_canvas;
}

void GoldenViewportOverlay::setCanvas(GoldenCanvasItem* c) {
    if (m_canvas == c) {
        return;
    }
    if (m_canvas) {
        disconnect(m_canvas, nullptr, this, nullptr);
    }
    m_canvas = c;
    if (m_canvas) {
        auto refresh = [this]() { update(); };
        connect(m_canvas, &GoldenCanvasItem::zoomChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::panXChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::panYChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::canvasWidthChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::canvasHeightChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::currentToolChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::brushSizeChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::eraserSizeChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::pixelSquareTipChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::activeColorChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::hoverChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::shiftPressedChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::showCanvasChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::lastStrokeChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::historyChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::selectionChanged, this, refresh);
        connect(m_canvas, &GoldenCanvasItem::lassoPreviewChanged, this, refresh);
    }
    emit canvasChanged();
    update();
}

void GoldenViewportOverlay::paint(QPainter* painter) {
    if (!m_canvas || !m_canvas->showCanvas()) {
        return;
    }
    const qreal zoom = m_canvas->zoom();
    const qreal panX = m_canvas->panX();
    const qreal panY = m_canvas->panY();
    const int cw = m_canvas->canvasWidth();
    const int ch = m_canvas->canvasHeight();
    if (zoom <= 0.0 || cw <= 0 || ch <= 0 || width() <= 0.0 || height() <= 0.0) {
        return;
    }

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, false);

    const int viewW = static_cast<int>(std::ceil(width()));
    const int viewH = static_cast<int>(std::ceil(height()));
    const int canvasScrX0 = std::clamp(static_cast<int>(std::round(m_canvas->canvasToDeviceX(0))), 0, viewW);
    const int canvasScrY0 = std::clamp(static_cast<int>(std::round(m_canvas->canvasToDeviceY(0))), 0, viewH);
    const int canvasScrX1 = std::clamp(static_cast<int>(std::round(m_canvas->canvasToDeviceX(cw))), 0, viewW);
    const int canvasScrY1 = std::clamp(static_cast<int>(std::round(m_canvas->canvasToDeviceY(ch))), 0, viewH);

    if (m_canvas->pixelGridVisible() && canvasScrX0 < canvasScrX1 && canvasScrY0 < canvasScrY1) {
        QPen gridPen(QColor(128, 128, 128, 75));
        gridPen.setWidth(1);
        gridPen.setCosmetic(true);
        painter->setPen(gridPen);

        const int ixStart = std::max(0, static_cast<int>(std::floor((0.0 - panX) / zoom)));
        const int ixEnd = std::min(cw, static_cast<int>(std::ceil((width() - panX) / zoom)));
        for (int ix = ixStart; ix <= ixEnd; ++ix) {
            const int xScreen = static_cast<int>(std::round(m_canvas->canvasToDeviceX(ix)));
            if (xScreen >= canvasScrX0 && xScreen <= canvasScrX1) {
                painter->drawLine(xScreen, canvasScrY0, xScreen, canvasScrY1 - 1);
            }
        }

        const int iyStart = std::max(0, static_cast<int>(std::floor((0.0 - panY) / zoom)));
        const int iyEnd = std::min(ch, static_cast<int>(std::ceil((height() - panY) / zoom)));
        for (int iy = iyStart; iy <= iyEnd; ++iy) {
            const int yScreen = static_cast<int>(std::round(m_canvas->canvasToDeviceY(iy)));
            if (yScreen >= canvasScrY0 && yScreen <= canvasScrY1) {
                painter->drawLine(canvasScrX0, yScreen, canvasScrX1 - 1, yScreen);
            }
        }
    }

    const int tool = m_canvas->currentTool();
    if (m_canvas->shiftPressed() &&
        m_canvas->hasLastPaintedPoint() &&
        m_canvas->hasHoverPixel() &&
        isBrushTool(tool) &&
        !m_canvas->isPainting()) {
        const QPoint from = m_canvas->lastPaintedPoint();
        const QPoint to(m_canvas->hoverX(), m_canvas->hoverY());
        QColor pvCol = m_canvas->activeColor();
        pvCol.setAlpha(135);
        const int sz = m_canvas->brushSize();
        const int half = (sz <= 1) ? 0 : (sz / 2);

        if (tool == GoldenCanvasItem::PixelPenTool) {
            const bool sqTip = m_canvas->pixelSquareTip();
            const int stepCount = std::max(std::abs(to.x() - from.x()), std::abs(to.y() - from.y()));
            if (sz <= 6 && stepCount <= 256) {
                const int minX = std::max(0, std::min(from.x(), to.x()) - half);
                const int minY = std::max(0, std::min(from.y(), to.y()) - half);
                const int maxX = std::min(cw - 1, std::max(from.x(), to.x()) - half + sz - 1);
                const int maxY = std::min(ch - 1, std::max(from.y(), to.y()) - half + sz - 1);
                if (minX <= maxX && minY <= maxY) {
                    const int bw = maxX - minX + 1;
                    const int bh = maxY - minY + 1;
                    std::vector<uint8_t> mask(static_cast<size_t>(bw) * static_cast<size_t>(bh), 0);
                    int x = from.x();
                    int y = from.y();
                    const int dx = std::abs(to.x() - x);
                    const int dy = -std::abs(to.y() - y);
                    const int sx = x < to.x() ? 1 : -1;
                    const int sy = y < to.y() ? 1 : -1;
                    int err = dx + dy;
                    while (true) {
                        for (int ty = 0; ty < sz; ++ty) {
                            for (int tx = 0; tx < sz; ++tx) {
                                if (sz > 1 && !sqTip) {
                                    const int cx2 = 2 * tx + 1 - sz;
                                    const int cy2 = 2 * ty + 1 - sz;
                                    if (cx2 * cx2 + cy2 * cy2 > sz * sz) {
                                        continue;
                                    }
                                }
                                const int px = x - half + tx;
                                const int py = y - half + ty;
                                if (px >= minX && px <= maxX && py >= minY && py <= maxY) {
                                    mask[static_cast<size_t>(py - minY) * static_cast<size_t>(bw) + static_cast<size_t>(px - minX)] = 1;
                                }
                            }
                        }
                        if (x == to.x() && y == to.y()) {
                            break;
                        }
                        const int e2 = 2 * err;
                        if (e2 >= dy) {
                            err += dy;
                            x += sx;
                        }
                        if (e2 <= dx) {
                            err += dx;
                            y += sy;
                        }
                    }
                    for (int my = 0; my < bh; ++my) {
                        const int py = minY + my;
                        const int sy0 = static_cast<int>(std::round(panY + py * zoom));
                        const int sy1 = static_cast<int>(std::round(panY + (py + 1) * zoom));
                        if (sy1 <= 0 || sy0 >= viewH) {
                            continue;
                        }
                        int mx = 0;
                        while (mx < bw) {
                            if (!mask[static_cast<size_t>(my) * static_cast<size_t>(bw) + static_cast<size_t>(mx)]) {
                                ++mx;
                                continue;
                            }
                            const int runStart = mx;
                            while (mx < bw && mask[static_cast<size_t>(my) * static_cast<size_t>(bw) + static_cast<size_t>(mx)]) {
                                ++mx;
                            }
                            const int sx0 = static_cast<int>(std::round(panX + (minX + runStart) * zoom));
                            const int sx1 = static_cast<int>(std::round(panX + (minX + mx) * zoom));
                            if (sx1 > 0 && sx0 < viewW) {
                                painter->fillRect(sx0, sy0, std::max(1, sx1 - sx0), std::max(1, sy1 - sy0), pvCol);
                            }
                        }
                    }
                }
            } else {
                painter->save();
                painter->setClipRect(QRectF(panX, panY, cw * zoom, ch * zoom));
                if (sqTip) {
                    const QRectF r0(panX + (from.x() - half) * zoom, panY + (from.y() - half) * zoom, sz * zoom, sz * zoom);
                    const QRectF r1(panX + (to.x() - half) * zoom, panY + (to.y() - half) * zoom, sz * zoom, sz * zoom);
                    painter->setPen(Qt::NoPen);
                    painter->setBrush(pvCol);
                    const int ddx = to.x() - from.x();
                    const int ddy = to.y() - from.y();
                    if (ddx == 0 || ddy == 0) {
                        painter->drawRect(r0.united(r1));
                    } else {
                        QPolygonF poly;
                        if ((ddx > 0 && ddy > 0) || (ddx < 0 && ddy < 0)) {
                            const QRectF& a = (ddx > 0) ? r0 : r1;
                            const QRectF& b = (ddx > 0) ? r1 : r0;
                            poly << a.topLeft() << a.topRight() << b.topRight()
                                 << b.bottomRight() << b.bottomLeft() << a.bottomLeft();
                        } else {
                            const QRectF& a = (ddx > 0) ? r0 : r1;
                            const QRectF& b = (ddx > 0) ? r1 : r0;
                            poly << a.bottomLeft() << a.topLeft() << b.topLeft()
                                 << b.topRight() << b.bottomRight() << a.bottomRight();
                        }
                        painter->drawPolygon(poly);
                    }
                } else {
                    painter->setRenderHint(QPainter::Antialiasing, true);
                    QPen linePen(pvCol, std::max(1.0, sz * zoom), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
                    painter->setPen(linePen);
                    painter->drawLine(
                        QPointF(panX + (from.x() + 0.5) * zoom, panY + (from.y() + 0.5) * zoom),
                        QPointF(panX + (to.x() + 0.5) * zoom, panY + (to.y() + 0.5) * zoom));
                }
                painter->restore();
            }
        } else {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing, true);
            QPen linePen(pvCol, std::max(1.0, sz * zoom), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            painter->setPen(linePen);
            painter->drawLine(
                QPointF(panX + (from.x() + 0.5) * zoom, panY + (from.y() + 0.5) * zoom),
                QPointF(panX + (to.x() + 0.5) * zoom, panY + (to.y() + 0.5) * zoom));
            painter->restore();
        }
    }

    if (m_canvas->hasHoverPixel() && (isBrushTool(tool) || tool == GoldenCanvasItem::EraserTool)) {
        const int hx = m_canvas->hoverX();
        const int hy = m_canvas->hoverY();
        const int sz = (tool == GoldenCanvasItem::EraserTool) ? m_canvas->eraserSize() : m_canvas->brushSize();
        const int half = (sz <= 1) ? 0 : (sz / 2);

        QPen outerPen(QColor(0, 0, 0, 190));
        outerPen.setWidth(1);
        outerPen.setCosmetic(true);
        QPen innerPen(QColor(255, 255, 255, 210));
        innerPen.setWidth(1);
        innerPen.setCosmetic(true);
        painter->setBrush(Qt::NoBrush);

        if (tool == GoldenCanvasItem::PixelPenTool || tool == GoldenCanvasItem::EraserTool) {
            if (m_canvas->pixelSquareTip() || sz <= 1) {
                const int x0 = static_cast<int>(std::round(panX + (hx - half) * zoom));
                const int y0 = static_cast<int>(std::round(panY + (hy - half) * zoom));
                const int x1 = static_cast<int>(std::round(panX + (hx - half + sz) * zoom));
                const int y1 = static_cast<int>(std::round(panY + (hy - half + sz) * zoom));
                const int rw = std::max(2, x1 - x0);
                const int rh = std::max(2, y1 - y0);
                painter->setPen(outerPen);
                painter->drawRect(x0, y0, rw - 1, rh - 1);
                if (rw >= 4 && rh >= 4) {
                    painter->setPen(innerPen);
                    painter->drawRect(x0 + 1, y0 + 1, rw - 3, rh - 3);
                }
            } else {
                auto inTip = [&](int tx, int ty) -> bool {
                    if (tx < 0 || tx >= sz || ty < 0 || ty >= sz) {
                        return false;
                    }
                    const int cx2 = 2 * tx + 1 - sz;
                    const int cy2 = 2 * ty + 1 - sz;
                    return (cx2 * cx2 + cy2 * cy2) <= (sz * sz);
                };

                painter->setPen(innerPen);
                for (int ty = 0; ty < sz; ++ty) {
                    for (int tx = 0; tx < sz; ++tx) {
                        if (!inTip(tx, ty)) continue;
                        const int xL = static_cast<int>(std::round(panX + (hx - half + tx) * zoom));
                        const int xR = static_cast<int>(std::round(panX + (hx - half + tx + 1) * zoom));
                        const int yT = static_cast<int>(std::round(panY + (hy - half + ty) * zoom));
                        const int yB = static_cast<int>(std::round(panY + (hy - half + ty + 1) * zoom));
                        if (!inTip(tx, ty - 1) && (yB - yT >= 3)) {
                            painter->drawLine(xL, yT + 1, xR - 1, yT + 1);
                        }
                        if (!inTip(tx, ty + 1) && (yB - yT >= 3)) {
                            painter->drawLine(xL, yB - 2, xR - 1, yB - 2);
                        }
                        if (!inTip(tx - 1, ty) && (xR - xL >= 3)) {
                            painter->drawLine(xL + 1, yT, xL + 1, yB - 1);
                        }
                        if (!inTip(tx + 1, ty) && (xR - xL >= 3)) {
                            painter->drawLine(xR - 2, yT, xR - 2, yB - 1);
                        }
                    }
                }

                painter->setPen(outerPen);
                for (int ty = 0; ty < sz; ++ty) {
                    for (int tx = 0; tx < sz; ++tx) {
                        if (!inTip(tx, ty)) continue;
                        const int xL = static_cast<int>(std::round(panX + (hx - half + tx) * zoom));
                        const int xR = static_cast<int>(std::round(panX + (hx - half + tx + 1) * zoom));
                        const int yT = static_cast<int>(std::round(panY + (hy - half + ty) * zoom));
                        const int yB = static_cast<int>(std::round(panY + (hy - half + ty + 1) * zoom));
                        if (!inTip(tx, ty - 1)) {
                            painter->drawLine(xL, yT, xR - 1, yT);
                        }
                        if (!inTip(tx, ty + 1)) {
                            painter->drawLine(xL, yB - 1, xR - 1, yB - 1);
                        }
                        if (!inTip(tx - 1, ty)) {
                            painter->drawLine(xL, yT, xL, yB - 1);
                        }
                        if (!inTip(tx + 1, ty)) {
                            painter->drawLine(xR - 1, yT, xR - 1, yB - 1);
                        }
                    }
                }
            }
        } else {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing, true);
            const qreal cx = panX + (hx + 0.5) * zoom;
            const qreal cy = panY + (hy + 0.5) * zoom;
            const qreal diam = std::max(3.0, sz * zoom);
            painter->setPen(outerPen);
            painter->drawEllipse(QRectF(cx - diam * 0.5, cy - diam * 0.5, diam, diam));
            if (diam >= 5.0) {
                painter->setPen(innerPen);
                painter->drawEllipse(QRectF(cx - diam * 0.5 + 1.0, cy - diam * 0.5 + 1.0, diam - 2.0, diam - 2.0));
            }
            painter->restore();
        }
    }

    const auto& lassoPts = m_canvas->lassoPoints();
    if (m_canvas->isLassoSelecting() && lassoPts.size() >= 2) {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        QPolygonF scrPoly;
        scrPoly.reserve(static_cast<int>(lassoPts.size()));
        for (const auto& pt : lassoPts) {
            scrPoly.append(QPointF(panX + (pt.x + 0.5) * zoom, panY + (pt.y + 0.5) * zoom));
        }
        QPen outerPen(QColor(255, 255, 255), 3.0);
        painter->setPen(outerPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawPolyline(scrPoly);

        QPen innerPen(QColor(0, 120, 215), 1.5, Qt::DashLine);
        painter->setPen(innerPen);
        painter->drawPolyline(scrPoly);
        painter->restore();
    }

    if (m_canvas->hasSelection() && m_canvas->selectionRect().isValid()) {
        painter->save();
        const auto& lassoPoly = m_canvas->lassoPolygon();
        const QRect sel = m_canvas->selectionRect();

        QPen outerPen(QColor(255, 255, 255), 3.0);
        QPen innerPen(QColor(0, 120, 215), 1.5, Qt::DashLine);
        painter->setBrush(Qt::NoBrush);

        const qreal selRot = m_canvas->selectionRotation();
        if (!lassoPoly.empty() && std::abs(selRot) < 0.001) {
            painter->setRenderHint(QPainter::Antialiasing, true);
            QPolygonF scrPoly;
            scrPoly.reserve(static_cast<int>(lassoPoly.size()));
            for (const auto& pt : lassoPoly) {
                scrPoly.append(QPointF(panX + (pt.x + 0.5) * zoom, panY + (pt.y + 0.5) * zoom));
            }
            painter->setPen(outerPen);
            painter->drawPolygon(scrPoly);
            painter->setPen(innerPen);
            painter->drawPolygon(scrPoly);
        } else {
            const QRectF scrRect(
                panX + sel.x() * zoom,
                panY + sel.y() * zoom,
                sel.width() * zoom,
                sel.height() * zoom);
            painter->save();
            if (std::abs(selRot) > 0.001) {
                painter->setRenderHint(QPainter::Antialiasing, true);
                painter->translate(scrRect.center());
                painter->rotate(selRot);
                const QRectF localRect(-scrRect.width() * 0.5, -scrRect.height() * 0.5, scrRect.width(), scrRect.height());
                painter->setPen(outerPen);
                painter->drawRect(localRect);
                painter->setPen(innerPen);
                painter->drawRect(localRect);
            } else {
                painter->setPen(outerPen);
                painter->drawRect(scrRect);
                painter->setPen(innerPen);
                painter->drawRect(scrRect);
            }
            painter->restore();
        }
        painter->restore();
    }

    painter->restore();
}
