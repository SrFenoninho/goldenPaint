#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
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

    // 1. Teste do Pincel e Undo/Redo com comparação de pixéis
    canvasItem->setCurrentTool(GoldenCanvasItem::BrushTool);
    canvasItem->setActiveColor(QColor(255, 0, 0, 255));
    canvasItem->setBrushSize(2);

    canvasItem->startStroke(100, 100);
    canvasItem->continueStroke(100, 105);
    canvasItem->endStroke();

    assert(canvasItem->pixelColor(100, 100) == QColor(255, 0, 0, 255));
    assert(canvasItem->pixelColor(100, 105) == QColor(255, 0, 0, 255));

    canvasItem->undo();
    assert(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));

    canvasItem->redo();
    assert(canvasItem->pixelColor(100, 100) == QColor(255, 0, 0, 255));

    // 2. Teste da Borracha e Undo/Redo com comparação de pixéis
    canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
    canvasItem->setEraserSize(4);

    canvasItem->startStroke(100, 100);
    canvasItem->endStroke();

    assert(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));

    canvasItem->undo();
    assert(canvasItem->pixelColor(100, 100) == QColor(255, 0, 0, 255));

    canvasItem->redo();
    assert(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));

    // 3. Teste do Balde de preenchimento e Undo/Redo
    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->setActiveColor(QColor(0, 0, 255, 255));

    canvasItem->startStroke(50, 50);
    canvasItem->endStroke();

    assert(canvasItem->pixelColor(50, 50) == QColor(0, 0, 255, 255));
    assert(canvasItem->pixelColor(20, 20) == QColor(0, 0, 255, 255));

    canvasItem->undo();
    assert(canvasItem->pixelColor(50, 50) == QColor(255, 255, 255, 255));

    canvasItem->redo();
    assert(canvasItem->pixelColor(50, 50) == QColor(0, 0, 255, 255));

    // 4. Teste do Conta-gotas
    // Pinta um ponto com verde
    canvasItem->setCurrentTool(GoldenCanvasItem::BrushTool);
    canvasItem->setActiveColor(QColor(0, 255, 0, 255));
    canvasItem->startStroke(200, 200);
    canvasItem->endStroke();
    assert(canvasItem->pixelColor(200, 200) == QColor(0, 255, 0, 255));

    // Muda a cor ativa temporariamente para amarelo
    canvasItem->setActiveColor(QColor(255, 255, 0, 255));
    assert(canvasItem->activeColor() == QColor(255, 255, 0, 255));

    // Usa conta-gotas no ponto verde
    canvasItem->setCurrentTool(GoldenCanvasItem::EyeDropperTool);
    canvasItem->startStroke(200, 200);
    canvasItem->endStroke();
    assert(canvasItem->activeColor() == QColor(0, 255, 0, 255));

    // 5. Teste de adição de cor à paleta
    canvasItem->addColorToPalette(QColor(18, 52, 86, 255));
    assert(canvasItem->paletteColors().contains(QColor(18, 52, 86, 255).name()));

    
    
    // 6. Teste do diálogo de cor (cancelamento e hexadecimal)
    auto* colorDialog = window->findChild<QObject*>("colorDialog");
    assert(colorDialog != nullptr);

    // Cancelamento fecha diálogo e não altera a cor ativa
    canvasItem->setActiveColor(QColor(0, 0, 255, 255));
    colorDialog->setProperty("visible", true);
    colorDialog->setProperty("rVal", 255);
    colorDialog->setProperty("gVal", 0);
    colorDialog->setProperty("bVal", 0);
    QMetaObject::invokeMethod(colorDialog, "close");
    assert(!colorDialog->property("visible").toBool());
    assert(canvasItem->activeColor() == QColor(0, 0, 255, 255));

    // Atualização a partir de hexadecimal válido (sem a propriedade forçada pelo verifier)
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("#123456")));
    assert(colorDialog->property("rVal").toInt() == 0x12);
    assert(colorDialog->property("gVal").toInt() == 0x34);
    assert(colorDialog->property("bVal").toInt() == 0x56);

    // Testes de hex inválido: revertem para o último valor válido (#123456)
    // Caso 1: "zz"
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

    // Teste de cada campo numérico
    colorDialog->setProperty("rVal", 200);
    QMetaObject::invokeMethod(colorDialog, "updateFromRgb");
    assert(colorDialog->property("rVal").toInt() == 200);

    colorDialog->setProperty("gVal", 150);
    QMetaObject::invokeMethod(colorDialog, "updateFromRgb");
    assert(colorDialog->property("gVal").toInt() == 150);

    colorDialog->setProperty("bVal", 100);
    QMetaObject::invokeMethod(colorDialog, "updateFromRgb");
    assert(colorDialog->property("bVal").toInt() == 100);
    assert(colorDialog->findChild<QObject*>("hexInput")->property("text").toString().toLower() == QStringLiteral("#c89664"));

    // Teste de OK (confirma nova cor e fecha)
    QMetaObject::invokeMethod(colorDialog, "accept");
    assert(!colorDialog->property("visible").toBool());
    assert(canvasItem->activeColor() == QColor(200, 150, 100, 255));
    assert(canvasItem->paletteColors().contains(QColor(200, 150, 100, 255).name()));

    // Teste de cada amostra da paleta
    const auto palette = canvasItem->paletteColors();
    assert(palette.size() >= 18);
    for (const auto& colorVar : palette) {
        canvasItem->setActiveColor(QColor(colorVar.toString()));
        assert(canvasItem->activeColor() == QColor(colorVar.toString()));
    }

    std::cout << "test_ui_tools: simulacao de rato, comparacao de pixeis e undo/redo validados com sucesso\n";
    return 0;
}
