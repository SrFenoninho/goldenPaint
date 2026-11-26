#include "check.h"
#include "canvas_item.h"
#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/flood_fill.h"
#include "golden/layer_stack.h"
#include "golden/selection.h"
#include "golden/shapes.h"

#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include <cmath>
#include <iostream>
#include <vector>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QQuickItem* findVisualItem(QQuickItem* root, const QString& objName) {
    if (!root) {
        return nullptr;
    }
    if (root->objectName() == objName) {
        return root;
    }
    const auto children = root->childItems();
    for (QQuickItem* ch : children) {
        if (QQuickItem* found = findVisualItem(ch, objName)) {
            return found;
        }
    }
    return nullptr;
}

// 1. Filtro Pixel-Perfect L-corner e pontas quadrada/circular da PixelPen
void testPixelPerfectLCornerAndTips() {
    const golden::Color white{255, 255, 255, 255};
    const golden::Color red{255, 0, 0, 255};

    {
        golden::Canvas canvas(32, 32, white);
        golden::Brush pen(golden::BrushType::PixelPen, red, 1, 1.0f);
        CHECK(pen.pixelPerfect());
        CHECK(pen.pixelSquareTip());

        pen.beginStroke(canvas, {10, 10});
        pen.continueStroke(canvas, {11, 10}, 0.01);
        pen.continueStroke(canvas, {11, 11}, 0.01);
        pen.continueStroke(canvas, {12, 11}, 0.01);
        pen.continueStroke(canvas, {12, 12}, 0.01);
        pen.endStroke(canvas);

        // Escada de 5 pontos menos 2 cantos em L ((11,10) e (12,11)) = 3 pixeis diagonais exatos
        int painted = 0;
        for (int y = 0; y < 32; ++y) {
            for (int x = 0; x < 32; ++x) {
                if (canvas.pixel(x, y) == red) {
                    ++painted;
                } else {
                    CHECK(canvas.pixel(x, y) == white);
                }
            }
        }
        CHECK(painted == 3);
        CHECK(canvas.pixel(10, 10) == red);
        CHECK(canvas.pixel(11, 11) == red);
        CHECK(canvas.pixel(12, 12) == red);
        CHECK(canvas.pixel(11, 10) == white);
        CHECK(canvas.pixel(12, 11) == white);
    }

    {
        golden::Canvas canvas(32, 32, white);
        golden::Brush pen(golden::BrushType::PixelPen, red, 1, 1.0f);
        pen.setPixelPerfect(false);
        CHECK(!pen.pixelPerfect());

        pen.beginStroke(canvas, {10, 10});
        pen.continueStroke(canvas, {11, 10}, 0.01);
        pen.continueStroke(canvas, {11, 11}, 0.01);
        pen.continueStroke(canvas, {12, 11}, 0.01);
        pen.continueStroke(canvas, {12, 12}, 0.01);
        pen.endStroke(canvas);

        // Sem filtro Pixel-Perfect: todos os 5 pontos da escada permanecem pintados
        int painted = 0;
        for (int y = 0; y < 32; ++y) {
            for (int x = 0; x < 32; ++x) {
                if (canvas.pixel(x, y) == red) {
                    ++painted;
                }
            }
        }
        CHECK(painted == 5);
        CHECK(canvas.pixel(11, 10) == red);
        CHECK(canvas.pixel(12, 11) == red);
    }

    {
        golden::Canvas sqCanvas(16, 16, white);
        golden::Brush sqPen(golden::BrushType::PixelPen, red, 4, 1.0f);
        sqPen.setPixelSquareTip(true);
        sqPen.paintPoint(sqCanvas, {8, 8});

        golden::Canvas circCanvas(16, 16, white);
        golden::Brush circPen(golden::BrushType::PixelPen, red, 4, 1.0f);
        circPen.setPixelSquareTip(false);
        circPen.paintPoint(circCanvas, {8, 8});

        int sqCount = 0;
        int circCount = 0;
        for (int y = 0; y < 16; ++y) {
            for (int x = 0; x < 16; ++x) {
                if (sqCanvas.pixel(x, y) == red) ++sqCount;
                if (circCanvas.pixel(x, y) == red) ++circCount;
            }
        }
        // Ponta quadrada N=4: 4*4 = 16 pixeis; circulo inteiro N=4 exclui os 4 cantos ((-3)^2+(-3)^2=18 > 16): 16 - 4 = 12 pixeis
        CHECK(sqCount == 16);
        CHECK(circCount == 12);
    }

    // Filtro Pixel-Perfect restrito a size == 1 (100% e 50% Simple Ink); inativo para size > 1 mantendo Simple Ink uniforme
    for (float opac : {1.0f, 0.5f}) {
        golden::Canvas cStair(32, 32, white);
        golden::Brush bStair(golden::BrushType::PixelPen, {0, 0, 0, 255}, 1, opac);
        bStair.setPixelPerfect(true);
        bStair.beginStroke(cStair, {10, 10});
        bStair.continueStroke(cStair, {11, 10}, 0.01);
        bStair.continueStroke(cStair, {11, 11}, 0.01);
        bStair.endStroke(cStair);

        golden::Canvas cDiag(32, 32, white);
        golden::Brush bDiag(golden::BrushType::PixelPen, {0, 0, 0, 255}, 1, opac);
        bDiag.setPixelPerfect(true);
        bDiag.beginStroke(cDiag, {10, 10});
        bDiag.continueStroke(cDiag, {11, 11}, 0.01);
        bDiag.endStroke(cDiag);

        CHECK(cStair.rawData() == cDiag.rawData());
    }

    const int thickSizes[] = {3, 6};
    for (int sz : thickSizes) {
        for (bool sqTip : {true, false}) {
            for (float opac : {1.0f, 0.5f}) {
                golden::Canvas cStair(32, 32, white);
                golden::Brush bStair(golden::BrushType::PixelPen, {0, 0, 0, 255}, sz, opac);
                bStair.setPixelPerfect(true);
                bStair.setPixelSquareTip(sqTip);
                bStair.beginStroke(cStair, {10, 10});
                bStair.continueStroke(cStair, {11, 10}, 0.01);
                bStair.continueStroke(cStair, {11, 11}, 0.01);
                bStair.endStroke(cStair);

                golden::Canvas cDiag(32, 32, white);
                golden::Brush bDiag(golden::BrushType::PixelPen, {0, 0, 0, 255}, sz, opac);
                bDiag.setPixelPerfect(true);
                bDiag.setPixelSquareTip(sqTip);
                bDiag.beginStroke(cDiag, {10, 10});
                bDiag.continueStroke(cDiag, {11, 11}, 0.01);
                bDiag.endStroke(cDiag);

                CHECK(cStair.rawData() != cDiag.rawData());

                if (opac < 1.0f) {
                    for (int y = 0; y < 32; ++y) {
                        for (int x = 0; x < 32; ++x) {
                            const golden::Color px = cStair.pixel(x, y);
                            CHECK((px == white || px == golden::Color{127, 127, 127, 255}));
                        }
                    }
                }
            }
        }
    }
}

