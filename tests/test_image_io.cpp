#include <QCoreApplication>
#include <QFile>
#include <QImage>
#include <QTemporaryDir>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstring>
#include <iostream>

#include "canvas_item.h"
#include "image_io.h"

void testPngRoundTripExact(const QString& dirPath) {
    golden::Canvas original(64, 48, {255, 255, 255, 0});
    for (int y = 0; y < 48; ++y) {
        for (int x = 0; x < 64; ++x) {
            const uint8_t r = static_cast<uint8_t>((x * 4) % 256);
            const uint8_t g = static_cast<uint8_t>((y * 5) % 256);
            const uint8_t b = static_cast<uint8_t>((x + y) % 256);
            const uint8_t a = static_cast<uint8_t>((x * y) % 256);
            original.setPixel(x, y, {r, g, b, a});
        }
    }

    const QString path = dirPath + QStringLiteral("/ida_volta.png");
    bool ok = golden_app::saveCanvasToImage(original, path);
    assert(ok);

    golden::Canvas loaded(1, 1);
    ok = golden_app::loadCanvasFromImage(loaded, path);
    assert(ok);

    assert(loaded.width() == original.width());
    assert(loaded.height() == original.height());
    assert(loaded.rawData().size() == original.rawData().size());
    assert(loaded.rawData() == original.rawData());
}

void testJpgAlphaFlattenAndTolerance(const QString& dirPath) {
    golden::Canvas original(32, 32, {255, 255, 255, 255});
    // Define região com alfa semitransparente (área suficiente para evitar artefactos DCT de alta frequência)
    for (int y = 4; y < 28; ++y) {
        for (int x = 4; x < 28; ++x) {
            original.setPixel(x, y, {100, 200, 50, 128});
        }
    }

    // Fundo branco achatado esperado
    const int expR = (100 * 128 + 255 * 127 + 127) / 255;
    const int expG = (200 * 128 + 255 * 127 + 127) / 255;
    const int expB = (50 * 128 + 255 * 127 + 127) / 255;

    const QString path = dirPath + QStringLiteral("/achatamento.jpg");
    bool ok = golden_app::saveCanvasToImage(original, path, 90);
    assert(ok);

    golden::Canvas loaded(1, 1);
    ok = golden_app::loadCanvasFromImage(loaded, path);
    assert(ok);

    assert(loaded.width() == original.width());
    assert(loaded.height() == original.height());

    const auto p = loaded.pixel(10, 10);
    assert(p.a == 255);
    assert(std::abs(static_cast<int>(p.r) - expR) <= 12);
    assert(std::abs(static_cast<int>(p.g) - expG) <= 12);
    assert(std::abs(static_cast<int>(p.b) - expB) <= 12);
}

void testErrorHandling(const QString& dirPath) {
    golden::Canvas canvas(10, 10);

    // 1. Inexistente
    QString err;
    assert(!golden_app::loadCanvasFromImage(canvas, dirPath + QStringLiteral("/inexistente.png"), &err));
    assert(err == QStringLiteral("Ficheiro inexistente"));

    // 2. Vazio
    const QString emptyPath = dirPath + QStringLiteral("/vazio.png");
    {
        QFile f(emptyPath);
        assert(f.open(QIODevice::WriteOnly));
    }
    assert(!golden_app::loadCanvasFromImage(canvas, emptyPath, &err));
    assert(err == QStringLiteral("Ficheiro vazio"));

    // 3. Truncado
    const QString truncPath = dirPath + QStringLiteral("/truncado.png");
    {
        QFile f(truncPath);
        assert(f.open(QIODevice::WriteOnly));
        const char header[] = "\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR";
        f.write(header, sizeof(header) - 1);
    }
    assert(!golden_app::loadCanvasFromImage(canvas, truncPath, &err));

    // 4. Extensão trocada (texto com extensão .png)
    const QString fakePath = dirPath + QStringLiteral("/falso.png");
    {
        QFile f(fakePath);
        assert(f.open(QIODevice::WriteOnly));
        f.write("Isto e um ficheiro de texto puro.");
    }
    assert(!golden_app::loadCanvasFromImage(canvas, fakePath, &err));

    // 5. Dimensão desmesurada (PNG que declara 20000x20000 píxeis no cabeçalho)
    const QString giantPath = dirPath + QStringLiteral("/gigante.png");
    {
        QFile f(giantPath);
        assert(f.open(QIODevice::WriteOnly));
        // Magic
        f.write("\x89PNG\r\n\x1a\n", 8);
        // IHDR chunk: length 13, type IHDR, width 20000, height 20000, 8-bit RGBA
        const char ihdrChunk[] =
            "\x00\x00\x00\x0d"
            "IHDR"
            "\x00\x00\x4e\x20"
            "\x00\x00\x4e\x20"
            "\x08\x06\x00\x00\x00"
            "\x00\x00\x00\x00"; // CRC fictício
        f.write(ihdrChunk, 25);
    }
    assert(!golden_app::loadCanvasFromImage(canvas, giantPath, &err));
}

