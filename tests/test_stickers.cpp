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

void testProceduralTextures() {
    const golden::ProceduralTexture types[6] = {
        golden::ProceduralTexture::Wood,
        golden::ProceduralTexture::Stone,
        golden::ProceduralTexture::Fabric,
        golden::ProceduralTexture::Paper,
        golden::ProceduralTexture::Grid,
        golden::ProceduralTexture::Dots
    };

    std::vector<golden::Canvas> generated;
    for (int i = 0; i < 6; ++i) {
        golden::Canvas t1 = golden::generateProceduralTexture(types[i], 64, 64);
        golden::Canvas t2 = golden::generateProceduralTexture(types[i], 64, 64);
        CHECK(t1.width() == 64);
        CHECK(t1.height() == 64);
        CHECK(t1.rawData() == t2.rawData());
        generated.push_back(std::move(t1));
    }

    // Conta: 6 texturas procedimentais => C(6,2) = 15 pares distintos.
    int distinctPairs = 0;
    for (size_t i = 0; i < generated.size(); ++i) {
        for (size_t j = i + 1; j < generated.size(); ++j) {
            if (generated[i].rawData() != generated[j].rawData()) {
                distinctPairs++;
            }
        }
    }
    CHECK(distinctPairs == 15);

    // Conta Grid 64x64: stepX = 64 / 4 = 16 => x=0 e x=16 estao sobre linha (74, 128, 196, 255), x=3,y=5 e fundo (245, 248, 252, 255).
    const golden::Canvas& grid = generated[4];
    CHECK(grid.pixel(0, 5) == (golden::Color{74, 128, 196, 255}));
    CHECK(grid.pixel(16, 5) == (golden::Color{74, 128, 196, 255}));
    CHECK(grid.pixel(3, 5) == (golden::Color{245, 248, 252, 255}));
}

void testStickerAssetsAndLicense() {
    QFile lic(QStringLiteral(REPO_SOURCE_DIR) + "/src/app/assets/stickers/LICENSE");
    CHECK(lic.exists());
    CHECK(lic.open(QIODevice::ReadOnly));
    const QString licText = QString::fromUtf8(lic.readAll());
    CHECK(licText.contains("Apache License"));
    CHECK(licText.contains("Version 2.0"));

    QFile tp(QStringLiteral(REPO_SOURCE_DIR) + "/THIRD_PARTY");
    CHECK(tp.exists());
    CHECK(tp.open(QIODevice::ReadOnly));
    const QString tpText = QString::fromUtf8(tp.readAll());
    CHECK(tpText.contains("Noto Emoji"));
    CHECK(tpText.contains("Apache"));

    const char* svgResources[12] = {
        ":/assets/stickers/emoji_u2b50.svg",
        ":/assets/stickers/emoji_u2764.svg",
        ":/assets/stickers/emoji_u2600.svg",
        ":/assets/stickers/emoji_u2601.svg",
        ":/assets/stickers/emoji_u1f308.svg",
        ":/assets/stickers/emoji_u1f338.svg",
        ":/assets/stickers/emoji_u1f525.svg",
        ":/assets/stickers/emoji_u1f680.svg",
        ":/assets/stickers/emoji_u1f4a1.svg",
        ":/assets/stickers/emoji_u1f3b5.svg",
        ":/assets/stickers/emoji_u1f600.svg",
        ":/assets/stickers/emoji_u1f60e.svg"
    };
    for (const char* res : svgResources) {
        QFile f(QString::fromUtf8(res));
        CHECK(f.exists());
        CHECK(f.size() > 100);
    }
}