// 2. Simple Ink sem sobreposicao dupla e composicao Porter-Duff src-over
void testSimpleInkNoDoubleOverlap() {
    const golden::Color white{255, 255, 255, 255};
    const golden::Color black{0, 0, 0, 255};

    // sa = round(255 * 0.5) / 255 = 128 / 255; sobre branco opaco: R=G=B = round(255 * (1 - 128/255)) = round(255 * 127 / 255) = 127, alfa = 255
    const golden::Color expectedGray{127, 127, 127, 255};

    {
        golden::Canvas canvas(40, 40, white);
        golden::Brush pen(golden::BrushType::PixelPen, black, 2, 0.5f);

        pen.beginStroke(canvas, {10, 15});
        pen.continueStroke(canvas, {20, 15}, 0.01);
        pen.continueStroke(canvas, {15, 15}, 0.01); // volta atras sobre o mesmo segmento
        pen.continueStroke(canvas, {15, 25}, 0.01); // cruza vertice partilhado (15,15)
        pen.endStroke(canvas);

        int grayCount = 0;
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 40; ++x) {
                const golden::Color px = canvas.pixel(x, y);
                CHECK(px.a == 255);
                if (px != white) {
                    CHECK(px == expectedGray);
                    ++grayCount;
                }
            }
        }
        CHECK(grayCount > 0);
    }

    {
        // Chamada direta a paintLine com opacidade parcial tambem nao escurece carimbos adjacentes sobrepostos
        golden::Canvas canvas(30, 30, white);
        golden::Brush pen(golden::BrushType::PixelPen, black, 3, 0.5f);
        pen.paintLine(canvas, {5, 10}, {15, 10});

        // Faixa de 11 centros x in [5..15] com quadrado 3x3 -> largura (15-5+3) = 13, altura 3 -> 13 * 3 = 39 pixeis cinzentos uniformes
        int grayCount = 0;
        for (int y = 0; y < 30; ++y) {
            for (int x = 0; x < 30; ++x) {
                const golden::Color px = canvas.pixel(x, y);
                if (px != white) {
                    CHECK(px == expectedGray);
                    ++grayCount;
                }
            }
        }
        CHECK(grayCount == 39);
    }
}

