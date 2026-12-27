// Golden Paint - Autonomous Deep Bug-Hunter & Chaos Fuzzer
// Runs continuous adversarial tests across Engine + UI + I/O + Small/Large Canvases
// Usage: QT_QPA_PLATFORM=offscreen ./bug_hunter --seconds 30 --seed 42 --report bug_hunter_report.md

#include "ui/paint3d_mainwindow.h"
#include "ui/paint3d_widgets.h"
#include "krita_engine/krita_brush_engine.h"
#include "krita_engine/krita_document.h"
#include "krita_engine/krita_filters.h"
#include "krita_engine/krita_ora_io.h"
#include "krita_engine/krita_shapes.h"
#include "krita_engine/krita_stickers.h"

#include <QAbstractButton>
#include <QApplication>
#include <QComboBox>
#include <QDateTime>
#include <QElapsedTimer>
#include <QFile>
#include <QLabel>
#include <QListWidget>
#include <QSlider>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>
#include <QTextEdit>
#include <QTextStream>
#include <QToolButton>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>

using namespace ui;
using namespace krita_engine;

namespace {

struct BugFinding {
    QString category;
    QString description;
    uint64_t round = 0;
    uint64_t seed = 0;
};

struct HunterContext {
    std::mt19937_64 rng;
    uint64_t seed = 0;
    uint64_t round = 0;
    uint64_t totalChecks = 0;
    QVector<BugFinding> bugs;
    QSet<QString> uniqueKeys;

    void recordBug(const QString& cat, const QString& desc) {
        QString key = cat + QStringLiteral("::") + desc.left(80);
        if (!uniqueKeys.contains(key)) {
            uniqueKeys.insert(key);
            bugs.push_back({cat, desc, round, seed});
            std::cerr << "[BUG FOUND] [" << cat.toStdString() << "] (round " << round
                      << ", seed " << seed << "): " << desc.toStdString() << std::endl;
        }
    }

    int randInt(int lo, int hi) {
        if (lo > hi) std::swap(lo, hi);
        std::uniform_int_distribution<int> d(lo, hi);
        return d(rng);
    }

