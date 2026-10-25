#include <QCoreApplication>
#include <QImage>
#include <iostream>
#include <vector>
#include <cmath>

#include "golden/brush.h"
#include "golden/canvas.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QCoreApplication app(argc, argv);

    const int rowHeight = 120;
    const int colWidth = 300;
    const int numBrushes = 9;
    const int totalWidth = colWidth * 3; // 3 espessuras: 4, 12, 28
    const int totalHeight = rowHeight * numBrushes;

    golden::Canvas canvas(totalWidth, totalHeight, {255, 255, 255, 255});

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

    const int thicknesses[] = {4, 12, 28};
    const golden::Color strokeColor{30, 80, 200, 255}; // Azul escuro de teste

    for (int b = 0; b < numBrushes; ++b) {
        const int baseY = b * rowHeight;

        for (int t = 0; t < 3; ++t) {
            const int baseX = t * colWidth;
            const int size = thicknesses[t];

            golden::Brush brush(brushes[b], strokeColor, size, 1.0f);
            brush.resetRng(0xCAFEBABE + b * 10 + t);

            // 1. Linha reta horizontal: de (baseX + 20, baseY + 30) a (baseX + 260, baseY + 30)
            brush.paintLine(canvas, {baseX + 20, baseY + 30}, {baseX + 260, baseY + 30});

            // 2. Curva em 'S': desenhada com sequencia de segmentos interpolados
            const int sStartX = baseX + 40;
            const int sEndX = baseX + 240;
            const int sMidY = baseY + 75;
            const int sAmp = 25;

            golden::Point prevPt{sStartX, sMidY};
            for (int step = 1; step <= 40; ++step) {
                const float u = static_cast<float>(step) / 40.0f;
                const int curX = sStartX + static_cast<int>(u * (sEndX - sStartX));
                // Funcao em S: seno com um periodo completo
                const int curY = sMidY - static_cast<int>(std::sin(u * 2.0f * M_PI) * sAmp);
                golden::Point curPt{curX, curY};
                brush.paintLine(canvas, prevPt, curPt);
                prevPt = curPt;
            }
        }
    }

    const QString outPath = (argc > 1) ? QString::fromLocal8Bit(argv[1]) : QStringLiteral("folha_contacto_pinceis.png");
    QImage img(canvas.rawData().data(), canvas.width(), canvas.height(), canvas.width() * 4, QImage::Format_RGBA8888);
    if (!img.save(outPath, "PNG")) {
        std::cerr << "Erro ao gravar folha de contacto.\n";
        return 1;
    }

    std::cout << "Folha de contacto gerada com sucesso em: " << outPath.toStdString() << "\n";
    return 0;
}
