#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QTest>
#include "check.h"
#include <iostream>

#include "canvas_item.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QGuiApplication app(argc, argv);

    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));

    CHECK(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);

    window->show();
    CHECK(window->isVisible());

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);
    CHECK(!canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    const QPoint pStart = canvasItem->mapToScene(QPointF(100, 100)).toPoint();
    const QPoint pEnd = canvasItem->mapToScene(QPointF(150, 100)).toPoint();

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pStart);
    QTest::mouseMove(window, pEnd);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pEnd);
    QCoreApplication::processEvents();

    CHECK(canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->canUndo());
    CHECK(canvasItem->canRedo());

    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    std::cout << "test_app_offscreen: simulacao com eventos reais de rato e teclado concluida com sucesso\n";
    return 0;
}
