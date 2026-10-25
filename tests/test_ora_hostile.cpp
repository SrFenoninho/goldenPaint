#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <iostream>

#include "check.h"
#include "ora_io.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QCoreApplication app(argc, argv);

    QString pythonExe = QStandardPaths::findExecutable("python3");
    if (pythonExe.isEmpty()) {
        pythonExe = QStandardPaths::findExecutable("python");
    }
    if (pythonExe.isEmpty()) {
        std::cout << "SKIP: Interpretador Python não encontrado no sistema.\n";
        return 77;
    }

    QTemporaryDir tempDir;
    if (!tempDir.isValid()) {
        std::cerr << "Falha ao criar diretório temporário para testes hostis.\n";
        return 1;
    }

#ifdef REPO_SOURCE_DIR
    const QString scriptPath = QStringLiteral(REPO_SOURCE_DIR) + QStringLiteral("/tools/generate_hostile_ora.py");
#else
    const QString scriptPath = QDir::currentPath() + QStringLiteral("/tools/generate_hostile_ora.py");
#endif

    if (!QFile::exists(scriptPath)) {
        std::cerr << "Script gerador não encontrado em: " << scriptPath.toStdString() << "\n";
        return 1;
    }

    QProcess proc;
    proc.start(pythonExe, {scriptPath, tempDir.path()});
    if (!proc.waitForFinished(10000) || proc.exitCode() != 0) {
        std::cerr << "Falha ao executar gerador de ficheiros hostis: "
                  << proc.readAllStandardError().toStdString() << "\n";
        return 1;
    }

    struct TestCase {
        QString filename;
        bool shouldFail;
        QString expectedErrSnippet;
    };

    const std::vector<TestCase> cases = {
        {"hostil_01_vazio.ora", true, "vazio"},
        {"hostil_02_nao_zip.ora", true, "Formato inválido ou corrompido"},
        {"hostil_03_zip_truncado.ora", true, "Formato inválido ou corrompido"},
        {"hostil_04_sem_mimetype.ora", true, "mimetype"},
        {"hostil_05_mimetype_comprimido.ora", true, "mimetype comprimida"},
        {"hostil_06_mimetype_fora_de_ordem.ora", true, "mimetype"},
        {"hostil_07_sem_stack_xml.ora", true, "stack.xml"},
        {"hostil_08_xml_invalido.ora", true, "mal formada"},
        {"hostil_09_xml_entidades_bomba.ora", false, ""},
        {"hostil_10_stack_xml_enorme.ora", true, "desmesurado"},
        {"hostil_11_src_em_falta.ora", true, "não encontrado"},
        {"hostil_12_src_ponto_ponto.ora", true, "inseguros"},
        {"hostil_13_src_absoluto.ora", true, "inseguros"},
        {"hostil_14_png_corrompido.ora", true, "corrompida"},
        {"hostil_15_png_dimensoes_falsas.ora", true, "corrompida"},
        {"hostil_16_66_camadas.ora", true, "64"},
        {"hostil_17_memoria_acima_teto.ora", true, "teto de memória"},
        {"hostil_18_bomba_compressao.ora", true, "descompressão"},
        {"hostil_19_xy_enormes.ora", false, ""},
        {"hostil_20_opacidade_nan_negativa.ora", false, ""},
        {"hostil_21_composite_op_desconhecido.ora", false, ""}
    };

    for (const auto& tc : cases) {
        const QString path = tempDir.path() + "/" + tc.filename;
        golden::LayerStack stack(1, 1);
        QString errMsg;
        const bool ok = golden_app::loadLayerStackFromOra(stack, path, &errMsg);
        std::cout << "Testando: " << tc.filename.toStdString() << " -> ok=" << ok << " err='" << errMsg.toStdString() << "'\n";

        if (tc.shouldFail) {
            CHECK(!ok);
            CHECK(!errMsg.isEmpty());
            if (!tc.expectedErrSnippet.isEmpty()) {
                CHECK(errMsg.contains(tc.expectedErrSnippet, Qt::CaseInsensitive));
            }
        } else {
            CHECK(ok);
        }
    }

    std::cout << "test_ora_hostile: todos os 21 ficheiros hostis validados com total seguranca e sem falhas!\n";
    return 0;
}
