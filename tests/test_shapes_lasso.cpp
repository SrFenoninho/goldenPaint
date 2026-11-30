#include "check.h"
#include "canvas_item.h"
#include "golden/shapes.h"
#include "golden/selection.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include <cmath>

extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}

namespace {

QQuickItem* findVisualItem(QQuickItem* root, const QString& objName) {
    if (!root) return nullptr;
    if (root->objectName() == objName) return root;
    const auto children = root->childItems();
    for (QQuickItem* ch : children) {
        if (QQuickItem* found = findVisualItem(ch, objName)) {
            return found;
        }
    }
    return nullptr;
}

void testCoreLinesAndCurves() {
    {
        golden::Canvas c(100, 60, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::Line;
        p.useExplicitPoints = true;
        p.p0 = {10.0f, 20.0f};
        p.p1 = {80.0f, 20.0f};
        p.strokeColor = {255, 0, 0, 255};
        p.strokeWidth = 6.0f;
        golden::stampShape(c, p);

        // Segmento horizontal y=20, espessura 6 -> ponto medio (45, 20) vermelho opaco (255,0,0,255)
        CHECK(c.pixel(45, 20) == (golden::Color{255, 0, 0, 255}));
        CHECK(c.pixel(45, 5) == (golden::Color{255, 255, 255, 255}));
    }

    {
        golden::Canvas c(100, 70, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::QuadraticCurve;
        p.useExplicitPoints = true;
        p.p0 = {10.0f, 50.0f};
        p.p1 = {50.0f, 10.0f};
        p.p2 = {90.0f, 50.0f};
        p.strokeColor = {0, 180, 0, 255};
        p.strokeWidth = 6.0f;
        golden::stampShape(c, p);

        // Bezier quadratica em t=0.5: B(0.5) = 0.25*(10,50) + 0.5*(50,10) + 0.25*(90,50) = (50, 30)
        CHECK(c.pixel(50, 30) == (golden::Color{0, 180, 0, 255}));
        CHECK(c.pixel(50, 50) == (golden::Color{255, 255, 255, 255}));
    }

    {
        golden::Canvas c(100, 70, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::CubicCurve;
        p.useExplicitPoints = true;
        p.p0 = {10.0f, 50.0f};
        p.p1 = {10.0f, 10.0f};
        p.p2 = {90.0f, 10.0f};
        p.p3 = {90.0f, 50.0f};
        p.strokeColor = {0, 0, 220, 255};
        p.strokeWidth = 6.0f;
        golden::stampShape(c, p);

        // Bezier cubica em t=0.5: B_x = (10+30+270+90)/8 = 50; B_y = (50+30+30+50)/8 = 20
        CHECK(c.pixel(50, 20) == (golden::Color{0, 0, 220, 255}));
        CHECK(c.pixel(50, 50) == (golden::Color{255, 255, 255, 255}));
    }

    {
        golden::Canvas c(100, 60, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::ArrowLine;
        p.useExplicitPoints = true;
        p.p0 = {10.0f, 30.0f};
        p.p1 = {80.0f, 30.0f};
        p.strokeColor = {200, 0, 100, 255};
        p.strokeWidth = 4.0f;
        golden::stampShape(c, p);

        // Haste em y=30 pintada; junto a ponta x=74 as asas alargam acima/abaixo de y=30
        CHECK(c.pixel(40, 30) == (golden::Color{200, 0, 100, 255}));
        bool wingFound = false;
        for (int y = 22; y <= 26; ++y) {
            if (c.pixel(73, y).g < 200) {
                wingFound = true;
            }
        }
        CHECK(wingFound);
        CHECK(c.pixel(20, 24) == (golden::Color{255, 255, 255, 255}));
    }
}

void testCoreClosedShapesFillStrokeAndRotation() {
    {
        golden::Canvas c(100, 100, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::Rectangle;
        p.x = 20.0f;
        p.y = 20.0f;
        p.width = 40.0f;
        p.height = 30.0f;
        p.hasStroke = false;
        p.hasFill = true;
        p.fillColor = {200, 0, 0, 255};
        p.fillOpacity = 0.5f;
        golden::stampShape(c, p);

        // Porter-Duff Over com alpha=0.5 (128/255): R = (200*128 + 255*127)/255 = 227; G = B = (0 + 255*127)/255 = 127
        const golden::Color mid = c.pixel(40, 35);
        CHECK(std::abs(static_cast<int>(mid.r) - 227) <= 2);
        CHECK(std::abs(static_cast<int>(mid.g) - 127) <= 2);
        CHECK(std::abs(static_cast<int>(mid.b) - 127) <= 2);
        CHECK(c.pixel(5, 5) == (golden::Color{255, 255, 255, 255}));
    }

    {
        golden::Canvas c(100, 100, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::Rectangle;
        p.x = 20.0f;
        p.y = 45.0f;
        p.width = 60.0f;
        p.height = 10.0f;
        p.hasStroke = false;
        p.hasFill = true;
        p.fillColor = {10, 20, 240, 255};
        p.fillOpacity = 1.0f;
        p.rotationDeg = 90.0f;
        golden::stampShape(c, p);

        // Barra 60x10 centrada em (50,50) rodada 90 graus ocupa x em [45,55] e y em [20,80]
        CHECK(c.pixel(50, 25) == (golden::Color{10, 20, 240, 255}));
        CHECK(c.pixel(25, 50) == (golden::Color{255, 255, 255, 255}));
    }

    for (int t = static_cast<int>(golden::ShapeType::Rectangle);
         t <= static_cast<int>(golden::ShapeType::SpeechBubble); ++t) {
        golden::Canvas c(120, 120, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = static_cast<golden::ShapeType>(t);
        p.x = 20.0f;
        p.y = 20.0f;
        p.width = 80.0f;
        p.height = 80.0f;
        p.hasStroke = true;
        p.strokeWidth = 2.0f;
        p.strokeColor = {0, 0, 0, 255};
        p.hasFill = true;
        p.fillColor = {255, 80, 0, 255};
        golden::stampShape(c, p);

        // Centro (60, 60) preenchido pela cor (255, 80, 0, 255) nas 13 formas fechadas
        CHECK(c.pixel(60, 60) == (golden::Color{255, 80, 0, 255}));

        if (p.type == golden::ShapeType::Ellipse || p.type == golden::ShapeType::RoundedRectangle) {
            // Canto extremo (20, 20) fica no exterior da curvatura
            CHECK(c.pixel(20, 20) == (golden::Color{255, 255, 255, 255}));
        }
        if (p.type == golden::ShapeType::Heart) {
            // Fenda superior central (60, 22) fica vazia; lobulos (38, 42) e (82, 42) preenchidos
            CHECK(c.pixel(60, 22) == (golden::Color{255, 255, 255, 255}));
            CHECK(c.pixel(38, 42) == (golden::Color{255, 80, 0, 255}));
            CHECK(c.pixel(82, 42) == (golden::Color{255, 80, 0, 255}));
        }
        if (p.type == golden::ShapeType::SpeechBubble) {
            // Cauda inferior esquerda atinge perto de (38, 94), enquanto canto inf-dir (95, 95) fica vazio
            CHECK(c.pixel(38, 92).b < 200);
            CHECK(c.pixel(95, 95) == (golden::Color{255, 255, 255, 255}));
        }
    }
}

void testCoreFreeformLasso() {
    golden::Canvas c(80, 80, {220, 20, 20, 255});
    const std::vector<golden::Point> tri = {{10, 10}, {50, 10}, {10, 50}};
    const auto sel = golden::rasterizeLassoMask(tri, c.width(), c.height());
    CHECK(!sel.isEmpty());

    // Triangulo x>=10, y>=10, x+y<=60:
    // (20, 20): 20+20 = 40 < 60 -> interior (mask == 255)
    // (45, 45): 45+45 = 90 > 60 -> exterior embora dentro da caixa [10..50, 10..50] (mask == 0)
    const size_t idxIn = static_cast<size_t>((20 - sel.bounds.y) * sel.bounds.width + (20 - sel.bounds.x));
    const size_t idxOut = static_cast<size_t>((45 - sel.bounds.y) * sel.bounds.width + (45 - sel.bounds.x));
    CHECK(sel.mask[idxIn] == 255);
    CHECK(sel.mask[idxOut] == 0);

    golden::Canvas cMove = c;
    golden::moveMaskedBlock(cMove, sel.bounds, sel.mask, sel.bounds.x + 20, sel.bounds.y + 20);
    // Origem (15, 15) foi limpa para transparente (0,0,0,0); ponto fora do laco (48, 12) permanece vermelho!
    CHECK(cMove.pixel(15, 15) == (golden::Color{0, 0, 0, 0}));
    CHECK(cMove.pixel(48, 48) == (golden::Color{220, 20, 20, 255}));
    // Destino (20+20, 20+20) = (40, 40) recebeu o pixel vermelho movido
    CHECK(cMove.pixel(40, 40) == (golden::Color{220, 20, 20, 255}));
}

void testQmlShapesAndLassoRealEvents() {
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* win = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(win != nullptr);
    win->show();
    CHECK(QTest::qWaitForWindowExposed(win));

    auto* canvas = win->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    auto* mouseArea = win->findChild<QQuickItem*>(QStringLiteral("canvasMouseArea"));
    auto* btnTabShapes = win->findChild<QQuickItem*>(QStringLiteral("btnTabShapes"));
    auto* btnToolLasso = win->findChild<QQuickItem*>(QStringLiteral("btnToolLasso"));
    CHECK(canvas != nullptr);
    CHECK(mouseArea != nullptr);
    CHECK(btnTabShapes != nullptr);
    CHECK(btnToolLasso != nullptr);

    canvas->newDocument(300, 220);
    canvas->resetView(700, 500);
    canvas->setPanX(20.0);
    canvas->setPanY(20.0);
    canvas->setZoom(1.0);
    QCoreApplication::processEvents();

    const auto clickItem = [win](QQuickItem* item) {
        const QPointF center = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5));
        QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, center.toPoint());
        QCoreApplication::processEvents();
    };

    clickItem(btnTabShapes);
    CHECK(canvas->currentTool() == GoldenCanvasItem::ShapeTool);

    auto* btnShapeEllipse = findVisualItem(win->contentItem(), QStringLiteral("btnShapeEllipse"));
    auto* switchShapeFill = findVisualItem(win->contentItem(), QStringLiteral("switchShapeFill"));
    auto* btnTargetFillColor = findVisualItem(win->contentItem(), QStringLiteral("btnTargetFillColor"));
    auto* swatch5 = findVisualItem(win->contentItem(), QStringLiteral("shapeSwatch_5"));
    CHECK(btnShapeEllipse != nullptr);
    CHECK(switchShapeFill != nullptr);
    CHECK(btnTargetFillColor != nullptr);
    CHECK(swatch5 != nullptr);

    clickItem(btnShapeEllipse);
    CHECK(canvas->shapeType() == static_cast<int>(golden::ShapeType::Ellipse));
    clickItem(btnTargetFillColor);
    clickItem(swatch5);
    CHECK(canvas->shapeHasFill());

    // Arrastar na tela de (40, 40) ate (100, 100) para criar elipse
    const QPoint pStart = mouseArea->mapToScene(QPointF(40, 40)).toPoint();
    const QPoint pEnd = mouseArea->mapToScene(QPointF(100, 100)).toPoint();
    QTest::mousePress(win, Qt::LeftButton, Qt::NoModifier, pStart);
    QTest::mouseMove(win, pEnd);
    QTest::mouseRelease(win, Qt::LeftButton, Qt::NoModifier, pEnd);
    QCoreApplication::processEvents();

    CHECK(canvas->shapeBoxActive());
    // Before confirming, active layer remains white (255,255,255)
    CHECK(canvas->pixelColor(70, 70) == QColor(255, 255, 255, 255));

    // Confirm first ellipse at (40,40)-(100,100)
    auto* btnShapeCommit = win->findChild<QQuickItem*>(QStringLiteral("btnShapeCommit"));
    CHECK(btnShapeCommit != nullptr);
    clickItem(btnShapeCommit);
    CHECK(!canvas->shapeBoxActive());
    // Palette swatch_5 = #ec1c24 -> R=236, G=28, B=36
    CHECK(canvas->pixelColor(70, 70) == QColor(236, 28, 36, 255));

    // Draw a second ellipse, drag its active box by (+110, 0), and confirm
    QTest::mousePress(win, Qt::LeftButton, Qt::NoModifier, pStart);
    QTest::mouseMove(win, pEnd);
    QTest::mouseRelease(win, Qt::LeftButton, Qt::NoModifier, pEnd);
    QCoreApplication::processEvents();
    CHECK(canvas->shapeBoxActive());

    auto* shapeMoveArea = win->findChild<QQuickItem*>(QStringLiteral("shapeMoveArea"));
    CHECK(shapeMoveArea != nullptr);

    const QPoint m0 = shapeMoveArea->mapToScene(QPointF(shapeMoveArea->width() * 0.5, shapeMoveArea->height() * 0.5)).toPoint();
    const QPoint m1(m0.x() + 110, m0.y());
    QTest::mousePress(win, Qt::LeftButton, Qt::NoModifier, m0);
    QTest::mouseMove(win, m1);
    QTest::mouseRelease(win, Qt::LeftButton, Qt::NoModifier, m1);
    QCoreApplication::processEvents();

    clickItem(btnShapeCommit);
    CHECK(!canvas->shapeBoxActive());
    // Center of second ellipse: 70 + 110 = 180 -> (180, 70) filled with #ec1c24
    CHECK(canvas->pixelColor(180, 70) == QColor(236, 28, 36, 255));

    // Ctrl+Z desfaz a segunda elipse mantendo o Carimbo anterior intacto
    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(180, 70) == QColor(255, 255, 255, 255));
    CHECK(canvas->pixelColor(70, 70) == QColor(236, 28, 36, 255));

    // Ctrl+Y refaz a segunda elipse
    QTest::keyClick(win, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(180, 70) == QColor(236, 28, 36, 255));

    // Testar Laco livre com eventos reais sobre a primeira elipse: apagar apenas metade superior-esquerda
    clickItem(btnToolLasso);
    CHECK(canvas->currentTool() == GoldenCanvasItem::LassoTool);

    const QPoint l0 = mouseArea->mapToScene(QPointF(40, 40)).toPoint();
    const QPoint l1 = mouseArea->mapToScene(QPointF(90, 40)).toPoint();
    const QPoint l2 = mouseArea->mapToScene(QPointF(40, 90)).toPoint();
    QTest::mousePress(win, Qt::LeftButton, Qt::NoModifier, l0);
    QTest::mouseMove(win, l1);
    QTest::mouseMove(win, l2);
    QTest::mouseRelease(win, Qt::LeftButton, Qt::NoModifier, l2);
    QCoreApplication::processEvents();
    CHECK(canvas->hasSelection());

    // Tecla Delete apaga (55, 55) (55+55=110 < 130, dentro do laco) para branco na camada 0 opaca e preserva (80, 80)
    QTest::keyClick(win, Qt::Key_Delete);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(55, 55) == QColor(255, 255, 255, 255));
    CHECK(canvas->pixelColor(80, 80) == QColor(236, 28, 36, 255));
    canvas->setCanvasTransparent(true);
    CHECK(canvas->pixelColor(55, 55).alpha() == 0);
    CHECK(canvas->pixelColor(80, 80) == QColor(236, 28, 36, 255));
}

} // namespace

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    registerGoldenPaintTypes();

    testCoreLinesAndCurves();
    testCoreClosedShapesFillStrokeAndRotation();
    testCoreFreeformLasso();
    testQmlShapesAndLassoRealEvents();

    return 0;
}
