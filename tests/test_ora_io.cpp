#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QLocale>
#include <QTemporaryDir>
#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif
#if defined(__linux__)
#include <sys/inotify.h>
#endif
#include <iostream>
#include <clocale>
#include <zip.h>

#include "canvas_item.h"
#include "check.h"
#include "image_io.h"
#include "ora_io.h"

namespace {

void testMimetypeIndexZeroAndUncompressed(const QString& dirPath) {
    golden::LayerStack stack(30, 20, {255, 255, 255, 255});
    const QString oraPath = dirPath + "/teste_mimetype.ora";
    QString err;
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath, &err));

    int zipErr = 0;
    zip_t* zip = zip_open(oraPath.toUtf8().constData(), ZIP_RDONLY, &zipErr);
    CHECK(zip != nullptr);

    // 1. Deve ser o índice 0
    const char* entry0 = zip_get_name(zip, 0, 0);
    CHECK(entry0 != nullptr);
    CHECK(std::string(entry0) == "mimetype");

    // 2. Método de compressão deve ser STORED (sem compressão)
    zip_stat_t st;
    zip_stat_init(&st);
    CHECK(zip_stat_index(zip, 0, 0, &st) == 0);
    CHECK(st.comp_method == ZIP_CM_STORE);
    CHECK(st.size == 16);

    // 3. Conteúdo exato "image/openraster" sem quebra de linha
    zip_file_t* zf = zip_fopen_index(zip, 0, 0);
    CHECK(zf != nullptr);
    char buf[32];
    std::memset(buf, 0, sizeof(buf));
    zip_int64_t n = zip_fread(zf, buf, sizeof(buf) - 1);
    CHECK(n == 16);
    CHECK(std::string(buf) == "image/openraster");
    zip_fclose(zf);
    zip_close(zip);

    // 4. Verificação no deslocamento do ficheiro cru
    QFile f(oraPath);
    CHECK(f.open(QIODevice::ReadOnly));
    const QByteArray head = f.read(80);
    CHECK(head.indexOf("mimetype") == 30);
    CHECK(head.indexOf("image/openraster") == 38);
}

void testStackXmlTopLayerFirstAndThreeLayers(const QString& dirPath) {
    golden::LayerStack stack(40, 30, {255, 255, 255, 255});
    stack.renameLayer(0, "Camada Fundo");

    // Camada Meio (índice 1)
    CHECK(stack.addLayer("Camada Meio", {255, 0, 0, 255}));
    stack.setLayerOpacity(1, 0.75f);
    stack.setLayerBlendMode(1, golden::BlendMode::Multiply);

    // Camada Topo (índice 2)
    CHECK(stack.addLayer("Camada Topo", {0, 255, 0, 255}));
    stack.setLayerOpacity(2, 0.50f);
    stack.setLayerBlendMode(2, golden::BlendMode::Screen);

    const QString oraPath = dirPath + "/teste_tres_camadas.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    // Inspeciona stack.xml diretamente no ZIP
    int zipErr = 0;
    zip_t* zip = zip_open(oraPath.toUtf8().constData(), ZIP_RDONLY, &zipErr);
    CHECK(zip != nullptr);

    zip_file_t* zf = zip_fopen(zip, "stack.xml", 0);
    CHECK(zf != nullptr);
    QByteArray xmlContent;
    char buffer[1024];
    zip_int64_t r = 0;
    while ((r = zip_fread(zf, buffer, sizeof(buffer))) > 0) {
        xmlContent.append(buffer, static_cast<int>(r));
    }
    zip_fclose(zf);
    zip_close(zip);

    // A primeira tag <layer> no XML tem de ser a de cima ("Camada Topo")
    const QString xmlStr = QString::fromUtf8(xmlContent);
    const int idxTopo = xmlStr.indexOf("name=\"Camada Topo\"");
    const int idxMeio = xmlStr.indexOf("name=\"Camada Meio\"");
    const int idxFundo = xmlStr.indexOf("name=\"Camada Fundo\"");

    CHECK(idxTopo != -1);
    CHECK(idxMeio != -1);
    CHECK(idxFundo != -1);
    CHECK(idxTopo < idxMeio);
    CHECK(idxMeio < idxFundo);

    // Carrega de volta e confirma reconstituição integral
    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, oraPath));
    CHECK(loaded.width() == 40);
    CHECK(loaded.height() == 30);
    CHECK(loaded.layerCount() == 3);

    // Índice 0 é o fundo
    CHECK(loaded.layer(0).name() == "Camada Fundo");
    CHECK(loaded.layer(0).canvas().pixel(0, 0) == (golden::Color{255, 255, 255, 255}));

    // Índice 1 é o meio
    CHECK(loaded.layer(1).name() == "Camada Meio");
    CHECK(std::abs(loaded.layer(1).opacity() - 0.75f) < 0.01f);
    CHECK(loaded.layer(1).blendMode() == golden::BlendMode::Multiply);
    CHECK(loaded.layer(1).canvas().pixel(0, 0) == (golden::Color{255, 0, 0, 255}));

    // Índice 2 é o topo
    CHECK(loaded.layer(2).name() == "Camada Topo");
    CHECK(std::abs(loaded.layer(2).opacity() - 0.50f) < 0.01f);
    CHECK(loaded.layer(2).blendMode() == golden::BlendMode::Screen);
    CHECK(loaded.layer(2).canvas().pixel(0, 0) == (golden::Color{0, 255, 0, 255}));
}

