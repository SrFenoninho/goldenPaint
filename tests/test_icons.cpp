#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QFile>
#include <iostream>
#include <string>

#include "canvas_item.h"
#include "check.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);

    // 1. Validacao de ficheiros de ativos TrueType, LICENSE e THIRD_PARTY
    // Conta: O ficheiro Phosphor.ttf tem de estar presente e ter tamanho superior a 100 KB (medido: ~478 KB).
    QFile fontFile(":/assets/Phosphor.ttf");
    CHECK(fontFile.exists());
    CHECK(fontFile.size() > 100000);

#ifndef REPO_SOURCE_DIR
#define REPO_SOURCE_DIR "."
#endif

    QFile licenseFile(QStringLiteral(REPO_SOURCE_DIR) + "/src/app/assets/LICENSE");
    CHECK(licenseFile.exists());
    CHECK(licenseFile.open(QIODevice::ReadOnly));
    const QString licenseText = QString::fromUtf8(licenseFile.readAll());
    CHECK(licenseText.contains("MIT License"));

    QFile thirdPartyFile(QStringLiteral(REPO_SOURCE_DIR) + "/THIRD_PARTY");
    CHECK(thirdPartyFile.exists());
    CHECK(thirdPartyFile.open(QIODevice::ReadOnly));
    const QString tpText = QString::fromUtf8(thirdPartyFile.readAll());
    CHECK(tpText.contains("Phosphor"));
    CHECK(tpText.contains("MIT"));

    // 2. Carregamento QML com FontLoader sem modulos adicionais
    registerGoldenPaintTypes();
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);

    // 3. Verificacao de substituicao de caracteres provisorios por codigos Phosphor
    const auto checkButtonIcon = [window](const char* objName, const QString& expectedUnicode) {
        auto* item = window->findChild<QObject*>(objName);
        CHECK(item != nullptr);
        const QString text = item->property("text").toString();
        // Conta: O texto do botao deve corresponder exatamente ao glifo unicode da fonte Phosphor.
        CHECK(text == expectedUnicode);
    };

    // Desfazer (\ue014), refazer (\ue016) e historico (\ue1a0)
    checkButtonIcon("btnUndo", QString(QChar(0xE014)));
    checkButtonIcon("btnRedo", QString(QChar(0xE016)));
    checkButtonIcon("btnHistory", QString(QChar(0xE1A0)));

    // 7 Separadores principais da barra superior (Phosphor + SVG)
    const auto checkTabIcon = [window](const char* objName, const QString& expectedUnicode) {
        auto* item = window->findChild<QObject*>(objName);
        CHECK(item != nullptr);
        const QString glyph = item->property("iconGlyph").toString();
        CHECK(glyph == expectedUnicode);
    };
    const auto checkSvgIcon = [window](const char* objName, const QString& expectedQrcUrl) {
        auto* item = window->findChild<QQuickItem*>(objName);
        CHECK(item != nullptr);
        const QString src = item->property("iconSource").toUrl().toString();
        CHECK(src == expectedQrcUrl);
        QString qrcPath = expectedQrcUrl;
        qrcPath.replace(QStringLiteral("qrc:/"), QStringLiteral(":/"));
        QFile svgFile(qrcPath);
        CHECK(svgFile.exists() && svgFile.size() > 100);
        bool foundReadyImage = false;
        const auto imgs = item->findChildren<QQuickItem*>();
        for (auto* child : imgs) {
            if (child->inherits("QQuickImage") &&
                child->property("source").toUrl().toString() == expectedQrcUrl) {
                CHECK(child->property("status").toInt() == 1);
                foundReadyImage = true;
                break;
            }
        }
        CHECK(foundReadyImage);
    };

    checkTabIcon("btnTabBrushes", QString(QChar(0xE6F0)));
    checkSvgIcon("btnTabShapes", QStringLiteral("qrc:/assets/icons/brancos/formas-2d.svg"));
    checkSvgIcon("btnTabStickers", QStringLiteral("qrc:/assets/icons/brancos/autocolagem.svg"));
    checkSvgIcon("btnTabText", QStringLiteral("qrc:/assets/icons/brancos/texto.svg"));
    checkSvgIcon("btnTabEffects", QStringLiteral("qrc:/assets/icons/brancos/efeitos.svg"));
    checkTabIcon("btnTabCanvas", QString(QChar(0xE626)));
    checkTabIcon("btnTabLayers", QString(QChar(0xE466)));

    // Rotacao e inversao
    checkButtonIcon("btnRotateLeft", QString(QChar(0xE038)));
    checkButtonIcon("btnRotateRight", QString(QChar(0xE036)));
    checkButtonIcon("btnFlipHorizontal", QString(QChar(0xED6A)));
    checkButtonIcon("btnFlipVertical", QString(QChar(0xED6C)));

    // Camadas
    checkButtonIcon("btnAddLayer", QString(QChar(0xE3D4)));
    checkButtonIcon("btnMoveLayerUp", QString::fromUtf8("\xEE\x84\xBC"));
    checkButtonIcon("btnMoveLayerDown", QString::fromUtf8("\xEE\x84\xB6"));
    checkButtonIcon("btnDuplicateLayer", QString::fromUtf8("\xEE\x87\x8A"));
    checkButtonIcon("btnMergeLayerDown", QString::fromUtf8("\xEE\x81\x9C"));
    checkButtonIcon("btnDeleteLayer", QString::fromUtf8("\xEE\x92\xA6"));

    // Zoom
    checkButtonIcon("btnZoomOut", QString::fromUtf8("\xEE\x8C\x8E"));
    checkButtonIcon("btnZoomIn", QString::fromUtf8("\xEE\x8C\x90"));
    checkButtonIcon("btnZoomFit", QString(QChar(0xE1D0)));

    // Ferramentas
    checkButtonIcon("btnToolSelect", QString::fromUtf8("\xEE\x9A\x9A"));
    checkButtonIcon("btnToolEyeDropper", QString::fromUtf8("\xEE\x95\xA8"));
    checkButtonIcon("btnAddColor", QString(QChar(0xE3D4)));
    checkButtonIcon("btnCloseHistory", QString(QChar(0xE4F6)));

    // 10 ferramentas da grelha de BrushesPanel.qml (icones SVG coloridos)
    checkSvgIcon("btnToolMarker", QStringLiteral("qrc:/assets/icons/coloridos/tinteiro.svg"));
    checkSvgIcon("btnToolCalligraphy", QStringLiteral("qrc:/assets/icons/coloridos/aparo.svg"));
    checkSvgIcon("btnToolOilBrush", QStringLiteral("qrc:/assets/icons/coloridos/pincel-chato.svg"));
    checkSvgIcon("btnToolWatercolor", QStringLiteral("qrc:/assets/icons/coloridos/pincel-redondo.svg"));
    checkSvgIcon("btnToolPixelPen", QStringLiteral("qrc:/assets/icons/coloridos/ponta-fina.svg"));
    checkSvgIcon("btnToolGraphitePencil", QStringLiteral("qrc:/assets/icons/coloridos/lapis.svg"));
    checkSvgIcon("btnToolEraser", QStringLiteral("qrc:/assets/icons/coloridos/borracha.svg"));
    checkSvgIcon("btnToolCrayon", QStringLiteral("qrc:/assets/icons/coloridos/giz-de-cera.svg"));
    checkSvgIcon("btnToolSprayCan", QStringLiteral("qrc:/assets/icons/coloridos/spray.svg"));
    checkSvgIcon("btnToolFill", QStringLiteral("qrc:/assets/icons/coloridos/balde-tinta.svg"));

    // Confirmar ausencia de desenhos manuais Canvas nos 10 botoes
    const char* brushGridNames[] = {
        "btnToolMarker", "btnToolCalligraphy", "btnToolOilBrush", "btnToolWatercolor", "btnToolPixelPen",
        "btnToolGraphitePencil", "btnToolEraser", "btnToolCrayon", "btnToolSprayCan", "btnToolFill"
    };
    for (const char* bName : brushGridNames) {
        auto* btnObj = window->findChild<QQuickItem*>(bName);
        CHECK(btnObj != nullptr);
        for (auto* child : btnObj->childItems()) {
            CHECK(!child->inherits("QQuickCanvasItem"));
        }
    }

    // 4. Teste recursivo que percorre a hierarquia de botoes
    const auto items = window->findChildren<QQuickItem*>();
    int buttonCount = 0;
    for (auto* it : items) {
        if (it->inherits("QQuickAbstractButton")) {
            const QString bText = it->property("text").toString();
            if (bText.isEmpty()) {
                std::cerr << "FALHA: Botao sem icone/rotulo: " << it->objectName().toStdString() << "\n";
            }
            CHECK(!bText.isEmpty());
            buttonCount++;
        }
    }
    // Conta: O numero total de botoes inspecionados na arvore deve ser superior a 15 (medido: >= 18).
    CHECK(buttonCount >= 15);

    // 5. Validacao dos 8 glifos e geometria do MainMenuOverlay
    const auto checkNavGlyph = [window](const char* objName, const QString& expectedGlyph) {
        auto* item = window->findChild<QObject*>(objName);
        CHECK(item != nullptr);
        const QString glyph = item->property("iconGlyph").toString();
        CHECK(glyph == expectedGlyph);
    };

    checkNavGlyph("btnMenuBack", QString(QChar(0xE058)));
    checkNavGlyph("btnMenuNew", QString(QChar(0xE236)));
    checkNavGlyph("btnMenuOpen", QString(QChar(0xE256)));
    checkNavGlyph("btnMenuInsert", QString(QChar(0xE2CC)));
    checkNavGlyph("btnMenuSave", QString(QChar(0xE248)));
    checkNavGlyph("btnMenuSaveAs", QString(QChar(0xEAF4)));

    auto* btnSaveAsImage = window->findChild<QQuickItem*>("btnSaveAsImage");
    CHECK(btnSaveAsImage != nullptr);
    CHECK(btnSaveAsImage->width() == 112);
    CHECK(btnSaveAsImage->height() == 112);

    auto* btnSaveAsProject = window->findChild<QQuickItem*>("btnSaveAsProject");
    CHECK(btnSaveAsProject != nullptr);
    CHECK(btnSaveAsProject->width() == 112);
    CHECK(btnSaveAsProject->height() == 112);

    // Encontrar os textos de icone interiores nos cartoes de 112x112
    const auto findInnerGlyphText = [](QQuickItem* parentItem) -> QString {
        const auto children = parentItem->findChildren<QQuickItem*>();
        for (auto* child : children) {
            if (child->inherits("QQuickText")) {
                const QString t = child->property("text").toString();
                if (t.size() == 1 && t.at(0).unicode() >= 0xE000) {
                    return t;
                }
            }
        }
        return QString();
    };

    CHECK(findInnerGlyphText(btnSaveAsImage) == QString(QChar(0xE2CA)));
    CHECK(findInnerGlyphText(btnSaveAsProject) == QString(QChar(0xE466)));

    // 6. Validacao do icone da aplicacao GoldenPaint.png
    QFile appIconFile(":/assets/GoldenPaint.png");
    CHECK(appIconFile.exists());
    CHECK(appIconFile.size() > 1000);

    std::cout << "test_icons: todos os icones Phosphor validados com sucesso (" << buttonCount << " botoes verificados)\n";
    return 0;
}
