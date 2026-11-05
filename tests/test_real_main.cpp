#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QTest>
#include <QTemporaryDir>
#include <QFile>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"
#include "file_dialog_provider.h"
#include "check.h"

int main(int argc, char* argv[]) {
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }

    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    // Confirmar que o provider padrao gere com seguranca a ausencia de widget se necessario
    CHECK(qobject_cast<QApplication*>(QCoreApplication::instance()) != nullptr);

    // Configurar provider de teste para simular selecao de ficheiros
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    const QString testPngPath = tmpDir.path() + "/documento_teste.png";
    const QString testOraPath = tmpDir.path() + "/documento_projeto.ora";
    const QString testInsertPath = tmpDir.path() + "/imagem_inserir.png";

    // Criar uma imagem valida para abrir e inserir
    {
        QImage dummy(64, 64, QImage::Format_ARGB32_Premultiplied);
        dummy.fill(QColor(0, 120, 215));
        CHECK(dummy.save(testPngPath, "PNG"));
        CHECK(dummy.save(testInsertPath, "PNG"));
    }

    auto mockProvider = std::make_shared<MockFileDialogProvider>();
    mockProvider->nextOpenFile = testPngPath;
    mockProvider->nextSaveFile = testOraPath;
    GoldenCanvasItem::setFileDialogProvider(mockProvider);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    CHECK(window->title() == "Golden Paint");
    CHECK(app.applicationDisplayName() == "Golden Paint");
    CHECK(app.applicationName() == "Golden Paint");
    CHECK(!QGuiApplication::windowIcon().isNull());
    window->show();
    QCoreApplication::processEvents();

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);

    // 1. Abrir menu principal
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    CHECK(window->property("menuOpen").toBool());

    const auto clickButton = [window](const char* objName) {
        auto* btn = window->findChild<QQuickItem*>(objName);
        CHECK(btn != nullptr);
        const QPoint clickPos = btn->mapToScene(QPointF(btn->width() / 2, btn->height() / 2)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, clickPos);
        QCoreApplication::processEvents();
    };

    // 2. Clicar em btnMenuOpen com provider ativo: deve carregar o ficheiro real sem crash
    mockProvider->nextOpenFile = testPngPath;
    clickButton("btnMenuOpen");
    CHECK(canvasItem->currentFilePath() == testPngPath);
    CHECK(canvasItem->canvasWidth() == 64);
    CHECK(canvasItem->canvasHeight() == 64);

    // 3. Clicar em btnMenuInsert
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    mockProvider->nextOpenFile = testInsertPath;
    clickButton("btnMenuInsert");

    // 4. Clicar em btnMenuSaveAs -> altera seccao para saveAs
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuSaveAs");

    // 5. Clicar em btnSaveAsProject
    mockProvider->nextSaveFile = testOraPath;
    clickButton("btnSaveAsProject");
    CHECK(QFile::exists(testOraPath));

    // 6. Clicar em btnSaveAsImage
    const QString testExportPng = tmpDir.path() + "/exportado.png";
    mockProvider->nextSaveFile = testExportPng;
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnSaveAsImage");
    CHECK(QFile::exists(testExportPng));

    // 7. Clicar em btnMenuSave
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuSave");

    // 8. Clicar em btnMenuNew
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuNew");
    CHECK(canvasItem->currentFilePath().isEmpty());

    // 9. Teste de cancelamento: cancelar nos diálogos nativos nunca deve abrir modais internos
    mockProvider->nextOpenFile = QString();
    mockProvider->nextSaveFile = QString();

    auto* fileOpenModal = window->findChild<QQuickItem*>("fileOpenModal");
    CHECK(fileOpenModal != nullptr);
    auto* fileInsertModal = window->findChild<QQuickItem*>("fileInsertModal");
    CHECK(fileInsertModal != nullptr);
    auto* fileSaveModal = window->findChild<QQuickItem*>("fileSaveModal");
    CHECK(fileSaveModal != nullptr);

    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuOpen");
    CHECK(!fileOpenModal->isVisible());

    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuInsert");
    CHECK(!fileInsertModal->isVisible());

    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuSaveAs");
    clickButton("btnSaveAsImage");
    CHECK(!fileSaveModal->isVisible());

    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    clickButton("btnMenuSaveAs");
    clickButton("btnSaveAsProject");
    CHECK(!fileSaveModal->isVisible());

    // Limpar provider
    GoldenCanvasItem::setFileDialogProvider(nullptr);

    std::cout << "test_real_main: todos os botoes do menu e operacoes de ficheiro testadas com sucesso sem crash\n";
    return 0;
}

