// Golden Paint - Paint 3D Stickers & Textures Library
// Matches Paint 3D's 3-tab Stickers panel (Stickers / Textures / Custom)

#pragma once

#include <QImage>
#include <QString>
#include <QVector>

namespace krita_engine {

enum class StickerCategory {
    Sticker = 0,
    Texture = 1,
    Custom = 2
};

struct StickerItem {
    QString id;
    QString name;
    StickerCategory category = StickerCategory::Sticker;
    QString filePath;
    QImage image;
};

class KritaStickerLibrary {
public:
    static KritaStickerLibrary& instance();

    QVector<StickerItem> itemsForCategory(StickerCategory cat) const;
    bool importCustomSticker(const QString& srcPath, QString* errorOut = nullptr);
    bool addCustomStickerImage(const QString& name, const QImage& img);
    bool deleteCustomSticker(const QString& id);
    void reloadCustom();

private:
    KritaStickerLibrary();
    void buildBuiltinStickers();
    void buildBuiltinTextures();
    QString customDir() const;

    QVector<StickerItem> m_stickers;
    QVector<StickerItem> m_textures;
    QVector<StickerItem> m_custom;
};

} // namespace krita_engine
