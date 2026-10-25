#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <iostream>

#include "canvas_item.h"
#include "check.h"
#include "ora_io.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QCoreApplication app(argc, argv);

    // 1. Verifica se o interpretador python3 esta disponivel
    QString pythonPath = QStandardPaths::findExecutable("python3");
    if (pythonPath.isEmpty()) { pythonPath = QStandardPaths::findExecutable("python"); }
    if (pythonPath.isEmpty() || !QFile::exists(pythonPath)) {
        std::cout << "python3 nao encontrado no sistema. Teste saltado.\n";
        return 77; // SKIP_RETURN_CODE
    }

#ifndef REPO_SOURCE_DIR
#define REPO_SOURCE_DIR "."
#endif
    const QString makeScript = QStringLiteral(REPO_SOURCE_DIR) + "/tools/ora_make.py";
    const QString checkScript = QStringLiteral(REPO_SOURCE_DIR) + "/tools/ora_check.py";

    if (!QFile::exists(makeScript) || !QFile::exists(checkScript)) {
        std::cout << "Scripts de validacao cruzada nao encontrados. Teste saltado.\n";
        return 77;
    }

    QTemporaryDir tempDir;
    CHECK(tempDir.isValid());
    const QString dirPath = tempDir.path();

    // 2. ora_make.py gera ficheiro sintetico
    const QString syntheticOra = dirPath + "/sintetico.ora";
    {
        QProcess proc;
        proc.start(pythonPath, {makeScript, "--output", syntheticOra});
        CHECK(proc.waitForFinished(10000));
        CHECK(proc.exitCode() == 0);
        CHECK(QFile::exists(syntheticOra));
    }

    // 3. golden_paint carrega o ficheiro sintetico e valida propriedades
    golden::LayerStack loaded(1, 1);
    QString err;
    CHECK(golden_app::loadLayerStackFromOra(loaded, syntheticOra, &err));
    CHECK(loaded.width() == 40);
    CHECK(loaded.height() == 40);
    CHECK(loaded.layerCount() == 3);

    // Topo (indice 2)
    CHECK(loaded.layer(2).name() == "Camada & Âncora");
    CHECK(loaded.layer(2).blendMode() == golden::BlendMode::Multiply);
    CHECK(std::abs(loaded.layer(2).opacity() - 0.8f) < 0.01f);
    CHECK(loaded.layer(2).isVisible());

    // Meio (indice 1) com visibilidade oculta e offset negativo
    CHECK(loaded.layer(1).name() == "Camada Escondida");
    CHECK(loaded.layer(1).blendMode() == golden::BlendMode::Screen);
    CHECK(std::abs(loaded.layer(1).opacity() - 0.5f) < 0.01f);
    CHECK(!loaded.layer(1).isVisible());

    // Fundo (indice 0)
    CHECK(loaded.layer(0).name() == "Camada Fundo");
    CHECK(loaded.layer(0).blendMode() == golden::BlendMode::Normal);
    CHECK(loaded.layer(0).isVisible());

    // 4. golden_paint grava um ficheiro .ora e ora_check.py valida-o de forma independente
    const QString appOra = dirPath + "/app_gerado.ora";
    golden::LayerStack appStack(60, 45, {255, 255, 255, 255});
    appStack.renameLayer(0, "Fundo Branco");
    appStack.addLayer("Tinta Azul", {0, 50, 200, 255});
    appStack.setLayerBlendMode(1, golden::BlendMode::Multiply);
    appStack.setLayerOpacity(1, 0.9f);
    appStack.addLayer("Brilho & Sombra", {255, 255, 0, 180});
    appStack.setLayerBlendMode(2, golden::BlendMode::Screen);
    appStack.setLayerOpacity(2, 0.6f);

    CHECK(golden_app::saveLayerStackToOra(appStack, appOra, &err));
    CHECK(QFile::exists(appOra));

    {
        QProcess proc;
        proc.start(pythonPath, {checkScript, "--input", appOra});
        CHECK(proc.waitForFinished(10000));
        CHECK(proc.exitCode() == 0);
    }

    // 5. ora_check.py rejeita ficheiro invalido (ficheiro falso que nao e ZIP)
    const QString invalidOra = dirPath + "/invalido.ora";
    {
        QFile f(invalidOra);
        CHECK(f.open(QIODevice::WriteOnly));
        f.write("Falso contentor");
    }

    {
        QProcess proc;
        proc.start(pythonPath, {checkScript, "--input", invalidOra});
        CHECK(proc.waitForFinished(10000));
        CHECK(proc.exitCode() != 0); // Tem de falhar!
    }

    std::cout << "test_ora_cross: validacao cruzada bidirecional concluida com sucesso\n";
    return 0;
}
