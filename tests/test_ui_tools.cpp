#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include <QWheelEvent>
#include <cassert>
#include <iostream>

#include "canvas_item.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QGuiApplication app(argc, argv);

    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));

    assert(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    assert(window != nullptr);

    window->show();
    assert(window->isVisible());

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    assert(canvasItem != nullptr);
    assert(canvasItem->paletteColors().size() == 18);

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

    assert(canvasItem->pixelColor(100, 100) == canvasItem->activeColor());
    assert(canvasItem->pixelColor(100, 110) == canvasItem->activeColor());
    assert(canvasItem->pixelColor(100, 120) == canvasItem->activeColor());

    // 2. Ctrl+Z desfaz o traço inteiro e Ctrl+Y refaz
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));
    assert(canvasItem->pixelColor(100, 110) == QColor(255, 255, 255, 255));
    assert(canvasItem->pixelColor(100, 120) == QColor(255, 255, 255, 255));

    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(canvasItem->pixelColor(100, 100) == canvasItem->activeColor());
    assert(canvasItem->pixelColor(100, 110) == canvasItem->activeColor());
    assert(canvasItem->pixelColor(100, 120) == canvasItem->activeColor());

    // 3. Clicar numa amostra da paleta com o rato muda a cor ativa, e o traço seguinte sai dessa cor
    auto* repeater = window->findChild<QObject*>("paletteRepeater");
    assert(repeater != nullptr);
    QQuickItem* swatch = nullptr;
    QMetaObject::invokeMethod(repeater, "itemAt", Q_RETURN_ARG(QQuickItem*, swatch), Q_ARG(int, 5));
    assert(swatch != nullptr);
    const QPoint swatchPos = swatch->mapToScene(QPointF(swatch->width() / 2, swatch->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, swatchPos);
    QCoreApplication::processEvents();

    const QColor redColor("#ec1c24");
    assert(canvasItem->activeColor() == redColor);

    const QPoint p2Start = toWindowPoint(200, 200);
    const QPoint p2End = toWindowPoint(200, 210);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, p2Start);
    QTest::mouseMove(window, p2End);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, p2End);
    QCoreApplication::processEvents();

    assert(canvasItem->pixelColor(200, 200) == redColor);
    assert(canvasItem->pixelColor(200, 210) == redColor);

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
    assert(btnFill != nullptr);
    const QPoint btnFillPos = btnFill->mapToScene(QPointF(btnFill->width() / 2, btnFill->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnFillPos);
    QCoreApplication::processEvents();
    assert(canvasItem->currentTool() == GoldenCanvasItem::FloodFillTool);

    // Clica dentro do retângulo fechado em (300, 300)
    const QPoint fillPoint = toWindowPoint(300, 300);
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, fillPoint);
    QCoreApplication::processEvents();

    assert(canvasItem->pixelColor(300, 300) == redColor);
    // Fora do retângulo permanece branco
    assert((canvasItem->pixelColor(280, 280) == QColor(255, 255, 255, 255)));

    // 5. Borracha: arrastar por cima de um traço limpa-o
    auto* btnEraser = window->findChild<QQuickItem*>("btnToolEraser");
    assert(btnEraser != nullptr);
    const QPoint btnEraserPos = btnEraser->mapToScene(QPointF(btnEraser->width() / 2, btnEraser->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnEraserPos);
    QCoreApplication::processEvents();
    assert(canvasItem->currentTool() == GoldenCanvasItem::EraserTool);

    // Apaga o traço em (200, 200..210)
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, p2Start);
    QTest::mouseMove(window, p2End);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, p2End);
    QCoreApplication::processEvents();

    assert((canvasItem->pixelColor(200, 200) == QColor(255, 255, 255, 255)));
    assert((canvasItem->pixelColor(200, 210) == QColor(255, 255, 255, 255)));

    // 6. Conta-gotas: clicar numa cor desenhada passa-a a cor ativa
    auto* btnEye = window->findChild<QQuickItem*>("btnToolEyeDropper");
    assert(btnEye != nullptr);
    const QPoint btnEyePos = btnEye->mapToScene(QPointF(btnEye->width() / 2, btnEye->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnEyePos);
    QCoreApplication::processEvents();
    assert(canvasItem->currentTool() == GoldenCanvasItem::EyeDropperTool);

    // Muda temporariamente a cor ativa
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));
    assert(canvasItem->activeColor() == QColor(0, 0, 0, 255));

    // Clica sobre o pixel preenchido em (300, 300) que tem cor vermelha
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, fillPoint);
    QCoreApplication::processEvents();

    assert(canvasItem->activeColor() == redColor);

    // 7. Diálogo de cor e validações
    auto* colorDialog = window->findChild<QObject*>("colorDialog");
    assert(colorDialog != nullptr);

    // Cancelar não altera a cor ativa
    canvasItem->setActiveColor(QColor(0, 0, 255, 255));
    colorDialog->setProperty("visible", true);
    colorDialog->setProperty("rVal", 255);
    colorDialog->setProperty("gVal", 0);
    colorDialog->setProperty("bVal", 0);
    QMetaObject::invokeMethod(colorDialog, "close");
    assert(!colorDialog->property("visible").toBool());
    assert(canvasItem->activeColor() == QColor(0, 0, 255, 255));

    // Atualização com hexadecimal válido (sem updatingFields forçado por C++)
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("#123456")));
    assert(colorDialog->property("rVal").toInt() == 0x12);
    assert(colorDialog->property("gVal").toInt() == 0x34);
    assert(colorDialog->property("bVal").toInt() == 0x56);

    // Casos de hex inválido: revertem ao último valor válido (#123456)
    auto* hexInputObj = colorDialog->findChild<QObject*>("hexInput");
    assert(hexInputObj != nullptr);

    // Caso 1: "zz"
    hexInputObj->setProperty("text", QStringLiteral("zz"));
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("zz")));
    assert(colorDialog->property("rVal").toInt() == 0x12);
    assert(colorDialog->property("gVal").toInt() == 0x34);
    assert(colorDialog->property("bVal").toInt() == 0x56);
    assert(colorDialog->findChild<QObject*>("hexInput")->property("text").toString() == QStringLiteral("#123456"));

    // Caso 2: vazio ""
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("")));
    assert(colorDialog->property("rVal").toInt() == 0x12);
    assert(colorDialog->property("gVal").toInt() == 0x34);
    assert(colorDialog->property("bVal").toInt() == 0x56);
    assert(colorDialog->findChild<QObject*>("hexInput")->property("text").toString() == QStringLiteral("#123456"));

    // Caso 3: cinco dígitos "12345"
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("12345")));
    assert(colorDialog->property("rVal").toInt() == 0x12);
    assert(colorDialog->property("gVal").toInt() == 0x34);
    assert(colorDialog->property("bVal").toInt() == 0x56);
    assert(colorDialog->findChild<QObject*>("hexInput")->property("text").toString() == QStringLiteral("#123456"));

    // OK altera a cor ativa
    colorDialog->setProperty("rVal", 40);
    colorDialog->setProperty("gVal", 50);
    colorDialog->setProperty("bVal", 60);
    QMetaObject::invokeMethod(colorDialog, "accept");
    assert(canvasItem->activeColor() == QColor(40, 50, 60, 255));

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
    assert(palette.size() >= 18);
    for (int i = 0; i < 18; ++i) {
        assert(palette[i].toString().toLower() == expectedPalette[i]);
    }

    for (const auto& colorVar : palette) {
        canvasItem->setActiveColor(QColor(colorVar.toString()));
        assert(canvasItem->activeColor() == QColor(colorVar.toString()));
    }

    // 8. Zoom: limites, atalhos Ctrl++, Ctrl+-, Ctrl+0
    assert(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    QTest::keyClick(window, Qt::Key_Plus, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(canvasItem->zoom() > 1.0);

    QTest::keyClick(window, Qt::Key_Minus, Qt::ControlModifier);
    QCoreApplication::processEvents();

    QTest::keyClick(window, Qt::Key_0, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    // Limites de ampliação rigorosos: 12,5 % a 800 %
    canvasItem->setZoom(0.01);
    assert(std::abs(canvasItem->zoom() - 0.125) < 0.001);

    canvasItem->setZoom(10.0);
    assert(std::abs(canvasItem->zoom() - 8.0) < 0.001);

    
    // Validação estrita de setZoomAnchored e panBy no GoldenCanvasItem
    const qreal curPanX = canvasItem->panX();
    const qreal curPanY = canvasItem->panY();
    canvasItem->panBy(50.0, 30.0);
    assert(std::abs(canvasItem->panX() - (curPanX + 50.0)) < 0.001);
    assert(std::abs(canvasItem->panY() - (curPanY + 30.0)) < 0.001);

    canvasItem->setZoomAnchored(0.001, 100, 100);
    assert(std::abs(canvasItem->zoom() - 0.125) < 0.001);
    canvasItem->setZoomAnchored(50.0, 100, 100);
    assert(std::abs(canvasItem->zoom() - 8.0) < 0.001);

    canvasItem->setZoom(1.0);
    canvasItem->setPanX(0.0);
    canvasItem->setPanY(0.0);
    canvasItem->setZoomAnchored(2.0, 100, 100);
    assert(std::abs(canvasItem->zoom() - 2.0) < 0.001);
    assert(std::abs(canvasItem->panX() - (-100.0)) < 0.001);
    assert(std::abs(canvasItem->panY() - (-100.0)) < 0.001);

    canvasItem->resetView(960, 740);
    assert(std::abs(canvasItem->zoom() - 1.0) < 0.001);

    // 9. Deslocamento com o botão central do rato
    const qreal oldPanX = canvasItem->panX();
    const qreal oldPanY = canvasItem->panY();
    const QPoint panStart(300, 300);
    const QPoint panMove(350, 340);

    QTest::mousePress(window, Qt::MiddleButton, Qt::NoModifier, panStart);
    QTest::mouseMove(window, panMove);
    QTest::mouseRelease(window, Qt::MiddleButton, Qt::NoModifier, panMove);
    QCoreApplication::processEvents();

    assert(canvasItem->panX() != oldPanX || canvasItem->panY() != oldPanY);

    // 10. Separador Tela e redimensionamento da tela com preservação de pixeis e histórico
    auto* btnTabCanvas = window->findChild<QQuickItem*>("btnTabCanvas");
    assert(btnTabCanvas != nullptr);
    const QPoint tabPos = btnTabCanvas->mapToScene(QPointF(btnTabCanvas->width() / 2, btnTabCanvas->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, tabPos);
    QCoreApplication::processEvents();

    auto* canvasPanelLayout = window->findChild<QQuickItem*>("canvasPanelLayout");
    assert(canvasPanelLayout != nullptr);
    assert(canvasPanelLayout->isVisible());

    auto* inputWidth = window->findChild<QObject*>("inputCanvasWidth");
    auto* inputHeight = window->findChild<QObject*>("inputCanvasHeight");
    auto* btnApplyResize = window->findChild<QQuickItem*>("btnApplyCanvasResize");
    assert(inputWidth != nullptr && inputHeight != nullptr && btnApplyResize != nullptr);

    // Rejeição de dimensões inválidas (<= 0)
    inputWidth->setProperty("text", QStringLiteral("0"));
    inputHeight->setProperty("text", QStringLiteral("500"));
    const QPoint btnApplyPos = btnApplyResize->mapToScene(QPointF(btnApplyResize->width() / 2, btnApplyResize->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnApplyPos);
    QCoreApplication::processEvents();
    assert(canvasItem->canvasWidth() == 800);
    assert(canvasItem->canvasHeight() == 600);

    // Redimensionar para tamanho menor (600x500) com preservação de pixeis
    const QColor colorBeforeResize = canvasItem->pixelColor(100, 100);
    inputWidth->setProperty("text", QStringLiteral("600"));
    inputHeight->setProperty("text", QStringLiteral("500"));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnApplyPos);
    QCoreApplication::processEvents();

    assert(canvasItem->canvasWidth() == 600);
    assert(canvasItem->canvasHeight() == 500);

    assert(canvasItem->width() == 600);
    assert(canvasItem->height() == 500);
    assert(!canvasItem->resizeCanvas(0, 500));
    assert(!canvasItem->resizeCanvas(500, 0));
    assert(!canvasItem->resizeCanvas(-10, -10));

    assert(canvasItem->pixelColor(100, 100) == colorBeforeResize);

    // Desfazer (Ctrl+Z) repõe tamanho anterior e conteúdo
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(canvasItem->canvasWidth() == 800);
    assert(canvasItem->canvasHeight() == 600);
    assert(canvasItem->pixelColor(100, 100) == colorBeforeResize);

    // Refazer (Ctrl+Y) restaura novo tamanho
    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(canvasItem->canvasWidth() == 600);
    assert(canvasItem->canvasHeight() == 500);

    // Volta ao tamanho original
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    assert(canvasItem->canvasWidth() == 800);
    assert(canvasItem->canvasHeight() == 600);

    // 11. Teste de interface com a roda do rato (com e sem Ctrl)
    const qreal zoomBeforeWheel = canvasItem->zoom();
    const QPoint wheelPos = toWindowPoint(200, 200);

    // Roda sem Ctrl: zoom permanece inalterado
    QWheelEvent wheelNoCtrl(QPointF(wheelPos), QPointF(wheelPos), QPoint(), QPoint(0, 120),
                            Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(window, &wheelNoCtrl);
    QCoreApplication::processEvents();
    assert(std::abs(canvasItem->zoom() - zoomBeforeWheel) < 0.001);

    // Roda com Ctrl para a frente: amplia
    QWheelEvent wheelForward(QPointF(wheelPos), QPointF(wheelPos), QPoint(), QPoint(0, 120),
                             Qt::NoButton, Qt::ControlModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(window, &wheelForward);
    QCoreApplication::processEvents();
    assert(canvasItem->zoom() > zoomBeforeWheel);

    // Roda com Ctrl para trás: reduz
    const qreal zoomedIn = canvasItem->zoom();
    QWheelEvent wheelBackward(QPointF(wheelPos), QPointF(wheelPos), QPoint(), QPoint(0, -120),
                              Qt::NoButton, Qt::ControlModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(window, &wheelBackward);
    QCoreApplication::processEvents();
    assert(canvasItem->zoom() < zoomedIn);

    // 12. Menu principal e diálogos de confirmação de alterações
    auto* btnMenu = window->findChild<QQuickItem*>("btnMenu");
    assert(btnMenu != nullptr);
    const QPoint btnMenuPos = btnMenu->mapToScene(QPointF(btnMenu->width() / 2, btnMenu->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();

    auto* menuPanel = window->findChild<QQuickItem*>("menuPanel");
    assert(menuPanel != nullptr);
    assert(window->property("menuOpen").toBool());
    assert(menuPanel->width() == 400);

    // Botão de regresso fecha o menu sem perder o trabalho
    auto* btnMenuBack = window->findChild<QQuickItem*>("btnMenuBack");
    assert(btnMenuBack != nullptr);
    const QPoint btnMenuBackPos = btnMenuBack->mapToScene(QPointF(btnMenuBack->width() / 2, btnMenuBack->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuBackPos);
    QCoreApplication::processEvents();
    assert(!window->property("menuOpen").toBool());

    // Abre o menu novamente para testar comando Novo com alterações pendentes
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();

    canvasItem->setIsModified(true);
    assert(canvasItem->isModified());

    auto* btnMenuNew = window->findChild<QQuickItem*>("btnMenuNew");
    assert(btnMenuNew != nullptr);
    const QPoint btnMenuNewPos = btnMenuNew->mapToScene(QPointF(btnMenuNew->width() / 2, btnMenuNew->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuNewPos);
    QCoreApplication::processEvents();

    auto* dialogConfirmUnsaved = window->findChild<QQuickItem*>("dialogConfirmUnsaved");
    assert(dialogConfirmUnsaved != nullptr);
    assert(dialogConfirmUnsaved->isVisible());

    // Cancelar diálogo de confirmação mantém o estado modificado
    auto* btnConfirmCancel = window->findChild<QQuickItem*>("btnConfirmCancel");
    assert(btnConfirmCancel != nullptr);
    const QPoint btnConfirmCancelPos = btnConfirmCancel->mapToScene(QPointF(btnConfirmCancel->width() / 2, btnConfirmCancel->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnConfirmCancelPos);
    QCoreApplication::processEvents();
    assert(!dialogConfirmUnsaved->isVisible());
    assert(canvasItem->isModified());

    // Tenta Novo novamente e escolhe Não guardar
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuNewPos);
    QCoreApplication::processEvents();
    assert(dialogConfirmUnsaved->isVisible());

    auto* btnConfirmDiscard = window->findChild<QQuickItem*>("btnConfirmDiscard");
    assert(btnConfirmDiscard != nullptr);
    const QPoint btnConfirmDiscardPos = btnConfirmDiscard->mapToScene(QPointF(btnConfirmDiscard->width() / 2, btnConfirmDiscard->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnConfirmDiscardPos);
    QCoreApplication::processEvents();

    assert(!dialogConfirmUnsaved->isVisible());
    assert(!canvasItem->isModified());
    assert(canvasItem->canvasWidth() == 800);
    assert(canvasItem->canvasHeight() == 600);

    std::cout << "test_ui_tools: simulacao com QTest, eventos de janela e comparacao de pixeis concluidos com sucesso\n";
    return 0;
}
