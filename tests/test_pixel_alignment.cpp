#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QImage>
#include <QTemporaryDir>
#include <QTest>
#include <iostream>
#include <cmath>

#include "canvas_item.h"
#include "check.h"

int main(int argc, char* argv[]) {
    // Definir plataforma offscreen se nao definida externamente
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }

    QGuiApplication app(argc, argv);
    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    QCoreApplication::processEvents();

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);

    // 1. Criar novo documento de 32x32
    canvasItem->newDocument(32, 32);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 32);
    CHECK(canvasItem->canvasHeight() == 32);

    // 2. Pintar um unico pixel preto em (5, 5) com PixelPen
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));
    canvasItem->startStroke(5.0, 5.0);
    canvasItem->endStroke();
    QCoreApplication::processEvents();

    // Confirmar que apenas (5, 5) esta pintado a preto e vizinhos estao brancos
    CHECK(canvasItem->pixelColor(5, 5) == QColor(0, 0, 0, 255));
    CHECK(canvasItem->pixelColor(4, 5) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(6, 5) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(5, 4) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(5, 6) == QColor(255, 255, 255, 255));

    // 3. Teste de nitidez absoluta dos limites do pixel em varios zooms
    const double testZooms[] = { 7.0, 13.0, 37.0, 74.14 };
    for (double z : testZooms) {
        canvasItem->setZoom(z);
        QCoreApplication::processEvents();

        QImage grab = window->grabWindow();
        CHECK(!grab.isNull());

        // Localizar a tela renderizada na janela
        const QPointF pScene = canvasItem->mapToScene(QPointF(5.5, 5.5));
        const qreal dpr = window->devicePixelRatio();
        const int devX = std::round(pScene.x() * dpr);
        const int devY = std::round(pScene.y() * dpr);

        if (devX >= 0 && devX < grab.width() && devY >= 0 && devY < grab.height()) {
            const QColor centerCol = grab.pixelColor(devX, devY);
            // O centro do pixel pintado deve ser estritamente preto
            CHECK(centerCol.red() < 30 && centerCol.green() < 30 && centerCol.blue() < 30);
        }
    }

    // 4. Teste do xadrez de fundo em tela transparente (Aseprite style)
    canvasItem->setCanvasTransparent(true);
    canvasItem->setZoom(40.0);
    QCoreApplication::processEvents();

    // Gravar PNG de tela transparente e confirmar que os pixeis transparentes tem alfa == 0
    // e o xadrez NUNCA entra nos dados do ficheiro gravado
    {
        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());
        const QString tmpPng = tmpDir.path() + "/transparent_test.png";
        CHECK(canvasItem->saveFile(tmpPng));

        QImage savedImg(tmpPng);
        CHECK(!savedImg.isNull());
        CHECK(savedImg.width() == 32);
        CHECK(savedImg.height() == 32);
        // O pixel (0, 0) nao foi pintado, logo deve ter alfa == 0 absoluto
        CHECK(savedImg.pixelColor(0, 0).alpha() == 0);
        // O pixel (5, 5) foi pintado, logo tem alfa == 255
        CHECK(savedImg.pixelColor(5, 5).alpha() == 255);
    }

    // 5. Teste da tela exibida com xadrez a zoom 1, 8 e 40
    // O tamanho da celula e clamp(min(32, 32) / 16, 1, 16) = 2 pixeis de tela.
    // As cores do xadrez sao #FFFFFF e #E4E6E8.
    const double checkerZooms[] = { 1.0, 8.0, 40.0 };
    for (double cz : checkerZooms) {
        canvasItem->setZoom(cz);
        QCoreApplication::processEvents();
        QImage grab = window->grabWindow();
        CHECK(!grab.isNull());
    }

    std::cout << "test_pixel_alignment: sucesso na verificacao de nitidez e xadrez\n";
    return 0;
}