    double randReal(double lo, double hi) {
        std::uniform_real_distribution<double> d(lo, hi);
        return d(rng);
    }
};

// Suite 1: All 28 2D Shapes & Curves across tiny, small, and normal canvases
void fuzzShapes2D(HunterContext& ctx)
{
    const int sizes[] = {8, 16, 24, 32, 64, 160};
    int dim = sizes[ctx.randInt(0, 5)];
    QImage img(dim, dim, QImage::Format_RGBA8888);

    QVector<Shape2DKind> allShapes = lineAndCurveKinds();
    allShapes += closedShape2DKinds();
    Shape2DKind kind = allShapes[ctx.randInt(0, allShapes.size() - 1)];

    Shape2DStyle st;
    st.hasStroke = true;
    st.hasFill = (ctx.randInt(0, 1) == 1);
    st.strokeWidth = (dim <= 32) ? 1 : ctx.randInt(1, 6);
    st.strokeColor = QColor(ctx.randInt(0, 255), ctx.randInt(0, 255), ctx.randInt(0, 255));
    st.fillColor = QColor(ctx.randInt(0, 255), ctx.randInt(0, 255), ctx.randInt(0, 255));
    st.opacity = 1.0;
    st.antiAlias = (dim > 48);

    int margin = std::max(1, dim / 8);
    QRectF r(margin, margin, std::max(4, dim - margin * 2), std::max(4, dim - margin * 2));
    QVector<QPointF> cpts;
    if (isCurveShape(kind)) {
        int n = curveControlPointCount(kind);
        for (int i = 0; i < n; ++i) {
            qreal t = qreal(i) / std::max(1, n - 1);
            cpts.push_back(QPointF(r.left() + r.width() * t,
                                   r.center().y() + ((i % 2 == 1) ? -r.height() * 0.3 : r.height() * 0.3)));
        }
    }

    img.fill(Qt::transparent);
    {
        QPainter p(&img);
        paintShape2D(p, kind, r, st, cpts);
    }

    int opaquePx = 0, translucentPx = 0;
    for (int y = 0; y < dim; ++y) {
        const uint8_t* row = img.constScanLine(y);
        for (int x = 0; x < dim; ++x) {
            uint8_t a = row[x * 4 + 3];
            if (a == 255) ++opaquePx;
            else if (a > 0) ++translucentPx;
        }
    }
    ++ctx.totalChecks;
    if (opaquePx + translucentPx == 0) {
        ctx.recordBug(QStringLiteral("Shapes2D"),
            QStringLiteral("Shape '%1' rendered 0 pixels on %2x%2 canvas (rect=%3x%4)")
                .arg(shape2DName(kind, false)).arg(dim).arg(r.width()).arg(r.height()));
    }
    // Small shapes MUST be solid opaque (zero translucent gray mush!)
    if (dim <= 32 && translucentPx > 0) {
        ctx.recordBug(QStringLiteral("Shapes2D-Translucent"),
            QStringLiteral("Shape '%1' had %2 translucent pixels on %3x%3 canvas (opaque=%4)")
                .arg(shape2DName(kind, false)).arg(translucentPx).arg(dim).arg(opaquePx));
    }

    // Adversarial degenerate rect test (0x0, negative, huge out-of-bounds) — must never crash
    {
        QImage deg(16, 16, QImage::Format_RGBA8888);
        deg.fill(Qt::transparent);
        QPainter p(&deg);
        paintShape2D(p, kind, QRectF(5, 5, 0, 0), st, cpts);
        paintShape2D(p, kind, QRectF(10, 10, -8, -8), st, cpts);
        paintShape2D(p, kind, QRectF(-500, -500, 1200, 1200), st, cpts);
    }
    ++ctx.totalChecks;
}

// Suite 2: All 10 Brushes + Edge Coordinates + PixelPen Exactness
void fuzzBrushes(HunterContext& ctx)
{
    const int dims[] = {1, 4, 16, 32, 96};
    int w = dims[ctx.randInt(0, 4)];
    int h = dims[ctx.randInt(0, 4)];
    QImage img(w, h, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);

    KritaBrushEngine eng;
    BrushSettings s;
    s.preset = static_cast<BrushPreset>(ctx.randInt(0, 9));
    s.thickness = ctx.randInt(1, 60);
    s.opacity = ctx.randReal(0.1, 1.0);
    s.color = QColor(ctx.randInt(0, 255), ctx.randInt(0, 255), ctx.randInt(0, 255));
    s.finish = static_cast<MaterialFinish>(ctx.randInt(0, 3));
    s.fillTolerance = ctx.randInt(0, 100);
    s.fillContiguous = (ctx.randInt(0, 1) == 1);

    if (s.preset == BrushPreset::FillBucket) {
        QPoint seed(ctx.randInt(-5, w + 5), ctx.randInt(-5, h + 5));
        KritaBrushEngine::floodFill(img, seed, s.color, s.opacity, s.fillTolerance, s.fillContiguous);
    } else {
        QPointF p0(ctx.randReal(-20, w + 20), ctx.randReal(-20, h + 20));
        eng.beginStroke(img, p0, ctx.randReal(0.05, 1.2), s);
        int steps = ctx.randInt(1, 12);
        for (int i = 0; i < steps; ++i) {
            QPointF pi(ctx.randReal(-20, w + 20), ctx.randReal(-20, h + 20));
            eng.strokeTo(img, pi, ctx.randReal(0.05, 1.2), s);
        }
        eng.endStroke();
    }
    ++ctx.totalChecks;

    // Exact PixelPen 1x1 invariant: floor(x,y) ALWAYS paints ONLY (floor(x), floor(y))
    if (w >= 8 && h >= 8) {
        QImage pImg(w, h, QImage::Format_RGBA8888);
        pImg.fill(Qt::transparent);
        BrushSettings ps;
        ps.preset = BrushPreset::PixelPen;
        ps.thickness = 1;
        ps.opacity = 1.0;
        ps.color = QColor(12, 34, 56);
        int tx = ctx.randInt(1, w - 2);
        int ty = ctx.randInt(1, h - 2);
        double fx = tx + ctx.randReal(0.01, 0.99);
        double fy = ty + ctx.randReal(0.01, 0.99);
        eng.beginStroke(pImg, QPointF(fx, fy), 1.0, ps);
        eng.endStroke();
        if (pImg.pixelColor(tx, ty) != QColor(12, 34, 56, 255)) {
            ctx.recordBug(QStringLiteral("PixelPen-Accuracy"),
                QStringLiteral("PixelPen at (%1,%2) missed target pixel (%3,%4)").arg(fx).arg(fy).arg(tx).arg(ty));
        }
        if (pImg.pixelColor(tx + 1, ty).alpha() != 0 || pImg.pixelColor(tx, ty + 1).alpha() != 0) {
            ctx.recordBug(QStringLiteral("PixelPen-Bleed"),
                QStringLiteral("PixelPen 1px at (%1,%2) bled into neighbor pixel!").arg(fx).arg(fy));
        }
        ++ctx.totalChecks;
    }
}

// Suite 3: Multi-Layer Chaos + History + Transform Symmetries
void fuzzLayersAndTransforms(HunterContext& ctx)
{
    KritaDocument doc;
    int w = ctx.randInt(4, 64);
    int h = ctx.randInt(4, 64);
    doc.reset(w, h, ctx.randInt(0, 1) == 1);

    int ops = ctx.randInt(8, 24);
    for (int i = 0; i < ops; ++i) {
        int op = ctx.randInt(0, 12);
        switch (op) {
        case 0: doc.addLayer(); break;
        case 1: doc.duplicateLayer(doc.activeLayerIndex()); break;
        case 2: doc.removeLayer(doc.activeLayerIndex()); break;
        case 3: doc.clearLayer(doc.activeLayerIndex()); break;
        case 4: doc.moveLayer(doc.activeLayerIndex(), ctx.randInt(0, std::max(0, doc.layerCount() - 1))); break;
        case 5: doc.mergeDown(doc.activeLayerIndex()); break;
        case 6: doc.flattenAll(); break;
        case 7: doc.setLayerOpacity(doc.activeLayerIndex(), ctx.randReal(0.0, 1.0)); break;
        case 8: doc.setLayerVisible(doc.activeLayerIndex(), ctx.randInt(0, 1) == 1); break;
        case 9: doc.setLayerBlendMode(doc.activeLayerIndex(), static_cast<BlendMode>(ctx.randInt(0, 13))); break;
        case 10: doc.undo(); break;
        case 11: doc.redo(); break;
        case 12:
            if (auto* l = doc.activeLayer()) {
                l->image.detach();
                l->image.setPixelColor(ctx.randInt(0, doc.width() - 1), ctx.randInt(0, doc.height() - 1),
                                       QColor(ctx.randInt(0, 255), ctx.randInt(0, 255), ctx.randInt(0, 255), 255));
                doc.pushHistory(QStringLiteral("Paint"));
            }
            break;
        }
        if (doc.layerCount() < 1 || doc.activeLayerIndex() < 0 || doc.activeLayerIndex() >= doc.layerCount()) {
            ctx.recordBug(QStringLiteral("Layers-Invariant"),
                QStringLiteral("Invalid layer stack: count=%1 active=%2").arg(doc.layerCount()).arg(doc.activeLayerIndex()));
            return;
        }
        QImage comp = doc.composite();
        if (comp.size() != QSize(doc.width(), doc.height())) {
            ctx.recordBug(QStringLiteral("Composite-Size"),
                QStringLiteral("Composite size mismatch: %1x%2 vs %3x%4")
                    .arg(comp.width()).arg(comp.height()).arg(doc.width()).arg(doc.height()));
            return;
        }
        ++ctx.totalChecks;
    }

    // 4x Rotate90 symmetry invariant
    QImage orig = doc.composite();
    for (int k = 0; k < 4; ++k) doc.rotate90(true);
    if (doc.composite() != orig) {
        ctx.recordBug(QStringLiteral("Transform-Rotate90"), QStringLiteral("4x rotate90(CW) did not restore original image!"));
    }
    // 2x Flip symmetry invariant
    doc.flipCanvas(true);
    doc.flipCanvas(true);
    if (doc.composite() != orig) {
        ctx.recordBug(QStringLiteral("Transform-FlipH"), QStringLiteral("2x flipCanvas(H) did not restore original image!"));
    }
    ++ctx.totalChecks;
}

// Suite 4: Filters (Premultiplied Blur halo check + Effects + Unsharp)
void fuzzFilters(HunterContext& ctx)
{
    int w = ctx.randInt(8, 48);
    int h = ctx.randInt(8, 48);
    QImage img(w, h, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);
    for (int y = h / 4; y < (3 * h) / 4; ++y)
        for (int x = w / 4; x < (3 * w) / 4; ++x)
            img.setPixelColor(x, y, QColor(255, 255, 0, 255));

    double rad = ctx.randReal(0.5, 5.0);
    QImage blurred = applyKritaGaussianBlur(img, rad);
    for (int y = 0; y < h; ++y) {
        const uint8_t* row = blurred.constScanLine(y);
        for (int x = 0; x < w; ++x) {
            const uint8_t* p = row + x * 4;
            if (p[3] > 20 && (p[0] < 230 || p[1] < 230 || p[2] > 20)) {
                ctx.recordBug(QStringLiteral("Filter-BlurHalo"),
                    QStringLiteral("Dark halo in blur at (%1,%2): rgba(%3,%4,%5,%6)")
                        .arg(x).arg(y).arg(p[0]).arg(p[1]).arg(p[2]).arg(p[3]));
                return;
            }
        }
    }
    QImage eff = applyPaint3DEffect(img, ctx.randInt(0, 17), ctx.randReal(0.0, 1.0),
                                    ctx.randReal(0.0, 360.0), ctx.randReal(0.0, 1.0));
    QImage sharp = applyKritaUnsharpMask(img, ctx.randReal(0.5, 4.0), ctx.randReal(0.5, 2.5));
    if (eff.size() != img.size() || sharp.size() != img.size()) {
        ctx.recordBug(QStringLiteral("Filter-Size"), QStringLiteral("Filter altered image dimensions!"));
    }
    ++ctx.totalChecks;
}

// Suite 5: OpenRaster I/O + Corrupted Archive Fuzzing
void fuzzOraIO(HunterContext& ctx, const QTemporaryDir& tmpDir)
{
    KritaDocument doc;
    doc.reset(ctx.randInt(4, 64), ctx.randInt(4, 64), ctx.randInt(0, 1) == 1);
    int extra = ctx.randInt(1, 4);
    for (int i = 0; i < extra; ++i) {
        int idx = doc.addLayer(QStringLiteral("FuzzLayer_%1").arg(i));
        doc.setLayerOpacity(idx, ctx.randReal(0.1, 1.0));
        doc.setLayerBlendMode(idx, static_cast<BlendMode>(ctx.randInt(0, 13)));
        doc.layerAt(idx)->image.fill(QColor(ctx.randInt(0, 255), ctx.randInt(0, 255), ctx.randInt(0, 255), 180));
    }

    QString path = tmpDir.filePath(QStringLiteral("fuzz_%1.ora").arg(ctx.round));
    QString err;
    if (!KritaOraIO::saveOra(doc, path, &err)) {
        ctx.recordBug(QStringLiteral("ORA-Save"), err);
        return;
    }
    KritaDocument loaded;
    if (!KritaOraIO::loadOra(loaded, path, &err)) {
        ctx.recordBug(QStringLiteral("ORA-Load"), err);
        return;
    }
    if (loaded.layerCount() != doc.layerCount() || loaded.width() != doc.width() || loaded.height() != doc.height()) {
        ctx.recordBug(QStringLiteral("ORA-Roundtrip"), QStringLiteral("Mismatch after ORA reload"));
    }

    // Corrupted/garbage file must fail gracefully without crashing
    QString badPath = tmpDir.filePath(QStringLiteral("corrupt_%1.ora").arg(ctx.round));
    QFile f(badPath);
    if (f.open(QIODevice::WriteOnly)) {
        QByteArray junk(ctx.randInt(0, 256), '\0');
        for (int i = 0; i < junk.size(); ++i) junk[i] = char(ctx.randInt(0, 255));
        f.write(junk);
        f.close();
    }
    KritaDocument badDoc;
    KritaOraIO::loadOra(badDoc, badPath, &err); // must not crash
    QFile::remove(path);
    QFile::remove(badPath);
    ++ctx.totalChecks;
}

// Suite 6: Full Interactive UI Chaos Fuzzer (Windows, Selection Lifecycle, Zoom, i18n, Small Canvas)
void fuzzUiChaos(HunterContext& ctx, Paint3DMainWindow& win)
{
    auto* doc = win.document();
    auto* canvas = win.canvas();

    // Randomize canvas size including small pixel art sizes
    const int sizes[] = {8, 16, 32, 64, 240, 800};
    int cw = sizes[ctx.randInt(0, 5)];
    int ch = sizes[ctx.randInt(0, 5)];
    doc->reset(cw, ch, ctx.randInt(0, 1) == 1);
    QApplication::processEvents();

    // Verify Zoom bounds & slider sync
    qreal targetZoom = ctx.randReal(0.001, 5000.0);
    canvas->setZoom(targetZoom);
    QApplication::processEvents();
    if (canvas->zoom() < canvas->minZoom() - 1e-4 || canvas->zoom() > canvas->maxZoom() + 1e-4) {
        ctx.recordBug(QStringLiteral("UI-ZoomBounds"),
            QStringLiteral("Canvas zoom %1 outside [%2, %3]").arg(canvas->zoom()).arg(canvas->minZoom()).arg(canvas->maxZoom()));
    }

    // Selection lifecycle invariant: switching away from Select to Brush MUST clear selection!
    canvas->setToolMode(CanvasToolMode::SelectRect);
    canvas->selectAll();
    if (!canvas->hasSelection()) {
        ctx.recordBug(QStringLiteral("UI-SelectAll"), QStringLiteral("selectAll() did not activate selection!"));
    }
    canvas->setToolMode(CanvasToolMode::Brush);
    if (canvas->hasSelection()) {
        ctx.recordBug(QStringLiteral("UI-StaleSelection"),
            QStringLiteral("Selection stayed stuck on screen after switching to Brush!"));
    }

    // Random tab switch + language toggle + theme toggle + zero "Krita" check
    int tab = ctx.randInt(0, 6);
    win.selectTopTab(tab);
    win.setPortuguese(ctx.randInt(0, 1) == 1);
    win.setDarkMode(ctx.randInt(0, 1) == 1);
    QApplication::processEvents();

    for (auto* l : win.findChildren<QLabel*>()) {
        if (l->text().contains(QStringLiteral("krita"), Qt::CaseInsensitive))
            ctx.recordBug(QStringLiteral("UI-KritaLeak"), QStringLiteral("QLabel contains Krita: %1").arg(l->text()));
    }
    for (auto* b : win.findChildren<QAbstractButton*>()) {
        if (b->text().contains(QStringLiteral("krita"), Qt::CaseInsensitive))
            ctx.recordBug(QStringLiteral("UI-KritaLeak"), QStringLiteral("Button contains Krita: %1").arg(b->text()));
    }

    // Stickers on random canvas size (must never trigger UB or leave empty sticker)
    auto stickers = KritaStickerLibrary::instance().itemsForCategory(StickerCategory::Sticker);
    if (!stickers.isEmpty()) {
        canvas->startStickerPlacement(stickers[ctx.randInt(0, stickers.size() - 1)].image);
        if (!canvas->hasActiveSticker())
            ctx.recordBug(QStringLiteral("UI-Sticker"), QStringLiteral("startStickerPlacement failed on %1x%2").arg(cw).arg(ch));
        canvas->stampActiveSticker(false);
    }

    // Text2D on random canvas size
    win.selectTopTab(4);
    QPoint center(canvas->width() / 2, canvas->height() / 2);
    QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, center);
    QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, center);
    QApplication::processEvents();
    if (canvas->hasActiveTextBox()) {
        if (auto* te = canvas->findChild<QTextEdit*>())
            te->setPlainText(QStringLiteral("Olá 123"));
        canvas->commitTextBox();
    }

    // Restore Light Mode
    win.setDarkMode(false);
    ++ctx.totalChecks;
}

} // namespace