// 3. Borracha discreta na grelha inteira (3x3 = 9 pixeis alfa 0, 16 vizinhos alfa 255)
void testDiscreteEraserGrid(GoldenCanvasItem* canvasItem) {
    {
        golden::Canvas canvas(100, 100, {30, 140, 220, 255});
        golden::Eraser eraser(3, {0, 0, 0, 0});
        eraser.setUseMyPaint(false);
        eraser.paintPoint(canvas, {50, 50});

        // Quadrado 3x3 centrado em (50,50): [49..51]x[49..51] = 9 pixeis apagados; anel 5x5 \ 3x3 = 25 - 9 = 16 vizinhos intactos
        int erased = 0;
        int ringIntact = 0;
        for (int y = 48; y <= 52; ++y) {
            for (int x = 48; x <= 52; ++x) {
                const golden::Color px = canvas.pixel(x, y);
                if (x >= 49 && x <= 51 && y >= 49 && y <= 51) {
                    CHECK(px.a == 0);
                    ++erased;
                } else {
                    CHECK(px.a == 255);
                    ++ringIntact;
                }
            }
        }
        CHECK(erased == 9);
        CHECK(ringIntact == 16);
    }

    {
        canvasItem->newDocument(100, 100);
        canvasItem->setActiveColor(QColor(220, 220, 220, 255));
        canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
        canvasItem->startStroke(50.0, 50.0);
        canvasItem->setCanvasTransparent(true);
        canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
        canvasItem->setEraserSize(3);
        canvasItem->startStroke(50.0, 50.0);
        canvasItem->endStroke();

        int erased = 0;
        int ringIntact = 0;
        for (int y = 48; y <= 52; ++y) {
            for (int x = 48; x <= 52; ++x) {
                const QColor px = canvasItem->pixelColor(x, y);
                if (x >= 49 && x <= 51 && y >= 49 && y <= 51) {
                    CHECK(px.alpha() == 0);
                    ++erased;
                } else {
                    CHECK(px.alpha() == 255);
                    ++ringIntact;
                }
            }
        }
        CHECK(erased == 9);
        CHECK(ringIntact == 16);
    }

    {
        // Ponta circular na borracha discreta: N=4 apaga 12 pixeis (16 - 4 cantos)
        golden::Canvas cSq(20, 20, {30, 140, 220, 255});
        golden::Eraser erSq(4, {0, 0, 0, 0});
        erSq.setUseMyPaint(false);
        erSq.setPixelSquareTip(true);
        erSq.paintPoint(cSq, {10, 10});

        golden::Canvas cCi(20, 20, {30, 140, 220, 255});
        golden::Eraser erCi(4, {0, 0, 0, 0});
        erCi.setUseMyPaint(false);
        erCi.setPixelSquareTip(false);
        erCi.paintPoint(cCi, {10, 10});

        int erasedSq = 0;
        int erasedCi = 0;
        for (int y = 0; y < 20; ++y) {
            for (int x = 0; x < 20; ++x) {
                if (cSq.pixel(x, y).a == 0) ++erasedSq;
                if (cCi.pixel(x, y).a == 0) ++erasedCi;
            }
        }
        // Conta: N=4 quadrada = 4*4 = 16; N=4 circular = 16 - 4 = 12.
        CHECK(erasedSq == 16);
        CHECK(erasedCi == 12);
    }
}

// 4. Balde com tolerancia por canal e modo global nao contiguo
void testFloodFillToleranceAndGlobal() {
    {
        golden::Canvas canvas(20, 10, {100, 100, 100, 255});
        for (int y = 0; y < 10; ++y) {
            canvas.setPixel(8, y, {108, 100, 100, 255});   // |108 - 100| = 8 <= 10 (entra)
            canvas.setPixel(9, y, {90, 105, 100, 255});    // max(|90-100|, |105-100|) = 10 <= 10 (entra)
            canvas.setPixel(10, y, {111, 100, 100, 255});  // |111 - 100| = 11 > 10 (barreira!)
        }

        // fillColor (105,100,100,255) esta dentro da tolerancia 10 face a (100,100,100,255): testa ausencia de ciclo infinito
        const golden::Color fill{105, 100, 100, 255};
        const golden::Rect dirty = golden::floodFill(canvas, {2, 5}, fill, 10, true);

        // Colunas [0..9] * 10 linhas = 100 pixeis preenchidos; caixa delimitadora {0, 0, 10, 10}
        CHECK(dirty.x == 0);
        CHECK(dirty.y == 0);
        CHECK(dirty.width == 10);
        CHECK(dirty.height == 10);

        for (int y = 0; y < 10; ++y) {
            for (int x = 0; x <= 9; ++x) {
                CHECK(canvas.pixel(x, y) == fill);
            }
            CHECK((canvas.pixel(10, y) == golden::Color{111, 100, 100, 255}));
            for (int x = 11; x < 20; ++x) {
                CHECK((canvas.pixel(x, y) == golden::Color{100, 100, 100, 255}));
            }
        }
    }

    {
        golden::Canvas canvas(20, 20, {255, 255, 255, 255});
        const golden::Color islandA{50, 60, 70, 255};
        const golden::Color islandB{54, 58, 73, 255}; // diff max = 4 <= 5
        for (int y = 2; y <= 4; ++y) {
            for (int x = 2; x <= 4; ++x) {
                canvas.setPixel(x, y, islandA);
            }
        }
        for (int y = 15; y <= 16; ++y) {
            for (int x = 15; x <= 16; ++x) {
                canvas.setPixel(x, y, islandB);
            }
        }

        const golden::Color targetFill{220, 20, 60, 255};
        const golden::Rect dirty = golden::floodFill(canvas, {3, 3}, targetFill, 5, false);
        CHECK(!dirty.isEmpty());

        // Ilha A (3*3 = 9) + Ilha B (2*2 = 4) = 13 pixeis preenchidos globalmente
        int filledCount = 0;
        for (int y = 0; y < 20; ++y) {
            for (int x = 0; x < 20; ++x) {
                if (canvas.pixel(x, y) == targetFill) {
                    ++filledCount;
                }
            }
        }
        CHECK(filledCount == 13);
    }
}