void testNamesWithSpacesAccentsAndUppercase(const QString& dirPath) {
    golden::Canvas original(16, 16, {10, 20, 30, 255});
    original.setPixel(0, 0, {200, 100, 50, 255});

    // Nome com espaços, acentos e extensão em maiúsculas
    const QString pathPng = dirPath + QStringLiteral("/desenho com espaço e âncora.PNG");
    bool ok = golden_app::saveCanvasToImage(original, pathPng);
    assert(ok);

    golden::Canvas loadedPng(1, 1);
    ok = golden_app::loadCanvasFromImage(loadedPng, pathPng);
    assert(ok);
    assert(loadedPng.rawData() == original.rawData());

    const QString pathJpg = dirPath + QStringLiteral("/fotografia com espaço e acentuação.JPG");
    ok = golden_app::saveCanvasToImage(original, pathJpg, 90);
    assert(ok);

    golden::Canvas loadedJpg(1, 1);
    ok = golden_app::loadCanvasFromImage(loadedJpg, pathJpg);
    assert(ok);
    assert(loadedJpg.width() == 16);
    assert(loadedJpg.height() == 16);
}

void testOnePixelPng(const QString& dirPath) {
    golden::Canvas one(1, 1, {12, 34, 56, 255});
    const QString path = dirPath + QStringLiteral("/um_pixel.png");

    assert(golden_app::saveCanvasToImage(one, path));

    golden::Canvas loaded(2, 2);
    assert(golden_app::loadCanvasFromImage(loaded, path));
    assert(loaded.width() == 1);
    assert(loaded.height() == 1);
    assert((loaded.pixel(0, 0) == golden::Color{12, 34, 56, 255}));
}

void testSourceFormats(const QString& dirPath) {
    // 1. Escala de cinzentos (8 bits)
    const QString grayPath = dirPath + QStringLiteral("/cinzentos.png");
    {
        QImage gray(8, 8, QImage::Format_Grayscale8);
        gray.fill(128);
        gray.save(grayPath);
    }
    golden::Canvas loadedGray(1, 1);
    assert(golden_app::loadCanvasFromImage(loadedGray, grayPath));
    assert(loadedGray.width() == 8);
    assert(loadedGray.height() == 8);
    assert((loadedGray.pixel(0, 0) == golden::Color{128, 128, 128, 255}));

    // 2. Paleta indexada (8 bits com tabela de cores)
    const QString indexedPath = dirPath + QStringLiteral("/indexada.png");
    {
        QImage indexed(8, 8, QImage::Format_Indexed8);
        QList<QRgb> colorTable;
        colorTable.append(qRgb(255, 0, 0));
        colorTable.append(qRgb(0, 255, 0));
        indexed.setColorTable(colorTable);
        indexed.fill(0);
        indexed.setPixel(0, 0, 1);
        indexed.save(indexedPath);
    }
    golden::Canvas loadedIndexed(1, 1);
    assert(golden_app::loadCanvasFromImage(loadedIndexed, indexedPath));
    assert((loadedIndexed.pixel(0, 0) == golden::Color{0, 255, 0, 255}));
    assert((loadedIndexed.pixel(1, 1) == golden::Color{255, 0, 0, 255}));

    // 3. Formato 16 bits por canal (RGBA64)
    const QString rgb64Path = dirPath + QStringLiteral("/rgb64.png");
    {
        QImage rgb64(4, 4, QImage::Format_RGBA64);
        rgb64.fill(QColor(64, 128, 192, 255));
        rgb64.save(rgb64Path);
    }
    golden::Canvas loadedRgb64(1, 1);
    assert(golden_app::loadCanvasFromImage(loadedRgb64, rgb64Path));
    assert((loadedRgb64.pixel(0, 0) == golden::Color{64, 128, 192, 255}));
}

