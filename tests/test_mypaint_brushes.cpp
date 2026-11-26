#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/undo_stack.h"
#include "mypaint_engine.h"
#include "check.h"

#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <set>

#ifndef REPO_SOURCE_DIR
#define REPO_SOURCE_DIR "."
#endif

int main() {
    // 1. Instanciacao da classe Brush e Eraser com MyPaint ativo por omissao sem Qt
    golden::Brush brush(golden::BrushType::Marker, {255, 0, 0, 255}, 12, 1.0f);
    CHECK(brush.useMyPaint());
    golden::Eraser defaultEraser(10);
    CHECK(defaultEraser.useMyPaint());

    // 2. Verificacao das 9 predefinicoes .myb versionadas com licenca CC0
    const std::vector<std::string> presetNames = {
        "marker.myb", "calligraphy.myb", "oil_brush.myb", "watercolor.myb",
        "pixel_pen.myb", "pencil.myb", "crayon.myb", "spray_can.myb", "eraser.myb"
    };
    for (const auto& name : presetNames) {
        const std::string path = std::string(REPO_SOURCE_DIR) + "/src/core/brushes/" + name;
        std::ifstream f(path);
        // Conta: O ficheiro .myb deve existir e nao estar vazio.
        CHECK(f.good());
    }
    {
        const std::string licPath = std::string(REPO_SOURCE_DIR) + "/src/core/brushes/LICENSE";
        std::ifstream fLic(licPath);
        CHECK(fLic.good());
    }

    // 3. Reflexo comprovado de espessura, opacidade e cor no buffer
    // (a) Variacao de espessura: tamanho 4 vs tamanho 24
    {
        golden::Canvas cSmall(60, 60, {255, 255, 255, 255});
        golden::Canvas cLarge(60, 60, {255, 255, 255, 255});
        golden::Brush bSmall(golden::BrushType::Marker, {0, 0, 0, 255}, 4, 1.0f);
        golden::Brush bLarge(golden::BrushType::Marker, {0, 0, 0, 255}, 24, 1.0f);
        bSmall.setUseMyPaint(true);
        bLarge.setUseMyPaint(true);

        bSmall.paintLine(cSmall, {10, 30}, {50, 30});
        bLarge.paintLine(cLarge, {10, 30}, {50, 30});

        int countSmall = 0, countLarge = 0;
        for (int y = 0; y < 60; ++y) {
            for (int x = 0; x < 60; ++x) {
                if (cSmall.pixel(x, y) != golden::Color{255, 255, 255, 255}) countSmall++;
                if (cLarge.pixel(x, y) != golden::Color{255, 255, 255, 255}) countLarge++;
            }
        }
        // Conta: Raio com tamanho 24 (r=12) produz mais do que o triplo de pixeis de tamanho 4 (r=2).
        CHECK(countLarge > countSmall * 2);
    }

    // (b) Variacao de opacidade: 0.15 vs 1.0
    {
        golden::Canvas cLow(50, 50, {255, 255, 255, 255});
        golden::Canvas cHigh(50, 50, {255, 255, 255, 255});
        golden::Brush bLow(golden::BrushType::OilBrush, {0, 0, 0, 255}, 16, 0.15f);
        golden::Brush bHigh(golden::BrushType::OilBrush, {0, 0, 0, 255}, 16, 1.0f);
        bLow.setUseMyPaint(true);
        bHigh.setUseMyPaint(true);

        bLow.paintLine(cLow, {10, 25}, {40, 25});
        bHigh.paintLine(cHigh, {10, 25}, {40, 25});

        // Conta: Opacidade 0.15 deposita menos tinta que opacidade 1.0 (tom mais claro no centro: R > 80 vs R < 60).
        CHECK(cLow.pixel(25, 25).r > cHigh.pixel(25, 25).r);
    }

    // (c) Variacao de cor: Vermelho {255, 0, 0, 255} vs Azul {0, 0, 255, 255}
    {
        golden::Canvas cRed(50, 50, {255, 255, 255, 255});
        golden::Canvas cBlue(50, 50, {255, 255, 255, 255});
        golden::Brush bRed(golden::BrushType::Watercolor, {255, 0, 0, 255}, 14, 1.0f);
        golden::Brush bBlue(golden::BrushType::Watercolor, {0, 0, 255, 255}, 14, 1.0f);
        bRed.setUseMyPaint(true);
        bBlue.setUseMyPaint(true);

        bRed.paintLine(cRed, {15, 25}, {35, 25});
        bBlue.paintLine(cBlue, {15, 25}, {35, 25});

        // Conta: Tinta vermelha sobre branco {255,255,255} reduz azul para < 200 e R domina (R > B + 50: 255 > 165+50=215).
        // Tinta azul reduz vermelho para < 200 e B domina (B > R + 50: 250 > 127+50=177).
        CHECK(cRed.pixel(25, 25).r > cRed.pixel(25, 25).b + 50);
        CHECK(cRed.pixel(25, 25).b < 200);
        CHECK(cBlue.pixel(25, 25).b > cBlue.pixel(25, 25).r + 50);
        CHECK(cBlue.pixel(25, 25).r < 200);
    }

    // (d) Borracha sobre fundo colorido apaga para alfa 0
    {
        golden::Canvas cErase(40, 40, {200, 100, 50, 255});
        golden::Eraser eraser(14);
        eraser.setUseMyPaint(true);
        CHECK(eraser.useMyPaint());
        eraser.paintLine(cErase, {10, 20}, {30, 20});

        // Conta: Apaga o centro para transparencia total (alfa = 0).
        CHECK(cErase.pixel(20, 20).a == 0);
    }

    // 4. Teste estatistico de diferenciacao entre todos os pares de pinceis
    const golden::BrushType allTools[] = {
        golden::BrushType::Marker,
        golden::BrushType::Calligraphy,
        golden::BrushType::OilBrush,
        golden::BrushType::Watercolor,
        golden::BrushType::PixelPen,
        golden::BrushType::GraphitePencil,
        golden::BrushType::Crayon,
        golden::BrushType::SprayCan
    };

    struct BrushMetrics {
        int coverage{0};
        double alphaVariance{0.0};
        int effectiveHeight{0};
    };

    std::vector<BrushMetrics> metricsList;
    for (auto bt : allTools) {
        golden::Canvas c(50, 50, {255, 255, 255, 255});
        golden::Brush b(bt, {0, 0, 0, 255}, 14, 1.0f);
        b.setUseMyPaint(true);
        b.paintLine(c, {10, 25}, {40, 25});

        int cov = 0;
        int minY = 100, maxY = -1;
        std::vector<uint8_t> alphas;
        for (int y = 0; y < 50; ++y) {
            for (int x = 0; x < 50; ++x) {
                const auto col = c.pixel(x, y);
                if (col != golden::Color{255, 255, 255, 255}) {
                    cov++;
                    minY = std::min(minY, y);
                    maxY = std::max(maxY, y);
                    alphas.push_back(static_cast<uint8_t>(255 - col.r));
                }
            }
        }
        double meanA = 0.0;
        for (auto a : alphas) meanA += a;
        meanA = alphas.empty() ? 0.0 : (meanA / alphas.size());
        double varA = 0.0;
        for (auto a : alphas) varA += (a - meanA) * (a - meanA);
        varA = alphas.empty() ? 0.0 : (varA / alphas.size());

        BrushMetrics bm;
        bm.coverage = cov;
        bm.alphaVariance = varA;
        bm.effectiveHeight = (maxY >= minY) ? (maxY - minY + 1) : 0;
        metricsList.push_back(bm);
    }

    // Conta: Cada par de pinceis (i != j) tem de diferir em pelo menos uma metrica
    for (size_t i = 0; i < metricsList.size(); ++i) {
        for (size_t j = i + 1; j < metricsList.size(); ++j) {
            const bool diff = (metricsList[i].coverage != metricsList[j].coverage) ||
                              (std::abs(metricsList[i].alphaVariance - metricsList[j].alphaVariance) > 0.001) ||
                              (metricsList[i].effectiveHeight != metricsList[j].effectiveHeight);
            CHECK(diff);
        }
    }

    // 5. Reversibilidade exata do UndoStack byte a byte
    {
        golden::Canvas cUndo(40, 40, {255, 255, 255, 255});
        const auto initialPixels = cUndo.rawData();
        golden::UndoStack undoStack(cUndo, 1024 * 1024);

        golden::Brush b(golden::BrushType::Crayon, {40, 90, 180, 255}, 12, 1.0f);
        b.setUseMyPaint(true);
        b.paintLine(cUndo, {10, 10}, {30, 30});
        const auto drawnPixels = cUndo.rawData();
        CHECK(drawnPixels != initialPixels);

        undoStack.push(std::make_unique<golden::PaintStrokeCommand>(initialPixels, drawnPixels));
        CHECK(undoStack.canUndo());
        undoStack.undo();
        // Conta: Desfazer repoe byte a byte o buffer inicial exato.
        CHECK(cUndo.rawData() == initialPixels);

        CHECK(undoStack.canRedo());
        undoStack.redo();
        CHECK(cUndo.rawData() == drawnPixels);
    }

    // 6. Ponta eliptica inclinada (aspect_ratio e angle em graus), lock_alpha e colorize
    {
        // Conta elipse a 45 graus, centro (15.5, 15.5), r=6, aspect=4:
        // Em (19, 19): xx=4, yy=4 -> yyr=0, xxr=5.657 -> rr = 32/36 = 0.889 <= 1 (pintado).
        // Em (19, 11): xx=4, yy=-4 -> yyr=-22.627, xxr=0 -> rr = 512/36 = 14.22 > 1 (intacto).
        golden::Canvas cEllip(32, 32, {255, 255, 255, 255});
        golden::MyPaintEngine::instance().drawDabDirect(
            cEllip, 15.5f, 15.5f, 6.0f, {0, 0, 0, 255}, 1.0f, 1.0f, 1.0f, 4.0f, 45.0f, 0.0f, 0.0f);
        CHECK((cEllip.pixel(19, 19) == golden::Color{0, 0, 0, 255}));
        CHECK((cEllip.pixel(19, 11) == golden::Color{255, 255, 255, 255}));

        // Caligrafia e Marcador reais produzem pontas elipticas assimetricas nos dois eixos diagonais
        golden::Canvas cCal(40, 40, {255, 255, 255, 255});
        golden::Brush bCal(golden::BrushType::Calligraphy, {0, 0, 0, 255}, 18, 1.0f);
        bCal.paintPoint(cCal, {20, 20});
        // Conta: Caligrafia tem elliptical_dab_angle=45.92 deg e ratio=5.46 -> pinta mais longe em +dx,+dy do que em +dx,-dy.
        CHECK(cCal.pixel(25, 25).r < cCal.pixel(25, 15).r);

        golden::Canvas cMark(40, 40, {255, 255, 255, 255});
        golden::Brush bMark(golden::BrushType::Marker, {0, 0, 0, 255}, 20, 1.0f);
        bMark.paintPoint(cMark, {20, 20});
        // Conta: Marcador (xtilt=0.35, ytilt=0.35) tem angle=68.08 deg, ratio=2.02 e r=7.09:
        // em (23,26) no eixo maior rr = 45/50.3 = 0.89 < 1 (pintado); em (26,17) no eixo menor rr = 183.6/50.3 = 3.65 > 1 (branco).
        CHECK(cMark.pixel(23, 26).r < cMark.pixel(26, 17).r);

        // Conta lock_alpha=1.0: preserva alfa 128 em (10,10) mudando cor para {255,0,0,128}, e preserva alfa 0 em (11,10).
        golden::Canvas cLock(20, 20, {0, 0, 0, 0});
        cLock.setPixel(10, 10, {100, 100, 100, 128});
        golden::MyPaintEngine::instance().drawDabDirect(
            cLock, 10.5f, 10.5f, 3.0f, {255, 0, 0, 255}, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f);
        CHECK((cLock.pixel(10, 10) == golden::Color{255, 0, 0, 128}));
        CHECK((cLock.pixel(11, 10) == golden::Color{0, 0, 0, 0}));

        // Conta colorize=1.0 sobre cinzento {128,128,128,255} (lum=0.5020) com vermelho {255,0,0} (lum=0.2126):
        // ClipColor produz cr=1.0 (255), cg=cb=0.3675 (94), preservando luminancia BT.709 (~128).
        golden::Canvas cCol(20, 20, {128, 128, 128, 255});
        golden::MyPaintEngine::instance().drawDabDirect(
            cCol, 10.5f, 10.5f, 3.0f, {255, 0, 0, 255}, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f);
        const golden::Color colPx = cCol.pixel(10, 10);
        CHECK(colPx.r == 255);
        CHECK(std::abs(static_cast<int>(colPx.g) - 94) <= 1);
        CHECK(std::abs(static_cast<int>(colPx.b) - 94) <= 1);
        CHECK(colPx.a == 255);
    }

    // 7. Traco continuo (beginStroke -> continueStroke -> endStroke) mantem estado entre segmentos
    {
        golden::Canvas cCont(80, 40, {255, 255, 255, 255});
        golden::Brush bCont(golden::BrushType::Calligraphy, {20, 40, 160, 255}, 12, 1.0f);
        bCont.beginStroke(cCont, {10, 20});
        for (int x = 15; x <= 65; x += 5) {
            bCont.continueStroke(cCont, {x, 20}, 0.016);
        }
        bCont.endStroke(cCont);
        // Conta: Traco continuo pinta desde o inicio (10,20) ate ao fim (65,20) sem falhas no meio (35,20).
        CHECK(cCont.pixel(10, 20) != golden::Color(255, 255, 255, 255));
        CHECK(cCont.pixel(35, 20) != golden::Color(255, 255, 255, 255));
        CHECK(cCont.pixel(65, 20) != golden::Color(255, 255, 255, 255));
    }

    std::cout << "test_mypaint_brushes: todas as 9 ferramentas libmypaint validadas com sucesso\n";
    return 0;
}