// 5. Laco binario {0, 255} sem pixeis semitransparentes na origem
void testBinaryLassoNoGhostPixels(GoldenCanvasItem* canvasItem) {
    {
        const std::vector<golden::Point> poly = {{5, 5}, {37, 13}, {19, 41}};
        const golden::FreeformSelection sel = golden::rasterizeLassoMask(poly, 60, 60);
        CHECK(!sel.isEmpty());
        CHECK(sel.mask.size() == static_cast<size_t>(sel.bounds.width * sel.bounds.height));

        int zeros = 0;
        int fulls = 0;
        for (uint8_t v : sel.mask) {
            CHECK(v == 0 || v == 255);
            if (v == 0) ++zeros;
            if (v == 255) ++fulls;
        }
        CHECK(zeros > 0);
        CHECK(fulls > 0);
    }

    {
        canvasItem->newDocument(120, 100);
        canvasItem->setCanvasTransparent(true);
        // Apagar fundo branco da camada 0 para testar canal alfa puro {0, 255}
        canvasItem->setSelection(0, 0, 120, 100);
        canvasItem->deleteSelection();

        // Pintar bloco azul opaco [20..59]x[20..59]
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(40);
        canvasItem->setBrushOpacity(100);
        canvasItem->setActiveColor(QColor(0, 80, 200, 255));
        canvasItem->startStroke(40.0, 40.0);
        canvasItem->endStroke();

        // Selecionar triangulo diagonal com LassoTool e mover +45 px em X
        canvasItem->setCurrentTool(GoldenCanvasItem::LassoTool);
        canvasItem->startStroke(15.0, 20.0);
        canvasItem->continueStroke(58.0, 31.0);
        canvasItem->continueStroke(27.0, 58.0);
        canvasItem->endStroke();
        CHECK(canvasItem->hasSelection());

        canvasItem->moveSelection(45, 0);
        canvasItem->clearSelection();

        // Zero pixeis semitransparentes (1..254) em toda a tela apos mover laco diagonal
        for (int y = 0; y < 100; ++y) {
            for (int x = 0; x < 120; ++x) {
                const int a = canvasItem->pixelColor(x, y).alpha();
                CHECK(a == 0 || a == 255);
            }
        }
    }
}

// 6. Escala por Vizinho Mais Proximo (2x2 -> 6x6 em blocos exatos 3x3)
void testNearestNeighborScaling(GoldenCanvasItem* canvasItem) {
    const golden::Color c00{255, 0, 0, 255};
    const golden::Color c10{0, 255, 0, 255};
    const golden::Color c01{0, 0, 255, 255};
    const golden::Color c11{255, 255, 0, 255};

    {
        golden::Canvas sprite(2, 2);
        sprite.setPixel(0, 0, c00);
        sprite.setPixel(1, 0, c10);
        sprite.setPixel(0, 1, c01);
        sprite.setPixel(1, 1, c11);

        CHECK(sprite.resample(6, 6, true));
        CHECK(sprite.width() == 6);
        CHECK(sprite.height() == 6);

        // Fator 3x: cada quadrante [0..2] ou [3..5] contem 3*3 = 9 copias exatas da cor original
        for (int y = 0; y < 6; ++y) {
            for (int x = 0; x < 6; ++x) {
                const golden::Color expected = (y < 3) ? ((x < 3) ? c00 : c10) : ((x < 3) ? c01 : c11);
                CHECK(sprite.pixel(x, y) == expected);
            }
        }
    }

    {
        canvasItem->newDocument(2, 2);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setBrushOpacity(100);

        canvasItem->setActiveColor(QColor(255, 0, 0, 255));
        canvasItem->startStroke(0.0, 0.0);
        canvasItem->endStroke();

        canvasItem->setActiveColor(QColor(0, 255, 0, 255));
        canvasItem->startStroke(1.0, 0.0);
        canvasItem->endStroke();

        canvasItem->setActiveColor(QColor(0, 0, 255, 255));
        canvasItem->startStroke(0.0, 1.0);
        canvasItem->endStroke();

        canvasItem->setActiveColor(QColor(255, 255, 0, 255));
        canvasItem->startStroke(1.0, 1.0);
        canvasItem->endStroke();

        canvasItem->setResampleNearestNeighbor(true);
        CHECK(canvasItem->resampleNearestNeighbor());
        CHECK(canvasItem->resizeOrResampleCanvas(6, 6, true));
        CHECK(canvasItem->canvasWidth() == 6);
        CHECK(canvasItem->canvasHeight() == 6);

        for (int y = 0; y < 6; ++y) {
            for (int x = 0; x < 6; ++x) {
                const QColor expected = (y < 3)
                    ? ((x < 3) ? QColor(255, 0, 0, 255) : QColor(0, 255, 0, 255))
                    : ((x < 3) ? QColor(0, 0, 255, 255) : QColor(255, 255, 0, 255));
                CHECK(canvasItem->pixelColor(x, y) == expected);
            }
        }
        canvasItem->setResampleNearestNeighbor(false);
    }
}

