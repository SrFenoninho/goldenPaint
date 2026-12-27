// Golden Paint - Paint 3D Stickers & Textures Library
// Matches Paint 3D's 3-tab Stickers panel (Stickers / Textures / Custom)

#include "krita_stickers.h"
#include "krita_shapes.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QPainter>
#include <QStandardPaths>

#include <algorithm>
#include <cmath>

namespace krita_engine {

namespace {

QImage renderStickerGlyph(Shape2DKind shape, const QColor& fill, const QColor& stroke)
{
    QImage img(160, 160, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing, true);
    Shape2DStyle st;
    st.hasFill = true;
    st.fillColor = fill;
    st.hasStroke = true;
    st.strokeColor = stroke;
    st.strokeWidth = 6;
    paintShape2D(p, shape, QRectF(16, 16, 128, 128), st);
    return img;
}

QImage renderSmileySticker()
{
    QImage img(160, 160, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setBrush(QColor(0xFF, 0xD2, 0x33));
    p.setPen(QPen(QColor(0xD4, 0x8A, 0x00), 6));
    p.drawEllipse(16, 16, 128, 128);
    p.setBrush(QColor(0x2B, 0x2B, 0x2B));
    p.setPen(Qt::NoPen);
    p.drawEllipse(52, 56, 16, 18);
    p.drawEllipse(92, 56, 16, 18);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(0x2B, 0x2B, 0x2B), 8, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(48, 58, 64, 56, 200 * 16, 140 * 16);
    return img;
}

QImage renderRainbowSticker()
{
    QImage img(160, 160, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QColor cols[] = {
        QColor(0xEC,0x1C,0x24), QColor(0xFF,0x7F,0x27), QColor(0xFF,0xF2,0x00),
        QColor(0x0E,0xD1,0x45), QColor(0x00,0xA8,0xF3), QColor(0x6F,0x31,0x98)
    };
    for (int i = 0; i < 6; ++i) {
        p.setPen(QPen(cols[i], 10, Qt::SolidLine, Qt::FlatCap));
        int inset = 14 + i * 10;
        p.drawArc(inset, inset + 26, 160 - inset * 2, 160 - inset * 2, 0, 180 * 16);
    }
    return img;
}

inline uint32_t hash2d(int x, int y, uint32_t seed)
{
    uint32_t h = (uint32_t(x) * 374761393u + uint32_t(y) * 668265263u) ^ seed;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

QImage makeProceduralTexture(const QString& id)
{
    constexpr int S = 160;
    QImage img(S, S, QImage::Format_RGBA8888);
    for (int y = 0; y < S; ++y) {
        uint8_t* row = img.scanLine(y);
        for (int x = 0; x < S; ++x) {
            float n = (hash2d(x, y, 17) & 0xFF) / 255.0f;
            float n2 = (hash2d(x / 4, y / 4, 91) & 0xFF) / 255.0f;
            int r = 128, g = 128, b = 128;

            if (id == QLatin1String("tex_bark")) {
                float ridge = 0.5f + 0.5f * std::sin(x * 0.28f + std::sin(y * 0.08f) * 3.0f);
                float v = 0.45f * ridge + 0.35f * n2 + 0.20f * n;
                r = int(68 + v * 62); g = int(46 + v * 46); b = int(32 + v * 32);
            } else if (id == QLatin1String("tex_concrete")) {
                float v = 0.55f * n2 + 0.45f * n;
                r = g = b = int(152 + v * 58);
            } else if (id == QLatin1String("tex_fur")) {
                float strand = 0.5f + 0.5f * std::sin(x * 0.65f + (y % 12) * 0.3f + n2 * 4.0f);
                r = int(132 + strand * 58 + n * 18);
                g = int(100 + strand * 48 + n * 14);
                b = int(72 + strand * 36 + n * 12);
            } else if (id == QLatin1String("tex_gravel")) {
                int gx = x / 10, gy = y / 10;
                uint32_t h = hash2d(gx, gy, 333);
                float tone = 0.35f + 0.65f * ((h & 0xFF) / 255.0f);
                int base = int(85 + tone * 115);
                r = base + int((h >> 8) % 24) - 12;
                g = base + int((h >> 12) % 20) - 10;
                b = base + int((h >> 16) % 20) - 10;
            } else if (id == QLatin1String("tex_hedge")) {
                float leaf = 0.5f * n2 + 0.5f * n;
                r = int(34 + leaf * 58); g = int(96 + leaf * 92); b = int(28 + leaf * 44);
            } else if (id == QLatin1String("tex_marble")) {
                float vein = std::fabs(std::sin((x * 0.045f + y * 0.032f) + std::sin(x * 0.09f) * 1.4f + n2 * 1.2f));
                float v = std::pow(vein, 0.35f);
                r = int(166 + v * 68); g = int(134 + v * 72); b = int(150 + v * 66);
            } else if (id == QLatin1String("tex_sand")) {
                float wave = 0.5f + 0.5f * std::sin(y * 0.14f + std::sin(x * 0.05f) * 2.0f);
                r = int(196 + wave * 28 + n * 24);
                g = int(162 + wave * 24 + n * 20);
                b = int(106 + wave * 18 + n * 16);
            } else if (id == QLatin1String("tex_wood")) {
                float grain = 0.5f + 0.5f * std::sin(x * 0.16f + std::sin(y * 0.03f) * 2.5f);
                r = int(158 + grain * 48 + n * 12);
                g = int(112 + grain * 38 + n * 10);
                b = int(64 + grain * 26 + n * 8);
            }
            row[x*4+0] = uint8_t(std::clamp(r, 0, 255));
            row[x*4+1] = uint8_t(std::clamp(g, 0, 255));
            row[x*4+2] = uint8_t(std::clamp(b, 0, 255));
            row[x*4+3] = 255;
        }
    }
    return img;
}

} // anonymous namespace

KritaStickerLibrary& KritaStickerLibrary::instance()
{
    static KritaStickerLibrary inst;
    return inst;
}

KritaStickerLibrary::KritaStickerLibrary()
{
    buildBuiltinStickers();
    buildBuiltinTextures();
    reloadCustom();
}

QString KritaStickerLibrary::customDir() const
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (base.isEmpty()) base = QDir::homePath() + QStringLiteral("/.config/goldenPaint");
    return base + QStringLiteral("/stickers");
}

void KritaStickerLibrary::buildBuiltinStickers()
{
    m_stickers.clear();
    m_stickers.push_back({"stk_smiley",  "Smiley",    StickerCategory::Sticker, {}, renderSmileySticker()});
    m_stickers.push_back({"stk_rainbow", "Rainbow",   StickerCategory::Sticker, {}, renderRainbowSticker()});
    m_stickers.push_back({"stk_star",    "Star",      StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Star5, QColor(0xFF,0xCA,0x18), QColor(0xD9,0x8A,0x00))});
    m_stickers.push_back({"stk_heart",   "Heart",     StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Heart, QColor(0xEC,0x1C,0x24), QColor(0x9E,0x0B,0x18))});
    m_stickers.push_back({"stk_sun",     "Sun",       StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::SunBurst, QColor(0xFF,0xA8,0x14), QColor(0xE0,0x66,0x00))});
    m_stickers.push_back({"stk_bolt",    "Lightning", StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Lightning, QColor(0xFF,0xE4,0x24), QColor(0xC8,0x8A,0x00))});
    m_stickers.push_back({"stk_sparkle", "Sparkle",   StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Star4, QColor(0x38,0xB6,0xFF), QColor(0x00,0x67,0xB8))});
    m_stickers.push_back({"stk_moon",    "Moon",      StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Crescent, QColor(0x8C,0x6E,0xE6), QColor(0x4E,0x34,0xA8))});
    m_stickers.push_back({"stk_check",   "Check",     StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Checkmark, QColor(0x0E,0xD1,0x45), QColor(0x00,0x7A,0x29))});
    m_stickers.push_back({"stk_bubble",  "Callout",   StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::SpeechRound, QColor(0xFF,0xFF,0xFF), QColor(0x2B,0x57,0x9A))});
    m_stickers.push_back({"stk_arrow",   "Arrow",     StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::ArrowRight, QColor(0x00,0xA8,0xF3), QColor(0x00,0x5A,0x9E))});
    m_stickers.push_back({"stk_flag",    "Flag",      StickerCategory::Sticker, {}, renderStickerGlyph(Shape2DKind::Flag, QColor(0xFF,0x5C,0x8A), QColor(0xB8,0x1D,0x52))});
}

