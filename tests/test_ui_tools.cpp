#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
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
    QMetaObject::invokeMethod(repeater, "itemAt", Q_RETURN_ARG(QQuickItem*, swatch), Q_ARG(int, 3));
    assert(swatch != nullptr);
    const QPoint swatchPos = swatch->mapToScene(QPointF(swatch->width() / 2, swatch->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, swatchPos);
    QCoreApplication::processEvents();

    const QColor redColor("#ed1c24");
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
    assert(palette.size() >= 18);
    for (const auto& colorVar : palette) {
        canvasItem->setActiveColor(QColor(colorVar.toString()));
        assert(canvasItem->activeColor() == QColor(colorVar.toString()));
    }

    std::cout << "test_ui_tools: simulacao com QTest, eventos de janela e comparacao de pixeis concluidos com sucesso\n";
    return 0;
}