// 7. Formas 2D Pixel-Perfect (Line, Rectangle e Ellipse sem antialiasing e simetrica nos 4 quadrantes)
void testPixelPerfectShapes() {
    const golden::Color white{255, 255, 255, 255};
    const golden::Color strokeCol{200, 10, 90, 255};
    const golden::Color fillCol{20, 180, 60, 255};

    // 7a. Linha de Bresenham: dx = 35 - 10 = 25 >= dy = 21 - 10 = 11 -> exatamente 25 + 1 = 26 pixeis
    {
        golden::Canvas c(60, 40, white);
        golden::ShapeParams p;
        p.type = golden::ShapeType::Line;
        p.useExplicitPoints = true;
        p.p0 = {10.0f, 10.0f};
        p.p1 = {35.0f, 21.0f};
        p.hasStroke = true;
        p.strokeColor = strokeCol;
        p.strokeOpacity = 1.0f;
        p.strokeWidth = 1.0f;
        p.pixelPerfect = true;
        golden::stampShape(c, p);

        int countStroke = 0;
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 60; ++x) {
                const golden::Color px = c.pixel(x, y);
                CHECK(px == white || px == strokeCol);
                if (px == strokeCol) ++countStroke;
            }
        }
        CHECK(countStroke == 26);
    }

    // 7b. Retangulo 8x6: total = 48 pixeis, interior 6*4 = 24 preenchimento, contorno 48 - 24 = 24
    {
        golden::Canvas c(40, 40, white);
        golden::ShapeParams p;
        p.type = golden::ShapeType::Rectangle;
        p.x = 10.0f;
        p.y = 12.0f;
        p.width = 8.0f;
        p.height = 6.0f;
        p.hasStroke = true;
        p.strokeColor = strokeCol;
        p.strokeOpacity = 1.0f;
        p.strokeWidth = 1.0f;
        p.hasFill = true;
        p.fillColor = fillCol;
        p.fillOpacity = 1.0f;
        p.pixelPerfect = true;
        golden::stampShape(c, p);

        int countStroke = 0;
        int countFill = 0;
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 40; ++x) {
                const golden::Color px = c.pixel(x, y);
                CHECK(px == white || px == strokeCol || px == fillCol);
                if (px == strokeCol) ++countStroke;
                if (px == fillCol) ++countFill;
            }
        }
        CHECK(countStroke == 24);
        CHECK(countFill == 24);
    }

    // 7c. Elipse inteira por ponto medio inscrita em [20..40]x[20..34] (largura 21, altura 15, centro (30, 27))
    {
        golden::Canvas c(64, 56, white);
        golden::ShapeParams p;
        p.type = golden::ShapeType::Ellipse;
        p.x = 20.0f;
        p.y = 20.0f;
        p.width = 21.0f;
        p.height = 15.0f;
        p.hasStroke = true;
        p.strokeColor = strokeCol;
        p.strokeOpacity = 1.0f;
        p.strokeWidth = 1.0f;
        p.hasFill = true;
        p.fillColor = fillCol;
        p.fillOpacity = 1.0f;
        p.pixelPerfect = true;
        golden::stampShape(c, p);

        int countStroke = 0;
        int countFill = 0;
        for (int y = 0; y < 56; ++y) {
            for (int x = 0; x < 64; ++x) {
                const golden::Color px = c.pixel(x, y);
                CHECK(px == white || px == strokeCol || px == fillCol);
                if (px == strokeCol) ++countStroke;
                if (px == fillCol) ++countFill;
            }
        }
        CHECK(countStroke > 0);
        CHECK(countFill > 0);

        // Simetria exata nos 4 quadrantes em torno de (cx = 30, cy = 27)
        for (int dy = 0; dy <= 7; ++dy) {
            for (int dx = 0; dx <= 10; ++dx) {
                const golden::Color q00 = c.pixel(30 - dx, 27 - dy);
                const golden::Color q10 = c.pixel(30 + dx, 27 - dy);
                const golden::Color q01 = c.pixel(30 - dx, 27 + dy);
                const golden::Color q11 = c.pixel(30 + dx, 27 + dy);
                CHECK(q00 == q10);
                CHECK(q00 == q01);
                CHECK(q00 == q11);
            }
        }
    }

    // 7d. Espessura inteira sw = 1, 4, 10 em Line, Rectangle e Ellipse sem antialiasing
    {
        const int widths[] = {1, 4, 10};
        int prevLineCov = 0;
        int prevRectCov = 0;
        int prevEllipseCov = 0;
        for (int sw : widths) {
            golden::Canvas cLine(80, 60, white);
            golden::ShapeParams pL;
            pL.type = golden::ShapeType::Line;
            pL.useExplicitPoints = true;
            pL.p0 = {15.0f, 30.0f};
            pL.p1 = {60.0f, 30.0f};
            pL.hasStroke = true;
            pL.strokeColor = strokeCol;
            pL.strokeWidth = static_cast<float>(sw);
            pL.pixelPerfect = true;
            golden::stampShape(cLine, pL);

            int covL = 0;
            for (int y = 0; y < 60; ++y) {
                for (int x = 0; x < 80; ++x) {
                    const auto px = cLine.pixel(x, y);
                    CHECK(px == white || px == strokeCol);
                    if (px == strokeCol) ++covL;
                }
            }
            CHECK(covL > prevLineCov);
            prevLineCov = covL;

            golden::Canvas cRect(80, 60, white);
            golden::ShapeParams pR;
            pR.type = golden::ShapeType::Rectangle;
            pR.x = 15.0f;
            pR.y = 10.0f;
            pR.width = 40.0f;
            pR.height = 30.0f;
            pR.hasStroke = true;
            pR.strokeColor = strokeCol;
            pR.strokeWidth = static_cast<float>(sw);
            pR.hasFill = true;
            pR.fillColor = fillCol;
            pR.pixelPerfect = true;
            golden::stampShape(cRect, pR);

            int covR = 0;
            int fillR = 0;
            for (int y = 0; y < 60; ++y) {
                for (int x = 0; x < 80; ++x) {
                    const auto px = cRect.pixel(x, y);
                    CHECK(px == white || px == strokeCol || px == fillCol);
                    if (px == strokeCol) ++covR;
                    if (px == fillCol) ++fillR;
                }
            }
            const int outPad = sw / 2;
            const int inPad = sw - outPad;
            const int expectedOuter = (40 + 2 * outPad) * (30 + 2 * outPad);
            const int expectedFill = (40 - 2 * inPad) * (30 - 2 * inPad);
            const int expectedStroke = expectedOuter - expectedFill;
            CHECK(fillR == expectedFill);
            CHECK(covR == expectedStroke);
            CHECK(covR > prevRectCov);
            prevRectCov = covR;

            golden::Canvas cEl(80, 70, white);
            golden::ShapeParams pE;
            pE.type = golden::ShapeType::Ellipse;
            pE.x = 15.0f;
            pE.y = 15.0f;
            pE.width = 41.0f;
            pE.height = 31.0f;
            pE.hasStroke = true;
            pE.strokeColor = strokeCol;
            pE.strokeWidth = static_cast<float>(sw);
            pE.pixelPerfect = true;
            golden::stampShape(cEl, pE);

            int covE = 0;
            for (int y = 0; y < 70; ++y) {
                for (int x = 0; x < 80; ++x) {
                    const auto px = cEl.pixel(x, y);
                    CHECK(px == white || px == strokeCol);
                    if (px == strokeCol) ++covE;
                }
            }
            CHECK(covE > prevEllipseCov);
            prevEllipseCov = covE;

            // Simetria de 4 quadrantes na elipse com espessura sw em torno de (cx = 35, cy = 30)
            for (int dy = 0; dy <= 25; ++dy) {
                for (int dx = 0; dx <= 28; ++dx) {
                    const auto q00 = cEl.pixel(35 - dx, 30 - dy);
                    const auto q10 = cEl.pixel(35 + dx, 30 - dy);
                    const auto q01 = cEl.pixel(35 - dx, 30 + dy);
                    const auto q11 = cEl.pixel(35 + dx, 30 + dy);
                    CHECK(q00 == q10);
                    CHECK(q00 == q01);
                    CHECK(q00 == q11);
                }
            }
        }
    }
}

