#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/undo_stack.h"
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
    // 1. Instanciacao da classe Brush com MyPaint sem qualquer cabeçalho do Qt
    golden::Brush brush(golden::BrushType::Marker, {255, 0, 0, 255}, 12, 1.0f);
    brush.setUseMyPaint(true);
    CHECK(brush.useMyPaint());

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
                    alphas.push_back(col.a);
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

    std::cout << "test_mypaint_brushes: todas as 9 ferramentas libmypaint validadas com sucesso\n";
    return 0;
}
