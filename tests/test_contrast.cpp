#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QQuickStyle>
#include <QPalette>
#include <QColor>
#include <QTest>
#include "check.h"
#include "canvas_item.h"

#include <cmath>
#include <cstring>
#include <iostream>
#include <vector>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

// Formula de Luminancia Relativa e Racio de Contraste WCAG 2.x
// Especificacao oficial W3C: https://www.w3.org/TR/WCAG21/#dfn-contrast-ratio
// Luminancia relativa L = 0.2126 * R + 0.7152 * G + 0.0722 * B
// onde cada componente sRGB normalizado c em [0, 1] e linearizado por:
// c_linear = (c <= 0.04045) ? (c / 12.92) : pow((c + 0.055) / 1.055, 2.4)
// Racio de contraste = (L1 + 0.05) / (L2 + 0.05) onde L1 >= L2
// Criterio WCAG 2.x Nivel AA para texto normal exige racio >= 4.5:1.

static double srgbToLinear(double val) {
    return (val <= 0.04045) ? (val / 12.92) : std::pow((val + 0.055) / 1.055, 2.4);
}

static double relativeLuminance(const QColor& color) {
    const double r = srgbToLinear(color.redF());
    const double g = srgbToLinear(color.greenF());
    const double b = srgbToLinear(color.blueF());
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

static double contrastRatio(const QColor& c1, const QColor& c2) {
    const double l1 = relativeLuminance(c1);
    const double l2 = relativeLuminance(c2);
    const double brighter = std::max(l1, l2);
    const double darker = std::min(l1, l2);
    return (brighter + 0.05) / (darker + 0.05);
}

static bool isTextItem(QQuickItem* item) {
    if (!item) return false;
    const char* cls = item->metaObject()->className();
    return (strstr(cls, "Text") != nullptr || strstr(cls, "Label") != nullptr ||
            strstr(cls, "TextField") != nullptr || strstr(cls, "TextInput") != nullptr);
}

static bool isBackgroundContainer(QQuickItem* item) {
    if (!item) return false;
    const char* cls = item->metaObject()->className();
    return (strstr(cls, "Rectangle") != nullptr);
}

static QColor findEffectiveBackgroundColor(QQuickItem* item, const QColor& defaultBg) {
    QQuickItem* curr = item ? item->parentItem() : nullptr;
    while (curr) {
        if (curr->isVisible()) {
            // Se o antepassado for um botao com background explicito
            QVariant bgVar = curr->property("background");
            if (bgVar.isValid()) {
                auto* bgItem = bgVar.value<QQuickItem*>();
                if (bgItem && bgItem->isVisible()) {
                    QVariant bgCol = bgItem->property("color");
                    if (bgCol.isValid() && bgCol.canConvert<QColor>()) {
                        QColor c = bgCol.value<QColor>();
                        if (c.isValid() && c.alpha() >= 240) {
                            return c;
                        }
                    }
                }
            }

            // Se for um botao padrao opaco (nao flat)
            if (curr->inherits("QQuickAbstractButton")) {
                bool isFlat = curr->property("flat").toBool();
                if (!isFlat) {
                    QVariant palVar = curr->property("palette");
                    if (palVar.isValid() && palVar.canConvert<QPalette>()) {
                        return palVar.value<QPalette>().color(QPalette::Button);
                    }
                    return QColor("#FFFFFF");
                }
            }

            // Se for um Rectangle explicito
            if (isBackgroundContainer(curr)) {
                QVariant colVar = curr->property("color");
                if (colVar.isValid() && colVar.canConvert<QColor>()) {
                    QColor c = colVar.value<QColor>();
                    if (c.isValid() && c.alpha() >= 240) {
                        return c;
                    }
                }
            }
        }
        curr = curr->parentItem();
    }
    return defaultBg;
}

static void checkItemContrastRecursive(QQuickItem* root, int& testedCount, const QColor& rootDefaultBg) {
    if (!root || !root->isVisible()) {
        return;
    }

    if (isTextItem(root) && root->isEnabled()) {
        QString textStr;
        QVariant txtVar = root->property("text");
        if (txtVar.isValid() && txtVar.canConvert<QString>()) {
            textStr = txtVar.toString();
        }

        if (!textStr.trimmed().isEmpty()) {
            QColor textColor;
            bool hasColor = false;
            QVariant colVar = root->property("color");
            if (colVar.isValid() && colVar.canConvert<QColor>()) {
                textColor = colVar.value<QColor>();
                hasColor = true;
            } else {
                QVariant palVar = root->property("palette");
                if (palVar.isValid() && palVar.canConvert<QPalette>()) {
                    textColor = palVar.value<QPalette>().color(QPalette::Text);
                    hasColor = true;
                }
            }

            if (hasColor && textColor.alpha() >= 200) {
                const QColor bg = findEffectiveBackgroundColor(root, rootDefaultBg);
                const double ratio = contrastRatio(textColor, bg);
                if (ratio < 4.5) {
                    std::cerr << "FALHA CONTRASTE: Item '" << root->objectName().toStdString()
                              << "' (classe " << root->metaObject()->className() << ")"
                              << " Texto: \"" << textStr.left(30).toStdString()
                              << "\" CorTexto=" << textColor.name().toStdString()
                              << " CorFundo=" << bg.name().toStdString()
                              << " Racio=" << ratio << " (minimo 4.5)\n";
                }
                // Conta manual: WCAG AA exige racio >= 4.5 para texto normal
                CHECK(ratio >= 4.5);
                testedCount++;
            }
        }
    }

    // Se tiver contentItem (Button, ComboBox, ItemDelegate)
    QVariant contentItemVar = root->property("contentItem");
    if (contentItemVar.isValid()) {
        auto* ci = contentItemVar.value<QQuickItem*>();
        if (ci && ci->isVisible()) {
            checkItemContrastRecursive(ci, testedCount, rootDefaultBg);
        }
    }

    for (auto* child : root->childItems()) {
        checkItemContrastRecursive(child, testedCount, rootDefaultBg);
    }
}

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");

    // Prova de independencia do tema do sistema:
    // 1. Limpar variavel QT_QUICK_CONTROLS_STYLE
    qunsetenv("QT_QUICK_CONTROLS_STYLE");

    QGuiApplication app(argc, argv);

    // 2. Definir uma paleta escura inicial hostil (como um desktop com tema escuro forcado)
    QPalette hostilDarkPalette;
    hostilDarkPalette.setColor(QPalette::Window, QColor("#121212"));
    hostilDarkPalette.setColor(QPalette::WindowText, QColor("#FFFFFF"));
    hostilDarkPalette.setColor(QPalette::Base, QColor("#1E1E1E"));
    hostilDarkPalette.setColor(QPalette::Text, QColor("#FFFFFF"));
    hostilDarkPalette.setColor(QPalette::Button, QColor("#2D2D2D"));
    hostilDarkPalette.setColor(QPalette::ButtonText, QColor("#FFFFFF"));
    QGuiApplication::setPalette(hostilDarkPalette);

    // 3. Aplicar a solucao do produto (Basic style + paleta clara completa)
    QQuickStyle::setStyle("Basic");

    QPalette pal;
    const QColor windowColor("#F0F2F3");
    const QColor windowTextColor("#222222");
    const QColor baseColor("#FFFFFF");
    const QColor alternateBaseColor("#F5F5F5");
    const QColor textColor("#222222");
    const QColor buttonColor("#FFFFFF");
    const QColor buttonTextColor("#222222");
    const QColor toolTipBaseColor("#FFFFFF");
    const QColor toolTipTextColor("#222222");
    const QColor placeholderTextColor("#757575");
    const QColor highlightColor("#0078D7");
    const QColor highlightedTextColor("#FFFFFF");
    const QColor disabledTextColor("#9E9E9E");

    const QPalette::ColorGroup groups[] = { QPalette::Active, QPalette::Inactive };
    for (auto grp : groups) {
        pal.setColor(grp, QPalette::Window, windowColor);
        pal.setColor(grp, QPalette::WindowText, windowTextColor);
        pal.setColor(grp, QPalette::Base, baseColor);
        pal.setColor(grp, QPalette::AlternateBase, alternateBaseColor);
        pal.setColor(grp, QPalette::Text, textColor);
        pal.setColor(grp, QPalette::Button, buttonColor);
        pal.setColor(grp, QPalette::ButtonText, buttonTextColor);
        pal.setColor(grp, QPalette::ToolTipBase, toolTipBaseColor);
        pal.setColor(grp, QPalette::ToolTipText, toolTipTextColor);
        pal.setColor(grp, QPalette::PlaceholderText, placeholderTextColor);
        pal.setColor(grp, QPalette::Highlight, highlightColor);
        pal.setColor(grp, QPalette::HighlightedText, highlightedTextColor);
    }
    pal.setColor(QPalette::Disabled, QPalette::Window, windowColor);
    pal.setColor(QPalette::Disabled, QPalette::WindowText, disabledTextColor);
    pal.setColor(QPalette::Disabled, QPalette::Base, baseColor);
    pal.setColor(QPalette::Disabled, QPalette::AlternateBase, alternateBaseColor);
    pal.setColor(QPalette::Disabled, QPalette::Text, disabledTextColor);
    pal.setColor(QPalette::Disabled, QPalette::Button, buttonColor);
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, disabledTextColor);
    pal.setColor(QPalette::Disabled, QPalette::ToolTipBase, toolTipBaseColor);
    pal.setColor(QPalette::Disabled, QPalette::ToolTipText, disabledTextColor);
    pal.setColor(QPalette::Disabled, QPalette::PlaceholderText, disabledTextColor);
    pal.setColor(QPalette::Highlight, highlightColor);
    pal.setColor(QPalette::HighlightedText, highlightedTextColor);

    QGuiApplication::setPalette(pal);

    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));
    window->show();
    QCoreApplication::processEvents();

    // 4. Abrir popups de ComboBoxes a forca
    const auto allItems = window->findChildren<QQuickItem*>();
    for (auto* item : allItems) {
        if (item->inherits("QQuickComboBox")) {
            QVariant popupVar = item->property("popup");
            if (popupVar.isValid()) {
                QObject* popupObj = popupVar.value<QObject*>();
                if (popupObj) {
                    QMetaObject::invokeMethod(popupObj, "open");
                }
            }
        }
    }
    QCoreApplication::processEvents();

    // 5. Validar contraste de todos os textos com a janela principal normal
    int countTested = 0;
    checkItemContrastRecursive(window->contentItem(), countTested, QColor("#F0F2F3"));
    CHECK(countTested > 20);

    // 6. Validar contraste com o MainMenuOverlay aberto
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    int countTestedMenu = 0;
    checkItemContrastRecursive(window->contentItem(), countTestedMenu, QColor("#363941"));
    CHECK(countTestedMenu > 5);

    // Validar textos atualizados de marca "Golden Paint"
    bool foundTitle = false;
    bool foundFooter = false;
    bool foundProject = false;
    for (auto* textItem : window->findChildren<QQuickItem*>()) {
        if (textItem->inherits("QQuickText")) {
            const QString txt = textItem->property("text").toString();
            if (txt.contains("Golden Paint")) {
                if (txt.contains("Untitled") || txt.contains("document")) foundTitle = true;
                if (txt.contains("v1.0.0 (MIT)")) foundFooter = true;
                if (txt.contains("Save as a Golden Paint project")) foundProject = true;
            }
        }
    }
    CHECK(foundTitle);
    CHECK(foundFooter);
    CHECK(foundProject);

    std::cout << "test_contrast: " << countTested + countTestedMenu
              << " elementos de texto validados com racio WCAG 2.x >= 4.5:1\n";
    return 0;
}