// 8. Fluxo de trabalho UI real (QTest em Main.qml: Shift+Clique, Alt+Clique, Botao Direito e Atalhos)
void testRealQmlAsepriteWorkflow(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    window->show();
    QCoreApplication::processEvents();

    auto* mouseArea = findVisualItem(window->contentItem(), QStringLiteral("canvasMouseArea"));
    CHECK(mouseArea != nullptr);

    // Controlos de painel adicionados na Etapa 3
    CHECK(window->findChild<QQuickItem*>("cbPixelPerfect") != nullptr);
    CHECK(window->findChild<QQuickItem*>("sliderFillTolerance") != nullptr);
    CHECK(window->findChild<QQuickItem*>("cbFillContiguous") != nullptr);
    CHECK(window->findChild<QQuickItem*>("cbShapePixelPerfect") != nullptr);
    CHECK(window->findChild<QQuickItem*>("cbNearestNeighbor") != nullptr);

    canvasItem->newDocument(200, 150);
    canvasItem->setZoom(1.0);
    canvasItem->setPanX(20.0);
    canvasItem->setPanY(20.0);
    QCoreApplication::processEvents();

    auto scenePt = [&](int cx, int cy) {
        return canvasItem->mapToScene(QPointF(cx, cy)).toPoint();
    };

    // 8a. Atalhos rapidos B, E, G, I, M, Q, [ e ]
    canvasItem->setCurrentTool(GoldenCanvasItem::BrushTool);
    QTest::keyClick(window, Qt::Key_B);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::PixelPenTool);

    canvasItem->setBrushSize(5);
    QTest::keyClick(window, Qt::Key_BracketLeft);
    QCoreApplication::processEvents();
    // 5 - 1 = 4
    CHECK(canvasItem->brushSize() == 4);

    QTest::keyClick(window, Qt::Key_BracketRight);
    QTest::keyClick(window, Qt::Key_BracketRight);
    QCoreApplication::processEvents();
    // 4 + 2 = 6
    CHECK(canvasItem->brushSize() == 6);

    QTest::keyClick(window, Qt::Key_E);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EraserTool);

    QTest::keyClick(window, Qt::Key_G);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::FloodFillTool);

    QTest::keyClick(window, Qt::Key_I);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EyeDropperTool);

    QTest::keyClick(window, Qt::Key_V);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);

    QTest::keyClick(window, Qt::Key_Q);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::LassoTool);

    // Confirmar bloqueio de atalhos quando textBoxActive esta ativo
    canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
    CHECK(canvasItem->beginTextBox(30, 30));
    CHECK(canvasItem->textBoxActive());
    QTest::keyClick(window, Qt::Key_B);
    QTest::keyClick(window, Qt::Key_E);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);
    canvasItem->cancelTextBox();
    CHECK(!canvasItem->textBoxActive());

    // 8b. Shift+Clique Esquerdo: linha reta desde o ultimo ponto + undo unico da linha
    canvasItem->newDocument(200, 150);
    canvasItem->setZoom(1.0);
    canvasItem->setPanX(20.0);
    canvasItem->setPanY(20.0);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setBrushOpacity(100);
    canvasItem->setActiveColor(QColor(220, 30, 40, 255));
    QCoreApplication::processEvents();

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, scenePt(20, 30));
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(20, 30) == QColor(220, 30, 40, 255));

    QTest::mouseClick(window, Qt::LeftButton, Qt::ShiftModifier, scenePt(50, 30));
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(35, 30) == QColor(220, 30, 40, 255));
    CHECK(canvasItem->pixelColor(50, 30) == QColor(220, 30, 40, 255));

    // Um unico undo remove apenas o segmento Shift+Clique mantendo o primeiro ponto (20,30)
    canvasItem->undo();
    CHECK(canvasItem->pixelColor(20, 30) == QColor(220, 30, 40, 255));
    CHECK(canvasItem->pixelColor(35, 30) == QColor(255, 255, 255, 255));
    canvasItem->redo();
    CHECK(canvasItem->pixelColor(35, 30) == QColor(220, 30, 40, 255));

    // 8c. Alt+Clique Esquerdo: recolhe cor sem mudar currentTool (continua PixelPenTool)
    canvasItem->setActiveColor(QColor(10, 200, 80, 255));
    QTest::mouseClick(window, Qt::LeftButton, Qt::AltModifier, scenePt(35, 30));
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::PixelPenTool);
    CHECK(canvasItem->activeColor() == QColor(220, 30, 40, 255));

    // 8d. Clique e arrasto com Botao Direito: borracha rapida direta + undo
    const QPoint r0 = scenePt(30, 30);
    const QPoint r1 = scenePt(40, 30);
    QTest::mousePress(window, Qt::RightButton, Qt::NoModifier, r0);
    QTest::mouseMove(window, r1);
    QTest::mouseRelease(window, Qt::RightButton, Qt::NoModifier, r1);
    QCoreApplication::processEvents();

    CHECK(canvasItem->pixelColor(35, 30) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::PixelPenTool);

    canvasItem->undo();
    CHECK(canvasItem->pixelColor(35, 30) == QColor(220, 30, 40, 255));

    // 8e. Shift + Clique Direito: apaga em linha reta desde o ultimo ponto num unico passo de Undo
    canvasItem->setEraserSize(1);
    QTest::mouseClick(window, Qt::RightButton, Qt::NoModifier, scenePt(22, 30));
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(22, 30) == QColor(255, 255, 255, 255));

    QTest::mouseClick(window, Qt::RightButton, Qt::ShiftModifier, scenePt(48, 30));
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(35, 30) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(48, 30) == QColor(255, 255, 255, 255));

    // Um unico undo restaura a linha reta apagada mantendo (22, 30) apagado pelo clique anterior
    canvasItem->undo();
    CHECK(canvasItem->pixelColor(22, 30) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(35, 30) == QColor(220, 30, 40, 255));

    // 8f. Botoes de ponta Quadrada / Circular e GoldenViewportOverlay (grelha 4x vs 12x e pre-visualizacao Shift)
    window->setProperty("activeTab", 0);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    QCoreApplication::processEvents();

    auto* btnTipSquare = window->findChild<QQuickItem*>("btnTipSquare");
    auto* btnTipCircle = window->findChild<QQuickItem*>("btnTipCircle");
    CHECK(btnTipSquare != nullptr && btnTipSquare->isVisible());
    CHECK(btnTipCircle != nullptr && btnTipCircle->isVisible());

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier,
                      btnTipCircle->mapToScene(QPointF(btnTipCircle->width() / 2, btnTipCircle->height() / 2)).toPoint());
    QCoreApplication::processEvents();
    CHECK(!canvasItem->pixelSquareTip());

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier,
                      btnTipSquare->mapToScene(QPointF(btnTipSquare->width() / 2, btnTipSquare->height() / 2)).toPoint());
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelSquareTip());

    auto* overlay = window->findChild<GoldenViewportOverlay*>("viewportOverlay");
    CHECK(overlay != nullptr);

    canvasItem->newDocument(16, 16);
    canvasItem->setPanX(0.0);
    canvasItem->setPanY(0.0);
    canvasItem->clearHoverPixel();
    canvasItem->setShiftPressed(false);

    // Renderizar overlay a 4x: sem grelha de pixeis (imagem 100% transparente)
    canvasItem->setZoom(4.0);
    {
        QImage ov4(64, 64, QImage::Format_ARGB32);
        ov4.fill(Qt::transparent);
        QPainter p4(&ov4);
        overlay->paint(&p4);
        p4.end();
        CHECK(qAlpha(ov4.pixel(16, 8)) == 0);
    }

    // Renderizar overlay a 12x: grelha nitida de 1 px em x=12, y=6, e interior x=6 transparente
    canvasItem->setZoom(12.0);
    {
        QImage ov12(96, 96, QImage::Format_ARGB32);
        ov12.fill(Qt::transparent);
        QPainter p12(&ov12);
        overlay->paint(&p12);
        p12.end();
        CHECK(qAlpha(ov12.pixel(12, 6)) > 0);
        CHECK(qAlpha(ov12.pixel(6, 6)) == 0);
    }

    // Pre-visualizacao ao vivo com Shift entre lastPaintedPoint (1, 2) e hover (5, 2)
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setActiveColor(QColor(255, 0, 0, 255));
    canvasItem->startStroke(1.0, 2.0);
    canvasItem->endStroke();
    canvasItem->updateHoverPixel(5.0, 2.0);
    canvasItem->setShiftPressed(true);
    {
        QImage ovShift(96, 96, QImage::Format_ARGB32);
        ovShift.fill(Qt::transparent);
        QPainter pS(&ovShift);
        overlay->paint(&pS);
        pS.end();
        // Conta: Pixel (3, 2) a zoom 12x ocupa [36..47]x[24..35], centro em (42, 30) tem pre-visualizacao vermelha translucida.
        const QRgb midPreview = ovShift.pixel(42, 30);
        CHECK(qAlpha(midPreview) > 0);
        CHECK(qRed(midPreview) > 200);
    }
    canvasItem->setShiftPressed(false);
    canvasItem->clearHoverPixel();
}

