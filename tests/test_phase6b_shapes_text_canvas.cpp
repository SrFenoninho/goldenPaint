#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "golden/shapes.h"
#include "golden/stickers.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QTest>
#include <cmath>
#include <iostream>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QtMessageHandler g_prevHandler = nullptr;
QStringList g_warnings;

void captureWarnings(QtMsgType type, const QMessageLogContext& ctx, const QString& msg) {
    if (type == QtWarningMsg || type == QtCriticalMsg || type == QtFatalMsg) {
        if (!msg.contains(QStringLiteral("This plugin does not support propagateSizeHints"))) {
            g_warnings.append(msg);
        }
    }
    if (g_prevHandler) {
        g_prevHandler(type, ctx, msg);
    }
}

QQuickItem* findVisual(QQuickItem* root, const QString& name) {
    if (!root) return nullptr;
    if (root->objectName() == name) return root;
    const auto children = root->childItems();
    for (QQuickItem* ch : children) {
        if (QQuickItem* found = findVisual(ch, name)) {
            return found;
        }
    }
    return nullptr;
}

void clickVisual(QQuickWindow* win, QQuickItem* item) {
    CHECK(item != nullptr);
    const QPoint pos = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5)).toPoint();
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, pos);
    QCoreApplication::processEvents();
}