void testXmlNumbersDecimalPointLocaleInvariant(const QString& dirPath) {
    QLocale::setDefault(QLocale(QLocale::Portuguese, QLocale::Portugal));
    std::setlocale(LC_NUMERIC, "pt_PT.UTF-8");

    golden::LayerStack stack(20, 20, {0, 0, 0, 0});
    stack.setLayerOpacity(0, 0.8525f);

    const QString oraPath = dirPath + "/teste_locale.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    // Inspeciona stack.xml para garantir que usa '.' e não ','
    int zipErr = 0;
    zip_t* zip = zip_open(oraPath.toUtf8().constData(), ZIP_RDONLY, &zipErr);
    CHECK(zip != nullptr);
    zip_file_t* zf = zip_fopen(zip, "stack.xml", 0);
    CHECK(zf != nullptr);
    QByteArray xmlContent;
    char buffer[512];
    zip_int64_t r = 0;
    while ((r = zip_fread(zf, buffer, sizeof(buffer))) > 0) {
        xmlContent.append(buffer, static_cast<int>(r));
    }
    zip_fclose(zf);
    zip_close(zip);

    const QString xmlStr = QString::fromUtf8(xmlContent);
    CHECK(xmlStr.contains("opacity=\"0.8525\""));
    CHECK(!xmlStr.contains("opacity=\"0,8525\""));

    // Recarrega e confirma
    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, oraPath));
    CHECK(std::abs(loaded.layer(0).opacity() - 0.8525f) < 0.001f);
}

void testNonPremultipliedRgba8888AlphaBytes(const QString& dirPath) {
    golden::LayerStack stack(10, 10, {0, 0, 0, 0});
    auto& canvas = stack.layer(0).canvas();

    // Píxeis críticos com valores distintos e alfas baixos, médios e altos
    canvas.setPixel(0, 0, {210, 120, 45, 1});
    canvas.setPixel(1, 0, {210, 120, 45, 128});
    canvas.setPixel(2, 0, {210, 120, 45, 254});

    const QString oraPath = dirPath + "/teste_alfa_cru.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, oraPath));
    const auto& loadedCanvas = loaded.layer(0).canvas();

    CHECK(loadedCanvas.pixel(0, 0) == (golden::Color{210, 120, 45, 1}));
    CHECK(loadedCanvas.pixel(1, 0) == (golden::Color{210, 120, 45, 128}));
    CHECK(loadedCanvas.pixel(2, 0) == (golden::Color{210, 120, 45, 254}));
}

