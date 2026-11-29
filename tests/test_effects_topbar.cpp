#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QtTest/QTest>
#include <iostream>
#include <vector>

#include "canvas_item.h"
#include "check.h"
#include "golden/effects.h"

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QQuickItem* findVisualItem(QQuickItem* root, const QString& name) {
    if (!root) {
        return nullptr;
    }
    if (root->objectName() == name) {
        return root;
    }
    const auto children = root->childItems();
    for (QQuickItem* child : children) {
        if (QQuickItem* found = findVisualItem(child, name)) {
            return found;
        }
    }
    return nullptr;
}

void clickItem(QQuickWindow* win, QQuickItem* item) {
    CHECK(item != nullptr);
    CHECK(item->isVisible());
    const QPointF scenePos = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5));
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, scenePos.toPoint());
    QCoreApplication::processEvents();
}

void testW3cColorMatrices() {
    const golden::Color sample{100, 150, 50, 255};

    // Sepia W3C (https://www.w3.org/TR/filter-effects-1/#sepiaEquivalent):
    // R' = 0.393*100 + 0.769*150 + 0.189*50 = 39.3 + 115.35 + 9.45 = 164.1 => 164
    // G' = 0.349*100 + 0.686*150 + 0.168*50 = 34.9 + 102.90 + 8.40 = 146.2 => 146
    // B' = 0.272*100 + 0.534*150 + 0.131*50 = 27.2 + 80.10 + 6.55 = 113.85 => 114
    const golden::Color sepia100 = golden::applyEffectColor(sample, golden::EffectPreset::Sepia, 1.0f);
    CHECK(sepia100 == (golden::Color{164, 146, 114, 255}));

    // Sepia W3C sobre branco puro (255, 255, 255):
    // R' = min(1.0, 1.351)*255 = 255; G' = min(1.0, 1.203)*255 = 255; B' = 0.937*255 = 238.935 => 239.
    const golden::Color sepiaWhite = golden::applyEffectColor({255, 255, 255, 255}, golden::EffectPreset::Sepia, 1.0f);
    CHECK(sepiaWhite == (golden::Color{255, 255, 239, 255}));

    // Sepia W3C a 50 % sobre (100, 150, 50):
    // outR = 0.5*100 + 0.5*164.1 = 132.05 => 132
    // outG = 0.5*150 + 0.5*146.2 = 148.10 => 148
    // outB = 0.5*50  + 0.5*113.85 = 81.925 => 82
    const golden::Color sepia50 = golden::applyEffectColor(sample, golden::EffectPreset::Sepia, 0.5f);
    CHECK(sepia50 == (golden::Color{132, 148, 82, 255}));

    // Monocromatico W3C Rec.709 (0.2126, 0.7152, 0.0722):
    // Y = 0.2126*100 + 0.7152*150 + 0.0722*50 = 21.26 + 107.28 + 3.61 = 132.15 => 132
    const golden::Color mono100 = golden::applyEffectColor(sample, golden::EffectPreset::Monochrome, 1.0f);
    CHECK(mono100 == (golden::Color{132, 132, 132, 255}));

    // Inversao W3C sobre (40, 120, 200, 180):
    // R' = 255 - 40 = 215; G' = 255 - 120 = 135; B' = 255 - 200 = 55; A' = 180.
    const golden::Color inv100 = golden::applyEffectColor({40, 120, 200, 180}, golden::EffectPreset::Invert, 1.0f);
    CHECK(inv100 == (golden::Color{215, 135, 55, 180}));

    // Inversao a 50 % sobre (40, 120, 200, 255): 0.5*c + 0.5*(255 - c) = 127.5 => 128 nos tres canais.
    const golden::Color inv50 = golden::applyEffectColor({40, 120, 200, 255}, golden::EffectPreset::Invert, 0.5f);
    CHECK(inv50 == (golden::Color{128, 128, 128, 255}));

    // Identidade exata a 0 % para todos os 16 filtros e distincao par a par a 100 %
    golden::Canvas refCanvas(8, 8, {0, 0, 0, 255});
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            refCanvas.setPixel(x, y, {
                static_cast<uint8_t>(20 + x * 28),
                static_cast<uint8_t>(30 + y * 26),
                static_cast<uint8_t>(210 - x * 12 - y * 10),
                255
            });
        }
    }
    const auto origBytes = refCanvas.rawData();

    std::vector<std::vector<uint8_t>> outputs100;
    for (int i = 0; i < golden::kEffectPresetCount; ++i) {
        const auto preset = static_cast<golden::EffectPreset>(i);
        golden::Canvas cZero = refCanvas;
        golden::applyEffect(cZero, preset, 0.0f);
        CHECK(cZero.rawData() == origBytes);

        golden::Canvas cFull = refCanvas;
        golden::applyEffect(cFull, preset, 1.0f);
        if (preset == golden::EffectPreset::Normal) {
            CHECK(cFull.rawData() == origBytes);
        } else {
            CHECK(cFull.rawData() != origBytes);
        }
        outputs100.push_back(cFull.rawData());
    }

    // Conta: 16 filtros predefinidos => C(16, 2) = 16 * 15 / 2 = 120 pares distintos.
    int distinctPairs = 0;
    for (size_t i = 0; i < outputs100.size(); ++i) {
        for (size_t j = i + 1; j < outputs100.size(); ++j) {
            if (outputs100[i] != outputs100[j]) {
                distinctPairs++;
            }
        }
    }
    CHECK(distinctPairs == 120);
}