void testCoreFivePointCurveAndNewShapes() {
    // 1. Curva de 5 pontos com pontos explicitos passa por todos os 5 pontos de controlo
    {
        golden::Canvas c(160, 120, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::FivePointCurve;
        p.useExplicitPoints = true;
        p.p0 = {15.0f, 60.0f};
        p.p1 = {45.0f, 20.0f};
        p.p2 = {80.0f, 60.0f};
        p.p3 = {115.0f, 100.0f};
        p.p4 = {145.0f, 60.0f};
        p.strokeColor = {200, 10, 10, 255};
        p.strokeWidth = 5.0f;
        const golden::Rect dirty = golden::stampShape(c, p);
        CHECK(!dirty.isEmpty());
        CHECK(golden::isOpenLineOrCurve(golden::ShapeType::FivePointCurve));

        CHECK(c.pixel(15, 60).r == 200 && c.pixel(15, 60).g < 40);
        CHECK(c.pixel(45, 20).r == 200 && c.pixel(45, 20).g < 40);
        CHECK(c.pixel(80, 60).r == 200 && c.pixel(80, 60).g < 40);
        CHECK(c.pixel(115, 100).r == 200 && c.pixel(115, 100).g < 40);
        CHECK(c.pixel(145, 60).r == 200 && c.pixel(145, 60).g < 40);
        CHECK(c.pixel(80, 10) == (golden::Color{255, 255, 255, 255}));
    }

    // 2. Dimensoes negativas em linha e curva nao sofrem clipping
    {
        golden::Canvas c(120, 120, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::Line;
        p.x = 100.0f;
        p.y = 90.0f;
        p.width = -80.0f;
        p.height = -60.0f;
        p.strokeColor = {0, 0, 220, 255};
        p.strokeWidth = 4.0f;
        const golden::Rect dirty = golden::stampShape(c, p);
        CHECK(!dirty.isEmpty());
        CHECK(dirty.x <= 20 && dirty.x + dirty.width >= 100);
        CHECK(dirty.y <= 30 && dirty.y + dirty.height >= 90);
        CHECK(c.pixel(60, 60).b == 220 && c.pixel(60, 60).r < 40);
    }

    // 3. Pivo de rotacao em curvas com useExplicitPoints (curva de 5 pontos rodada 180 graus em torno do ponto medio das extremidades)
    {
        golden::Canvas c(180, 180, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::FivePointCurve;
        p.useExplicitPoints = true;
        // Extremidades (30, 90) e (150, 90) -> pivo = (90, 90). Ponto central p2 = (90, 40).
        p.p0 = {30.0f, 90.0f};
        p.p1 = {60.0f, 55.0f};
        p.p2 = {90.0f, 40.0f};
        p.p3 = {120.0f, 55.0f};
        p.p4 = {150.0f, 90.0f};
        p.strokeColor = {0, 160, 0, 255};
        p.strokeWidth = 6.0f;
        p.rotationDeg = 180.0f;
        const golden::Rect dirty = golden::stampShape(c, p);
        CHECK(!dirty.isEmpty());
        // Rodado 180 graus em torno de (90, 90): p2 (90, 40) passa para (90, 140), enquanto (90, 40) fica branco
        CHECK(c.pixel(90, 140).g == 160 && c.pixel(90, 140).r < 40);
        CHECK(c.pixel(90, 40) == (golden::Color{255, 255, 255, 255}));
    }

    // 4. Todas as 8 novas formas 2D fechadas renderizam com geometria esperada
    const golden::ShapeType newShapes[8] = {
        golden::ShapeType::Capsule,
        golden::ShapeType::Diamond,
        golden::ShapeType::RightTriangle,
        golden::ShapeType::Lightning,
        golden::ShapeType::FourPointStar,
        golden::ShapeType::SixPointStar,
        golden::ShapeType::OvalSpeechBubble,
        golden::ShapeType::CloudSpeechBubble
    };
    for (golden::ShapeType st : newShapes) {
        golden::Canvas c(120, 120, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = st;
        p.x = 20.0f;
        p.y = 20.0f;
        p.width = 80.0f;
        p.height = 80.0f;
        p.hasStroke = true;
        p.strokeWidth = 2.0f;
        p.strokeColor = {0, 0, 0, 255};
        p.hasFill = true;
        p.fillColor = {230, 70, 20, 255};
        const golden::Rect dirty = golden::stampShape(c, p);
        CHECK(!dirty.isEmpty());

        if (st == golden::ShapeType::RightTriangle) {
            CHECK(c.pixel(40, 80) == (golden::Color{230, 70, 20, 255}));
            CHECK(c.pixel(85, 35) == (golden::Color{255, 255, 255, 255}));
        } else if (st == golden::ShapeType::OvalSpeechBubble) {
            CHECK(c.pixel(60, 50) == (golden::Color{230, 70, 20, 255}));
            CHECK(c.pixel(22, 22) == (golden::Color{255, 255, 255, 255}));
            CHECK(c.pixel(95, 95) == (golden::Color{255, 255, 255, 255}));
        } else if (st == golden::ShapeType::CloudSpeechBubble) {
            CHECK(c.pixel(60, 50) == (golden::Color{230, 70, 20, 255}));
            CHECK(c.pixel(95, 95) == (golden::Color{255, 255, 255, 255}));
            bool thoughtDotFound = false;
            for (int y = 84; y <= 98; ++y) {
                for (int x = 28; x <= 48; ++x) {
                    if (c.pixel(x, y) != (golden::Color{255, 255, 255, 255})) {
                        thoughtDotFound = true;
                    }
                }
            }
            CHECK(thoughtDotFound);
        } else if (st == golden::ShapeType::Lightning) {
            CHECK(c.pixel(60, 58) == (golden::Color{230, 70, 20, 255}));
            CHECK(c.pixel(22, 22) == (golden::Color{255, 255, 255, 255}));
            CHECK(c.pixel(96, 96) == (golden::Color{255, 255, 255, 255}));
        } else {
            CHECK(c.pixel(60, 60) == (golden::Color{230, 70, 20, 255}));
            CHECK(c.pixel(21, 21) == (golden::Color{255, 255, 255, 255}));
        }
    }

    // 5. Pixel-Perfect: traco < 1 px visivel e diagonal 1 px sem falhas
    {
        golden::Canvas c(80, 80, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::Diamond;
        p.x = 10.0f;
        p.y = 10.0f;
        p.width = 60.0f;
        p.height = 60.0f;
        p.hasFill = false;
        p.hasStroke = true;
        p.strokeColor = {0, 0, 0, 255};
        p.strokeWidth = 0.5f;
        p.pixelPerfect = true;
        golden::stampShape(c, p);

        int blackRows = 0;
        for (int y = 12; y <= 68; ++y) {
            bool rowHasBlack = false;
            for (int x = 8; x <= 72; ++x) {
                const golden::Color col = c.pixel(x, y);
                if (col == (golden::Color{0, 0, 0, 255})) {
                    rowHasBlack = true;
                } else {
                    CHECK(col == (golden::Color{255, 255, 255, 255}));
                }
            }
            if (rowHasBlack) {
                ++blackRows;
            }
        }
        CHECK(blackRows == 57);
    }

    // 6. Flip H/V na forma (triangulo retangulo)
    {
        golden::Canvas c(100, 100, {255, 255, 255, 255});
        golden::ShapeParams p;
        p.type = golden::ShapeType::RightTriangle;
        p.x = 10.0f;
        p.y = 10.0f;
        p.width = 80.0f;
        p.height = 80.0f;
        p.hasStroke = false;
        p.hasFill = true;
        p.fillColor = {10, 120, 220, 255};
        p.flipHorizontal = true;
        golden::stampShape(c, p);
        CHECK(c.pixel(75, 75) == (golden::Color{10, 120, 220, 255}));
        CHECK(c.pixel(25, 25) == (golden::Color{255, 255, 255, 255}));
    }
}

void testQmlShapesFlipCancelAnd1pxLine(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(300, 240);
    canvasItem->setPanX(40.0);
    canvasItem->setPanY(40.0);
    canvasItem->setZoom(1.0);
    window->setProperty("activeTab", 4);
    QCoreApplication::processEvents();

    // Linha horizontal de 1 px mantem altura 1 ao mover (nao distorce para 4 px)
    auto* btnLine = findVisual(window->contentItem(), QStringLiteral("btnShapeLine"));
    clickVisual(window, btnLine);
    CHECK(canvasItem->shapeIsOpen());
    CHECK(canvasItem->beginShapeBox(20, 40, 100, 1));
    CHECK(canvasItem->shapeBoxRect() == QRect(20, 40, 100, 1));
    canvasItem->setShapeBoxRect(50, 70, 100, 1);
    CHECK(canvasItem->shapeBoxRect() == QRect(50, 70, 100, 1));

    // Botao Cancelar (X) na barra flutuante de forma cancela sem pintar nem sujar historico
    auto* btnShapeCancel = findVisual(window->contentItem(), QStringLiteral("btnShapeCancel"));
    CHECK(btnShapeCancel != nullptr && btnShapeCancel->isVisible());
    clickVisual(window, btnShapeCancel);
    CHECK(!canvasItem->shapeBoxActive());
    CHECK(!canvasItem->canUndo());

    // Curva de 5 pontos no painel + 5 pontos de controlo no overlay
    auto* btn5Pt = findVisual(window->contentItem(), QStringLiteral("btnShapeFivePointCurve"));
    CHECK(btn5Pt != nullptr && btn5Pt->isVisible());
    clickVisual(window, btn5Pt);
    CHECK(canvasItem->shapeType() == static_cast<int>(golden::ShapeType::FivePointCurve));
    CHECK(canvasItem->shapeIsOpen());
    CHECK(canvasItem->beginShapeBox(30, 30, 160, 80));
    QCoreApplication::processEvents();
    CHECK(canvasItem->shapeControlPoints().size() == 5);
    auto* curveOverlay = findVisual(window->contentItem(), QStringLiteral("curveControlOverlay"));
    CHECK(curveOverlay != nullptr && curveOverlay->isVisible());
    canvasItem->setShapeControlPoint(2, 110.0, 40.0);
    CHECK(canvasItem->commitActiveShape());
    CHECK(canvasItem->pixelColor(110, 40) != QColor(255, 255, 255, 255));

    // Inverter forma ativa pelo painel
    canvasItem->newDocument(200, 200);
    auto* btnRightTri = findVisual(window->contentItem(), QStringLiteral("btnShapeRightTriangle"));
    CHECK(btnRightTri != nullptr && btnRightTri->isVisible());
    clickVisual(window, btnRightTri);
    canvasItem->setShapeHasFill(true);
    canvasItem->setShapeHasStroke(false);
    canvasItem->setShapeFillColor(QColor(220, 40, 40, 255));
    CHECK(canvasItem->beginShapeBox(20, 20, 100, 100));
    QCoreApplication::processEvents();
    auto* btnFlipH = findVisual(window->contentItem(), QStringLiteral("btnShapeFlipH"));
    CHECK(btnFlipH != nullptr && btnFlipH->isEnabled());
    clickVisual(window, btnFlipH);
    CHECK(canvasItem->shapeFlipH());
    CHECK(canvasItem->commitActiveShape());
    CHECK(canvasItem->pixelColor(100, 100) == QColor(220, 40, 40, 255));
    CHECK(canvasItem->pixelColor(40, 40) == QColor(255, 255, 255, 255));
}

void testRotatedTextCustomBgDpiAndOverlayButtons(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(360, 280);
    canvasItem->setPanX(40.0);
    canvasItem->setPanY(40.0);
    canvasItem->setZoom(1.0);
    window->setProperty("activeTab", 3);
    canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
    QCoreApplication::processEvents();

    // Paridade DPI: pixelSize calculado a 96 DPI corresponde exatamente ao TextEdit em QML
    canvasItem->setTextFontSize(24);
    CHECK(canvasItem->textFontPixelSize() == 32);

    auto* inputFontSize = findVisual(window->contentItem(), QStringLiteral("inputFontSize"));
    auto* btnTextAddColor = findVisual(window->contentItem(), QStringLiteral("btnTextAddColor"));
    CHECK(inputFontSize != nullptr && inputFontSize->isVisible());
    CHECK(btnTextAddColor != nullptr && btnTextAddColor->isVisible());

    // Fundo opaco personalizado + texto rodado 45 graus
    canvasItem->setTextOpaqueBackground(true);
    canvasItem->setTextBackgroundColor(QColor(255, 224, 102, 255));
    canvasItem->setActiveColor(QColor(20, 20, 20, 255));
    QCoreApplication::processEvents();

    auto* btnTextBgColor = findVisual(window->contentItem(), QStringLiteral("btnTextBgColor"));
    CHECK(btnTextBgColor != nullptr && btnTextBgColor->isVisible());

    // 1) Abrir caixa, cancelar pelo botao flutuante X sem alterar tela
    CHECK(canvasItem->beginTextBox(80, 100));
    canvasItem->setTextContent(QStringLiteral("Teste"));
    QCoreApplication::processEvents();
    auto* textBoxInput = findVisual(window->contentItem(), QStringLiteral("textBoxInput"));
    CHECK(textBoxInput != nullptr);
    CHECK(textBoxInput->property("font").value<QFont>().pixelSize() == canvasItem->textFontPixelSize());

    auto* textActionsRow = findVisual(window->contentItem(), QStringLiteral("textActionsRow"));
    auto* btnTextCancel = findVisual(window->contentItem(), QStringLiteral("btnTextCancel"));
    auto* btnTextCommit = findVisual(window->contentItem(), QStringLiteral("btnTextCommit"));
    CHECK(textActionsRow != nullptr && textActionsRow->isVisible());
    CHECK(btnTextCancel != nullptr && btnTextCancel->isVisible());
    CHECK(btnTextCommit != nullptr && btnTextCommit->isVisible());

    clickVisual(window, btnTextCancel);
    CHECK(!canvasItem->textBoxActive());
    CHECK(!canvasItem->canUndo());

    // 2) Abrir caixa 160x60 centrada em (180, 140), rodar 45 graus, confirmar pelo botao ✓
    CHECK(canvasItem->beginTextBox(100, 110));
    canvasItem->resizeTextBox(160, 60);
    canvasItem->setTextContent(QStringLiteral("OI"));
    canvasItem->setTextRotation(45.0);
    QCoreApplication::processEvents();

    auto* textBoxOverlay = findVisual(window->contentItem(), QStringLiteral("textBoxOverlay"));
    CHECK(textBoxOverlay != nullptr);
    CHECK(std::abs(textBoxOverlay->rotation() - 45.0) < 0.01);
    CHECK(std::abs(textActionsRow->rotation()) < 0.01);

    clickVisual(window, btnTextCommit);
    CHECK(!canvasItem->textBoxActive());
    CHECK(canvasItem->canUndo());

    // Caixa 160x60 rodada 45 graus em torno de (180, 140):
    // Ponto (180 + 50, 140 + 50) = (230, 190) tem local (lx=70.7 < 80, ly=0) -> dentro do fundo amarelo!
    // Ponto (180 + 70, 140 - 40) = (250, 100) tem local (lx=21.2, ly=-77.8 -> |ly|>30) -> fora (branco)!
    const QColor insideRot = canvasItem->pixelColor(230, 190);
    CHECK(insideRot == QColor(255, 224, 102, 255));
    CHECK(canvasItem->pixelColor(250, 100) == QColor(255, 255, 255, 255));

    // Undo / Redo
    canvasItem->undo();
    CHECK(canvasItem->pixelColor(230, 190) == QColor(255, 255, 255, 255));
    canvasItem->redo();
    CHECK(canvasItem->pixelColor(230, 190) == QColor(255, 224, 102, 255));
}

void testDirectCanvasHandlesAnd9PointAnchor(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    // 1. Ancora de 9 pontos (centro = 4 e inferior-direito = 8) com Undo/Redo
    canvasItem->newDocument(100, 100);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setActiveColor(QColor(220, 20, 40, 255));
    canvasItem->startStroke(0, 0);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(0, 0) == QColor(220, 20, 40, 255));

    window->setProperty("activeTab", 1);
    QCoreApplication::processEvents();

    auto* btnAnchorCenter = findVisual(window->contentItem(), QStringLiteral("btnAnchor_4"));
    auto* btnAnchorBR = findVisual(window->contentItem(), QStringLiteral("btnAnchor_8"));
    CHECK(btnAnchorCenter != nullptr && btnAnchorCenter->isVisible());
    CHECK(btnAnchorBR != nullptr && btnAnchorBR->isVisible());

    clickVisual(window, btnAnchorCenter);
    CHECK(canvasItem->canvasResizeAnchor() == 4);
    CHECK(canvasItem->resizeOrResampleCanvas(200, 200, false));
    CHECK(canvasItem->canvasWidth() == 200 && canvasItem->canvasHeight() == 200);
    CHECK(canvasItem->pixelColor(50, 50) == QColor(220, 20, 40, 255));
    CHECK(canvasItem->pixelColor(0, 0) == QColor(255, 255, 255, 255));

    canvasItem->undo();
    CHECK(canvasItem->canvasWidth() == 100 && canvasItem->canvasHeight() == 100);
    CHECK(canvasItem->pixelColor(0, 0) == QColor(220, 20, 40, 255));

    clickVisual(window, btnAnchorBR);
    CHECK(canvasItem->canvasResizeAnchor() == 8);
    CHECK(canvasItem->resizeOrResampleCanvas(160, 140, false));
    CHECK(canvasItem->pixelColor(60, 40) == QColor(220, 20, 40, 255));
    CHECK(canvasItem->pixelColor(0, 0) == QColor(255, 255, 255, 255));

    canvasItem->undo();
    CHECK(canvasItem->canvasWidth() == 100 && canvasItem->canvasHeight() == 100);
    CHECK(canvasItem->pixelColor(0, 0) == QColor(220, 20, 40, 255));
    canvasItem->redo();
    CHECK(canvasItem->canvasWidth() == 160 && canvasItem->canvasHeight() == 140);
    CHECK(canvasItem->pixelColor(60, 40) == QColor(220, 20, 40, 255));

    // 2. 8 pegas diretas na tela (visiveis apenas no separador Tela)
    canvasItem->newDocument(200, 150);
    canvasItem->setPanX(80.0);
    canvasItem->setPanY(60.0);
    canvasItem->setZoom(1.0);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setActiveColor(QColor(20, 80, 220, 255));
    canvasItem->startStroke(10, 10);
    canvasItem->endStroke();

    window->setProperty("activeTab", 0);
    QCoreApplication::processEvents();
    auto* handlesOverlay = findVisual(window->contentItem(), QStringLiteral("canvasResizeHandlesOverlay"));
    CHECK(handlesOverlay != nullptr && !handlesOverlay->isVisible());

    window->setProperty("activeTab", 1);
    window->setProperty("canvasLockRatio", false);
    window->setProperty("canvasResampleImage", false);
    QCoreApplication::processEvents();
    CHECK(handlesOverlay->isVisible());

    auto* handleR = findVisual(window->contentItem(), QStringLiteral("canvasHandleR"));
    auto* handleL = findVisual(window->contentItem(), QStringLiteral("canvasHandleL"));
    CHECK(handleR != nullptr && handleR->isVisible());
    CHECK(handleL != nullptr && handleL->isVisible());

    // Arrastar pega direita +40 px: largura passa 200 -> 240
    const QPoint rStart = handleR->mapToScene(QPointF(handleR->width() * 0.5, handleR->height() * 0.5)).toPoint();
    const QPoint rEnd(rStart.x() + 40, rStart.y());
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, rStart);
    QTest::mouseMove(window, rEnd);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, rEnd);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 240);
    CHECK(canvasItem->canvasHeight() == 150);
    CHECK(canvasItem->pixelColor(10, 10) == QColor(20, 80, 220, 255));

    // Arrastar pega esquerda -30 px para fora: largura passa 240 -> 270 e pixel (10,10) desloca-se para (40,10)
    const QPoint lStart = handleL->mapToScene(QPointF(handleL->width() * 0.5, handleL->height() * 0.5)).toPoint();
    const QPoint lEnd(lStart.x() - 30, lStart.y());
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, lStart);
    QTest::mouseMove(window, lEnd);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, lEnd);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 270);
    CHECK(canvasItem->pixelColor(40, 10) == QColor(20, 80, 220, 255));
    CHECK(canvasItem->pixelColor(10, 10) == QColor(255, 255, 255, 255));

    canvasItem->undo();
    CHECK(canvasItem->canvasWidth() == 240);
    CHECK(canvasItem->pixelColor(10, 10) == QColor(20, 80, 220, 255));
}