void KritaStickerLibrary::buildBuiltinTextures()
{
    m_textures.clear();
    const QPair<QString, QString> defs[] = {
        {"tex_bark",     "Bark"},
        {"tex_concrete", "Concrete"},
        {"tex_fur",      "Fur"},
        {"tex_gravel",   "Gravel"},
        {"tex_hedge",    "Hedge"},
        {"tex_marble",   "Marble"},
        {"tex_sand",     "Sand"},
        {"tex_wood",     "Wood"},
    };
    for (const auto& d : defs) {
        m_textures.push_back({d.first, d.second, StickerCategory::Texture, {}, makeProceduralTexture(d.first)});
    }
}

void KritaStickerLibrary::reloadCustom()
{
    m_custom.clear();
    QDir dir(customDir());
    if (!dir.exists()) return;
    const QStringList filters = {QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.webp")};
    for (const QFileInfo& fi : dir.entryInfoList(filters, QDir::Files, QDir::Name)) {
        QImage img(fi.absoluteFilePath());
        if (img.isNull()) continue;
        StickerItem it;
        it.id = fi.fileName();
        it.name = fi.baseName();
        it.category = StickerCategory::Custom;
        it.filePath = fi.absoluteFilePath();
        it.image = img.convertToFormat(QImage::Format_RGBA8888);
        m_custom.push_back(it);
    }
}

QVector<StickerItem> KritaStickerLibrary::itemsForCategory(StickerCategory cat) const
{
    if (cat == StickerCategory::Sticker) return m_stickers;
    if (cat == StickerCategory::Texture) return m_textures;
    return m_custom;
}

bool KritaStickerLibrary::importCustomSticker(const QString& srcPath, QString* errorOut)
{
    QImage img(srcPath);
    if (img.isNull()) {
        if (errorOut) *errorOut = QStringLiteral("Could not load sticker image.");
        return false;
    }
    return addCustomStickerImage(QFileInfo(srcPath).baseName(), img);
}

bool KritaStickerLibrary::addCustomStickerImage(const QString& name, const QImage& img)
{
    if (img.isNull()) return false;
    QDir().mkpath(customDir());
    QString base = name.isEmpty() ? QStringLiteral("sticker") : name;
    QString safe;
    for (QChar c : base) {
        if (c.isLetterOrNumber() || c == '_' || c == '-') safe.append(c);
    }
    if (safe.isEmpty()) safe = QStringLiteral("sticker");
    QString outPath = customDir() + "/" + safe + QStringLiteral(".png");
    int suffix = 1;
    while (QFile::exists(outPath)) {
        outPath = customDir() + "/" + safe + "_" + QString::number(suffix++) + QStringLiteral(".png");
    }
    if (!img.save(outPath, "PNG"))
        return false;
    reloadCustom();
    return true;
}

bool KritaStickerLibrary::deleteCustomSticker(const QString& id)
{
    for (const auto& it : m_custom) {
        if (it.id == id && !it.filePath.isEmpty()) {
            QFile::remove(it.filePath);
            reloadCustom();
            return true;
        }
    }
    return false;
}

} // namespace krita_engine