// 9. Verificacao do Marco M4 (LICENSE MIT, THIRD_PARTY, manifestos de empacotamento e CI de release)
void testM4PackagingArtifacts() {
    const QString root = QStringLiteral(REPO_SOURCE_DIR);

    auto readUtf8 = [&](const QString& relPath) -> QString {
        QFile f(root + QLatin1Char('/') + relPath);
        CHECK(f.exists());
        CHECK(f.open(QIODevice::ReadOnly | QIODevice::Text));
        return QString::fromUtf8(f.readAll());
    };

    const QString licenseText = readUtf8(QStringLiteral("LICENSE"));
    CHECK(licenseText.contains(QStringLiteral("MIT License")));
    CHECK(licenseText.contains(QStringLiteral("Permission is hereby granted, free of charge")));

    const QString thirdParty = readUtf8(QStringLiteral("THIRD_PARTY"));
    CHECK(!thirdParty.trimmed().isEmpty());

    const QString svgIcon = readUtf8(QStringLiteral("tools/packaging/linux/io.github.golden_paint.GoldenPaint.svg"));
    CHECK(svgIcon.contains(QStringLiteral("<svg")));

    const QString desktopEntry = readUtf8(QStringLiteral("tools/packaging/linux/io.github.golden_paint.GoldenPaint.desktop"));
    CHECK(desktopEntry.contains(QStringLiteral("[Desktop Entry]")));
    CHECK(desktopEntry.contains(QStringLiteral("Exec=golden_paint")));
    CHECK(desktopEntry.contains(QStringLiteral("Categories=Graphics;2DGraphics;RasterGraphics;")));

    const QString metainfo = readUtf8(QStringLiteral("tools/packaging/linux/io.github.golden_paint.GoldenPaint.metainfo.xml"));
    CHECK(metainfo.contains(QStringLiteral("<project_license>MIT</project_license>")));
    CHECK(metainfo.contains(QStringLiteral("version=\"1.0.0\"")));

    const QString flatpakManifest = readUtf8(QStringLiteral("tools/packaging/flatpak/io.github.golden_paint.GoldenPaint.yml"));
    CHECK(flatpakManifest.contains(QStringLiteral("org.kde.Platform")));
    CHECK(flatpakManifest.contains(QStringLiteral("golden_paint")));

    const QString releaseWorkflow = readUtf8(QStringLiteral(".github/workflows/release.yml"));
    CHECK(releaseWorkflow.contains(QStringLiteral("flatpak")));
    CHECK(releaseWorkflow.contains(QStringLiteral("windows-installer")));
    CHECK(releaseWorkflow.contains(QStringLiteral("windeployqt")));
    CHECK(releaseWorkflow.contains(QStringLiteral("cpack")));
}

} // namespace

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

    testPixelPerfectLCornerAndTips();
    testSimpleInkNoDoubleOverlap();
    testDiscreteEraserGrid(canvasItem);
    testFloodFillToleranceAndGlobal();
    testBinaryLassoNoGhostPixels(canvasItem);
    testNearestNeighborScaling(canvasItem);
    testPixelPerfectShapes();
    testRealQmlAsepriteWorkflow(window, canvasItem);
    testM4PackagingArtifacts();

    std::cout << "test_aseprite_parity: todas as 9 baterias de paridade Aseprite e M4 aprovadas\n";
    return 0;
}
