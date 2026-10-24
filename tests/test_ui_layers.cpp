#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include <iostream>

#include "canvas_item.h"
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

    // 1. Alterna para o separador de camadas
    auto* btnTabLayers = window->findChild<QQuickItem*>("btnTabLayers");
    CHECK(btnTabLayers != nullptr);
    const QPoint tabPos = btnTabLayers->mapToScene(QPointF(btnTabLayers->width() / 2, btnTabLayers->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, tabPos);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 2);

    auto* layersPanel = window->findChild<QQuickItem*>("layersPanelLayout");
    CHECK(layersPanel != nullptr);
    CHECK(layersPanel->isVisible());

    // 2. Com uma camada única, o botão de eliminar deve estar desativado
    auto* btnDeleteLayer = window->findChild<QQuickItem*>("btnDeleteLayer");
    CHECK(btnDeleteLayer != nullptr);
    CHECK(canvasItem->layerCount() == 1);
    CHECK(!btnDeleteLayer->isEnabled());

    // Clicar no botão desativado não deve remover a camada
    const QPoint delPos = btnDeleteLayer->mapToScene(QPointF(btnDeleteLayer->width() / 2, btnDeleteLayer->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, delPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerCount() == 1);

    // 3. Adiciona nova camada através do botão (+)
    auto* btnAddLayer = window->findChild<QQuickItem*>("btnAddLayer");
    CHECK(btnAddLayer != nullptr);
    const QPoint addPos = btnAddLayer->mapToScene(QPointF(btnAddLayer->width() / 2, btnAddLayer->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, addPos);
    QCoreApplication::processEvents();

    CHECK(canvasItem->layerCount() == 2);
    CHECK(canvasItem->activeLayerIndex() == 1);
    CHECK(btnDeleteLayer->isEnabled());

    // 4. Ordem da lista: topo da lista corresponde ao topo da pilha (camada visual 0 é a camada 1)
    const auto list = canvasItem->layersList();
    CHECK(list.size() == 2);
    const auto topMap = list.at(0).toMap();
    CHECK(topMap["index"].toInt() == 1);
    CHECK(topMap["visualIndex"].toInt() == 0);
    CHECK(!topMap["thumbnailUrl"].toString().isEmpty());
    const QString thumbUrl = topMap["thumbnailUrl"].toString();
    CHECK(thumbUrl.startsWith("data:image/png;base64,"));
    const QByteArray base64Data = thumbUrl.mid(QString("data:image/png;base64,").length()).toLatin1();
    QImage decodedThumb;
    CHECK(decodedThumb.loadFromData(QByteArray::fromBase64(base64Data), "PNG"));
    CHECK(decodedThumb.width() == 48);
    CHECK(decodedThumb.height() == 48);
    CHECK(decodedThumb.pixelColor(0, 0) == QColor("#FFFFFF"));
    CHECK(decodedThumb.pixelColor(6, 0) == QColor("#E4E6E8"));

    // 5. Desenhar na nova camada ativa e verificar atualização cirúrgica
    auto toWindowPoint = [&](int cx, int cy) -> QPoint {
        return canvasItem->mapToScene(QPointF(cx, cy)).toPoint();
    };

    const QPoint p1 = toWindowPoint(150, 150);
    const QPoint p2 = toWindowPoint(155, 155);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, p1);
    QTest::mouseMove(window, p2);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, p2);
    QCoreApplication::processEvents();

    CHECK(canvasItem->pixelColor(150, 150) == canvasItem->activeColor());
    CHECK(!canvasItem->lastStrokeRecomposedFull());
    CHECK(canvasItem->lastCompositePixelCount() < canvasItem->canvasWidth() * canvasItem->canvasHeight());

    // 6. Testar visibilidade e regra de camada oculta
    CHECK(!canvasItem->isActiveLayerHidden());
    auto* bannerHidden = window->findChild<QQuickItem*>("bannerHiddenLayer");
    CHECK(bannerHidden != nullptr);
    CHECK(!bannerHidden->isVisible());

    // Oculta a camada ativa
    canvasItem->toggleLayerVisibility(canvasItem->activeLayerIndex());
    QCoreApplication::processEvents();
    CHECK(canvasItem->isActiveLayerHidden());
    CHECK(bannerHidden->isVisible());

    // Com a camada oculta, a cor desenhada não deve estar na composição (volta ao fundo branco)
    CHECK(canvasItem->pixelColor(150, 150) == QColor(255, 255, 255, 255));

    // Cursor sobre o canvas deve ser ForbiddenCursor
    auto* canvasMouseArea = window->findChild<QQuickItem*>("canvasMouseArea");
    CHECK(canvasMouseArea != nullptr);
    CHECK(canvasMouseArea->property("cursorShape").toInt() == Qt::ForbiddenCursor);

    // Tentativa de pintar na camada oculta não altera píxeis
    const QPoint pBlocked1 = toWindowPoint(180, 180);
    const QPoint pBlocked2 = toWindowPoint(185, 185);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, pBlocked1);
    QTest::mouseMove(window, pBlocked2);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, pBlocked2);
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(180, 180) == QColor(255, 255, 255, 255));

    // Reativa a visibilidade da camada
    canvasItem->toggleLayerVisibility(canvasItem->activeLayerIndex());
    QCoreApplication::processEvents();
    CHECK(!canvasItem->isActiveLayerHidden());
    CHECK(!bannerHidden->isVisible());
    CHECK(canvasItem->pixelColor(150, 150) == canvasItem->activeColor());
    CHECK(canvasItem->pixelColor(180, 180) == QColor(255, 255, 255, 255));

    // 7. Testar deslizador de opacidade e modo de mistura
    auto* layerOpacitySlider = window->findChild<QQuickItem*>("layerOpacitySlider");
    CHECK(layerOpacitySlider != nullptr);
    layerOpacitySlider->setProperty("value", 50);
    canvasItem->setActiveLayerOpacity(50);
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerOpacity() == 50);

    auto* layerBlendModeCombo = window->findChild<QQuickItem*>("layerBlendModeCombo");
    CHECK(layerBlendModeCombo != nullptr);
    canvasItem->setActiveLayerBlendMode(1); // Multiplicar
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerBlendMode() == 1);

    // 8. Testar renomeação de camada com eventos reais de teclado (Escape e Return)
    auto* layersListView = window->findChild<QQuickItem*>("layersListView");
    CHECK(layersListView != nullptr);
    auto* contentItem = layersListView->property("contentItem").value<QQuickItem*>();
    CHECK(contentItem != nullptr);

    QQuickItem* layerDelegateItem = nullptr;
    for (auto* item : contentItem->childItems()) {
        if (item->objectName() == "layerItem_1") {
            layerDelegateItem = item;
            break;
        }
    }
    CHECK(layerDelegateItem != nullptr);
    auto* layerNameInput = layerDelegateItem->findChild<QQuickItem*>("layerNameInput");
    CHECK(layerNameInput != nullptr);

    const QString nomeInicial = canvasItem->activeLayerName();
    const bool undoInicial = canvasItem->canUndo();

    // Ativa edição em linha
    layerDelegateItem->setProperty("isEditingName", true);
    layerNameInput->setProperty("text", "TentativaCancelada");
    layerNameInput->forceActiveFocus();
    QCoreApplication::processEvents();

    // Premir Escape com evento real: cancela e repõe o nome anterior sem histórico
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();

    CHECK(!layerDelegateItem->property("isEditingName").toBool());
    CHECK(canvasItem->activeLayerName() == nomeInicial);
    CHECK(canvasItem->canUndo() == undoInicial);

    // Ativa edição e tenta nome vazio ou só com espaços: premir Return repõe nome anterior
    layerDelegateItem->setProperty("isEditingName", true);
    layerNameInput->setProperty("text", "   ");
    layerNameInput->forceActiveFocus();
    QCoreApplication::processEvents();

    QTest::keyClick(window, Qt::Key_Return);
    QCoreApplication::processEvents();

    CHECK(!layerDelegateItem->property("isEditingName").toBool());
    CHECK(canvasItem->activeLayerName() == nomeInicial);
    CHECK(canvasItem->canUndo() == undoInicial);

    // Ativa edição e confirma novo nome com Return: atualiza modelo e cria passo no histórico
    layerDelegateItem->setProperty("isEditingName", true);
    layerNameInput->setProperty("text", "Trabalho");
    layerNameInput->forceActiveFocus();
    QCoreApplication::processEvents();

    QTest::keyClick(window, Qt::Key_Return);
    QCoreApplication::processEvents();

    // Com a alteração de modelo, os delegates foram recriados
    QQuickItem* newLayerDelegate = nullptr;
    for (auto* item : contentItem->childItems()) {
        if (item->objectName() == "layerItem_1") {
            newLayerDelegate = item;
            break;
        }
    }
    CHECK(newLayerDelegate != nullptr);
    CHECK(!newLayerDelegate->property("isEditingName").toBool());
    CHECK(canvasItem->activeLayerName() == "Trabalho");
    CHECK(canvasItem->canUndo());

    // Desfazer (Ctrl+Z) repõe o nome original
    canvasItem->undo();
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerName() == nomeInicial);

    // Refazer volta a aplicar o nome
    canvasItem->redo();
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerName() == "Trabalho");

    // 9. Duplicar, subir, descer e fundir camadas
    auto* btnDuplicateLayer = window->findChild<QQuickItem*>("btnDuplicateLayer");
    CHECK(btnDuplicateLayer != nullptr);
    const QPoint dupPos = btnDuplicateLayer->mapToScene(QPointF(btnDuplicateLayer->width() / 2, btnDuplicateLayer->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, dupPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerCount() == 3);

    auto* btnMoveLayerDown = window->findChild<QQuickItem*>("btnMoveLayerDown");
    CHECK(btnMoveLayerDown != nullptr);
    const QPoint downPos = btnMoveLayerDown->mapToScene(QPointF(btnMoveLayerDown->width() / 2, btnMoveLayerDown->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, downPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerIndex() == 1);

    auto* btnMoveLayerUp = window->findChild<QQuickItem*>("btnMoveLayerUp");
    CHECK(btnMoveLayerUp != nullptr);
    const QPoint upPos = btnMoveLayerUp->mapToScene(QPointF(btnMoveLayerUp->width() / 2, btnMoveLayerUp->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, upPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerIndex() == 2);

    auto* btnMergeLayerDown = window->findChild<QQuickItem*>("btnMergeLayerDown");
    CHECK(btnMergeLayerDown != nullptr);
    const QPoint mergePos = btnMergeLayerDown->mapToScene(QPointF(btnMergeLayerDown->width() / 2, btnMergeLayerDown->height() / 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, mergePos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerCount() == 2);

    // 10. Eliminar camada ativa
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, delPos);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerCount() == 1);
    CHECK(!btnDeleteLayer->isEnabled());

    // 11. Caso limite: suportar até 64 camadas sem quebras
    for (int i = 0; i < 63; ++i) {
        canvasItem->addLayer();
    }
    CHECK(canvasItem->layerCount() == 64);
    CHECK(canvasItem->layersList().size() == 64);

    std::cout << "test_ui_layers: testes de interface de camadas concluidos com sucesso\n";
    return 0;
}
