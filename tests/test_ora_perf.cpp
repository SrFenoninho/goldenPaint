#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <chrono>
#include <fstream>
#include <iostream>

#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

#include "check.h"
#include "ora_io.h"

static long getRssKb() {
#if defined(__unix__) || defined(__APPLE__)
    std::ifstream statm("/proc/self/statm");
    long size = 0, resident = 0;
    if (statm >> size >> resident) {
        long pageSize = sysconf(_SC_PAGESIZE);
        return (resident * pageSize) / 1024;
    }
#endif
    return 0;
}

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QCoreApplication app(argc, argv);

    QTemporaryDir tempDir;
    if (!tempDir.isValid()) {
        std::cerr << "Falha ao criar diretório temporário para teste de desempenho.\n";
        return 1;
    }
    const QString tmpDir = tempDir.path();

    // 1. Ida e volta byte a byte com alfa 1, 128 e 254
    {
        golden::LayerStack stack(16, 16, {0, 0, 0, 0});
        auto& c = stack.layer(0).canvas();
        c.setPixel(0, 0, {15, 230, 80, 1});
        c.setPixel(1, 0, {15, 230, 80, 128});
        c.setPixel(2, 0, {15, 230, 80, 254});

        const QString p = tmpDir + "/alfa_exacto.ora";
        CHECK(golden_app::saveLayerStackToOra(stack, p));

        golden::LayerStack loaded(1, 1);
        CHECK(golden_app::loadLayerStackFromOra(loaded, p));
        const auto& lc = loaded.layer(0).canvas();
        CHECK(lc.pixel(0, 0) == (golden::Color{15, 230, 80, 1}));
        CHECK(lc.pixel(1, 0) == (golden::Color{15, 230, 80, 128}));
        CHECK(lc.pixel(2, 0) == (golden::Color{15, 230, 80, 254}));
        std::cout << "1. Ida e volta byte a byte com alfa 1, 128 e 254: SUCESSO\n";
    }

    // 2. 64 camadas numa tela pequena (32x32)
    {
        golden::LayerStack stack(32, 32, {255, 255, 255, 255});
        for (int i = 1; i < 64; ++i) {
            CHECK(stack.addLayer("Camada_" + std::to_string(i), {static_cast<uint8_t>(i * 3), 100, 200, 255}));
        }
        CHECK(stack.layerCount() == 64);

        const QString p = tmpDir + "/64_camadas.ora";
        CHECK(golden_app::saveLayerStackToOra(stack, p));

        golden::LayerStack loaded(1, 1);
        CHECK(golden_app::loadLayerStackFromOra(loaded, p));
        CHECK(loaded.layerCount() == 64);
        CHECK(loaded.width() == 32);
        CHECK(loaded.height() == 32);
        std::cout << "2. 64 camadas em tela 32x32: SUCESSO (tamanho ficheiro: " << QFile(p).size() << " bytes)\n";
    }

    // 3. Desempenho e memoria: 4000x4000 com 4 camadas
    {
        const long memBefore = getRssKb();
        golden::LayerStack stack(4000, 4000, {255, 255, 255, 255});
        stack.renameLayer(0, "Fundo Branco");
        CHECK(stack.addLayer("Vermelho", {255, 0, 0, 180}));
        CHECK(stack.addLayer("Verde", {0, 255, 0, 150}));
        CHECK(stack.addLayer("Azul", {0, 0, 255, 200}));
        CHECK(stack.layerCount() == 4);

        const long memAllocated = getRssKb();
        const QString p = tmpDir + "/4000x4000_4camadas.ora";

        auto t0 = std::chrono::steady_clock::now();
        CHECK(golden_app::saveLayerStackToOra(stack, p));
        auto t1 = std::chrono::steady_clock::now();
        const double saveSec = std::chrono::duration<double>(t1 - t0).count();
        const long memSaved = getRssKb();

        golden::LayerStack loaded(1, 1);
        auto t2 = std::chrono::steady_clock::now();
        CHECK(golden_app::loadLayerStackFromOra(loaded, p));
        auto t3 = std::chrono::steady_clock::now();
        const double loadSec = std::chrono::duration<double>(t3 - t2).count();
        const long memLoaded = getRssKb();

        CHECK(loaded.width() == 4000);
        CHECK(loaded.height() == 4000);
        CHECK(loaded.layerCount() == 4);

        std::cout << "3. 4000x4000 4 camadas:\n"
                  << "   Tempo guardar: " << saveSec << " s\n"
                  << "   Tempo abrir: " << loadSec << " s\n"
                  << "   Memoria RSS inicial: " << memBefore / 1024 << " MB\n"
                  << "   Memoria RSS com 4 camadas: " << memAllocated / 1024 << " MB\n"
                  << "   Memoria RSS pico gravar: " << memSaved / 1024 << " MB\n"
                  << "   Memoria RSS apos abrir: " << memLoaded / 1024 << " MB\n"
                  << "   Tamanho ficheiro .ora: " << QFile(p).size() / (1024 * 1024) << " MB\n";
    }

    return 0;
}
