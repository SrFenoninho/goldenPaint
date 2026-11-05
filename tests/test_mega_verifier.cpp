#include <QFile>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <iostream>
#include <cmath>

#include "canvas_item.h"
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

    std::cout << "test_mega_verifier: todas as 14 verificacoes integradas passaram com sucesso\n";
    return 0;
}

