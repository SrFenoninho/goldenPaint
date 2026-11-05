#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QTest>
#include <QTemporaryDir>
#include <iostream>

#include "canvas_item.h"
#include "file_dialog_provider.h"
#include "check.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QGuiApplication app(argc, argv);

    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));

    CHECK(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);

    window->show();
    CHECK(window->isVisible());

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);
    CHECK(!canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    // 1. Desenho e atalhos Ctrl+Z / Ctrl+Y
    const QPoint pStart = canvasItem->mapToScene(QPointF(100, 100)).toPoint();
    const QPoint pEnd = canvasItem->mapToScene(QPointF(150, 100)).toPoint();

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pStart);
    QTest::mouseMove(window, pEnd);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pEnd);
    QCoreApplication::processEvents();

    CHECK(canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->canUndo());
    CHECK(canvasItem->canRedo());

    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canUndo());
    CHECK(!canvasItem->canRedo());

    // 2. Integração com modais de ficheiro e aviso de achatamento
    QTemporaryDir tempDir;
    CHECK(tempDir.isValid());
    const QString dirPath = tempDir.path();

    auto* fileSaveModal = window->findChild<QQuickItem*>("fileSaveModal");
    CHECK(fileSaveModal != nullptr);
    auto* fileOpenModal = window->findChild<QQuickItem*>("fileOpenModal");
    CHECK(fileOpenModal != nullptr);
    auto* dialogConfirmFlatten = window->findChild<QQuickItem*>("dialogConfirmFlatten");
    CHECK(dialogConfirmFlatten != nullptr);

    auto* inputSavePath = window->findChild<QQuickItem*>("inputSavePath");
    CHECK(inputSavePath != nullptr);
    auto* inputOpenPath = window->findChild<QQuickItem*>("inputOpenPath");
    CHECK(inputOpenPath != nullptr);

    auto* btnSaveConfirm = window->findChild<QQuickItem*>("btnSaveConfirm");
    CHECK(btnSaveConfirm != nullptr);
    auto* btnCancelFlatten = window->findChild<QQuickItem*>("btnCancelFlatten");
    CHECK(btnCancelFlatten != nullptr);
    auto* btnConfirmFlatten = window->findChild<QQuickItem*>("btnConfirmFlatten");
    CHECK(btnConfirmFlatten != nullptr);

    // Adiciona uma segunda camada
    canvasItem->addLayer();
    CHECK(canvasItem->layerCount() == 2);

    // Validação da interface dos modais isolados
    QMetaObject::invokeMethod(fileSaveModal, "openWithDefault", Q_ARG(QVariant, "projeto.ora"));
    CHECK(fileSaveModal->isVisible());
    CHECK(inputSavePath->property("text").toString().endsWith(".ora"));
    QMetaObject::invokeMethod(fileSaveModal, "close");
    CHECK(!fileSaveModal->isVisible());

    QMetaObject::invokeMethod(fileOpenModal, "open");
    CHECK(fileOpenModal->isVisible());
    QMetaObject::invokeMethod(fileOpenModal, "close");
    CHECK(!fileOpenModal->isVisible());

    // Configurar fornecedor nativo de teste
    auto mockProvider = std::make_shared<MockFileDialogProvider>();
    GoldenCanvasItem::setFileDialogProvider(mockProvider);

    auto* btnMenu = window->findChild<QQuickItem*>("btnMenu");
    CHECK(btnMenu != nullptr);
    const QPoint btnMenuPos = btnMenu->mapToScene(QPointF(btnMenu->width() / 2, btnMenu->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();

    auto* btnMenuSaveAs = window->findChild<QQuickItem*>("btnMenuSaveAs");
    CHECK(btnMenuSaveAs != nullptr);
    const QPoint btnSaveAsPos = btnMenuSaveAs->mapToScene(QPointF(btnMenuSaveAs->width() / 2, btnMenuSaveAs->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnSaveAsPos);
    QCoreApplication::processEvents();

    auto* btnSaveAsImage = window->findChild<QQuickItem*>("btnSaveAsImage");
    auto* btnSaveAsProject = window->findChild<QQuickItem*>("btnSaveAsProject");
    CHECK(btnSaveAsImage != nullptr && btnSaveAsImage->isVisible());
    CHECK(btnSaveAsProject != nullptr && btnSaveAsProject->isVisible());

    // Tenta guardar em formato PNG (com várias camadas): tem de abrir aviso de achatamento
    const QString testPngPath = dirPath + "/teste_interface_achatamento.png";
    mockProvider->nextSaveFile = testPngPath;

    const QPoint btnSaveImagePos = btnSaveAsImage->mapToScene(QPointF(btnSaveAsImage->width() / 2, btnSaveAsImage->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnSaveImagePos);
    QCoreApplication::processEvents();

    CHECK(dialogConfirmFlatten->isVisible());

    // Clicar em Cancelar no aviso de achatamento cancela a gravação
    const QPoint btnCancelFlatPos = btnCancelFlatten->mapToScene(QPointF(btnCancelFlatten->width() / 2, btnCancelFlatten->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnCancelFlatPos);
    QCoreApplication::processEvents();

    CHECK(!dialogConfirmFlatten->isVisible());
    CHECK(!QFile::exists(testPngPath));

    // Clica novamente em Guardar como Imagem e desta vez confirma o achatamento
    mockProvider->nextSaveFile = testPngPath;
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnSaveImagePos);
    QCoreApplication::processEvents();
    CHECK(dialogConfirmFlatten->isVisible());

    const QPoint btnConfirmFlatPos = btnConfirmFlatten->mapToScene(QPointF(btnConfirmFlatten->width() / 2, btnConfirmFlatten->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnConfirmFlatPos);
    QCoreApplication::processEvents();

    CHECK(!dialogConfirmFlatten->isVisible());
    CHECK(QFile::exists(testPngPath));
    // Guardar em PNG com várias camadas não altera o caminho do documento ativo
    CHECK(canvasItem->currentFilePath() != testPngPath);

    // Agora guarda em .ora através do menu Guardar como Projeto
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnSaveAsPos);
    QCoreApplication::processEvents();

    const QString testOraPath = dirPath + "/projeto_interface.ora";
    mockProvider->nextSaveFile = testOraPath;

    const QPoint btnSaveProjectPos = btnSaveAsProject->mapToScene(QPointF(btnSaveAsProject->width() / 2, btnSaveAsProject->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnSaveProjectPos);
    QCoreApplication::processEvents();

    // Guardar em .ora com várias camadas NÃO apresenta aviso de achatamento
    CHECK(!dialogConfirmFlatten->isVisible());
    CHECK(QFile::exists(testOraPath));
    CHECK(canvasItem->currentFilePath() == testOraPath);

    // Aciona Guardar com atalho Ctrl+S tendo já caminho associado: grava diretamente
    QTest::keyClick(window, Qt::Key_S, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(QFile::exists(testOraPath));

    // Abre o ficheiro .ora através do menu Abrir
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnMenuPos);
    QCoreApplication::processEvents();

    auto* btnMenuOpen = window->findChild<QQuickItem*>("btnMenuOpen");
    CHECK(btnMenuOpen != nullptr);
    mockProvider->nextOpenFile = testOraPath;
    const QPoint btnOpenMenuPos = btnMenuOpen->mapToScene(QPointF(btnMenuOpen->width() / 2, btnMenuOpen->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, btnOpenMenuPos);
    QCoreApplication::processEvents();

    CHECK(canvasItem->currentFilePath() == testOraPath);
    CHECK(canvasItem->layerCount() == 2);
    CHECK(!canvasItem->canUndo());

    GoldenCanvasItem::setFileDialogProvider(nullptr);

    std::cout << "test_app_offscreen: simulacao com eventos reais de rato e teclado concluida com sucesso\n";
    return 0;
}