void testAttributesAndFallbackRules(const QString& dirPath) {
    golden::LayerStack stack(20, 20, {0, 0, 0, 0});
    stack.setLayerBlendMode(0, golden::BlendMode::Overlay);
    stack.setLayerVisibility(0, false);
    stack.setLayerOpacity(0, 0.40f);

    const QString oraPath = dirPath + "/teste_modos.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, oraPath));
    CHECK(loaded.layer(0).blendMode() == golden::BlendMode::Overlay);
    CHECK(!loaded.layer(0).isVisible());
    CHECK(std::abs(loaded.layer(0).opacity() - 0.40f) < 0.01f);
}

void testSpecialNamesAccentsEntities(const QString& dirPath) {
    golden::LayerStack stack(15, 15, {0, 0, 0, 0});
    stack.renameLayer(0, "Camada & Âncora");

    stack.addLayer("<Especial>");
    stack.addLayer("Aspas \"duplas\" e 'simples'");
    stack.addLayer(""); // Vazio
    stack.addLayer("Duplicado");
    stack.addLayer("Duplicado");

    const std::string longName(200, 'X');
    stack.addLayer(longName);

    const QString oraPath = dirPath + "/teste_nomes.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, oraPath));
    CHECK(loaded.layerCount() == 7);

    CHECK(loaded.layer(0).name() == "Camada & Âncora");
    CHECK(loaded.layer(1).name() == "<Especial>");
    CHECK(loaded.layer(2).name() == "Aspas \"duplas\" e 'simples'");
    CHECK(!loaded.layer(3).name().empty());
    CHECK(loaded.layer(4).name() == "Duplicado");
    CHECK(loaded.layer(5).name() == "Duplicado");
    CHECK(loaded.layer(6).name() == longName);
}

void testMergedImageAndThumbnailPresence(const QString& dirPath) {
    golden::LayerStack stack(100, 50, {255, 255, 255, 255});
    stack.addLayer("Verde", {0, 255, 0, 255});

    const QString oraPath = dirPath + "/teste_visual.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    int zipErr = 0;
    zip_t* zip = zip_open(oraPath.toUtf8().constData(), ZIP_RDONLY, &zipErr);
    CHECK(zip != nullptr);

    // Verifica mergedimage.png
    zip_file_t* zfMerged = zip_fopen(zip, "mergedimage.png", 0);
    CHECK(zfMerged != nullptr);
    QByteArray mergedData;
    char buf[1024];
    zip_int64_t r = 0;
    while ((r = zip_fread(zfMerged, buf, sizeof(buf))) > 0) {
        mergedData.append(buf, static_cast<int>(r));
    }
    zip_fclose(zfMerged);

    QImage mergedImg;
    CHECK(mergedImg.loadFromData(mergedData, "PNG"));
    CHECK(mergedImg.width() == 100);
    CHECK(mergedImg.height() == 50);
    CHECK(mergedImg.pixelColor(10, 10) == QColor(0, 255, 0, 255));

    // Verifica Thumbnails/thumbnail.png
    zip_file_t* zfThumb = zip_fopen(zip, "Thumbnails/thumbnail.png", 0);
    CHECK(zfThumb != nullptr);
    QByteArray thumbData;
    while ((r = zip_fread(zfThumb, buf, sizeof(buf))) > 0) {
        thumbData.append(buf, static_cast<int>(r));
    }
    zip_fclose(zfThumb);
    zip_close(zip);

    QImage thumbImg;
    CHECK(thumbImg.loadFromData(thumbData, "PNG"));
    CHECK(thumbImg.width() <= 256);
    CHECK(thumbImg.height() <= 256);
}