void testEffectsPanelAndTopBarNavigation() {
    registerGoldenPaintTypes();
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* win = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(win != nullptr);
    win->show();
    CHECK(QTest::qWaitForWindowExposed(win));

    auto* canvas = win->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvas != nullptr);

    // 1. Verificar ordem exata dos 8 separadores principais de docs/funcionalidades.md e icones Phosphor
    const char* orderedTabs[8] = {
        "btnMenu",
        "btnTabBrushes",
        "btnTabShapes",
        "btnTabStickers",
        "btnTabText",
        "btnTabEffects",
        "btnTabCanvas",
        "btnTabLayers"
    };

    qreal prevX = -1.0;
    for (int i = 0; i < 8; ++i) {
        auto* btn = findVisualItem(win->contentItem(), QString::fromUtf8(orderedTabs[i]));
        CHECK(btn != nullptr);
        CHECK(btn->isVisible());
        const QString iconSrc = btn->property("iconSource").toUrl().toString();
        if (!iconSrc.isEmpty()) {
            CHECK(iconSrc.startsWith(QStringLiteral("qrc:/assets/icons/")));
        } else {
            const QString glyph = btn->property("iconGlyph").toString();
            CHECK(glyph.size() == 1);
            const ushort code = glyph.at(0).unicode();
            CHECK(code >= 0xE000 && code <= 0xF8FF);
        }

        const qreal sceneX = btn->mapToScene(QPointF(0, 0)).x();
        CHECK(sceneX > prevX);
        prevX = sceneX;
    }

    // Verificar tambem Selecionar, Laco, Recortar, Anular, Refazer e Historico na barra superior
    const char* globalButtons[6] = {
        "btnToolSelect", "btnToolLasso", "btnToolCrop", "btnUndo", "btnRedo", "btnHistory"
    };
    for (const char* gb : globalButtons) {
        auto* item = findVisualItem(win->contentItem(), QString::fromUtf8(gb));
        CHECK(item != nullptr);
        CHECK(item->isVisible());
        const QString txt = item->property("text").toString();
        CHECK(txt.size() == 1);
        CHECK(txt.at(0).unicode() >= 0xE000 && txt.at(0).unicode() <= 0xF8FF);
    }

    // 2. Navegacao completa entre separadores com cliques reais QTest
    struct TabExpectation {
        const char* tabButton;
        int expectedActiveTab;
        const char* panelObjectName;
    };
    const TabExpectation navSequence[7] = {
        {"btnTabShapes", 4, "shapesPanelLayout"},
        {"btnTabStickers", 5, "stickersPanel"},
        {"btnTabText", 3, "textPanelLayout"},
        {"btnTabEffects", 6, "effectsPanel"},
        {"btnTabCanvas", 1, "canvasPanelLayout"},
        {"btnTabLayers", 2, "layersPanelLayout"},
        {"btnTabBrushes", 0, "brushesPanelLayout"}
    };

    for (const auto& step : navSequence) {
        auto* btn = findVisualItem(win->contentItem(), QString::fromUtf8(step.tabButton));
        clickItem(win, btn);
        CHECK(win->property("activeTab").toInt() == step.expectedActiveTab);
        auto* panel = findVisualItem(win->contentItem(), QString::fromUtf8(step.panelObjectName));
        CHECK(panel != nullptr && panel->isVisible());
    }

    // Menu abrir e regressar
    clickItem(win, findVisualItem(win->contentItem(), "btnMenu"));
    CHECK(win->property("menuOpen").toBool());
    clickItem(win, findVisualItem(win->contentItem(), "btnMenuBack"));
    CHECK(!win->property("menuOpen").toBool());

    // 3. Painel de Efeitos: grelha 4x4 (16 amostras), pre-visualizacao nao destrutiva, Aplicar e Undo/Redo
    canvas->newDocument(64, 64);
    canvas->setActiveColor(QColor(100, 150, 50, 255));
    canvas->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvas->startStroke(10, 10);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(10, 10) == QColor(100, 150, 50, 255));

    clickItem(win, findVisualItem(win->contentItem(), "btnTabEffects"));
    CHECK(win->property("activeTab").toInt() == 6);
    CHECK(canvas->effectPresetsList().size() == 16);

    for (int i = 0; i < 16; ++i) {
        auto* presetBtn = findVisualItem(win->contentItem(), QString("btnEffectPreset%1").arg(i));
        CHECK(presetBtn != nullptr && presetBtn->isVisible());
    }

    // Selecionar Sepia (indice 3) -> pre-visualizacao muda, camada permanece intacta
    clickItem(win, findVisualItem(win->contentItem(), "btnEffectPreset3"));
    CHECK(canvas->effectPreset() == 3);
    CHECK(canvas->pixelColor(10, 10) == QColor(100, 150, 50, 255));
    CHECK(canvas->previewPixelColor(10, 10) == QColor(164, 146, 114, 255));

    // Intensidade a 0 % mantem identidade exata na pre-visualizacao
    canvas->setEffectIntensity(0);
    QCoreApplication::processEvents();
    CHECK(canvas->previewPixelColor(10, 10) == QColor(100, 150, 50, 255));

    // Intensidade a 100 % e clicar Aplicar -> grava na camada ativa e repoe filtro em Normal (0)
    canvas->setEffectIntensity(100);
    QCoreApplication::processEvents();
    auto* btnApply = findVisualItem(win->contentItem(), "btnApplyEffect");
    clickItem(win, btnApply);
    CHECK(canvas->effectPreset() == 0);
    CHECK(canvas->pixelColor(10, 10) == QColor(164, 146, 114, 255));

    // Desfazer e Refazer por teclado
    QTest::keyClick(win, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(10, 10) == QColor(100, 150, 50, 255));

    QTest::keyClick(win, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvas->pixelColor(10, 10) == QColor(164, 146, 114, 255));
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);

    testW3cColorMatrices();
    testEffectsPanelAndTopBarNavigation();

    std::cout << "test_effects_topbar: todos os testes aprovados\n";
    return 0;
}