int main(int argc, char* argv[])
{
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    app.setStyle(new AbsoluteSliderStyle(app.style()));

    double maxSeconds = 15.0;
    uint64_t seed = uint64_t(QDateTime::currentMSecsSinceEpoch());
    QString reportPath = QStringLiteral("bug_hunter_report.md");

    for (int i = 1; i < argc; ++i) {
        QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg == QLatin1String("--seconds") && i + 1 < argc)
            maxSeconds = QString::fromLocal8Bit(argv[++i]).toDouble();
        else if (arg == QLatin1String("--seed") && i + 1 < argc)
            seed = QString::fromLocal8Bit(argv[++i]).toULongLong();
        else if (arg == QLatin1String("--report") && i + 1 < argc)
            reportPath = QString::fromLocal8Bit(argv[++i]);
    }

    HunterContext ctx;
    ctx.seed = seed;
    ctx.rng.seed(seed);

    QTemporaryDir tmpDir;
    Paint3DMainWindow win;
    win.resize(1280, 800);
    win.show();
    QApplication::processEvents();

    std::cout << "=== Golden Paint Autonomous Bug-Hunter ===" << std::endl;
    std::cout << "Seed: " << seed << " | Duration target: " << maxSeconds << "s" << std::endl;

    QElapsedTimer timer;
    timer.start();
    qint64 lastPrintMs = 0;

    while (timer.elapsed() < qint64(maxSeconds * 1000.0)) {
        ++ctx.round;
        fuzzShapes2D(ctx);
        fuzzBrushes(ctx);
        fuzzLayersAndTransforms(ctx);
        fuzzFilters(ctx);
        if (ctx.round % 5 == 0) fuzzOraIO(ctx, tmpDir);
        if (ctx.round % 4 == 0) fuzzUiChaos(ctx, win);

        if (timer.elapsed() - lastPrintMs >= 5000) {
            lastPrintMs = timer.elapsed();
            std::cout << "[Progress] " << (timer.elapsed() / 1000.0) << "s | rounds=" << ctx.round
                      << " | checks=" << ctx.totalChecks << " | unique_bugs=" << ctx.bugs.size() << std::endl;
        }
    }

    double elapsedSec = timer.elapsed() / 1000.0;
    std::cout << "=== Finished in " << elapsedSec << "s | rounds=" << ctx.round
              << " | checks=" << ctx.totalChecks << " | unique_bugs=" << ctx.bugs.size() << " ===" << std::endl;

    // Write structured Mega Report (Markdown)
    QFile rf(reportPath);
    if (rf.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        QTextStream out(&rf);
        out << "# Golden Paint — Autonomous Bug-Hunter Mega Report\n\n";
        out << "- **Timestamp:** " << QDateTime::currentDateTime().toString(Qt::ISODate) << "\n";
        out << "- **Seed:** `" << seed << "`\n";
        out << "- **Duration:** " << QString::number(elapsedSec, 'f', 2) << " s\n";
        out << "- **Total Fuzz Rounds:** " << ctx.round << "\n";
        out << "- **Total Invariant Checks Executed:** " << ctx.totalChecks << "\n";
        out << "- **Unique Bugs Found:** **" << ctx.bugs.size() << "**\n\n";
        if (ctx.bugs.isEmpty()) {
            out << "## Status: CLEAN (0 bugs found)\n\n"
                << "All engine, UI, small-canvas, shape solidity, pixel-pen accuracy, blur halo, selection lifecycle, "
                << "zoom bounds, and OpenRaster I/O invariants passed across " << ctx.totalChecks << " checks.\n";
        } else {
            out << "## Discovered Bugs\n\n";
            out << "| # | Category | Round | Seed | Description |\n";
            out << "|---|----------|-------|------|-------------|\n";
            for (int i = 0; i < ctx.bugs.size(); ++i) {
                const auto& b = ctx.bugs[i];
                out << "| " << (i + 1) << " | `" << b.category << "` | " << b.round
                    << " | `" << b.seed << "` | " << b.description << " |\n";
            }
        }
        rf.close();
    }

    return ctx.bugs.isEmpty() ? 0 : 2;
}