void testSecurityLimitsBeforeAllocation(const QString& dirPath) {
    // 1. Arquivo declarando mais de 64 camadas
    const QString oraOverLimit = dirPath + "/mais_64_camadas.ora";
    {
        int err = 0;
        zip_t* z = zip_open(oraOverLimit.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
        CHECK(z != nullptr);
        const char m[] = "image/openraster";
        zip_source_t* sm = zip_source_buffer(z, m, 16, 0);
        zip_int64_t idx = zip_file_add(z, "mimetype", sm, ZIP_FL_OVERWRITE);
        zip_set_file_compression(z, idx, ZIP_CM_STORE, 0);

        QByteArray xml = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><image w=\"10\" h=\"10\"><stack>";
        for (int i = 0; i < 70; ++i) {
            xml += QString("<layer name=\"L%1\" src=\"data/layer0.png\"/>").arg(i).toUtf8();
        }
        xml += "</stack></image>";
        zip_source_t* sx = zip_source_buffer(z, xml.constData(), xml.size(), 0);
        zip_file_add(z, "stack.xml", sx, ZIP_FL_OVERWRITE);

        // Imagem mínima
        QImage tiny(10, 10, QImage::Format_RGBA8888);
        tiny.fill(Qt::white);
        QByteArray pngB;
        QBuffer buf(&pngB);
        buf.open(QIODevice::WriteOnly);
        tiny.save(&buf, "PNG");
        zip_source_t* sp = zip_source_buffer(z, pngB.constData(), pngB.size(), 0);
        zip_file_add(z, "data/layer0.png", sp, ZIP_FL_OVERWRITE);
        zip_close(z);
    }

    golden::LayerStack loaded(1, 1);
    QString errMsg;
    CHECK(!golden_app::loadLayerStackFromOra(loaded, oraOverLimit, &errMsg));
    CHECK(errMsg.contains("64"));

    // 2. Arquivo com entrada insegura "../perigo.png"
    const QString oraUnsafe = dirPath + "/inseguro.ora";
    {
        int err = 0;
        zip_t* z = zip_open(oraUnsafe.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
        CHECK(z != nullptr);
        const char m[] = "image/openraster";
        zip_source_t* sm = zip_source_buffer(z, m, 16, 0);
        zip_int64_t idx = zip_file_add(z, "mimetype", sm, ZIP_FL_OVERWRITE);
        zip_set_file_compression(z, idx, ZIP_CM_STORE, 0);

        const char fakeData[] = "perigo";
        zip_source_t* sf = zip_source_buffer(z, fakeData, 6, 0);
        zip_file_add(z, "../perigo.txt", sf, ZIP_FL_OVERWRITE);
        zip_close(z);
    }

    CHECK(!golden_app::loadLayerStackFromOra(loaded, oraUnsafe, &errMsg));
    CHECK(errMsg.contains("inseguros"));
}

void testErrorHandlingGraceful(const QString& dirPath) {
    golden::LayerStack loaded(1, 1);
    QString err;

    // Ficheiro vazio
    const QString emptyPath = dirPath + "/vazio.ora";
    {
        QFile f(emptyPath);
        CHECK(f.open(QIODevice::WriteOnly));
    }
    CHECK(!golden_app::loadLayerStackFromOra(loaded, emptyPath, &err));
    CHECK(err == QStringLiteral("Ficheiro vazio"));

    // Ficheiro de texto falso
    const QString fakePath = dirPath + "/falso.ora";
    {
        QFile f(fakePath);
        CHECK(f.open(QIODevice::WriteOnly));
        f.write("Isto nao e um ficheiro ZIP.");
    }
    CHECK(!golden_app::loadLayerStackFromOra(loaded, fakePath, &err));
    CHECK(err == QStringLiteral("Formato inválido ou corrompido"));

    // Ficheiro ZIP sem mimetype
    const QString noMimePath = dirPath + "/sem_mimetype.ora";
    {
        int zipErr = 0;
        zip_t* z = zip_open(noMimePath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &zipErr);
        const char d[] = "dummy";
        zip_source_t* s = zip_source_buffer(z, d, 5, 0);
        zip_file_add(z, "ficheiro.txt", s, ZIP_FL_OVERWRITE);
        zip_close(z);
    }
    CHECK(!golden_app::loadLayerStackFromOra(loaded, noMimePath, &err));
    CHECK(err.contains("mimetype"));
}

void testAtomicSaveSafety(const QString& dirPath) {
    golden::LayerStack stack(20, 20, {255, 255, 255, 255});
    const QString oraPath = dirPath + "/original.ora";
    CHECK(golden_app::saveLayerStackToOra(stack, oraPath));

    const QByteArray originalContent = [&]() {
        QFile f(oraPath);
        CHECK(f.open(QIODevice::ReadOnly));
        return f.readAll();
    }();

    // 1. Tenta guardar sobre um diretório existente (colisão de destino)
    const QString dirTarget = dirPath + "/dir_colisao";
    QDir().mkdir(dirTarget);
    QString dirErr;
    CHECK(!golden_app::saveLayerStackToOra(stack, dirTarget, &dirErr));
    CHECK(QDir(dirTarget).exists());

    // 2. Tenta guardar num caminho onde o diretório não tem permissão de escrita
#if defined(__unix__) || defined(__APPLE__)
    if (geteuid() != 0) {
        QTemporaryDir roDir;
        if (roDir.isValid()) {
            const QString roPath = roDir.path() + "/ro_sub";
            QDir().mkdir(roPath);
            QFile::setPermissions(roPath, QFileDevice::ReadOwner | QFileDevice::ExeOwner);
            const QString roTarget = roPath + "/documento.ora";
            QString roErr;
            CHECK(!golden_app::saveLayerStackToOra(stack, roTarget, &roErr));
            QFile::setPermissions(roPath, QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
        }
    }
#endif

    // 3. Confirma que o original permanece exatamente igual byte a byte
    QFile f(oraPath);
    CHECK(f.open(QIODevice::ReadOnly));
    CHECK(f.readAll() == originalContent);

    // 4. Confirma que a gravacao atomica sobre ficheiro existente nao apaga o destino antes de substituir
#if defined(__linux__)
    int inotifyFd = inotify_init1(IN_CLOEXEC | IN_NONBLOCK);
    if (inotifyFd >= 0) {
        int wd = inotify_add_watch(inotifyFd, dirPath.toUtf8().constData(), IN_DELETE);
        if (wd >= 0) {
            CHECK(golden_app::saveLayerStackToOra(stack, oraPath));
            char buf[512];
            ssize_t len = read(inotifyFd, buf, sizeof(buf));
            CHECK(len <= 0);
            inotify_rm_watch(inotifyFd, wd);
        }
        close(inotifyFd);
    }
#endif
}

void testIntegrationAppWorkflow(const QString& dirPath) {
    GoldenCanvasItem item;

    // 1. Cria 2 camadas e guarda em .ora
    item.addLayer();
    CHECK(item.layerCount() == 2);
    item.startStroke(10, 10);
    item.continueStroke(15, 15);
    item.endStroke();
    CHECK(item.canUndo());
    CHECK(item.isModified());

    const QString oraPath = dirPath + "/projeto_app.ora";
    CHECK(item.saveFile(oraPath));
    CHECK(item.currentFilePath() == oraPath);
    CHECK(!item.isModified());

    // 2. Abrir .ora limpa histórico e restaura camadas
    GoldenCanvasItem item2;
    CHECK(item2.openFile(oraPath));
    CHECK(item2.currentFilePath() == oraPath);
    CHECK(!item2.isModified());
    CHECK(!item2.canUndo());
    CHECK(item2.layerCount() == 2);

    // 3. Guardar com múltiplas camadas em PNG: não altera currentFilePath
    const QString pngExport = dirPath + "/exportado.png";
    CHECK(item2.saveFile(pngExport));
    CHECK(item2.currentFilePath() == oraPath); // Mantém o ficheiro .ora atual!

    // 4. Abrir PNG cria documento com 1 camada
    GoldenCanvasItem itemPng;
    CHECK(itemPng.openFile(pngExport));
    CHECK(itemPng.layerCount() == 1);
    CHECK(itemPng.currentFilePath() == pngExport);
}


void testLayerOffsetsAndFallbackMerged(const QString& dirPath) {
    // 1. Testa carregamento com offsets x e y
    const QString oraOffsetPath = dirPath + "/teste_offset.ora";
    {
        int err = 0;
        zip_t* z = zip_open(oraOffsetPath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
        CHECK(z != nullptr);
        const char m[] = "image/openraster";
        zip_source_t* sm = zip_source_buffer(z, m, 16, 0);
        zip_int64_t idx = zip_file_add(z, "mimetype", sm, ZIP_FL_OVERWRITE);
        zip_set_file_compression(z, idx, ZIP_CM_STORE, 0);

        const char xml[] = R"(<?xml version="1.0" encoding="UTF-8"?><image w="20" h="20"><stack><layer name="Deslocada" src="data/l0.png" x="5" y="8"/></stack></image>)";
        zip_source_t* sx = zip_source_buffer(z, xml, sizeof(xml) - 1, 0);
        zip_file_add(z, "stack.xml", sx, ZIP_FL_OVERWRITE);

        QImage tiny(10, 10, QImage::Format_RGBA8888);
        tiny.fill(QColor(255, 0, 0, 255));
        QByteArray pngB;
        QBuffer buf(&pngB);
        buf.open(QIODevice::WriteOnly);
        tiny.save(&buf, "PNG");
        zip_source_t* sp = zip_source_buffer(z, pngB.constData(), pngB.size(), 0);
        zip_file_add(z, "data/l0.png", sp, ZIP_FL_OVERWRITE);
        zip_close(z);
    }

    golden::LayerStack loadedOffset(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loadedOffset, oraOffsetPath));
    const auto& co = loadedOffset.layer(0).canvas();
    CHECK(co.pixel(0, 0) == (golden::Color{0, 0, 0, 0}));
    CHECK(co.pixel(4, 7) == (golden::Color{0, 0, 0, 0}));
    CHECK(co.pixel(5, 8) == (golden::Color{255, 0, 0, 255}));
    CHECK(co.pixel(14, 17) == (golden::Color{255, 0, 0, 255}));
    CHECK(co.pixel(15, 18) == (golden::Color{0, 0, 0, 0}));

    // 2. Testa fallback de tolerancia: sem stack.xml mas com mergedimage.png
    const QString oraFallbackPath = dirPath + "/teste_fallback_merged.ora";
    {
        int err = 0;
        zip_t* z = zip_open(oraFallbackPath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
        CHECK(z != nullptr);
        const char m[] = "image/openraster";
        zip_source_t* sm = zip_source_buffer(z, m, 16, 0);
        zip_int64_t idx = zip_file_add(z, "mimetype", sm, ZIP_FL_OVERWRITE);
        zip_set_file_compression(z, idx, ZIP_CM_STORE, 0);

        QImage merged(30, 25, QImage::Format_RGBA8888);
        merged.fill(QColor(0, 120, 240, 255));
        QByteArray pngB;
        QBuffer buf(&pngB);
        buf.open(QIODevice::WriteOnly);
        merged.save(&buf, "PNG");
        zip_source_t* sp = zip_source_buffer(z, pngB.constData(), pngB.size(), 0);
        zip_file_add(z, "mergedimage.png", sp, ZIP_FL_OVERWRITE);
        zip_close(z);
    }

    golden::LayerStack loadedFallback(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loadedFallback, oraFallbackPath));
    CHECK(loadedFallback.layerCount() == 1);
    CHECK(loadedFallback.width() == 30);
    CHECK(loadedFallback.height() == 25);
    CHECK(loadedFallback.layer(0).name() == "Composição");
    CHECK(loadedFallback.layer(0).canvas().pixel(0, 0) == (golden::Color{0, 120, 240, 255}));
}

void testAccentedPathAndFileName(const QString& baseDir) {
    QDir dir(baseDir);
    const QString subDirName = QString::fromUtf8("Transferências");
    CHECK(dir.mkdir(subDirName));
    const QString accentedDir = dir.filePath(subDirName);
    const QString filePath = QDir(accentedDir).filePath(QString::fromUtf8("ação.ora"));

    golden::LayerStack original(40, 30);
    original.layer(0).canvas().clear({12, 34, 56, 255});
    original.layer(0).setName("Camada de Ação");

    QString err;
    CHECK(golden_app::saveLayerStackToOra(original, filePath, &err));
    CHECK(QFile::exists(filePath));

    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, filePath, &err));
    CHECK(loaded.width() == 40);
    CHECK(loaded.height() == 30);
    CHECK(loaded.layerCount() == 1);
    CHECK(loaded.layer(0).name() == "Camada de Ação");
    CHECK(loaded.layer(0).canvas().pixel(5, 5) == (golden::Color{12, 34, 56, 255}));
}

void testDifferenceBlendModeRoundTrip(const QString& baseDir) {
    const QString filePath = QDir(baseDir).filePath(QStringLiteral("diferenca.ora"));

    golden::LayerStack original(32, 24, {200, 150, 100, 255});
    CHECK(original.addLayer("Camada Diferença", {120, 200, 60, 255}));
    original.setLayerBlendMode(1, golden::BlendMode::Difference);
    original.setLayerOpacity(1, 0.8f);

    QString err;
    CHECK(golden_app::saveLayerStackToOra(original, filePath, &err));

    int zipErr = 0;
    zip_t* zip = zip_open(filePath.toUtf8().constData(), ZIP_RDONLY, &zipErr);
    CHECK(zip != nullptr);
    zip_file_t* zf = zip_fopen(zip, "stack.xml", 0);
    CHECK(zf != nullptr);
    QByteArray xmlBytes;
    char buf[512];
    zip_int64_t n = 0;
    while ((n = zip_fread(zf, buf, sizeof(buf))) > 0) {
        xmlBytes.append(buf, static_cast<int>(n));
    }
    zip_fclose(zf);
    zip_close(zip);
    CHECK(QString::fromUtf8(xmlBytes).contains(QStringLiteral("composite-op=\"svg:difference\"")));

    golden::LayerStack loaded(1, 1);
    CHECK(golden_app::loadLayerStackFromOra(loaded, filePath, &err));
    CHECK(loaded.layerCount() == 2);
    CHECK(loaded.layer(1).blendMode() == golden::BlendMode::Difference);
    CHECK(loaded.composite().rawData() == original.composite().rawData());
}

void testNestedStackGroupsAndFileUrlNormalization(const QString& baseDir) {
    const QString oraPath = QDir(baseDir).filePath(QStringLiteral("nested_stacks.ora"));
    {
        int err = 0;
        zip_t* z = zip_open(oraPath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
        CHECK(z != nullptr);
        const char mime[] = "image/openraster";
        zip_source_t* sm = zip_source_buffer(z, mime, 16, 0);
        zip_int64_t idx = zip_file_add(z, "mimetype", sm, ZIP_FL_OVERWRITE);
        zip_set_file_compression(z, idx, ZIP_CM_STORE, 0);

        const char xml[] = R"(<?xml version="1.0" encoding="UTF-8"?>
<image w="40" h="30">
  <stack>
    <stack name="GrupoExterno" opacity="0.5" x="4" y="6">
      <stack name="GrupoInterno" opacity="0.5" x="2" y="3">
        <layer name="CamadaAninhada" src="data/l_nested.png" opacity="0.8" x="1" y="2"/>
      </stack>
      <stack name="GrupoOculto" visibility="hidden" x="10" y="10">
        <layer name="CamadaOcultaPorGrupo" src="data/l_hidden.png" visibility="visible"/>
      </stack>
    </stack>
    <layer name="Base" src="data/l_base.png"/>
  </stack>
</image>)";
        zip_source_t* sx = zip_source_buffer(z, xml, sizeof(xml) - 1, 0);
        zip_file_add(z, "stack.xml", sx, ZIP_FL_OVERWRITE);

        auto addPng = [&](const char* entryName, int w, int h, const QColor& col) {
            QImage img(w, h, QImage::Format_RGBA8888);
            img.fill(col);
            QByteArray bytes;
            QBuffer buf(&bytes);
            buf.open(QIODevice::WriteOnly);
            CHECK(img.save(&buf, "PNG"));
            auto* copy = new QByteArray(bytes);
            zip_source_t* sp = zip_source_buffer(z, copy->constData(), copy->size(), 0);
            CHECK(zip_file_add(z, entryName, sp, ZIP_FL_OVERWRITE) >= 0);
            return copy;
        };

        std::unique_ptr<QByteArray> b1(addPng("data/l_nested.png", 6, 6, QColor(0, 200, 0, 255)));
        std::unique_ptr<QByteArray> b2(addPng("data/l_hidden.png", 5, 5, QColor(255, 0, 0, 255)));
        std::unique_ptr<QByteArray> b3(addPng("data/l_base.png", 40, 30, QColor(255, 255, 255, 255)));
        CHECK(zip_close(z) == 0);
    }

    golden::LayerStack loaded(1, 1);
    QString err;
    CHECK(golden_app::loadLayerStackFromOra(loaded, QStringLiteral("file://") + oraPath, &err));
    CHECK(loaded.width() == 40);
    CHECK(loaded.height() == 30);
    CHECK(loaded.layerCount() == 3);

    CHECK(loaded.layer(0).name() == "Base");
    CHECK(loaded.layer(0).isVisible());
    CHECK(loaded.layer(0).canvas().pixel(0, 0) == (golden::Color{255, 255, 255, 255}));

    CHECK(loaded.layer(1).name() == "CamadaOcultaPorGrupo");
    CHECK(!loaded.layer(1).isVisible());

    CHECK(loaded.layer(2).name() == "CamadaAninhada");
    CHECK(loaded.layer(2).isVisible());
    CHECK(std::abs(loaded.layer(2).opacity() - 0.2f) < 0.01f);
    const auto& nestedCanvas = loaded.layer(2).canvas();
    CHECK(nestedCanvas.pixel(6, 11) == (golden::Color{0, 0, 0, 0}));
    CHECK(nestedCanvas.pixel(7, 10) == (golden::Color{0, 0, 0, 0}));
    CHECK(nestedCanvas.pixel(7, 11) == (golden::Color{0, 200, 0, 255}));
    CHECK(nestedCanvas.pixel(12, 16) == (golden::Color{0, 200, 0, 255}));
    CHECK(nestedCanvas.pixel(13, 17) == (golden::Color{0, 0, 0, 0}));

    const QString urlSaveTarget = QDir(baseDir).filePath(QStringLiteral("salvo_via_url.ora"));
    CHECK(golden_app::saveLayerStackToOra(loaded, QStringLiteral("file://") + urlSaveTarget, &err));
    CHECK(QFile::exists(urlSaveTarget));
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QCoreApplication app(argc, argv);

    QTemporaryDir tempDir;
    CHECK(tempDir.isValid());
    const QString dirPath = tempDir.path();

    testMimetypeIndexZeroAndUncompressed(dirPath);
    testStackXmlTopLayerFirstAndThreeLayers(dirPath);
    testXmlNumbersDecimalPointLocaleInvariant(dirPath);
    testNonPremultipliedRgba8888AlphaBytes(dirPath);
    testAttributesAndFallbackRules(dirPath);
    testSpecialNamesAccentsEntities(dirPath);
    testMergedImageAndThumbnailPresence(dirPath);
    testSecurityLimitsBeforeAllocation(dirPath);
    testErrorHandlingGraceful(dirPath);
    testAtomicSaveSafety(dirPath);
    testIntegrationAppWorkflow(dirPath);
    testLayerOffsetsAndFallbackMerged(dirPath);
    testAccentedPathAndFileName(dirPath);
    testDifferenceBlendModeRoundTrip(dirPath);
    testNestedStackGroupsAndFileUrlNormalization(dirPath);

    std::cout << "test_ora_io: todos os casos obrigatorios concluidos com sucesso\n";
    return 0;
}
