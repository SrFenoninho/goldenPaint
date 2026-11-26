#include <QFile>
#include <QGuiApplication>
#include <QClipboard>
#include <QPainter>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QTemporaryDir>
#include <QTest>
#include <QWheelEvent>
#include <iostream>
#include <cmath>

#include "canvas_item.h"
#include "file_dialog_provider.h"
#include "golden/brush.h"
#include "golden/eraser.h"
#include "golden/shapes.h"
#include "check.h"

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", QByteArrayLiteral("offscreen"));
    QGuiApplication app(argc, argv);

    registerGoldenPaintTypes();
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));

    CHECK(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);

    // 1. Teste Caneta de pixel (Pixel-Perfect)
    {
        canvasItem->newDocument(800, 600);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setBrushOpacity(100);
        canvasItem->setActiveColor(QColor(255, 0, 0, 255));

        canvasItem->startStroke(100.0, 100.0);
        canvasItem->endStroke();

        CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 0, 0, 255));

        const QPoint neighbors[8] = {
            {99, 100}, {101, 100}, {100, 99}, {100, 101},
            {99, 99}, {101, 99}, {99, 101}, {101, 101}
        };
        for (const auto& nb : neighbors) {
            CHECK(canvasItem->pixelColor(nb.x(), nb.y()) == QColor(255, 255, 255, 255));
        }

        // Repetir com brushSize = 3
        canvasItem->newDocument(800, 600);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(3);
        canvasItem->setActiveColor(QColor(0, 255, 0, 255));

        canvasItem->startStroke(200.0, 200.0);
        canvasItem->endStroke();

        int greenCount = 0;
        for (int y = 195; y <= 205; ++y) {
            for (int x = 195; x <= 205; ++x) {
                if (canvasItem->pixelColor(x, y) == QColor(0, 255, 0, 255)) {
                    greenCount++;
                    // Verifica que esta estritamente no quadrado [199..201, 199..201]
                    CHECK(x >= 199 && x <= 201 && y >= 199 && y <= 201);
                }
            }
        }
        CHECK(greenCount == 9);
    }

    // 2. Teste Eliminar selecao (Delete e botao)
    {
        canvasItem->newDocument(800, 600);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(40);
        canvasItem->setActiveColor(QColor(0, 0, 255, 255));
        canvasItem->startStroke(70.0, 70.0);
        canvasItem->endStroke();

        CHECK(canvasItem->pixelColor(50, 50) == QColor(0, 0, 255, 255));
        CHECK(canvasItem->pixelColor(89, 89) == QColor(0, 0, 255, 255));

        canvasItem->setSelection(50, 50, 40, 40);
        CHECK(canvasItem->hasSelection());

        canvasItem->deleteSelection();
        CHECK(!canvasItem->hasSelection());
        const QColor p50 = canvasItem->pixelColor(50, 50);
        const QColor p70 = canvasItem->pixelColor(70, 70);
        const QColor p89 = canvasItem->pixelColor(89, 89);
        CHECK(p50.alpha() == 0 || p50 == QColor(255, 255, 255, 255));
        CHECK(p70.alpha() == 0 || p70 == QColor(255, 255, 255, 255));
        CHECK(p89.alpha() == 0 || p89 == QColor(255, 255, 255, 255));
    }

    // 3. Teste Cortar, Colar e Mover
    {
        canvasItem->newDocument(800, 600);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(40);
        canvasItem->setActiveColor(QColor(0, 0, 255, 255));
        canvasItem->startStroke(70.0, 70.0);
        canvasItem->endStroke();

        canvasItem->setSelection(50, 50, 40, 40);
        canvasItem->cutSelection();
        CHECK(!canvasItem->hasSelection());
        const QColor cutPx = canvasItem->pixelColor(70, 70);
        CHECK(cutPx.alpha() == 0 || cutPx == QColor(255, 255, 255, 255));

        canvasItem->pasteSelection();
        CHECK(canvasItem->hasSelection());
        CHECK(canvasItem->pixelColor(70, 70) == QColor(0, 0, 255, 255));

        canvasItem->moveSelection(20, 20);
        const QColor oldPx = canvasItem->pixelColor(50, 50);
        CHECK(oldPx.alpha() == 0 || oldPx == QColor(255, 255, 255, 255));
        CHECK(canvasItem->pixelColor(70, 70) == QColor(0, 0, 255, 255));
        CHECK(canvasItem->pixelColor(90, 90) == QColor(0, 0, 255, 255));
    }

    // 4. Teste Desfazer e Refazer
    {
        canvasItem->newDocument(800, 600);
        const QColor orig = canvasItem->pixelColor(100, 100);
        canvasItem->setActiveColor(QColor(255, 0, 0, 255));
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->startStroke(100.0, 100.0);
        canvasItem->endStroke();
        CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 0, 0, 255));

        canvasItem->undo();
        CHECK(canvasItem->pixelColor(100, 100) == orig);

        canvasItem->redo();
        CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 0, 0, 255));
    }

    // 5. Teste Historico temporal
    {
        canvasItem->newDocument(800, 600);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);

        canvasItem->setActiveColor(QColor(10, 10, 10, 255));
        canvasItem->startStroke(10.0, 10.0);
        canvasItem->endStroke();

        canvasItem->setActiveColor(QColor(20, 20, 20, 255));
        canvasItem->startStroke(20.0, 20.0);
        canvasItem->endStroke();

        canvasItem->setActiveColor(QColor(30, 30, 30, 255));
        canvasItem->startStroke(30.0, 30.0);
        canvasItem->endStroke();

        CHECK(canvasItem->historyCount() >= 3);

        canvasItem->goToHistoryIndex(1);
        CHECK(canvasItem->pixelColor(10, 10) == QColor(10, 10, 10, 255));
        CHECK(canvasItem->pixelColor(20, 20) != QColor(20, 20, 20, 255));
        CHECK(canvasItem->pixelColor(30, 30) != QColor(30, 30, 30, 255));

        canvasItem->goToHistoryIndex(3);
        CHECK(canvasItem->pixelColor(30, 30) == QColor(30, 30, 30, 255));
    }

    // 6. Teste Redimensionamento da tela
    {
        canvasItem->newDocument(800, 600);
        CHECK(canvasItem->canvasWidth() == 800);
        CHECK(canvasItem->canvasHeight() == 600);

        const bool ok = canvasItem->resizeOrResampleCanvas(1024, 768, false);
        CHECK(ok);
        CHECK(canvasItem->canvasWidth() == 1024);
        CHECK(canvasItem->canvasHeight() == 768);
    }

    // 7. Teste de Controlos de Zoom e Barras de Scroll
    {
        auto* zoomControls = window->findChild<QQuickItem*>("zoomControls");
        CHECK(zoomControls != nullptr);
        CHECK(zoomControls->width() > 0.0);

        auto* btnZoomIn = window->findChild<QQuickItem*>("btnZoomIn");
        CHECK(btnZoomIn != nullptr);

        auto* btnZoomOut = window->findChild<QQuickItem*>("btnZoomOut");
        CHECK(btnZoomOut != nullptr);

        auto* btnZoomReset = window->findChild<QQuickItem*>("btnZoomReset");
        CHECK(btnZoomReset != nullptr);
        CHECK(!btnZoomReset->property("text").toString().isEmpty());

        auto* vScrollBar = window->findChild<QQuickItem*>("workspaceVScrollBar");
        CHECK(vScrollBar != nullptr);

        auto* hScrollBar = window->findChild<QQuickItem*>("workspaceHScrollBar");
        CHECK(hScrollBar != nullptr);
    }

    // 8. Teste de Dialogos nativos
    {
        const auto* mo = canvasItem->metaObject();
        CHECK(mo->indexOfMethod("getOpenFileNameNative(QString,QString)") >= 0);
        CHECK(mo->indexOfMethod("getSaveFileNameNative(QString,QString,QString)") >= 0);

        const QString openRes = canvasItem->getOpenFileNameNative();
        CHECK(openRes.isEmpty()); // em offscreen retorna vazio de imediato sem bloquear

        const QString saveRes = canvasItem->getSaveFileNameNative("", "teste.ora");
        CHECK(saveRes.isEmpty());
    }

    // 9. Teste de Cores personalizadas (alteracao direta da cor ativa vs adicao a paleta)
    {
        auto* colorDialog = window->findChild<QObject*>("colorDialog");
        CHECK(colorDialog != nullptr);
        CHECK(!colorDialog->property("visible").toBool());

        auto* activeColorMouseArea = window->findChild<QQuickItem*>("activeColorMouseArea");
        CHECK(activeColorMouseArea != nullptr);

        const int initialPaletteCount = canvasItem->paletteColors().size();

        // Fluxo A: Clicar na cor ativa para alterar diretamente sem poluir a paleta (addToPalette = false)
        QMetaObject::invokeMethod(colorDialog, "open", Q_ARG(QVariant, canvasItem->activeColor()), Q_ARG(QVariant, false));
        CHECK(colorDialog->property("visible").toBool());
        colorDialog->setProperty("rVal", 70);
        colorDialog->setProperty("gVal", 80);
        colorDialog->setProperty("bVal", 90);
        QMetaObject::invokeMethod(colorDialog, "accept");

        CHECK(!colorDialog->property("visible").toBool());
        CHECK(canvasItem->activeColor() == QColor(70, 80, 90, 255));
        // A paleta permanece intacta sem nova amostra criada
        CHECK(canvasItem->paletteColors().size() == initialPaletteCount);

        // Fluxo B: Clicar no botao + para adicionar cor a paleta (addToPalette = true)
        QMetaObject::invokeMethod(colorDialog, "open", Q_ARG(QVariant, canvasItem->activeColor()), Q_ARG(QVariant, true));
        CHECK(colorDialog->property("visible").toBool());
        colorDialog->setProperty("rVal", 200);
        colorDialog->setProperty("gVal", 100);
        colorDialog->setProperty("bVal", 50);
        QMetaObject::invokeMethod(colorDialog, "accept");

        CHECK(!colorDialog->property("visible").toBool());
        CHECK(canvasItem->activeColor() == QColor(200, 100, 50, 255));
        CHECK(canvasItem->paletteColors().size() == initialPaletteCount + 1);

        const auto pal = canvasItem->paletteColors();
        bool foundCustom = false;
        for (const auto& c : pal) {
            if (c.toString().toLower() == QStringLiteral("#c86432")) {
                foundCustom = true;
                break;
            }
        }
        CHECK(foundCustom);
    }

    // 10. Teste de Fidelidade do Zoom (tela mantem-se branca limpa sem artefactos cinzentos)
    {
        canvasItem->newDocument(800, 600);
        canvasItem->setZoom(8.0);
        CHECK(canvasItem->pixelGridVisible());

        // Com zoom alto (>= 8.0x), o fundo da tela continua #ffffff imaculado
        CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));
        CHECK(canvasItem->pixelColor(400, 300) == QColor(255, 255, 255, 255));

        canvasItem->setZoom(32.0);
        CHECK(canvasItem->pixelGridVisible());
        CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));
        CHECK(canvasItem->pixelColor(400, 300) == QColor(255, 255, 255, 255));

        canvasItem->setZoom(1.0);
    }

    // 11. Paridade Aseprite: Filtro Pixel-Perfect L-corner e Simple Ink na UI
    {
        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setBrushOpacity(100);
        canvasItem->setPixelPerfectStroke(true);
        canvasItem->setActiveColor(QColor(255, 0, 0, 255));

        canvasItem->startStroke(10.0, 10.0);
        canvasItem->continueStroke(11.0, 10.0);
        canvasItem->continueStroke(11.0, 11.0);
        canvasItem->continueStroke(12.0, 11.0);
        canvasItem->continueStroke(12.0, 12.0);
        canvasItem->endStroke();

        // 5 entradas com 2 cantos em L -> 3 pixeis diagonais exatos
        CHECK(canvasItem->pixelColor(10, 10) == QColor(255, 0, 0, 255));
        CHECK(canvasItem->pixelColor(11, 11) == QColor(255, 0, 0, 255));
        CHECK(canvasItem->pixelColor(12, 12) == QColor(255, 0, 0, 255));
        CHECK(canvasItem->pixelColor(11, 10) == QColor(255, 255, 255, 255));
        CHECK(canvasItem->pixelColor(12, 11) == QColor(255, 255, 255, 255));

        // Simple Ink opacidade 50 %: R=G=B = round(255 * 127 / 255) = 127 uniforme sem dupla sobreposicao
        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(2);
        canvasItem->setBrushOpacity(50);
        canvasItem->setActiveColor(QColor(0, 0, 0, 255));

        canvasItem->startStroke(20.0, 20.0);
        canvasItem->continueStroke(30.0, 20.0);
        canvasItem->continueStroke(25.0, 20.0);
        canvasItem->continueStroke(25.0, 30.0);
        canvasItem->endStroke();

        CHECK(canvasItem->pixelColor(25, 20) == QColor(127, 127, 127, 255));
        CHECK(canvasItem->pixelColor(28, 20) == QColor(127, 127, 127, 255));
        canvasItem->setBrushOpacity(100);
    }

    // 12. Borracha discreta, Balde com tolerancia/modo global e Laco binario
    {
        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
        canvasItem->setEraserSize(3);
        canvasItem->startStroke(50.0, 50.0);
        canvasItem->endStroke();

        // 3x3 = 9 pixeis alfa 0, vizinho imediato (48, 50) alfa 255
        CHECK(canvasItem->pixelColor(50, 50).alpha() == 0);
        CHECK(canvasItem->pixelColor(49, 49).alpha() == 0);
        CHECK(canvasItem->pixelColor(51, 51).alpha() == 0);
        CHECK(canvasItem->pixelColor(48, 50).alpha() == 255);
        CHECK(canvasItem->pixelColor(52, 50).alpha() == 255);

        // Balde global nao contiguo na UI
        canvasItem->newDocument(40, 40);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(4);
        canvasItem->setActiveColor(QColor(40, 50, 60, 255));
        canvasItem->startStroke(5.0, 5.0);
        canvasItem->endStroke();
        canvasItem->startStroke(30.0, 30.0);
        canvasItem->endStroke();

        canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
        canvasItem->setFillTolerance(5);
        canvasItem->setFillContiguous(false);
        canvasItem->setActiveColor(QColor(240, 120, 10, 255));
        canvasItem->startStroke(5.0, 5.0);
        canvasItem->endStroke();

        CHECK(canvasItem->pixelColor(5, 5) == QColor(240, 120, 10, 255));
        CHECK(canvasItem->pixelColor(30, 30) == QColor(240, 120, 10, 255));
        canvasItem->setFillTolerance(0);
        canvasItem->setFillContiguous(true);
    }

    // 13. Vizinho mais proximo, Formas Pixel-Perfect, Shift+Clique, Alt+Clique e Botao Direito
    {
        canvasItem->newDocument(2, 2);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setActiveColor(QColor(255, 0, 0, 255));
        canvasItem->startStroke(0.0, 0.0);
        canvasItem->endStroke();
        canvasItem->setActiveColor(QColor(0, 0, 255, 255));
        canvasItem->startStroke(1.0, 1.0);
        canvasItem->endStroke();

        canvasItem->setResampleNearestNeighbor(true);
        CHECK(canvasItem->resizeOrResampleCanvas(6, 6, true));
        CHECK(canvasItem->pixelColor(2, 2) == QColor(255, 0, 0, 255));
        CHECK(canvasItem->pixelColor(3, 3) == QColor(0, 0, 255, 255));
        canvasItem->setResampleNearestNeighbor(false);

        canvasItem->newDocument(80, 80);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setActiveColor(QColor(180, 20, 90, 255));
        canvasItem->startStroke(10.0, 20.0);
        canvasItem->endStroke();
        canvasItem->strokeLineFromLast(30.0, 20.0);
        CHECK(canvasItem->pixelColor(20, 20) == QColor(180, 20, 90, 255));

        canvasItem->setActiveColor(QColor(0, 0, 0, 255));
        canvasItem->quickEyedropper(20.0, 20.0);
        CHECK(canvasItem->activeColor() == QColor(180, 20, 90, 255));
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::PixelPenTool);

        canvasItem->startRightErase(20.0, 20.0);
        canvasItem->endRightErase();
        CHECK(canvasItem->pixelColor(20, 20).alpha() == 0);
        canvasItem->undo();
        CHECK(canvasItem->pixelColor(20, 20) == QColor(180, 20, 90, 255));
    }

    // 14. Marco M4: Licenca MIT, manifestos de empacotamento e fluxo de release
    {
        const QString root = QStringLiteral(REPO_SOURCE_DIR);
        CHECK(QFile::exists(root + QStringLiteral("/LICENSE")));
        CHECK(QFile::exists(root + QStringLiteral("/THIRD_PARTY")));
        CHECK(QFile::exists(root + QStringLiteral("/tools/packaging/linux/io.github.golden_paint.GoldenPaint.svg")));
        CHECK(QFile::exists(root + QStringLiteral("/tools/packaging/linux/io.github.golden_paint.GoldenPaint.desktop")));
        CHECK(QFile::exists(root + QStringLiteral("/tools/packaging/linux/io.github.golden_paint.GoldenPaint.metainfo.xml")));
        CHECK(QFile::exists(root + QStringLiteral("/tools/packaging/flatpak/io.github.golden_paint.GoldenPaint.yml")));
        CHECK(QFile::exists(root + QStringLiteral("/.github/workflows/release.yml")));
    }

    window->show();
    QCoreApplication::processEvents();

    // 15. Espessura monotonica (2, 8, 20, 40 px) nas 9 ferramentas, Formas Pixel-Perfect (1, 4, 10) e sliderSize bidirecional
    {
        const golden::BrushType allBrushes[8] = {
            golden::BrushType::Marker,
            golden::BrushType::Calligraphy,
            golden::BrushType::OilBrush,
            golden::BrushType::Watercolor,
            golden::BrushType::PixelPen,
            golden::BrushType::GraphitePencil,
            golden::BrushType::Crayon,
            golden::BrushType::SprayCan
        };
        const int testSizes[4] = {2, 8, 20, 40};

        for (auto bt : allBrushes) {
            int prevCov = 0;
            int prevH = 0;
            for (int sz : testSizes) {
                golden::Canvas c(200, 140, {255, 255, 255, 255});
                golden::Brush b(bt, {10, 20, 30, 255}, sz, 1.0f);
                b.setUseMyPaint(true);
                b.paintLine(c, {30, 70}, {170, 70});

                int cov = 0;
                int minY = 140;
                int maxY = -1;
                for (int y = 0; y < 140; ++y) {
                    for (int x = 0; x < 200; ++x) {
                        if (c.pixel(x, y) != golden::Color{255, 255, 255, 255}) {
                            ++cov;
                            minY = std::min(minY, y);
                            maxY = std::max(maxY, y);
                        }
                    }
                }
                const int effH = (maxY >= minY) ? (maxY - minY + 1) : 0;
                CHECK(cov > prevCov);
                CHECK(effH > prevH);
                prevCov = cov;
                prevH = effH;
            }
        }

        // 9.a ferramenta: Borracha (motor discreto e motor MyPaint)
        for (bool mp : {false, true}) {
            int prevCov = 0;
            int prevH = 0;
            for (int sz : testSizes) {
                golden::Canvas c(200, 140, {20, 80, 160, 255});
                golden::Eraser er(sz, {0, 0, 0, 0});
                er.setUseMyPaint(mp);
                er.paintLine(c, {30, 70}, {170, 70});

                int cov = 0;
                int minY = 140;
                int maxY = -1;
                for (int y = 0; y < 140; ++y) {
                    for (int x = 0; x < 200; ++x) {
                        if (c.pixel(x, y).a < 255) {
                            ++cov;
                            minY = std::min(minY, y);
                            maxY = std::max(maxY, y);
                        }
                    }
                }
                const int effH = (maxY >= minY) ? (maxY - minY + 1) : 0;
                CHECK(cov > prevCov);
                CHECK(effH > prevH);
                prevCov = cov;
                prevH = effH;
            }
        }

        // Formas Pixel-Perfect com strokeWidth = 1, 4, 10
        int prevShapeStroke = 0;
        for (int sw : {1, 4, 10}) {
            golden::Canvas c(80, 60, {255, 255, 255, 255});
            golden::ShapeParams sp;
            sp.type = golden::ShapeType::Rectangle;
            sp.x = 10.0f;
            sp.y = 10.0f;
            sp.width = 40.0f;
            sp.height = 30.0f;
            sp.hasStroke = true;
            sp.strokeColor = {0, 0, 0, 255};
            sp.strokeWidth = static_cast<float>(sw);
            sp.pixelPerfect = true;
            golden::stampShape(c, sp);

            int cnt = 0;
            for (int y = 0; y < 60; ++y) {
                for (int x = 0; x < 80; ++x) {
                    if (c.pixel(x, y) == golden::Color{0, 0, 0, 255}) ++cnt;
                }
            }
            const int outPad = sw / 2;
            const int inPad = sw - outPad;
            const int expectedStroke = (40 + 2 * outPad) * (30 + 2 * outPad) - (40 - 2 * inPad) * (30 - 2 * inPad);
            CHECK(cnt == expectedStroke);
            CHECK(cnt > prevShapeStroke);
            prevShapeStroke = cnt;
        }

        // Sincronizacao bidirecional de sliderSize em QML apos clique, arrasto, troca de ferramenta e teclas [ / ]
        window->setProperty("activeTab", 0);
        canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
        canvasItem->setBrushSize(12);
        canvasItem->setEraserSize(35);
        QCoreApplication::processEvents();

        auto* sliderSize = window->findChild<QQuickItem*>("sliderSize");
        CHECK(sliderSize != nullptr && sliderSize->isVisible());
        CHECK(std::abs(sliderSize->property("value").toDouble() - 12.0) < 0.01);

        // Clique na pista e arrasto manual (que sem Binding quebraria a sincronizacao)
        const QPoint pMid = sliderSize->mapToScene(QPointF(sliderSize->width() * 0.5, sliderSize->height() * 0.5)).toPoint();
        const QPoint pRight = sliderSize->mapToScene(QPointF(sliderSize->width() * 0.8, sliderSize->height() * 0.5)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pMid);
        QCoreApplication::processEvents();
        CHECK(canvasItem->brushSize() >= 40 && canvasItem->brushSize() <= 60);

        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pMid);
        QTest::mouseMove(window, pRight);
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pRight);
        QCoreApplication::processEvents();
        const int draggedBrushSize = canvasItem->brushSize();
        CHECK(draggedBrushSize >= 70);

        // Mudar para Eraser tem de atualizar a pega de sliderSize para eraserSize (35) mesmo apos arrastos!
        canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
        QCoreApplication::processEvents();
        CHECK(std::abs(sliderSize->property("value").toDouble() - 35.0) < 0.01);

        // Teclas [ e ] atualizam eraserSize e a pega visual de sliderSize
        QTest::keyClick(window, Qt::Key_BracketRight);
        QCoreApplication::processEvents();
        CHECK(canvasItem->eraserSize() == 36);
        CHECK(std::abs(sliderSize->property("value").toDouble() - 36.0) < 0.01);

        // Voltar a PixelPen sincroniza sliderSize para draggedBrushSize e [ reduz 1
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        QCoreApplication::processEvents();
        CHECK(std::abs(sliderSize->property("value").toDouble() - draggedBrushSize) < 0.01);
        QTest::keyClick(window, Qt::Key_BracketLeft);
        QCoreApplication::processEvents();
        CHECK(canvasItem->brushSize() == draggedBrushSize - 1);
        CHECK(std::abs(sliderSize->property("value").toDouble() - (draggedBrushSize - 1)) < 0.01);
    }

    // 16. Limites dinamicos minZoom / maxZoom (16x16, 800x600, 1920x1080) e sliderZoom logaritmico
    {
        auto* workspace = window->findChild<QQuickItem*>("workspace");
        auto* sliderZoom = window->findChild<QQuickItem*>("sliderZoom");
        CHECK(workspace != nullptr && sliderZoom != nullptr);

        const qreal vw = workspace->width();
        const qreal vh = workspace->height();
        // Conta: maxZoom = max(16.0, floor(max(64.0, min(vw, vh)) * 0.85)).
        const qreal expectedMax = std::max(16.0, std::floor(std::max(64.0, std::min(vw, vh)) * 0.85));

        struct DocCase { int w; int h; };
        for (const auto& dc : {DocCase{16, 16}, DocCase{800, 600}, DocCase{1920, 1080}}) {
            canvasItem->newDocument(dc.w, dc.h);
            QCoreApplication::processEvents();

            const qreal fitZ = std::min(vw / dc.w, vh / dc.h);
            const qreal expectedMin = std::clamp(fitZ * 0.25, 0.01, 1.0);
            CHECK(std::abs(canvasItem->minZoom() - expectedMin) < 0.001);
            CHECK(std::abs(canvasItem->maxZoom() - expectedMax) < 0.001);

            // No maxZoom, 1 pixel da tela ocupa exatamente expectedMax pixeis de ecra
            canvasItem->setZoom(canvasItem->maxZoom());
            QCoreApplication::processEvents();
            CHECK(std::abs(1.0 * canvasItem->zoom() - expectedMax) < 0.001);
            CHECK(std::abs(sliderZoom->property("value").toDouble() - 1.0) < 0.001);

            // No minZoom, sliderZoom vale 0.0
            canvasItem->setZoom(canvasItem->minZoom());
            QCoreApplication::processEvents();
            CHECK(std::abs(sliderZoom->property("value").toDouble() - 0.0) < 0.001);

            // A meio da escala logaritmica (t = 0.5), zoom = sqrt(minZoom * maxZoom) => sliderZoom = 0.5
            const qreal geomMean = std::sqrt(expectedMin * expectedMax);
            canvasItem->setZoom(geomMean);
            QCoreApplication::processEvents();
            CHECK(std::abs(sliderZoom->property("value").toDouble() - 0.5) < 0.01);
        }
        canvasItem->newDocument(800, 600);
        canvasItem->resetView(vw, vh);
        QCoreApplication::processEvents();
    }

    // 17. PixelPen L-corner para size = 1, 3, 6, GoldenViewportOverlay (4x vs 12x) e Shift + Clique Direito
    {
        for (int sz : {1, 3, 6}) {
            golden::Canvas c1(32, 32, {255, 255, 255, 255});
            golden::Brush b1(golden::BrushType::PixelPen, {0, 0, 0, 255}, sz, 0.5f);
            b1.setPixelPerfect(true);
            b1.beginStroke(c1, {10, 10});
            b1.continueStroke(c1, {11, 10}, 0.01);
            b1.continueStroke(c1, {11, 11}, 0.01);
            b1.endStroke(c1);

            golden::Canvas c2(32, 32, {255, 255, 255, 255});
            golden::Brush b2(golden::BrushType::PixelPen, {0, 0, 0, 255}, sz, 0.5f);
            b2.setPixelPerfect(true);
            b2.beginStroke(c2, {10, 10});
            b2.continueStroke(c2, {11, 11}, 0.01);
            b2.endStroke(c2);

            if (sz == 1) {
                CHECK(c1.rawData() == c2.rawData());
            } else {
                CHECK(c1.rawData() != c2.rawData());
            }
        }

        auto* overlay = window->findChild<GoldenViewportOverlay*>("viewportOverlay");
        CHECK(overlay != nullptr);
        canvasItem->newDocument(32, 32);
        canvasItem->setPanX(0.0);
        canvasItem->setPanY(0.0);
        canvasItem->clearHoverPixel();
        canvasItem->setShiftPressed(false);

        canvasItem->setZoom(4.0);
        {
            QImage img4(64, 64, QImage::Format_ARGB32);
            img4.fill(Qt::transparent);
            QPainter p(&img4);
            overlay->paint(&p);
            p.end();
            CHECK(qAlpha(img4.pixel(16, 10)) == 0);
        }

        canvasItem->setZoom(12.0);
        {
            QImage img12(96, 96, QImage::Format_ARGB32);
            img12.fill(Qt::transparent);
            QPainter p(&img12);
            overlay->paint(&p);
            p.end();
            CHECK(qAlpha(img12.pixel(12, 6)) > 0);
            CHECK(qAlpha(img12.pixel(6, 6)) == 0);
        }

        // Shift + Clique Direito (eraseLineFromLast) num unico passo de Undo
        canvasItem->setZoom(1.0);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushOpacity(100);
        canvasItem->setBrushSize(9);
        canvasItem->setActiveColor(QColor(20, 40, 200, 255));
        canvasItem->startStroke(20.0, 20.0);
        canvasItem->endStroke();
        canvasItem->setBrushSize(1);
        canvasItem->startRightErase(17.0, 20.0);
        canvasItem->endRightErase();
        CHECK(canvasItem->pixelColor(20, 20) == QColor(20, 40, 200, 255));
        canvasItem->eraseLineFromLast(23.0, 20.0);
        CHECK(canvasItem->pixelColor(20, 20).alpha() == 0);
        canvasItem->undo();
        CHECK(canvasItem->pixelColor(20, 20) == QColor(20, 40, 200, 255));
        CHECK(canvasItem->pixelColor(17, 20).alpha() == 0);
    }

    // 18. Geometria de ZoomControls e MainMenuOverlay (cartoes Imagem e Projeto)
    {
        auto* zoomControls = window->findChild<QQuickItem*>("zoomControls");
        CHECK(zoomControls != nullptr);
        CHECK(std::abs(zoomControls->width() - 296.0) < 0.5);
        CHECK(std::abs(zoomControls->height() - 36.0) < 0.5);

        for (const char* childName : {"btnZoomOut", "sliderZoom", "btnZoomIn", "btnZoomReset"}) {
            auto* ch = window->findChild<QQuickItem*>(childName);
            CHECK(ch != nullptr);
            const QPointF relTopLeft = ch->mapToItem(zoomControls, QPointF(0.0, 0.0));
            CHECK(relTopLeft.y() >= 0.0);
            CHECK(relTopLeft.y() + ch->height() <= zoomControls->height() + 0.5);
        }

        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());

        window->setProperty("menuOpen", true);
        QCoreApplication::processEvents();

        auto* menuPanel = window->findChild<QQuickItem*>("menuPanel");
        auto* menuRightPane = window->findChild<QQuickItem*>("menuRightPane");
        auto* btnSaveAsImage = window->findChild<QQuickItem*>("btnSaveAsImage");
        auto* btnSaveAsProject = window->findChild<QQuickItem*>("btnSaveAsProject");
        auto* fileSaveModal = window->findChild<QQuickItem*>("fileSaveModal");
        auto* inputSavePath = window->findChild<QQuickItem*>("inputSavePath");

        CHECK(menuPanel != nullptr && menuPanel->isVisible());
        CHECK(menuRightPane != nullptr && menuRightPane->isVisible());
        CHECK(btnSaveAsImage != nullptr && btnSaveAsImage->isVisible());
        CHECK(btnSaveAsProject != nullptr && btnSaveAsProject->isVisible());

        const QString outPng = tmpDir.path() + QStringLiteral("/copia_menu.png");
        auto mockProvider = std::make_shared<MockFileDialogProvider>();
        mockProvider->nextSaveFile = outPng;
        GoldenCanvasItem::setFileDialogProvider(mockProvider);

        // Gravar copia PNG atraves do cartao btnSaveAsImage com provider nativo
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier,
                          btnSaveAsImage->mapToScene(QPointF(btnSaveAsImage->width() * 0.5, btnSaveAsImage->height() * 0.5)).toPoint());
        QCoreApplication::processEvents();
        CHECK(QFile::exists(outPng));
        CHECK(!window->property("menuOpen").toBool());

        // Testar tambem modal isolado
        QMetaObject::invokeMethod(fileSaveModal, "openWithDefault", Q_ARG(QVariant, "copia_modal.png"));
        CHECK(fileSaveModal->isVisible());
        CHECK(inputSavePath->property("text").toString().endsWith(QStringLiteral(".png")));
        QMetaObject::invokeMethod(fileSaveModal, "close");
        CHECK(!fileSaveModal->isVisible());

        GoldenCanvasItem::setFileDialogProvider(nullptr);
    }

    // 19. Touchpad / Roda (vertical = zoom sem pan; horizontal = zero pan) e ScrollBar / MiddleButton
    {
        auto* workspace = window->findChild<QQuickItem*>("workspace");
        auto* hScrollBar = window->findChild<QQuickItem*>("workspaceHScrollBar");
        CHECK(workspace != nullptr && hScrollBar != nullptr);

        canvasItem->newDocument(800, 600);
        canvasItem->resetView(workspace->width(), workspace->height());
        QCoreApplication::processEvents();

        const QPoint centerScene = canvasItem->mapToScene(QPointF(400.0, 300.0)).toPoint();
        const QPointF anchorWs = workspace->mapFromScene(QPointF(centerScene));
        const qreal docX0 = (anchorWs.x() - canvasItem->panX()) / canvasItem->zoom();
        const qreal docY0 = (anchorWs.y() - canvasItem->panY()) / canvasItem->zoom();

        // Scroll vertical suave estilo touchpad (angleDelta.y = 60 => 1.25^0.5)
        QWheelEvent evTouchZoom(QPointF(centerScene), QPointF(centerScene), QPoint(), QPoint(0, 60),
                                Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QCoreApplication::sendEvent(window, &evTouchZoom);
        QCoreApplication::processEvents();
        // Conta: 1.0 * 1.25^(60/120) = sqrt(1.25) = 1.1180339887.
        CHECK(std::abs(canvasItem->zoom() - std::sqrt(1.25)) < 0.001);
        CHECK(std::abs(((anchorWs.x() - canvasItem->panX()) / canvasItem->zoom()) - docX0) < 0.5);
        CHECK(std::abs(((anchorWs.y() - canvasItem->panY()) / canvasItem->zoom()) - docY0) < 0.5);

        // Scroll horizontal no touchpad (angleDelta.x = -90, y = 0): zero pan, zero zoom
        const qreal pxBefore = canvasItem->panX();
        const qreal pyBefore = canvasItem->panY();
        const qreal zBefore = canvasItem->zoom();
        QWheelEvent evTouchHoriz(QPointF(centerScene), QPointF(centerScene), QPoint(), QPoint(-90, 0),
                                 Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QCoreApplication::sendEvent(window, &evTouchHoriz);
        QCoreApplication::processEvents();
        CHECK(std::abs(canvasItem->panX() - pxBefore) < 1e-5);
        CHECK(std::abs(canvasItem->panY() - pyBefore) < 1e-5);
        CHECK(std::abs(canvasItem->zoom() - zBefore) < 1e-5);

        // Arrasto com MiddleButton move panX/panY e sincroniza hScrollBar.position
        canvasItem->setZoom(4.0);
        QCoreApplication::processEvents();
        CHECK(hScrollBar->isVisible());
        const double posBeforeDrag = hScrollBar->property("position").toDouble();

        const QPoint m0 = workspace->mapToScene(QPointF(200.0, 200.0)).toPoint();
        const QPoint m1 = workspace->mapToScene(QPointF(100.0, 200.0)).toPoint();
        QTest::mousePress(window, Qt::MiddleButton, Qt::NoModifier, m0);
        QTest::mouseMove(window, m1);
        QTest::mouseRelease(window, Qt::MiddleButton, Qt::NoModifier, m1);
        QCoreApplication::processEvents();
        CHECK(hScrollBar->property("position").toDouble() > posBeforeDrag);
    }

    // 20. Diálogo de cores, abertura de foto com fitToWindow, inserção e colagem
    {
        auto* activeColorMouseArea = window->findChild<QQuickItem*>("activeColorMouseArea");
        CHECK(activeColorMouseArea != nullptr);
        auto* btnAddColor = window->findChild<QQuickItem*>("btnAddColor");
        CHECK(btnAddColor != nullptr);
        auto* colorDialog = window->findChild<QQuickItem*>("colorDialog");
        CHECK(colorDialog != nullptr);

        const QPoint pActiveColor = activeColorMouseArea->mapToScene(QPointF(activeColorMouseArea->width() / 2, activeColorMouseArea->height() / 2)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pActiveColor);
        QCoreApplication::processEvents();
        CHECK(colorDialog->isVisible());
        CHECK(colorDialog->property("addToPalette").toBool() == false);
        QMetaObject::invokeMethod(colorDialog, "close");
        QCoreApplication::processEvents();
        CHECK(!colorDialog->isVisible());

        const QPoint pAddColor = btnAddColor->mapToScene(QPointF(btnAddColor->width() / 2, btnAddColor->height() / 2)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pAddColor);
        QCoreApplication::processEvents();
        CHECK(colorDialog->isVisible());
        CHECK(colorDialog->property("addToPalette").toBool() == true);
        QMetaObject::invokeMethod(colorDialog, "close");
        QCoreApplication::processEvents();
        CHECK(!colorDialog->isVisible());

        // Abertura de foto com enquadramento visual fitToWindow
        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());
        const QString photoPath = tmpDir.path() + QStringLiteral("/foto_mega_grande.png");
        {
            QImage bigImg(1920, 1080, QImage::Format_ARGB32);
            bigImg.fill(QColor(50, 100, 150));
            CHECK(bigImg.save(photoPath, "PNG"));
        }
        CHECK(canvasItem->openFile(photoPath));
        CHECK(canvasItem->canvasWidth() == 1920);
        CHECK(canvasItem->canvasHeight() == 1080);
        CHECK(canvasItem->zoom() < 1.0);

        // Inserir imagem como selecao na camada ativa (insertImageAsSelection)
        const QString stampPath = tmpDir.path() + QStringLiteral("/sel_mega_imagem.png");
        {
            QImage stampImg(40, 30, QImage::Format_ARGB32);
            stampImg.fill(QColor(255, 0, 0));
            CHECK(stampImg.save(stampPath, "PNG"));
        }
        CHECK(canvasItem->insertImageAsSelection(stampPath, 1280, 800));
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);
        CHECK(canvasItem->hasSelection());
        CHECK(canvasItem->selectionRect().width() == 40);
        CHECK(canvasItem->selectionRect().height() == 30);
        CHECK(canvasItem->canUndo());

        // Colar (pasteSelection) com imagem e com texto
        {
            QImage clipImg(32, 32, QImage::Format_ARGB32);
            clipImg.fill(QColor(0, 255, 0));
            QGuiApplication::clipboard()->setImage(clipImg);
            QCoreApplication::processEvents();
            canvasItem->pasteSelection(1280, 800);
            CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);
            CHECK(canvasItem->hasSelection());
            CHECK(canvasItem->selectionRect().width() == 32);
            CHECK(canvasItem->selectionRect().height() == 32);
        }

        {
            QGuiApplication::clipboard()->setText(QStringLiteral("Texto colado de teste mega"));
            QCoreApplication::processEvents();
            canvasItem->pasteSelection(1280, 800);
            CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);
            CHECK(canvasItem->textBoxActive());
            CHECK(canvasItem->textContent() == QStringLiteral("Texto colado de teste mega"));
        }
    }

    std::cout << "test_mega_verifier: todas as 20 verificacoes integradas passaram com sucesso\n";
    return 0;
}

