#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include <QWheelEvent>
#include <QClipboard>
#include <QMimeData>
#include <QUrl>
#include <QTemporaryDir>
#include "check.h"
#include <iostream>

#include "canvas_item.h"

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QGuiApplication app(argc, argv);

    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));

    CHECK(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));

    window->show();
    CHECK(window->isVisible());

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);
    CHECK(canvasItem->paletteColors().size() == 18);
    // Verificacao do arranque com Marcador selecionado por omissao
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::MarkerTool);

    auto toWindowPoint = [&](int cx, int cy) -> QPoint {
        QPointF p = canvasItem->mapToScene(QPointF(cx, cy));
        return p.toPoint();
    };

    // 1. Arrastar o rato na tela desenha um traço contínuo e compara pixéis
    const QPoint pStart = toWindowPoint(100, 100);
    const QPoint pMid = toWindowPoint(100, 110);
    const QPoint pEnd = toWindowPoint(100, 120);

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pStart);
    QTest::mouseMove(window, pMid);
    QTest::mouseMove(window, pEnd);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pEnd);
    QCoreApplication::processEvents();

    CHECK(canvasItem->pixelColor(100, 100) == canvasItem->activeColor());
    CHECK(canvasItem->pixelColor(100, 110) == canvasItem->activeColor());
    CHECK(canvasItem->pixelColor(100, 120) == canvasItem->activeColor());

    // 2. Ctrl+Z desfaz o traço inteiro e Ctrl+Y refaz
    CHECK(canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(100, 110) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(100, 120) == QColor(255, 255, 255, 255));
    CHECK(!canvasItem->canUndo());
    CHECK(canvasItem->canRedo());

    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(100, 100) == canvasItem->activeColor());
    CHECK(canvasItem->pixelColor(100, 110) == canvasItem->activeColor());
    CHECK(canvasItem->pixelColor(100, 120) == canvasItem->activeColor());
    CHECK(canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    // 3. Clicar numa amostra da paleta com o rato muda a cor ativa, e o traço seguinte sai dessa cor
    auto* repeater = window->findChild<QObject*>("paletteRepeater");
    CHECK(repeater != nullptr);
    QQuickItem* swatch = nullptr;
    QMetaObject::invokeMethod(repeater, "itemAt", Q_RETURN_ARG(QQuickItem*, swatch), Q_ARG(int, 5));
    CHECK(swatch != nullptr);
    const QPoint swatchPos = swatch->mapToScene(QPointF(swatch->width() / 2, swatch->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, swatchPos);
    QCoreApplication::processEvents();

    const QColor redColor("#ec1c24");
    CHECK(canvasItem->activeColor() == redColor);
    // Verificacao geometrica das 18 amostras da paleta: formato rigorosamente quadrado
    for (int i = 0; i < 18; ++i) {
        QQuickItem* swItem = nullptr;
        QMetaObject::invokeMethod(repeater, "itemAt", Q_RETURN_ARG(QQuickItem*, swItem), Q_ARG(int, i));
        CHECK(swItem != nullptr);
        CHECK(swItem->width() == 44);
        CHECK(swItem->height() == 44);
        CHECK(swItem->property("radius").toInt() == 0);
    }

    const QPoint p2Start = toWindowPoint(200, 200);
    const QPoint p2End = toWindowPoint(200, 210);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, p2Start);
    QTest::mouseMove(window, p2End);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, p2End);
    QCoreApplication::processEvents();

    CHECK(canvasItem->pixelColor(200, 200) == redColor);
    CHECK(canvasItem->pixelColor(200, 210) == redColor);

    // 4. Balde: clicar numa região fechada enche-a
    // Desenha um quadrado fechado com o pincel em torno de (300, 300)
    canvasItem->setCurrentTool(GoldenCanvasItem::BrushTool);
    const QPoint b1 = toWindowPoint(290, 290);
    const QPoint b2 = toWindowPoint(310, 290);
    const QPoint b3 = toWindowPoint(310, 310);
    const QPoint b4 = toWindowPoint(290, 310);

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, b1);
    QTest::mouseMove(window, b2);
    QTest::mouseMove(window, b3);
    QTest::mouseMove(window, b4);
    QTest::mouseMove(window, b1);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, b1);
    QCoreApplication::processEvents();

    // Seleciona o balde clicando no botão da ferramenta na janela
    auto* btnFill = window->findChild<QQuickItem*>("btnToolFill");
    CHECK(btnFill != nullptr);
    const QPoint btnFillPos = btnFill->mapToScene(QPointF(btnFill->width() / 2, btnFill->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnFillPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::FloodFillTool);

    // Clica dentro do retângulo fechado em (300, 300)
    const QPoint fillPoint = toWindowPoint(300, 300);
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, fillPoint);
    QCoreApplication::processEvents();

    CHECK(canvasItem->pixelColor(300, 300) == redColor);
    // Fora do retângulo permanece branco
    CHECK((canvasItem->pixelColor(280, 280) == QColor(255, 255, 255, 255)));

    // 5. Borracha: arrastar por cima de um traço limpa-o
    auto* btnEraser = window->findChild<QQuickItem*>("btnToolEraser");
    CHECK(btnEraser != nullptr);
    const QPoint btnEraserPos = btnEraser->mapToScene(QPointF(btnEraser->width() / 2, btnEraser->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnEraserPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EraserTool);

    // Apaga o traço em (200, 200..210)
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, p2Start);
    QTest::mouseMove(window, p2End);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, p2End);
    QCoreApplication::processEvents();

    CHECK((canvasItem->pixelColor(200, 200) == QColor(255, 255, 255, 255)));
    CHECK((canvasItem->pixelColor(200, 210) == QColor(255, 255, 255, 255)));

    // 6. Conta-gotas: clicar numa cor desenhada passa-a a cor ativa (regressa primeiro a um pincel de cor)
    canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
    QTest::qWait(20);
    auto* btnEye = window->findChild<QQuickItem*>("btnToolEyeDropper");
    CHECK(btnEye != nullptr);
    const QPoint btnEyePos = btnEye->mapToScene(QPointF(btnEye->width() / 2, btnEye->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnEyePos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EyeDropperTool);

    // Muda temporariamente a cor ativa
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));
    CHECK(canvasItem->activeColor() == QColor(0, 0, 0, 255));

    // Clica sobre o pixel preenchido em (300, 300) que tem cor vermelha
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, fillPoint);
    QCoreApplication::processEvents();

    CHECK(canvasItem->activeColor() == redColor);

    // 7. Diálogo de cor e validações
    auto* colorDialog = window->findChild<QObject*>("colorDialog");
    CHECK(colorDialog != nullptr);

    // Cancelar não altera a cor ativa
    canvasItem->setActiveColor(QColor(0, 0, 255, 255));
    colorDialog->setProperty("visible", true);
    colorDialog->setProperty("rVal", 255);
    colorDialog->setProperty("gVal", 0);
    colorDialog->setProperty("bVal", 0);
    QMetaObject::invokeMethod(colorDialog, "close");
    CHECK(!colorDialog->property("visible").toBool());
    CHECK(canvasItem->activeColor() == QColor(0, 0, 255, 255));

    // Atualização com hexadecimal válido (sem updatingFields forçado por C++)
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("#123456")));
    CHECK(colorDialog->property("rVal").toInt() == 0x12);
    CHECK(colorDialog->property("gVal").toInt() == 0x34);
    CHECK(colorDialog->property("bVal").toInt() == 0x56);

    // Casos de hex inválido: revertem ao último valor válido (#123456)
    auto* hexInputObj = colorDialog->findChild<QObject*>("hexInput");
    CHECK(hexInputObj != nullptr);

    // Caso 1: "zz"
    hexInputObj->setProperty("text", QStringLiteral("zz"));
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("zz")));
    CHECK(colorDialog->property("rVal").toInt() == 0x12);
    CHECK(colorDialog->property("gVal").toInt() == 0x34);
    CHECK(colorDialog->property("bVal").toInt() == 0x56);
    CHECK(colorDialog->findChild<QObject*>("hexInput")->property("text").toString() == QStringLiteral("#123456"));

    // Caso 2: vazio ""
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("")));
    CHECK(colorDialog->property("rVal").toInt() == 0x12);
    CHECK(colorDialog->property("gVal").toInt() == 0x34);
    CHECK(colorDialog->property("bVal").toInt() == 0x56);
    CHECK(colorDialog->findChild<QObject*>("hexInput")->property("text").toString() == QStringLiteral("#123456"));

    // Caso 3: cinco dígitos "12345"
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("12345")));
    CHECK(colorDialog->property("rVal").toInt() == 0x12);
    CHECK(colorDialog->property("gVal").toInt() == 0x34);
    CHECK(colorDialog->property("bVal").toInt() == 0x56);
    CHECK(colorDialog->findChild<QObject*>("hexInput")->property("text").toString() == QStringLiteral("#123456"));

    // OK altera a cor ativa
    colorDialog->setProperty("rVal", 40);
    colorDialog->setProperty("gVal", 50);
    colorDialog->setProperty("bVal", 60);
    QMetaObject::invokeMethod(colorDialog, "accept");
    CHECK(canvasItem->activeColor() == QColor(40, 50, 60, 255));

    // Paleta: confere cada amostra
    const auto palette = canvasItem->paletteColors();
    
    // Conferência exata das 18 cores segundo specs/ui/painel-pinceis.md
    const QStringList expectedPalette = {
        QStringLiteral("#ffffff"), QStringLiteral("#c3c3c3"), QStringLiteral("#585858"),
        QStringLiteral("#000000"), QStringLiteral("#88001b"), QStringLiteral("#ec1c24"),
        QStringLiteral("#ff7f27"), QStringLiteral("#ffca18"), QStringLiteral("#fdeca6"),
        QStringLiteral("#fff200"), QStringLiteral("#c4ff0e"), QStringLiteral("#0ed145"),
        QStringLiteral("#8cfffb"), QStringLiteral("#00a8f3"), QStringLiteral("#3f48cc"),
        QStringLiteral("#b83dba"), QStringLiteral("#ffaec8"), QStringLiteral("#b97a56")
    };
    CHECK(palette.size() >= 18);
    for (int i = 0; i < 18; ++i) {
        CHECK(palette[i].toString().toLower() == expectedPalette[i]);
    }

    for (const auto& colorVar : palette) {
        canvasItem->setActiveColor(QColor(colorVar.toString()));
        CHECK(canvasItem->activeColor() == QColor(colorVar.toString()));
    }

    // 8. Zoom: limites, atalhos Ctrl++, Ctrl+-, Ctrl+0 (ajustar), 1 (100%)
    CHECK(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    QTest::keyClick(window, Qt::Key_Plus, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->zoom() > 1.0);

    QTest::keyClick(window, Qt::Key_Minus, Qt::ControlModifier);
    QCoreApplication::processEvents();

    QTest::keyClick(window, Qt::Key_0, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->zoom() > 0.1);

    QTest::keyClick(window, Qt::Key_1);
    QCoreApplication::processEvents();
    CHECK(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    // Limites dinamicos de ampliacao: [minZoom, maxZoom]
    const qreal expectedMinZ = canvasItem->minZoom();
    const qreal expectedMaxZ = canvasItem->maxZoom();
    CHECK(expectedMinZ >= 0.01 && expectedMinZ <= 1.0);
    CHECK(expectedMaxZ >= 16.0);

    canvasItem->setZoom(0.0001);
    CHECK(std::abs(canvasItem->zoom() - expectedMinZ) < 0.001);

    canvasItem->setZoom(5000.0);
    CHECK(std::abs(canvasItem->zoom() - expectedMaxZ) < 0.001);

    // Validacao estrita de setZoomAnchored e panBy no GoldenCanvasItem
    const qreal curPanX = canvasItem->panX();
    const qreal curPanY = canvasItem->panY();
    canvasItem->panBy(50.0, 30.0);
    CHECK(std::abs(canvasItem->panX() - (curPanX + 50.0)) < 0.001);
    CHECK(std::abs(canvasItem->panY() - (curPanY + 30.0)) < 0.001);

    canvasItem->setZoomAnchored(0.0001, 100, 100);
    CHECK(std::abs(canvasItem->zoom() - expectedMinZ) < 0.001);
    canvasItem->setZoomAnchored(5000.0, 100, 100);
    CHECK(std::abs(canvasItem->zoom() - expectedMaxZ) < 0.001);

    canvasItem->setZoom(1.0);
    canvasItem->setPanX(0.0);
    canvasItem->setPanY(0.0);
    canvasItem->setZoomAnchored(2.0, 100, 100);
    CHECK(std::abs(canvasItem->zoom() - 2.0) < 0.001);
    CHECK(std::abs(canvasItem->panX() - (-100.0)) < 0.001);
    CHECK(std::abs(canvasItem->panY() - (-100.0)) < 0.001);

    canvasItem->resetView(960, 740);
    CHECK(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    // 9. Deslocamento com o botão central do rato
    const qreal oldPanX = canvasItem->panX();
    const qreal oldPanY = canvasItem->panY();
    const QPoint panStart(300, 300);
    const QPoint panMove(350, 340);

    QTest::mousePress(window, Qt::MiddleButton, Qt::NoModifier, panStart);
    QTest::mouseMove(window, panMove);
    QTest::mouseRelease(window, Qt::MiddleButton, Qt::NoModifier, panMove);
    QCoreApplication::processEvents();

    CHECK(canvasItem->panX() != oldPanX || canvasItem->panY() != oldPanY);

    // 10. Separador Tela e redimensionamento da tela com preservação de pixeis e histórico
    auto* btnTabCanvas = window->findChild<QQuickItem*>("btnTabCanvas");
    CHECK(btnTabCanvas != nullptr);
    const QPoint tabPos = btnTabCanvas->mapToScene(QPointF(btnTabCanvas->width() / 2, btnTabCanvas->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, tabPos);
    QCoreApplication::processEvents();

    auto* canvasPanelLayout = window->findChild<QQuickItem*>("canvasPanelLayout");
    CHECK(canvasPanelLayout != nullptr);
    CHECK(canvasPanelLayout->isVisible());

    auto* inputWidth = window->findChild<QObject*>("inputCanvasWidth");
    auto* inputHeight = window->findChild<QObject*>("inputCanvasHeight");
    auto* btnApplyResize = window->findChild<QQuickItem*>("btnApplyCanvasResize");
    CHECK(inputWidth != nullptr && inputHeight != nullptr && btnApplyResize != nullptr);

    // Rejeição de dimensões inválidas (<= 0)
    inputWidth->setProperty("text", QStringLiteral("0"));
    inputHeight->setProperty("text", QStringLiteral("500"));
    const QPoint btnApplyPos = btnApplyResize->mapToScene(QPointF(btnApplyResize->width() / 2, btnApplyResize->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnApplyPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);

    // Redimensionar para tamanho menor (600x500) com preservação de pixeis
    const QColor colorBeforeResize = canvasItem->pixelColor(100, 100);
    inputWidth->setProperty("text", QStringLiteral("600"));
    inputHeight->setProperty("text", QStringLiteral("500"));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnApplyPos);
    QCoreApplication::processEvents();

    CHECK(canvasItem->canvasWidth() == 600);
    CHECK(canvasItem->canvasHeight() == 500);

    CHECK(canvasItem->width() == 600);
    CHECK(canvasItem->height() == 500);
    CHECK(!canvasItem->resizeCanvas(0, 500));
    CHECK(!canvasItem->resizeCanvas(500, 0));
    CHECK(!canvasItem->resizeCanvas(-10, -10));

    CHECK(canvasItem->pixelColor(100, 100) == colorBeforeResize);

    // Desfazer (Ctrl+Z) repõe tamanho anterior e conteúdo
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);
    CHECK(canvasItem->pixelColor(100, 100) == colorBeforeResize);

    // Refazer (Ctrl+Y) restaura novo tamanho
    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 600);
    CHECK(canvasItem->canvasHeight() == 500);

    // Volta ao tamanho original
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);

    // 10b. Botoes de rotacao e inversao no painel de tela (M3b-01)
    auto* btnRotateLeft = window->findChild<QQuickItem*>("btnRotateLeft");
    auto* btnRotateRight = window->findChild<QQuickItem*>("btnRotateRight");
    auto* btnFlipHorizontal = window->findChild<QQuickItem*>("btnFlipHorizontal");
    auto* btnFlipVertical = window->findChild<QQuickItem*>("btnFlipVertical");
    CHECK(btnRotateLeft != nullptr);
    CHECK(btnRotateRight != nullptr);
    CHECK(btnFlipHorizontal != nullptr);
    CHECK(btnFlipVertical != nullptr);

    // Dimensoes quadradas de 40x40 e alinhamento com tolerancia de 2 px
    CHECK(btnRotateLeft->width() == 40 && btnRotateLeft->height() == 40);
    CHECK(btnRotateRight->width() == 40 && btnRotateRight->height() == 40);
    CHECK(btnFlipHorizontal->width() == 40 && btnFlipHorizontal->height() == 40);
    CHECK(btnFlipVertical->width() == 40 && btnFlipVertical->height() == 40);

    const qreal y0 = btnRotateLeft->mapToScene(QPointF(0, 0)).y();
    CHECK(std::abs(btnRotateRight->mapToScene(QPointF(0, 0)).y() - y0) <= 2.0);
    CHECK(std::abs(btnFlipHorizontal->mapToScene(QPointF(0, 0)).y() - y0) <= 2.0);
    CHECK(std::abs(btnFlipVertical->mapToScene(QPointF(0, 0)).y() - y0) <= 2.0);

    // Clicar em rodar a direita via evento real de rato
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);
    const QPoint pRotR = btnRotateRight->mapToScene(QPointF(btnRotateRight->width() / 2, btnRotateRight->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pRotR);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 600 && canvasItem->canvasHeight() == 800);

    // Desfazer repoe dimensoes
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);

    // Inversao horizontal via evento de rato
    const QPoint pFlipH = btnFlipHorizontal->mapToScene(QPointF(btnFlipHorizontal->width() / 2, btnFlipHorizontal->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pFlipH);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);

    // 11. Teste de roda/touchpad: vertical faz zoom ancorado sem Ctrl; horizontal faz zero pan
    canvasItem->setZoom(1.0);
    canvasItem->setPanX(40.0);
    canvasItem->setPanY(30.0);
    QCoreApplication::processEvents();

    auto* workspaceItem = window->findChild<QQuickItem*>("workspace");
    CHECK(workspaceItem != nullptr);
    const QPoint wheelPos = toWindowPoint(200, 200);
    const QPointF anchorWs = workspaceItem->mapFromScene(QPointF(wheelPos));
    const qreal docAnchorX = (anchorWs.x() - canvasItem->panX()) / canvasItem->zoom();
    const qreal docAnchorY = (anchorWs.y() - canvasItem->panY()) / canvasItem->zoom();

    // Roda vertical sem Ctrl amplia 1.25x ancorado ao cursor: 1.0 * 1.25 = 1.25
    QWheelEvent wheelNoCtrl(QPointF(wheelPos), QPointF(wheelPos), QPoint(), QPoint(0, 120),
                            Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(window, &wheelNoCtrl);
    QCoreApplication::processEvents();
    CHECK(std::abs(canvasItem->zoom() - 1.25) < 0.001);
    CHECK(std::abs(((anchorWs.x() - canvasItem->panX()) / canvasItem->zoom()) - docAnchorX) < 0.5);
    CHECK(std::abs(((anchorWs.y() - canvasItem->panY()) / canvasItem->zoom()) - docAnchorY) < 0.5);

    // Deslize horizontal no touchpad (angleDelta.x = 120, y = 0): zero pan e zero zoom
    const qreal panXBeforeHoriz = canvasItem->panX();
    const qreal panYBeforeHoriz = canvasItem->panY();
    const qreal zoomBeforeHoriz = canvasItem->zoom();
    QWheelEvent wheelHoriz(QPointF(wheelPos), QPointF(wheelPos), QPoint(), QPoint(120, 0),
                           Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(window, &wheelHoriz);
    QCoreApplication::processEvents();
    CHECK(std::abs(canvasItem->panX() - panXBeforeHoriz) < 1e-5);
    CHECK(std::abs(canvasItem->panY() - panYBeforeHoriz) < 1e-5);
    CHECK(std::abs(canvasItem->zoom() - zoomBeforeHoriz) < 1e-5);

    // Roda vertical para tras reduz: 1.25 * 0.8 = 1.0
    QWheelEvent wheelBackward(QPointF(wheelPos), QPointF(wheelPos), QPoint(), QPoint(0, -120),
                              Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(window, &wheelBackward);
    QCoreApplication::processEvents();
    CHECK(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    // ScrollBar desloca a tela quando ampliada
    canvasItem->setZoom(4.0);
    QCoreApplication::processEvents();
    auto* hScrollBar = window->findChild<QQuickItem*>("workspaceHScrollBar");
    CHECK(hScrollBar != nullptr);
    CHECK(hScrollBar->isVisible());
    const qreal panXBeforeScroll = canvasItem->panX();
    canvasItem->panBy(-120.0, 0.0);
    QCoreApplication::processEvents();
    CHECK(canvasItem->panX() < panXBeforeScroll);
    canvasItem->resetView(workspaceItem->width(), workspaceItem->height());
    QCoreApplication::processEvents();

    // 12. Menu principal de bastidores (duas colunas estilo Paint 3D) e diálogos de confirmação
    auto* btnMenu = window->findChild<QQuickItem*>("btnMenu");
    CHECK(btnMenu != nullptr);
    const QPoint btnMenuPos = btnMenu->mapToScene(QPointF(btnMenu->width() / 2, btnMenu->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();

    auto* menuPanel = window->findChild<QQuickItem*>("menuPanel");
    auto* menuRightPane = window->findChild<QQuickItem*>("menuRightPane");
    CHECK(menuPanel != nullptr);
    CHECK(menuRightPane != nullptr);
    CHECK(window->property("menuOpen").toBool());
    // Conta: Largura proporcional da coluna esquerda = max(260, round(window->width() * 0.2083)).
    const int expectedMenuW = std::max(260, static_cast<int>(std::lround(window->width() * 0.2083)));
    CHECK(std::abs(menuPanel->width() - expectedMenuW) <= 1.0);

    // Botão de regresso fecha o menu sem perder o trabalho
    auto* btnMenuBack = window->findChild<QQuickItem*>("btnMenuBack");
    CHECK(btnMenuBack != nullptr);
    const QPoint btnMenuBackPos = btnMenuBack->mapToScene(QPointF(btnMenuBack->width() / 2, btnMenuBack->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuBackPos);
    QCoreApplication::processEvents();
    CHECK(!window->property("menuOpen").toBool());

    // Abre o menu novamente para testar comando Novo com alterações pendentes
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();

    canvasItem->setIsModified(true);
    CHECK(canvasItem->isModified());

    auto* btnMenuNew = window->findChild<QQuickItem*>("btnMenuNew");
    CHECK(btnMenuNew != nullptr);
    const QPoint btnMenuNewPos = btnMenuNew->mapToScene(QPointF(btnMenuNew->width() / 2, btnMenuNew->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuNewPos);
    QCoreApplication::processEvents();

    auto* dialogConfirmUnsaved = window->findChild<QQuickItem*>("dialogConfirmUnsaved");
    CHECK(dialogConfirmUnsaved != nullptr);
    CHECK(dialogConfirmUnsaved->isVisible());

    // Cancelar diálogo de confirmação mantém o estado modificado
    auto* btnConfirmCancel = window->findChild<QQuickItem*>("btnConfirmCancel");
    CHECK(btnConfirmCancel != nullptr);
    const QPoint btnConfirmCancelPos = btnConfirmCancel->mapToScene(QPointF(btnConfirmCancel->width() / 2, btnConfirmCancel->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnConfirmCancelPos);
    QCoreApplication::processEvents();
    CHECK(!dialogConfirmUnsaved->isVisible());
    CHECK(canvasItem->isModified());

    // Tenta Novo novamente e escolhe Não guardar
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuNewPos);
    QCoreApplication::processEvents();
    CHECK(dialogConfirmUnsaved->isVisible());

    auto* btnConfirmDiscard = window->findChild<QQuickItem*>("btnConfirmDiscard");
    CHECK(btnConfirmDiscard != nullptr);
    const QPoint btnConfirmDiscardPos = btnConfirmDiscard->mapToScene(QPointF(btnConfirmDiscard->width() / 2, btnConfirmDiscard->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnConfirmDiscardPos);
    QCoreApplication::processEvents();

    CHECK(!dialogConfirmUnsaved->isVisible());
    CHECK(!canvasItem->isModified());
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);

    // 13. Teste dos dez pinceis e controlos do painel de pinceis (M3a-02)
    auto* btnTabBrushes = window->findChild<QQuickItem*>("btnTabBrushes");
    CHECK(btnTabBrushes != nullptr);
    const QPoint tabBrushesPos = btnTabBrushes->mapToScene(QPointF(btnTabBrushes->width() / 2, btnTabBrushes->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, tabBrushesPos);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 0);
    auto* toolsGrid = window->findChild<QQuickItem*>("toolsGrid");
    CHECK(toolsGrid != nullptr);
    CHECK(toolsGrid->property("columns").toInt() == 5);

    auto* colorSection = window->findChild<QQuickItem*>("colorSection");
    CHECK(colorSection != nullptr);

    // Borracha desativa e oculta a seccao de cor
    auto* activeColorDisplay = window->findChild<QQuickItem*>("activeColorDisplay");
    CHECK(activeColorDisplay != nullptr);
    auto* btnEraserItem = window->findChild<QQuickItem*>("btnToolEraser");
    CHECK(btnEraserItem != nullptr);
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier,
                      btnEraserItem->mapToScene(QPointF(btnEraserItem->width() / 2, btnEraserItem->height() / 2)).toPoint());
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EraserTool);
    CHECK(!activeColorDisplay->isVisible());

    // Clicar em cada uma das ferramentas da grelha com evento de rato real
    struct ToolCheck {
        const char* name;
        int expectedTool;
    };
    const ToolCheck toolsToCheck[] = {
        {"btnToolMarker", GoldenCanvasItem::MarkerTool},
        {"btnToolCalligraphy", GoldenCanvasItem::CalligraphyTool},
        {"btnToolOilBrush", GoldenCanvasItem::OilBrushTool},
        {"btnToolWatercolor", GoldenCanvasItem::WatercolorTool},
        {"btnToolPixelPen", GoldenCanvasItem::PixelPenTool},
        {"btnToolGraphitePencil", GoldenCanvasItem::GraphitePencilTool},
        {"btnToolCrayon", GoldenCanvasItem::CrayonTool},
        {"btnToolSprayCan", GoldenCanvasItem::SprayCanTool},
        {"btnToolFill", GoldenCanvasItem::FloodFillTool}
    };

    for (const auto& tc : toolsToCheck) {
        auto* btn = window->findChild<QQuickItem*>(tc.name);
        CHECK(btn != nullptr);
        const QPoint pos = btn->mapToScene(QPointF(btn->width() / 2, btn->height() / 2)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pos);
        QCoreApplication::processEvents();
        CHECK(canvasItem->currentTool() == tc.expectedTool);
        if (tc.expectedTool != GoldenCanvasItem::EraserTool) {
            CHECK(activeColorDisplay->isVisible());
        }
    }

    // Desenho com evento de rato real na tela com Caneta de Pixel e comparacao de pixeis
    auto* btnPixelPen = window->findChild<QQuickItem*>("btnToolPixelPen");
    CHECK(btnPixelPen != nullptr);
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier,
                      btnPixelPen->mapToScene(QPointF(btnPixelPen->width() / 2, btnPixelPen->height() / 2)).toPoint());
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::PixelPenTool);

    canvasItem->setActiveColor(QColor(0, 180, 220, 255));
    canvasItem->setBrushSize(4);
    canvasItem->setBrushOpacity(100);

    const QPoint pPix1 = toWindowPoint(450, 450);
    const QPoint pPix2 = toWindowPoint(455, 455);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pPix1);
    QTest::mouseMove(window, pPix2);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pPix2);
    QCoreApplication::processEvents();

    CHECK(canvasItem->pixelColor(450, 450) == QColor(0, 180, 220, 255));
    CHECK(canvasItem->pixelColor(455, 455) == QColor(0, 180, 220, 255));

    // Deslizadores operados exclusivamente via eventos reais QTest
    auto* sliderSize = window->findChild<QQuickItem*>("sliderSize");
    CHECK(sliderSize != nullptr);
    const QPoint sliderSizeCenter = sliderSize->mapToScene(QPointF(sliderSize->width() / 2, sliderSize->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, sliderSizeCenter);
    QCoreApplication::processEvents();
    CHECK(canvasItem->brushSize() >= 40 && canvasItem->brushSize() <= 60);

    // Arraste para o inicio (limite minimo = 1)
    const QPoint pSizeMin = sliderSize->mapToScene(QPointF(1, sliderSize->height() / 2)).toPoint();
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, sliderSizeCenter);
    QTest::mouseMove(window, pSizeMin);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pSizeMin);
    QCoreApplication::processEvents();
    CHECK(canvasItem->brushSize() == 1);

    // Arraste para o fim (limite maximo = 100)
    const QPoint pSizeMax = sliderSize->mapToScene(QPointF(sliderSize->width() - 1, sliderSize->height() / 2)).toPoint();
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pSizeMin);
    QTest::mouseMove(window, pSizeMax);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pSizeMax);
    QCoreApplication::processEvents();
    CHECK(canvasItem->brushSize() == 100);

    auto* sliderOpacity = window->findChild<QQuickItem*>("sliderOpacity");
    CHECK(sliderOpacity != nullptr);
    QCoreApplication::processEvents();
    const QPoint sliderOpacityCenter = sliderOpacity->mapToScene(QPointF(sliderOpacity->width() / 2, sliderOpacity->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, sliderOpacityCenter);
    QCoreApplication::processEvents();
    CHECK(canvasItem->brushOpacity() >= 40 && canvasItem->brushOpacity() <= 60);

    // Confirmacao da eliminacao total do menu de acabamento
    auto* comboFinish = window->findChild<QQuickItem*>("comboFinish");
    CHECK(comboFinish == nullptr);

    std::cout << "test_ui_tools: simulacao com QTest, eventos de janela e comparacao de pixeis concluidos com sucesso\n";
    // 14. Ferramenta de selecao retangular com eventos reais de interface (M3b-02)
    auto* btnToolSelect = window->findChild<QQuickItem*>("btnToolSelect");
    CHECK(btnToolSelect != nullptr);
    const QPoint pSelectBtn = btnToolSelect->mapToScene(QPointF(btnToolSelect->width() / 2, btnToolSelect->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pSelectBtn);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);

    // Arrastar na tela para selecionar regiao de (50, 50) a (150, 100)
    const QPoint selP1 = toWindowPoint(50, 50);
    const QPoint selP2 = toWindowPoint(150, 100);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, selP1);
    QTest::mouseMove(window, selP2);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, selP2);
    QCoreApplication::processEvents();

    CHECK(canvasItem->hasSelection());
    // Calculo manual: x = min(50, 150) = 50, y = min(50, 100) = 50, w = abs(150 - 50) + 1 = 101, h = abs(100 - 50) + 1 = 51
    CHECK(canvasItem->selectionRect() == QRect(50, 50, 101, 51));

    // Mover a selecao arrastando no interior de (70, 70) para (90, 80)
    const QPoint moveFrom = toWindowPoint(70, 70);
    const QPoint moveTo = toWindowPoint(90, 80);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, moveFrom);
    QTest::mouseMove(window, moveTo);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, moveTo);
    QCoreApplication::processEvents();
    // Calculo manual do deslocamento: dx = 90 - 70 = 20, dy = 80 - 70 = 10 -> novo retangulo em (70, 60)
    CHECK(canvasItem->selectionRect().x() == 70 && canvasItem->selectionRect().y() == 60);

    // Teste de Ctrl+C (copiar) e Ctrl+V (colar)
    QTest::keyClick(window, Qt::Key_C, Qt::ControlModifier);
    QCoreApplication::processEvents();
    QTest::keyClick(window, Qt::Key_V, Qt::ControlModifier);
    QCoreApplication::processEvents();
    // Colar duas vezes seguidas
    QTest::keyClick(window, Qt::Key_V, Qt::ControlModifier);
    QCoreApplication::processEvents();

    // Teste de Ctrl+X (cortar)
    QTest::keyClick(window, Qt::Key_X, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->hasSelection());

    // Nova selecao e teste de Delete (apagar)
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, toWindowPoint(20, 20));
    QTest::mouseMove(window, toWindowPoint(40, 40));
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, toWindowPoint(40, 40));
    QCoreApplication::processEvents();
    CHECK(canvasItem->hasSelection());

    QTest::keyClick(window, Qt::Key_Delete);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->hasSelection());

    // 6. Testes do diálogo de cor no QML
    {
        auto* activeColorMouseArea = window->findChild<QQuickItem*>("activeColorMouseArea");
        CHECK(activeColorMouseArea != nullptr);
        auto* btnAddColor = window->findChild<QQuickItem*>("btnAddColor");
        CHECK(btnAddColor != nullptr);
        auto* dlg = window->findChild<QQuickItem*>("colorDialog");
        CHECK(dlg != nullptr);

        const QPoint pActiveColor = activeColorMouseArea->mapToScene(QPointF(activeColorMouseArea->width() / 2, activeColorMouseArea->height() / 2)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pActiveColor);
        QCoreApplication::processEvents();
        CHECK(dlg->isVisible());
        CHECK(dlg->property("addToPalette").toBool() == false);
        QMetaObject::invokeMethod(dlg, "close");
        QCoreApplication::processEvents();
        CHECK(!dlg->isVisible());

        const QPoint pAddColor = btnAddColor->mapToScene(QPointF(btnAddColor->width() / 2, btnAddColor->height() / 2)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pAddColor);
        QCoreApplication::processEvents();
        CHECK(dlg->isVisible());
        CHECK(dlg->property("addToPalette").toBool() == true);
        QMetaObject::invokeMethod(dlg, "close");
        QCoreApplication::processEvents();
        CHECK(!dlg->isVisible());
    }

    // 7. Abertura de foto com enquadramento visual fitToWindow
    QTemporaryDir tempDir;
    CHECK(tempDir.isValid());
    const QString photoPath = tempDir.path() + "/foto_grande.png";
    {
        QImage bigImg(1920, 1080, QImage::Format_ARGB32);
        bigImg.fill(QColor(50, 100, 150));
        CHECK(bigImg.save(photoPath, "PNG"));
    }
    CHECK(canvasItem->openFile(photoPath));
    CHECK(canvasItem->canvasWidth() == 1920);
    CHECK(canvasItem->canvasHeight() == 1080);
    CHECK(canvasItem->zoom() < 1.0);

    // 8. Inserir imagem como selecao na camada ativa (insertImageAsSelection)
    const QString stampPath = tempDir.path() + "/sel_imagem.png";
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

    // 9. Colar (pasteSelection) com imagem e com texto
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
        QGuiApplication::clipboard()->setText("Texto colado de teste");
        QCoreApplication::processEvents();
        canvasItem->pasteSelection(1280, 800);
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);
        CHECK(canvasItem->textBoxActive());
        CHECK(canvasItem->textContent() == "Texto colado de teste");
        canvasItem->cancelTextBox();
    }

    // 10. Colagem de caminho de ficheiro de imagem a partir do clipboard
    {
        const QString clipFilePath = tempDir.path() + "/imagem_ficheiro_colar.png";
        QImage clipFileImg(24, 24, QImage::Format_ARGB32);
        clipFileImg.fill(QColor(255, 128, 0));
        CHECK(clipFileImg.save(clipFilePath, "PNG"));

        // Com URL file:///
        auto* mimeFile = new QMimeData();
        mimeFile->setUrls({QUrl::fromLocalFile(clipFilePath)});
        QGuiApplication::clipboard()->setMimeData(mimeFile);
        QCoreApplication::processEvents();

        canvasItem->pasteSelection(1280, 800);
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);
        CHECK(!canvasItem->textBoxActive());
        CHECK(canvasItem->hasSelection());
        CHECK(canvasItem->selectionRect().width() == 24);
        CHECK(canvasItem->selectionRect().height() == 24);

        // Com texto que contem o caminho local direto
        QGuiApplication::clipboard()->setText(clipFilePath);
        QCoreApplication::processEvents();

        canvasItem->pasteSelection(1280, 800);
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);
        CHECK(!canvasItem->textBoxActive());
        CHECK(canvasItem->hasSelection());
        CHECK(canvasItem->selectionRect().width() == 24);
        CHECK(canvasItem->selectionRect().height() == 24);
    }

    // 11. Atalhos Aseprite Ctrl+A, Ctrl+D, V, T, X
    {
        canvasItem->newDocument(400, 300);
        QCoreApplication::processEvents();

        // Ctrl+A
        QTest::keyClick(window, Qt::Key_A, Qt::ControlModifier);
        QCoreApplication::processEvents();
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);
        CHECK(canvasItem->hasSelection());
        CHECK(canvasItem->selectionRect() == QRect(0, 0, 400, 300));

        // Ctrl+D
        QTest::keyClick(window, Qt::Key_D, Qt::ControlModifier);
        QCoreApplication::processEvents();
        CHECK(!canvasItem->hasSelection());

        // M (selecao retangular estilo Aseprite)
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        QTest::keyClick(window, Qt::Key_M);
        QCoreApplication::processEvents();
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);

        // T
        QTest::keyClick(window, Qt::Key_T);
        QCoreApplication::processEvents();
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);
        CHECK(window->property("activeTab").toInt() == 3);

        // X (troca de cor)
        canvasItem->setActiveColor(QColor(0, 0, 0, 255));
        QTest::keyClick(window, Qt::Key_X);
        QCoreApplication::processEvents();
        CHECK(canvasItem->activeColor() == QColor(255, 255, 255, 255));
        QTest::keyClick(window, Qt::Key_X);
        QCoreApplication::processEvents();
        CHECK(canvasItem->activeColor() == QColor(0, 0, 0, 255));
    }

    // 12. Validar abertura de imagem de 24 megapíxeis sem erro
    {
        const QString big24Path = tempDir.path() + "/foto_24mp.jpg";
        {
            QImage big24(6000, 4000, QImage::Format_RGB32);
            big24.fill(QColor(10, 20, 30));
            CHECK(big24.save(big24Path, "JPG", 85));
        }
        CHECK(canvasItem->openFile(big24Path));
        CHECK(canvasItem->canvasWidth() == 6000);
        CHECK(canvasItem->canvasHeight() == 4000);
    }

    // 13. Colar imagem maior do que a tela expande a tela sem corte
    {
        canvasItem->newDocument(400, 300);
        QCoreApplication::processEvents();
        CHECK(canvasItem->canvasWidth() == 400);
        CHECK(canvasItem->canvasHeight() == 300);

        QImage bigClip(1000, 800, QImage::Format_ARGB32);
        bigClip.fill(QColor(12, 34, 56));
        QGuiApplication::clipboard()->setImage(bigClip);
        QCoreApplication::processEvents();

        canvasItem->pasteSelection(1280, 800);
        QCoreApplication::processEvents();

        CHECK(canvasItem->canvasWidth() >= 1000);
        CHECK(canvasItem->canvasHeight() >= 800);
        CHECK(canvasItem->hasSelection());
        CHECK(canvasItem->selectionRect().width() == 1000);
        CHECK(canvasItem->selectionRect().height() == 800);
    }

    // 14. Abertura com openFile preserva cores exatas dos pixeis
    {
        const QString solidPngPath = tempDir.path() + "/solid_red.png";
        {
            QImage solidImg(100, 100, QImage::Format_ARGB32);
            solidImg.fill(QColor(255, 0, 0, 255));
            CHECK(solidImg.save(solidPngPath, "PNG"));
        }
        CHECK(canvasItem->openFile(solidPngPath));
        QCoreApplication::processEvents();
        CHECK(canvasItem->pixelColor(50, 50) == QColor(255, 0, 0, 255));
    }

    return 0;
}
