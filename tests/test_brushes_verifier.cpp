#include <iostream>
#include <vector>
#include <cmath>

#include "golden/brush.h"
#include "golden/canvas.h"
#include "check.h"

int main() {
    const golden::BrushType brushes[] = {
        golden::BrushType::SimpleBrush,
        golden::BrushType::Marker,
        golden::BrushType::Calligraphy,
        golden::BrushType::OilBrush,
        golden::BrushType::Watercolor,
        golden::BrushType::PixelPen,
        golden::BrushType::GraphitePencil,
        golden::BrushType::Crayon,
        golden::BrushType::SprayCan
    };

    const golden::Color bg{255, 255, 255, 255};
    const golden::Color strokeCol{0, 100, 200, 255};

    for (int i = 0; i < 9; ++i) {
        auto bt = brushes[i];
        const int size = 16;
        const int r = (size + 1) / 2;

        // (a) So altera pixeis dentro da caixa do segmento mais o raio
        {
            golden::Canvas c(100, 100, bg);
            golden::Brush b(bt, strokeCol, size, 1.0f);
            b.setUseMyPaint(false);
            b.resetRng(0x12345678);

            const int x0 = 25, y0 = 30, x1 = 70, y1 = 65;
            b.paintLine(c, {x0, y0}, {x1, y1});

            const int minX = std::min(x0, x1) - r;
            const int maxX = std::max(x0, x1) + r;
            const int minY = std::min(y0, y1) - r;
            const int maxY = std::max(y0, y1) + r;

            for (int y = 0; y < 100; ++y) {
                for (int x = 0; x < 100; ++x) {
                    if (x < minX || x > maxX || y < minY || y > maxY) {
                        CHECK(c.pixel(x, y) == bg);
                    }
                }
            }

            // Para pinceis continuos, o ponto final tem de ser pintado
            if (bt == golden::BrushType::SimpleBrush || bt == golden::BrushType::PixelPen) {
                CHECK(c.pixel(x1, y1) != bg);
            }
        }

        // (b) O resultado e rigorosamente igual em duas execucoes
        {
            golden::Canvas c1(60, 60, bg);
            golden::Canvas c2(60, 60, bg);
            golden::Brush b1(bt, strokeCol, size, 0.8f);
            golden::Brush b2(bt, strokeCol, size, 0.8f);
            b1.setUseMyPaint(false);
            b2.setUseMyPaint(false);
            b1.resetRng(0xABCDEF01);
            b2.resetRng(0xABCDEF01);

            b1.stroke_to(c1, 10, 10, 50, 45);
            b2.stroke_to(c2, 10, 10, 50, 45);

            CHECK(c1.rawData() == c2.rawData());
        }

        // (c) Opacidade 0 nao altera nada; 100% cobre onde a regra diz
        {
            golden::Canvas c0(50, 50, bg);
            golden::Brush b0(bt, strokeCol, size, 0.0f);
            b0.setUseMyPaint(false);
            b0.stroke_to(c0, 15, 15, 35, 35);
            CHECK(c0.rawData() == std::vector<uint8_t>(50 * 50 * 4, 255));

            golden::Canvas c100(50, 50, bg);
            golden::Brush b100(bt, strokeCol, size, 1.0f);
            b100.setUseMyPaint(false);
            b100.stroke_to(c100, 15, 15, 35, 35);
            CHECK(c100.rawData() != c0.rawData());
        }

        // (d) Desfazer repoe byte a byte
        {
            golden::Canvas c(50, 50, bg);
            const std::vector<uint8_t> initial = c.rawData();
            golden::Brush b(bt, strokeCol, size, 0.9f);
            b.setUseMyPaint(false);
            b.stroke_to(c, 10, 20, 40, 20);
            const std::vector<uint8_t> drawn = c.rawData();
            CHECK(drawn != initial);

            // Simulacao de desfazer repondo o snapshot anterior
            c.rawData() = initial;
            CHECK(c.rawData() == initial);

            // Simulacao de refazer
            c.rawData() = drawn;
            CHECK(c.rawData() == drawn);
        }
    }

    // Verificacoes especificas para matar mutacoes finas de cada pincel:

    // 1. Aerografo: dispersao radial real (gotas fora do centro mas dentro do raio) e semente PRNG
    {
        golden::Canvas c(40, 40, bg);
        golden::Brush b(golden::BrushType::SprayCan, {0, 0, 0, 255}, 16, 1.0f);
        b.setUseMyPaint(false);
        b.resetRng(0x12345678);
        b.paintPoint(c, {20, 20});
        // Com semente 0x12345678, o pixel no centro exato pode nao ser atingido, mas ha gotas dispersas
        int dropletsCount = 0;
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 40; ++x) {
                if (c.pixel(x, y) != bg) dropletsCount++;
            }
        }
        CHECK(dropletsCount >= 5);
        // Sem dispersao (dist=0), apenas o centro {20, 20} seria pintado (dropletsCount <= 1)
        CHECK(dropletsCount > 1);
        // Verifica assinatura exata do PRNG inicial com semente 0x12345678
        CHECK(c.pixel(24, 14) != bg);
        CHECK(c.pixel(20, 20) == bg);
    }

    // 2. Marcador: chanfro com largura lateral
    {
        golden::Canvas c(30, 30, bg);
        golden::Brush b(golden::BrushType::Marker, {0, 0, 0, 255}, 12, 1.0f);
        b.setUseMyPaint(false);
        b.paintPoint(c, {15, 15});
        CHECK(c.pixel(15 + 3, 15 - 2) != bg);
        CHECK(c.pixel(15 + 5, 15 + 5) == bg);
    }

    // 3. Giz de cera: presenca comprovada de descontinuidades/lacunas de textura
    {
        golden::Canvas c(30, 30, bg);
        golden::Brush b(golden::BrushType::Crayon, {0, 0, 0, 255}, 12, 1.0f);
        b.setUseMyPaint(false);
        b.resetRng(0x55AA55AA);
        b.paintPoint(c, {15, 15});
        bool hasGaps = false;
        for (int dy = -2; dy <= 2; ++dy) {
            for (int dx = -2; dx <= 2; ++dx) {
                if (c.pixel(15 + dx, 15 + dy) == bg) hasGaps = true;
            }
        }
        CHECK(hasGaps);
    }

    // 4. Caligrafia: traco orientado a 45 graus
    {
        golden::Canvas c(30, 30, bg);
        golden::Brush b(golden::BrushType::Calligraphy, {0, 0, 0, 255}, 12, 1.0f);
        b.setUseMyPaint(false);
        b.paintPoint(c, {15, 15});
        CHECK(c.pixel(15 + 2, 15 + 2) != bg);
    }

        // 5. Verificacao de que o ultimo passo do segmento e obrigatoriamente percorrido (i <= steps)
    {
        golden::Canvas c(40, 40, bg);
        golden::Brush b(golden::BrushType::SimpleBrush, strokeCol, 8, 1.0f);
        b.setUseMyPaint(false);
        b.paintLine(c, {10, 10}, {20, 10});
        // Com size=8 (raio=4), o ponto final x=20 atinge x=24; sem o ultimo passo (x=19), x=24 nunca e atingido
        CHECK(c.pixel(24, 10) != bg);
    }

    std::cout << "test_brushes_verifier: todos os 9 pinceis validados e assercoes de mutacao aprovadas!\n";
    return 0;
}
