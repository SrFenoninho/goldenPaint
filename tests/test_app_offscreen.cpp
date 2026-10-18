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
    assert(canvasItem->canvasWidth() == 800);
    assert(canvasItem->canvasHeight() == 600);
    assert(!canvasItem->canUndo());
    assert(!canvasItem->canRedo());

    canvasItem->startStroke(100, 100);
    canvasItem->continueStroke(150, 100);
    canvasItem->endStroke();

    assert(canvasItem->canUndo());
    assert(!canvasItem->canRedo());

    canvasItem->undo();
    assert(!canvasItem->canUndo());
    assert(canvasItem->canRedo());

    canvasItem->redo();
    assert(canvasItem->canUndo());
    assert(!canvasItem->canRedo());

    std::cout << "test_app_offscreen: arranque e interacao com a janela concluidos com sucesso\n";
    return 0;
}