void testPersistentStickersSvgAndRotationAA(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    const QString storeDir = tmpDir.filePath(QStringLiteral("custom_stickers"));
    GoldenCanvasItem::setCustomStickersDirOverride(storeDir);

    const QString svgPath = tmpDir.filePath(QStringLiteral("quadrado_verde.svg"));
    {
        QFile f(svgPath);
        CHECK(f.open(QIODevice::WriteOnly));
        f.write("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"36\" height=\"36\">"
                "<rect x=\"0\" y=\"0\" width=\"36\" height=\"36\" fill=\"#00C850\"/></svg>");
        f.close();
    }

    const QString pngPath = tmpDir.filePath(QStringLiteral("bloco_roxo.png"));
    {
        QImage img(24, 24, QImage::Format_RGBA8888);
        img.fill(QColor(140, 30, 210, 255));
        CHECK(img.save(pngPath, "PNG"));
    }

    // 1. insertImageAsSelection com SVG real
    canvasItem->newDocument(200, 160);
    CHECK(canvasItem->insertImageAsSelection(svgPath, 800, 600));
    CHECK(canvasItem->hasFloatingSelection());
    CHECK(canvasItem->selectionRect().width() == 36);
    CHECK(canvasItem->selectionRect().height() == 36);
    CHECK(canvasItem->commitFloatingSelection());
    const QRect selCenterCheck(0, 0, 200, 160);
    int greenPx = 0;
    for (int y = 0; y < selCenterCheck.height(); ++y) {
        for (int x = 0; x < selCenterCheck.width(); ++x) {
            const QColor c = canvasItem->pixelColor(x, y);
            if (c.green() > 180 && c.red() < 20) {
                ++greenPx;
            }
        }
    }
    CHECK(greenPx >= 30 * 30);

    // 2. Persistencia em disco de autocolantes personalizados (guardar, recarregar nova instancia, eliminar)
    GoldenCanvasItem writerItem;
    CHECK(writerItem.addCustomSticker(svgPath));
    CHECK(writerItem.addCustomSticker(pngPath));
    CHECK(writerItem.stickerCatalog().size() == 2);

    QDir savedDir(storeDir);
    CHECK(savedDir.exists());
    CHECK(savedDir.entryInfoList(QStringList{QStringLiteral("*.png")}, QDir::Files).size() == 2);

    // Nova instancia recarrega automaticamente os 2 autocolantes do disco
    GoldenCanvasItem readerItem;
    readerItem.setStickerCategory(2);
    const QVariantList reloaded = readerItem.stickerCatalog();
    CHECK(reloaded.size() == 2);
    CHECK(readerItem.selectCatalogSticker(0));
    CHECK(readerItem.stickerBoxActive());
    CHECK(readerItem.commitActiveSticker());

    // Eliminar o primeiro autocolante apaga tambem o ficheiro PNG no disco
    CHECK(readerItem.removeCustomSticker(0));
    CHECK(readerItem.stickerCatalog().size() == 1);
    CHECK(savedDir.entryInfoList(QStringList{QStringLiteral("*.png")}, QDir::Files).size() == 1);

    // Terceira instancia confirma persistencia da eliminacao
    GoldenCanvasItem verifyItem;
    verifyItem.setStickerCategory(2);
    CHECK(verifyItem.stickerCatalog().size() == 1);

    // 3. UI: botao cancelar (X) no overlay de autocolante e botao eliminar no cartao
    window->setProperty("activeTab", 5);
    canvasItem->newDocument(200, 160);
    canvasItem->setStickerCategory(0);
    QCoreApplication::processEvents();
    CHECK(canvasItem->selectCatalogSticker(0));
    QCoreApplication::processEvents();
    auto* btnStickerCancel = findVisual(window->contentItem(), QStringLiteral("btnStickerCancel"));
    CHECK(btnStickerCancel != nullptr && btnStickerCancel->isVisible());
    clickVisual(window, btnStickerCancel);
    CHECK(!canvasItem->stickerBoxActive());
    CHECK(!canvasItem->canUndo());

    // 4. Anti-aliasing nas bordas de autocolante rodado
    golden::Canvas dst(100, 100, {255, 255, 255, 255});
    golden::Canvas solidRed(40, 40, {255, 0, 0, 255});
    const golden::Rect dirty = golden::stampTransformedBuffer(
        dst, solidRed.rawData().data(), 40, 40, 30.0f, 30.0f, 40.0f, 40.0f, 30.0f, false, false, 1.0f);
    CHECK(!dirty.isEmpty());
    int antialiasedEdgePixels = 0;
    for (int y = dirty.y; y < dirty.y + dirty.height; ++y) {
        for (int x = dirty.x; x < dirty.x + dirty.width; ++x) {
            const golden::Color c = dst.pixel(x, y);
            if (c.r == 255 && c.g > 10 && c.g < 245 && c.b == c.g) {
                ++antialiasedEdgePixels;
            }
        }
    }
    CHECK(antialiasedEdgePixels >= 20);

    GoldenCanvasItem::setCustomStickersDirOverride(QString());
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    g_prevHandler = qInstallMessageHandler(captureWarnings);

    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    QTemporaryDir mainStickersDir;
    CHECK(mainStickersDir.isValid());
    GoldenCanvasItem::setCustomStickersDirOverride(mainStickersDir.filePath(QStringLiteral("custom_stickers")));

    testCoreFivePointCurveAndNewShapes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    CHECK(QTest::qWaitForWindowExposed(window));

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);

    testQmlShapesFlipCancelAnd1pxLine(window, canvasItem);
    testRotatedTextCustomBgDpiAndOverlayButtons(window, canvasItem);
    testDirectCanvasHandlesAnd9PointAnchor(window, canvasItem);
    testPersistentStickersSvgAndRotationAA(window, canvasItem);

    GoldenCanvasItem::setCustomStickersDirOverride(QString());
    qInstallMessageHandler(g_prevHandler);
    if (!g_warnings.isEmpty()) {
        for (const QString& w : g_warnings) {
            std::cerr << "QML/Qt warning: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_warnings.isEmpty());

    std::cout << "test_phase6b_shapes_text_canvas: todos os testes da Fase 6B aprovados com 0 warnings\n";
    return 0;
}