void testUndoRedoAfterOpenFile(const QString& dirPath) {
    golden::Canvas base(20, 20, {255, 255, 255, 255});
    base.setPixel(5, 5, {0, 0, 255, 255});
    const QString path = dirPath + QStringLiteral("/documento_base.png");
    assert(golden_app::saveCanvasToImage(base, path));

    GoldenCanvasItem item;
    // Desenha antes para ter histórico acumulado
    item.startStroke(10, 10);
    item.continueStroke(20, 20);
    item.endStroke();
    assert(item.canUndo());
    assert(item.canvasWidth() == 800);
    assert(item.width() == 800);

    // Abrir ficheiro tem de limpar o histórico e atualizar largura visual
    assert(item.openFile(path));
    assert(item.canvasWidth() == 20);
    assert(item.width() == 20);
    assert(item.height() == 20);
    assert(!item.canUndo());
    assert(!item.canRedo());
    assert(item.canvasWidth() == 20);
    assert(item.canvasHeight() == 20);
    assert(!item.canUndo());
    assert(!item.isModified());

    // Pinta um traço sobre a imagem aberta
    item.startStroke(5, 5);
    item.continueStroke(5, 6);
    item.endStroke();

    assert(item.canUndo());
    assert(item.isModified());
    assert(item.pixelColor(5, 6) == item.activeColor());

    // Desfazer repõe o documento exatamente como foi aberto
    item.undo();
    assert(item.pixelColor(5, 5) == QColor(0, 0, 255, 255));
    assert(item.pixelColor(5, 6) == QColor(255, 255, 255, 255));

    // Refazer volta a aplicar o traço
    item.redo();
    assert(item.pixelColor(5, 6) == item.activeColor());
}


void testInvalidCanvasDimensionsSave(const QString& dirPath) {
    golden::Canvas emptyCanvas(0, 0);
    QString err;
    assert(!golden_app::saveCanvasToImage(emptyCanvas, dirPath + "/invalido.png", 90, &err));
    assert(err == QStringLiteral("Dimensões de tela inválidas"));
}


void testNewDocumentClearsHistory() {
    GoldenCanvasItem item;
    item.startStroke(5, 5);
    item.endStroke();
    assert(item.canUndo());

    item.newDocument(400, 300);
    assert(!item.canUndo());
    assert(!item.canRedo());
    assert(item.canvasWidth() == 400);
    assert(item.canvasHeight() == 300);
    assert(item.width() == 400);
    assert(item.height() == 300);
}

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QCoreApplication app(argc, argv);

    QTemporaryDir tempDir;
    assert(tempDir.isValid());
    const QString dirPath = tempDir.path();

    testPngRoundTripExact(dirPath);
    testInvalidCanvasDimensionsSave(dirPath);
    testJpgAlphaFlattenAndTolerance(dirPath);
    testErrorHandling(dirPath);
    testNamesWithSpacesAccentsAndUppercase(dirPath);
    testOnePixelPng(dirPath);
    testSourceFormats(dirPath);
    testUndoRedoAfterOpenFile(dirPath);
    testNewDocumentClearsHistory();

    std::cout << "test_image_io: todos os casos obrigatorios concluidos com sucesso\n";
    return 0;
}
