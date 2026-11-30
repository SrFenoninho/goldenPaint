#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QtTest/QTest>
#include <cmath>
#include <iostream>

#include "canvas_item.h"
#include "file_dialog_provider.h"
#include "check.h"
#include "golden/stickers.h"

#ifndef REPO_SOURCE_DIR
#define REPO_SOURCE_DIR "."
#endif

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QQuickItem* findVisualItem(QQuickItem* root, const QString& name) {
    if (!root) {
        return nullptr;
    }
    if (root->objectName() == name) {
        return root;
    }
    const auto children = root->childItems();
    for (QQuickItem* child : children) {
        if (QQuickItem* found = findVisualItem(child, name)) {
            return found;
        }
    }
    return nullptr;
}

void clickItem(QQuickWindow* win, QQuickItem* item) {
    CHECK(item != nullptr);
    const QPointF scenePos = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5));
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, scenePos.toPoint());
    QCoreApplication::processEvents();
}

void testStampTransformMath() {
    golden::Canvas dst(20, 20, {100, 120, 140, 255});
    golden::Canvas src(4, 4, {200, 40, 20, 255});

    // Conta: aTop = 1.0 * 0.5 = 0.5, aBot = 1.0 => aOut = 1.0 (255).
    // outR = 0.5 * 200 + 0.5 * 100 = 150; outG = 0.5 * 40 + 0.5 * 120 = 80; outB = 0.5 * 20 + 0.5 * 140 = 80.
    const golden::Rect dirty = golden::stampTransformedBuffer(
        dst, src.rawData().data(), 4, 4, 5.0f, 6.0f, 8.0f, 8.0f, 0.0f, false, false, 0.5f);
    CHECK(!dirty.isEmpty());

    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            const golden::Color c = dst.pixel(x, y);
            if (x >= 5 && x < 13 && y >= 6 && y < 14) {
                CHECK(c == (golden::Color{150, 80, 80, 255}));
            } else {
                CHECK(c == (golden::Color{100, 120, 140, 255}));
            }
        }
    }

    // Conta: opacidade 0.0 => aTop = 0.0 => nenhum pixel alterado.
    const auto snapshot = dst.rawData();
    const golden::Rect emptyDirty = golden::stampTransformedBuffer(
        dst, src.rawData().data(), 4, 4, 2.0f, 2.0f, 6.0f, 6.0f, 0.0f, false, false, 0.0f);
    CHECK(emptyDirty.isEmpty());
    CHECK(dst.rawData() == snapshot);

    // Conta: sobre fundo transparente (aBot = 0), pixel (240, 120, 60, 128) com opacidade 1.0 mantem RGBA exato.
    golden::Canvas transparentDst(8, 8, {0, 0, 0, 0});
    golden::Canvas semiSrc(2, 2, {240, 120, 60, 128});
    golden::stampTransformedBuffer(transparentDst, semiSrc.rawData().data(), 2, 2, 2.0f, 3.0f, 2.0f, 2.0f);
    CHECK(transparentDst.pixel(2, 3) == (golden::Color{240, 120, 60, 128}));
    CHECK(transparentDst.pixel(0, 0) == (golden::Color{0, 0, 0, 0}));

    // Rotacao 90 graus e espelhamentos H e V numa matriz 2x2 de cores puras
    golden::Canvas quad(2, 2, {0, 0, 0, 255});
    const golden::Color red{255, 0, 0, 255};
    const golden::Color green{0, 255, 0, 255};
    const golden::Color blue{0, 0, 255, 255};
    const golden::Color yellow{255, 255, 0, 255};
    quad.setPixel(0, 0, red);
    quad.setPixel(1, 0, green);
    quad.setPixel(0, 1, blue);
    quad.setPixel(1, 1, yellow);

    golden::Canvas board(16, 8, {0, 0, 0, 0});
    // Conta flipH: coluna 0 <-> coluna 1 => (2,2)=green, (3,2)=red, (2,3)=yellow, (3,3)=blue.
    golden::stampTransformedBuffer(board, quad.rawData().data(), 2, 2, 2.0f, 2.0f, 2.0f, 2.0f, 0.0f, true, false, 1.0f);
    CHECK(board.pixel(2, 2) == green);
    CHECK(board.pixel(3, 2) == red);
    CHECK(board.pixel(2, 3) == yellow);
    CHECK(board.pixel(3, 3) == blue);

    // Conta flipV: linha 0 <-> linha 1 => (6,2)=blue, (7,2)=yellow, (6,3)=red, (7,3)=green.
    golden::stampTransformedBuffer(board, quad.rawData().data(), 2, 2, 6.0f, 2.0f, 2.0f, 2.0f, 0.0f, false, true, 1.0f);
    CHECK(board.pixel(6, 2) == blue);
    CHECK(board.pixel(7, 2) == yellow);
    CHECK(board.pixel(6, 3) == red);
    CHECK(board.pixel(7, 3) == green);

    // Conta rotacao +90 graus horario: (0,0)->(1,0), (0,1)->(0,0), (1,1)->(0,1), (1,0)->(1,1).
    golden::stampTransformedBuffer(board, quad.rawData().data(), 2, 2, 10.0f, 2.0f, 2.0f, 2.0f, 90.0f, false, false, 1.0f);
    CHECK(board.pixel(10, 2) == blue);
    CHECK(board.pixel(11, 2) == red);
    CHECK(board.pixel(10, 3) == yellow);
    CHECK(board.pixel(11, 3) == green);
}