void testStickersUiAndExternalImages() {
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
    canvas->newDocument(240, 180);
    QCoreApplication::processEvents();

    auto* btnTabStickers = findVisualItem(win->contentItem(), "btnTabStickers");
    CHECK(btnTabStickers != nullptr);
    clickItem(win, btnTabStickers);
    CHECK(win->property("activeTab").toInt() == 5);
    CHECK(canvas->currentTool() == GoldenCanvasItem::StickerTool);

    auto* stickersPanel = findVisualItem(win->contentItem(), "stickersPanel");
    auto* catFig = findVisualItem(win->contentItem(), "btnStickerCatFigurative");
    auto* catTex = findVisualItem(win->contentItem(), "btnStickerCatTextures");
    auto* catCus = findVisualItem(win->contentItem(), "btnStickerCatCustom");
    auto* galleryScroll = findVisualItem(win->contentItem(), "stickerGalleryScroll");
    CHECK(stickersPanel != nullptr && stickersPanel->isVisible());
    CHECK(catFig != nullptr && std::abs(catFig->height() - 40.0) <= 2.0);
    CHECK(catTex != nullptr && std::abs(catTex->height() - 40.0) <= 2.0);
    CHECK(catCus != nullptr && std::abs(catCus->height() - 40.0) <= 2.0);
    CHECK(galleryScroll != nullptr && galleryScroll->isVisible());

    // Conta: categoria 0 contem os 12 autocolantes figurativos SVG.
    CHECK(canvas->stickerCatalog().size() == 12);

    auto* item0 = findVisualItem(win->contentItem(), "btnStickerItem0");
    CHECK(item0 != nullptr);
    clickItem(win, item0);
    CHECK(canvas->stickerBoxActive());

    auto* overlay = findVisualItem(win->contentItem(), "stickerBoxOverlay");
    CHECK(overlay != nullptr && overlay->isVisible());
    // Conta: tela 240x180, autocolante 128x128 => maxW = 180, maxH = 135 => 128x128 centrado em ((240-128)/2, (180-128)/2) = (56, 26).
    CHECK(canvas->stickerBoxRect() == QRect(56, 26, 128, 128));

    // Carimbo mantem a caixa ativa e grava no historico
    auto* btnStamp = findVisualItem(win->contentItem(), "btnPanelStickerStamp");
    auto* btnCommit = findVisualItem(win->contentItem(), "btnPanelStickerCommit");
    CHECK(btnStamp != nullptr && btnCommit != nullptr);
    clickItem(win, btnStamp);
    CHECK(canvas->stickerBoxActive());
    CHECK(canvas->canUndo());

    canvas->setStickerBoxRect(10, 10, 64, 64);
    canvas->setStickerOpacity(50);
    QCoreApplication::processEvents();
    clickItem(win, btnCommit);
    CHECK(!canvas->stickerBoxActive());

    // Undo / Redo reais por teclado
    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    // Conta: apos anular as duas estampagens sobre tela nova branca, o centro (120, 90) volta a branco puro (255, 255, 255).
    CHECK(canvas->pixelColor(120, 90) == QColor(255, 255, 255, 255));

    QTest::keyClick(win, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(120, 90) != QColor(255, 255, 255, 255));

    // Categoria 1: 6 texturas procedimentais
    clickItem(win, catTex);
    CHECK(canvas->stickerCategory() == 1);
    CHECK(canvas->stickerCatalog().size() == 6);
    auto* texGridItem = findVisualItem(win->contentItem(), "btnStickerItem4");
    CHECK(texGridItem != nullptr);
    clickItem(win, texGridItem);
    CHECK(canvas->stickerBoxActive());
    clickItem(win, btnCommit);
    CHECK(!canvas->stickerBoxActive());

    // Categoria 2 ("Adicionar autocolante") + Menu -> "Inserir" com PNG, JPG e SVG externos em QTemporaryDir
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());

    const QString pngPath = tmpDir.filePath("bloco_azul.png");
    QImage pngImg(32, 32, QImage::Format_RGBA8888);
    pngImg.fill(QColor(20, 100, 220, 255));
    CHECK(pngImg.save(pngPath, "PNG"));

    const QString jpgPath = tmpDir.filePath("bloco_verde.jpg");
    QImage jpgImg(32, 32, QImage::Format_RGB888);
    jpgImg.fill(QColor(0, 200, 0));
    CHECK(jpgImg.save(jpgPath, "JPG", 100));

    const QString svgPath = tmpDir.filePath("circulo_vermelho.svg");
    {
        QFile svgFile(svgPath);
        CHECK(svgFile.open(QIODevice::WriteOnly));
        svgFile.write("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"40\" height=\"40\">"
                      "<rect x=\"0\" y=\"0\" width=\"40\" height=\"40\" fill=\"#FF0000\"/></svg>");
        svgFile.close();
    }

    canvas->newDocument(200, 160);
    QCoreApplication::processEvents();

    // 1) Adicionar autocolante personalizado SVG pela 3.a categoria
    clickItem(win, btnTabStickers);
    clickItem(win, catCus);
    CHECK(canvas->stickerCategory() == 2);
    auto* btnAddCustom = findVisualItem(win->contentItem(), "btnAddCustomSticker");
    CHECK(btnAddCustom != nullptr && btnAddCustom->isVisible());
    clickItem(win, btnAddCustom);

    auto* insertModal = findVisualItem(win->contentItem(), "fileInsertModal");
    auto* inputInsertPath = findVisualItem(win->contentItem(), "inputInsertPath");
    auto* btnInsertConfirm = findVisualItem(win->contentItem(), "btnInsertConfirm");
    CHECK(insertModal != nullptr && insertModal->isVisible());
    CHECK(inputInsertPath != nullptr && btnInsertConfirm != nullptr);

    inputInsertPath->setProperty("text", svgPath);
    clickItem(win, btnInsertConfirm);
    CHECK(!insertModal->isVisible());
    CHECK(canvas->stickerCatalog().size() == 1);
    CHECK(canvas->stickerBoxActive());
    // Conta: SVG 40x40 centrado em 200x160 => ((200-40)/2, (160-40)/2) = (80, 60).
    CHECK(canvas->stickerBoxRect() == QRect(80, 60, 40, 40));
    canvas->setStickerOpacity(50);
    clickItem(win, btnCommit);
    // Conta: vermelho (255, 0, 0) a 50 % sobre branco (255, 255, 255) => (255, round(127.5)=128, 128).
    const QColor cSvg = canvas->pixelColor(100, 80);
    CHECK(cSvg.red() == 255);
    CHECK(std::abs(cSvg.green() - 128) <= 1);
    CHECK(std::abs(cSvg.blue() - 128) <= 1);

    // 2) Menu principal -> "Inserir" com PNG externo via provider nativo
    auto mockProvider = std::make_shared<MockFileDialogProvider>();
    mockProvider->nextOpenFile = pngPath;
    GoldenCanvasItem::setFileDialogProvider(mockProvider);

    auto* btnMenu = findVisualItem(win->contentItem(), "btnMenu");
    CHECK(btnMenu != nullptr);
    clickItem(win, btnMenu);
    auto* btnMenuInsert = findVisualItem(win->contentItem(), "btnMenuInsert");
    CHECK(btnMenuInsert != nullptr && btnMenuInsert->isVisible());
    clickItem(win, btnMenuInsert);
    CHECK(!insertModal->isVisible());
    CHECK(canvas->stickerBoxActive());
    // Conta: PNG 32x32 centrado em 200x160 => ((200-32)/2, (160-32)/2) = (84, 64).
    CHECK(canvas->stickerBoxRect() == QRect(84, 64, 32, 32));
    canvas->commitActiveSticker();
    CHECK(canvas->pixelColor(100, 80) == QColor(20, 100, 220, 255));
    GoldenCanvasItem::setFileDialogProvider(nullptr);

    // Validar modal de insercao isolado
    QMetaObject::invokeMethod(insertModal, "openFor", Q_ARG(QVariant, "insert"));
    CHECK(insertModal->isVisible());
    QMetaObject::invokeMethod(insertModal, "close");
    CHECK(!insertModal->isVisible());

    // 3) Inserir JPG externo e testar Undo
    CHECK(canvas->insertExternalImage(jpgPath));
    CHECK(canvas->stickerBoxActive());
    canvas->setStickerBoxRect(10, 10, 32, 32);
    CHECK(canvas->commitActiveSticker());
    const QColor cJpg = canvas->pixelColor(20, 20);
    CHECK(cJpg.green() > 190 && cJpg.red() < 15 && cJpg.blue() < 15);

    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(20, 20) == QColor(255, 255, 255, 255));
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);

    testStampTransformMath();
    testProceduralTextures();
    testStickerAssetsAndLicense();
    testStickersUiAndExternalImages();

    std::cout << "test_stickers: todos os testes aprovados\n";
    return 0;
}