void testStickersUiAndExternalImages() {
    QTemporaryDir customDir;
    CHECK(customDir.isValid());
    GoldenCanvasItem::setCustomStickersDirOverride(customDir.filePath("custom_stickers"));

    registerGoldenPaintTypes();
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* win = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(win != nullptr);
    win->show();
    CHECK(QTest::qWaitForWindowExposed(win));

    auto* canvas = win->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvas != nullptr);
    canvas->newDocument(200, 160);
    QCoreApplication::processEvents();

    auto* btnTabStickers = findVisualItem(win->contentItem(), "btnTabStickers");
    CHECK(btnTabStickers != nullptr);
    clickItem(win, btnTabStickers);
    CHECK(win->property("activeTab").toInt() == 5);
    CHECK(canvas->currentTool() == GoldenCanvasItem::StickerTool);

    auto* stickersPanel = findVisualItem(win->contentItem(), "stickersPanel");
    auto* galleryScroll = findVisualItem(win->contentItem(), "stickerGalleryScroll");
    auto* btnAddCustom = findVisualItem(win->contentItem(), "btnAddCustomSticker");
    auto* btnMakeSticker = findVisualItem(win->contentItem(), "btnCreateStickerFromSelection");
    auto* lblEmpty = findVisualItem(win->contentItem(), "lblEmptyCustomStickers");
    CHECK(stickersPanel != nullptr && stickersPanel->isVisible());
    CHECK(galleryScroll != nullptr && galleryScroll->isVisible());
    CHECK(btnAddCustom != nullptr && btnAddCustom->isVisible());
    CHECK(btnMakeSticker != nullptr && btnMakeSticker->isVisible() && !btnMakeSticker->isEnabled());
    CHECK(lblEmpty != nullptr && lblEmpty->isVisible());
    CHECK(canvas->stickerCatalog().isEmpty());

    // Predefined category tabs and Stamp buttons must not exist
    CHECK(findVisualItem(win->contentItem(), "btnStickerCatFigurative") == nullptr);
    CHECK(findVisualItem(win->contentItem(), "btnStickerCatTextures") == nullptr);
    CHECK(findVisualItem(win->contentItem(), "btnStickerCatCustom") == nullptr);
    CHECK(findVisualItem(win->contentItem(), "btnPanelStickerStamp") == nullptr);
    CHECK(findVisualItem(win->contentItem(), "btnStickerStamp") == nullptr);

    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());

    const QString pngPath = tmpDir.filePath("blue_block.png");
    QImage pngImg(32, 32, QImage::Format_RGBA8888);
    pngImg.fill(QColor(20, 100, 220, 255));
    CHECK(pngImg.save(pngPath, "PNG"));

    const QString jpgPath = tmpDir.filePath("green_block.jpg");
    QImage jpgImg(32, 32, QImage::Format_RGB888);
    jpgImg.fill(QColor(0, 200, 0));
    CHECK(jpgImg.save(jpgPath, "JPG", 100));

    const QString svgPath = tmpDir.filePath("red_square.svg");
    {
        QFile svgFile(svgPath);
        CHECK(svgFile.open(QIODevice::WriteOnly));
        svgFile.write("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"40\" height=\"40\">"
                      "<rect x=\"0\" y=\"0\" width=\"40\" height=\"40\" fill=\"#FF0000\"/></svg>");
        svgFile.close();
    }

    auto mockProvider = std::make_shared<MockFileDialogProvider>();
    mockProvider->nextOpenFile = svgPath;
    GoldenCanvasItem::setFileDialogProvider(mockProvider);

    clickItem(win, btnAddCustom);
    CHECK(canvas->stickerCatalog().size() == 1);
    CHECK(!lblEmpty->isVisible());
    CHECK(canvas->stickerBoxActive());
    CHECK(canvas->stickerBoxRect() == QRect(80, 60, 40, 40));

    auto* btnCancel = findVisualItem(win->contentItem(), "btnPanelStickerCancel");
    auto* btnCommit = findVisualItem(win->contentItem(), "btnPanelStickerCommit");
    CHECK(btnCancel != nullptr && btnCommit != nullptr);
    canvas->setStickerOpacity(50);
    clickItem(win, btnCommit);
    CHECK(!canvas->stickerBoxActive());

    const QColor cSvg = canvas->pixelColor(100, 80);
    CHECK(cSvg.red() == 255);
    CHECK(std::abs(cSvg.green() - 128) <= 1);
    CHECK(std::abs(cSvg.blue() - 128) <= 1);

    // Re-select custom sticker from the grid, cancel it, then undo/redo previous commit
    auto* item0 = findVisualItem(win->contentItem(), "btnStickerItem0");
    CHECK(item0 != nullptr);
    QTRY_VERIFY_WITH_TIMEOUT(item0->isVisible() && item0->width() >= 20.0 && item0->height() >= 20.0 &&
                             item0->mapToScene(QPointF(0, 0)).x() > 100.0, 2000);
    clickItem(win, item0);
    CHECK(canvas->stickerBoxActive());
    clickItem(win, btnCancel);
    CHECK(!canvas->stickerBoxActive());

    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(100, 80) == QColor(255, 255, 255, 255));
    QTest::keyClick(win, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(100, 80) != QColor(255, 255, 255, 255));

    // Menu -> Insert external PNG
    mockProvider->nextOpenFile = pngPath;
    auto* btnMenu = findVisualItem(win->contentItem(), "btnMenu");
    CHECK(btnMenu != nullptr);
    clickItem(win, btnMenu);
    auto* btnMenuInsert = findVisualItem(win->contentItem(), "btnMenuInsert");
    CHECK(btnMenuInsert != nullptr && btnMenuInsert->isVisible());
    clickItem(win, btnMenuInsert);
    CHECK(canvas->hasSelection());
    CHECK(canvas->selectionRect().width() == 32);
    CHECK(canvas->selectionRect().height() == 32);
    const QRect sr = canvas->selectionRect();
    CHECK(canvas->pixelColor(sr.center().x(), sr.center().y()) == QColor(20, 100, 220, 255));
    GoldenCanvasItem::setFileDialogProvider(nullptr);

    // External JPG insert + commit + Undo
    CHECK(canvas->insertExternalImage(jpgPath));
    CHECK(canvas->stickerBoxActive());
    canvas->setStickerBoxRect(10, 10, 32, 32);
    CHECK(canvas->commitActiveSticker());
    const QColor cJpg = canvas->pixelColor(20, 20);
    CHECK(cJpg.green() > 190 && cJpg.red() < 15 && cJpg.blue() < 15);

    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(20, 20) == QColor(255, 255, 255, 255));
    GoldenCanvasItem::setCustomStickersDirOverride(QString());
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);

    testStampTransformMath();
    testStickersUiAndExternalImages();

    std::cout << "test_stickers: all tests passed\n";
    return 0;
}
