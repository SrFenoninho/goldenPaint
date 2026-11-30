#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "golden/shapes.h"

#include <QApplication>
#include <QClipboard>
#include <QColor>
#include <QPalette>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlProperty>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTest>
#include <cmath>
#include <cstring>
#include <iostream>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QtMessageHandler g_prevHandler = nullptr;
QStringList g_warnings;

void captureWarnings(QtMsgType type, const QMessageLogContext& ctx, const QString& msg) {
    if (type == QtWarningMsg || type == QtCriticalMsg || type == QtFatalMsg) {
        if (!msg.contains(QStringLiteral("This plugin does not support propagateSizeHints"))) {
            g_warnings.append(msg);
        }
    }
    if (g_prevHandler) {
        g_prevHandler(type, ctx, msg);
    }
}

double srgbToLinear(double val) {
    return (val <= 0.04045) ? (val / 12.92) : std::pow((val + 0.055) / 1.055, 2.4);
}

double relativeLuminance(const QColor& color) {
    return 0.2126 * srgbToLinear(color.redF()) +
           0.7152 * srgbToLinear(color.greenF()) +
           0.0722 * srgbToLinear(color.blueF());
}

double contrastRatio(const QColor& c1, const QColor& c2) {
    const double l1 = relativeLuminance(c1);
    const double l2 = relativeLuminance(c2);
    return (std::max(l1, l2) + 0.05) / (std::min(l1, l2) + 0.05);
}

bool isTextItem(QQuickItem* item) {
    if (!item) return false;
    const char* cls = item->metaObject()->className();
    return (std::strstr(cls, "Text") != nullptr || std::strstr(cls, "Label") != nullptr ||
            std::strstr(cls, "TextField") != nullptr || std::strstr(cls, "TextInput") != nullptr);
}

QColor findEffectiveBackgroundColor(QQuickItem* item, const QColor& defaultBg) {
    QQuickItem* curr = item ? item->parentItem() : nullptr;
    while (curr) {
        if (curr->isVisible()) {
            const QVariant bgVar = curr->property("background");
            if (bgVar.isValid()) {
                if (auto* bgItem = bgVar.value<QQuickItem*>(); bgItem && bgItem->isVisible()) {
                    const QVariant bgCol = bgItem->property("color");
                    if (bgCol.isValid() && bgCol.canConvert<QColor>()) {
                        const QColor c = bgCol.value<QColor>();
                        if (c.isValid() && c.alpha() >= 240) {
                            return c;
                        }
                    }
                }
            }
            if (curr->inherits("QQuickAbstractButton") && !curr->property("flat").toBool()) {
                const QVariant palVar = curr->property("palette");
                if (palVar.isValid() && palVar.canConvert<QPalette>()) {
                    return palVar.value<QPalette>().color(QPalette::Button);
                }
            }
            if (std::strstr(curr->metaObject()->className(), "Rectangle") != nullptr) {
                const QVariant colVar = curr->property("color");
                if (colVar.isValid() && colVar.canConvert<QColor>()) {
                    const QColor c = colVar.value<QColor>();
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

void checkContrastRecursive(QQuickItem* root, int& testedCount, const QColor& defaultBg) {
    if (!root || !root->isVisible()) return;
    if (isTextItem(root) && root->isEnabled()) {
        const QString txt = root->property("text").toString();
        if (!txt.trimmed().isEmpty()) {
            QColor textColor;
            bool hasColor = false;
            const QVariant colVar = root->property("color");
            if (colVar.isValid() && colVar.canConvert<QColor>()) {
                textColor = colVar.value<QColor>();
                hasColor = true;
            }
            if (hasColor && textColor.alpha() >= 200) {
                const QColor bg = findEffectiveBackgroundColor(root, defaultBg);
                const double ratio = contrastRatio(textColor, bg);
                if (ratio < 4.5) {
                    std::cerr << "DARK CONTRAST FAILED: '" << root->objectName().toStdString()
                              << "' (" << root->metaObject()->className() << ") txt=\""
                              << txt.left(32).toStdString() << "\" fg=" << textColor.name().toStdString()
                              << " bg=" << bg.name().toStdString() << " ratio=" << ratio << "\n";
                }
                CHECK(ratio >= 4.5);
                ++testedCount;
            }
        }
    }
    if (const QVariant ciVar = root->property("contentItem"); ciVar.isValid()) {
        if (auto* ci = ciVar.value<QQuickItem*>(); ci && ci->isVisible()) {
            checkContrastRecursive(ci, testedCount, defaultBg);
        }
    }
    for (QQuickItem* child : root->childItems()) {
        checkContrastRecursive(child, testedCount, defaultBg);
    }
}

void collectVisibleTexts(QQuickItem* root, QStringList& out, bool skipFontCombo) {
    if (!root || !root->isVisible()) return;
    if (skipFontCombo && root->objectName() == QStringLiteral("comboFontFamily")) return;
    if (isTextItem(root)) {
        const QString txt = root->property("text").toString().trimmed();
        if (!txt.isEmpty()) {
            bool isGlyphOnly = true;
            for (const QChar ch : txt) {
                if (ch.unicode() < 0xE000 || ch.unicode() > 0xF8FF) {
                    isGlyphOnly = false;
                    break;
                }
            }
            if (!isGlyphOnly) {
                out.append(txt);
            }
        }
    }
    if (const QVariant ciVar = root->property("contentItem"); ciVar.isValid()) {
        if (auto* ci = ciVar.value<QQuickItem*>(); ci && ci->isVisible()) {
            collectVisibleTexts(ci, out, skipFontCombo);
        }
    }
    for (QQuickItem* child : root->childItems()) {
        collectVisibleTexts(child, out, skipFontCombo);
    }
}

QQuickItem* findVisual(QQuickItem* root, const QString& name) {
    if (!root) return nullptr;
    if (root->objectName() == name) return root;
    for (QQuickItem* ch : root->childItems()) {
        if (QQuickItem* found = findVisual(ch, name)) {
            return found;
        }
    }
    return nullptr;
}

void clickVisual(QQuickWindow* win, QQuickItem* item) {
    CHECK(item != nullptr);
    const QPoint pos = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5)).toPoint();
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, pos);
    QCoreApplication::processEvents();
}

void testLanguageWelcomeModalFirstRun(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    auto* welcomeDialog = findVisual(window->contentItem(), QStringLiteral("languageWelcomeDialog"));
    auto* btnEn = findVisual(welcomeDialog, QStringLiteral("btnWelcomeLangEn"));
    auto* btnPt = findVisual(welcomeDialog, QStringLiteral("btnWelcomeLangPt"));
    auto* btnConfirm = findVisual(welcomeDialog, QStringLiteral("btnWelcomeConfirm"));
    CHECK(welcomeDialog && btnEn && btnPt && btnConfirm);

    // First run without app/languageChosen opens welcome modal with English default
    CHECK(!canvasItem->languageChosen());
    CHECK(canvasItem->language() == QStringLiteral("en"));
    CHECK(welcomeDialog->isVisible());
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));
    CHECK(btnConfirm->property("text").toString() == QStringLiteral("Continue"));

    // Shortcuts and Escape are blocked while welcome modal is visible
    const int toolBefore = canvasItem->currentTool();
    QTest::keyClick(window, Qt::Key_E);
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == toolBefore);
    CHECK(welcomeDialog->isVisible());

    // Live switch to European Portuguese and back to English
    clickVisual(window, btnPt);
    CHECK(canvasItem->language() == QStringLiteral("pt"));
    CHECK(window->title() == QStringLiteral("Sem título - Golden Paint"));
    CHECK(btnConfirm->property("text").toString() == QStringLiteral("Continuar"));

    clickVisual(window, btnEn);
    CHECK(canvasItem->language() == QStringLiteral("en"));
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));
    CHECK(btnConfirm->property("text").toString() == QStringLiteral("Continue"));

    // Confirm closes modal and persists languageChosen + language in QSettings
    clickVisual(window, btnConfirm);
    QTRY_VERIFY_WITH_TIMEOUT(!welcomeDialog->isVisible(), 500);
    CHECK(canvasItem->languageChosen());
    CHECK(canvasItem->language() == QStringLiteral("en"));

    {
        GoldenCanvasItem reloaded;
        CHECK(reloaded.languageChosen());
        CHECK(reloaded.language() == QStringLiteral("en"));
    }
}

void testQuickSwitchersDarkModeAndContrast(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    auto* sidePanel = findVisual(window->contentItem(), QStringLiteral("sidePanel"));
    auto* workspace = findVisual(window->contentItem(), QStringLiteral("workspace"));
    auto* statusBar = findVisual(window->contentItem(), QStringLiteral("statusBar"));
    auto* contextSubBar = findVisual(window->contentItem(), QStringLiteral("contextSubBar"));
    auto* settingsDialog = findVisual(window->contentItem(), QStringLiteral("settingsDialog"));
    CHECK(sidePanel && workspace && statusBar && contextSubBar && settingsDialog);

    CHECK(!canvasItem->darkMode());
    CHECK(sidePanel->property("color").value<QColor>() == QColor("#F0F2F3"));
    CHECK(workspace->property("color").value<QColor>() == QColor("#B5B8B6"));

    QMetaObject::invokeMethod(settingsDialog, "open");
    QTRY_VERIFY_WITH_TIMEOUT(settingsDialog->isVisible(), 500);
    auto* btnQuickLangEn = findVisual(settingsDialog, QStringLiteral("btnQuickLangEn"));
    auto* btnQuickLangPt = findVisual(settingsDialog, QStringLiteral("btnQuickLangPt"));
    auto* btnQuickThemeLight = findVisual(settingsDialog, QStringLiteral("btnQuickThemeLight"));
    auto* btnQuickThemeDark = findVisual(settingsDialog, QStringLiteral("btnQuickThemeDark"));
    auto* switchTransparent = findVisual(settingsDialog, QStringLiteral("switchDefaultTransparent"));
    auto* btnCancel = findVisual(settingsDialog, QStringLiteral("btnCancelSettings"));
    auto* btnSave = findVisual(settingsDialog, QStringLiteral("btnSaveSettings"));
    auto* btnReset = findVisual(settingsDialog, QStringLiteral("btnResetSettings"));
    CHECK(btnQuickLangEn && btnQuickLangPt && btnQuickThemeLight && btnQuickThemeDark);
    CHECK(switchTransparent && btnCancel && btnSave && btnReset);

    // 1-click quick language switch updates immediately and persists
    clickVisual(window, btnQuickLangPt);
    CHECK(canvasItem->language() == QStringLiteral("pt"));
    CHECK(window->title() == QStringLiteral("Sem título - Golden Paint"));
    {
        GoldenCanvasItem reloaded;
        CHECK(reloaded.language() == QStringLiteral("pt"));
    }
    clickVisual(window, btnQuickLangEn);
    CHECK(canvasItem->language() == QStringLiteral("en"));
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));

    // 1-click quick theme switch updates immediately and persists
    clickVisual(window, btnQuickThemeDark);
    CHECK(canvasItem->darkMode());
    CHECK(sidePanel->property("color").value<QColor>() == QColor("#23272E"));
    CHECK(workspace->property("color").value<QColor>() == QColor("#171A1F"));
    CHECK(statusBar->property("color").value<QColor>() == QColor("#1E2228"));
    CHECK(contextSubBar->property("color").value<QColor>() == QColor("#252931"));
    {
        GoldenCanvasItem reloaded;
        CHECK(reloaded.darkMode());
    }

    // Staged canvas settings remain cancelable independently of quick switches
    CHECK(!canvasItem->defaultCanvasTransparent());
    clickVisual(window, switchTransparent);
    CHECK(switchTransparent->property("checked").toBool());
    clickVisual(window, btnCancel);
    QTRY_VERIFY_WITH_TIMEOUT(!settingsDialog->isVisible(), 500);
    CHECK(!canvasItem->defaultCanvasTransparent());
    CHECK(canvasItem->darkMode());

    // Reset defaults resets staged form fields
    QMetaObject::invokeMethod(settingsDialog, "open");
    QTRY_VERIFY_WITH_TIMEOUT(settingsDialog->isVisible(), 500);
    clickVisual(window, switchTransparent);
    CHECK(switchTransparent->property("checked").toBool());
    clickVisual(window, btnReset);
    CHECK(!switchTransparent->property("checked").toBool());
    clickVisual(window, btnSave);
    QTRY_VERIFY_WITH_TIMEOUT(!settingsDialog->isVisible(), 500);

    // Dark mode WCAG AA contrast (>= 4.5:1) across all 7 tabs + menu + modals
    int totalChecked = 0;
    const QColor darkDefaultBg("#23272E");
    for (int tab : {0, 1, 2, 3, 4, 5, 6}) {
        window->setProperty("activeTab", tab);
        QCoreApplication::processEvents();
        checkContrastRecursive(window->contentItem(), totalChecked, darkDefaultBg);
    }

    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    checkContrastRecursive(window->contentItem(), totalChecked, QColor("#1B1E24"));
    window->setProperty("menuOpen", false);
    QCoreApplication::processEvents();

    QMetaObject::invokeMethod(settingsDialog, "open");
    QCoreApplication::processEvents();
    checkContrastRecursive(settingsDialog, totalChecked, QColor("#2A2E37"));
    QMetaObject::invokeMethod(settingsDialog, "close");

    auto* exportDialog = findVisual(window->contentItem(), QStringLiteral("exportDialog"));
    CHECK(exportDialog != nullptr);
    QMetaObject::invokeMethod(exportDialog, "open");
    QCoreApplication::processEvents();
    checkContrastRecursive(exportDialog, totalChecked, QColor("#2A2E37"));
    QMetaObject::invokeMethod(exportDialog, "close");

    auto* colorDialog = findVisual(window->contentItem(), QStringLiteral("colorDialog"));
    CHECK(colorDialog != nullptr);
    QMetaObject::invokeMethod(colorDialog, "openWithColor", Q_ARG(QVariant, QColor("#3366CC")));
    QCoreApplication::processEvents();
    checkContrastRecursive(colorDialog, totalChecked, QColor("#2A2E37"));
    QMetaObject::invokeMethod(colorDialog, "close");
    QCoreApplication::processEvents();

    CHECK(totalChecked > 80);

    // Switch back to light mode via 1-click quick button
    QMetaObject::invokeMethod(settingsDialog, "open");
    QTRY_VERIFY_WITH_TIMEOUT(settingsDialog->isVisible(), 500);
    clickVisual(window, btnQuickThemeLight);
    CHECK(!canvasItem->darkMode());
    clickVisual(window, btnCancel);
    QTRY_VERIFY_WITH_TIMEOUT(!settingsDialog->isVisible(), 500);
}

void testBilingualAuditAndPtPtPurity(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    auto* settingsDialog = findVisual(window->contentItem(), QStringLiteral("settingsDialog"));
    auto* exportDialog = findVisual(window->contentItem(), QStringLiteral("exportDialog"));
    auto* colorDialog = findVisual(window->contentItem(), QStringLiteral("colorDialog"));
    CHECK(settingsDialog && exportDialog && colorDialog);

    auto gatherAllVisibleUiTexts = [&]() {
        QStringList texts;
        for (int tab : {0, 1, 2, 3, 4, 5, 6}) {
            window->setProperty("activeTab", tab);
            QCoreApplication::processEvents();
            collectVisibleTexts(window->contentItem(), texts, true);
        }
        window->setProperty("menuOpen", true);
        QCoreApplication::processEvents();
        collectVisibleTexts(window->contentItem(), texts, true);
        window->setProperty("menuOpen", false);
        QCoreApplication::processEvents();

        QMetaObject::invokeMethod(settingsDialog, "open");
        QCoreApplication::processEvents();
        collectVisibleTexts(settingsDialog, texts, true);
        QMetaObject::invokeMethod(settingsDialog, "close");

        QMetaObject::invokeMethod(exportDialog, "open");
        QCoreApplication::processEvents();
        collectVisibleTexts(exportDialog, texts, true);
        QMetaObject::invokeMethod(exportDialog, "close");

        QMetaObject::invokeMethod(colorDialog, "openWithColor", Q_ARG(QVariant, QColor("#2288CC")));
        QCoreApplication::processEvents();
        collectVisibleTexts(colorDialog, texts, true);
        QMetaObject::invokeMethod(colorDialog, "close");
        QCoreApplication::processEvents();
        return texts;
    };

    // 1. English mode: zero residual Portuguese strings or diacritics
    canvasItem->setLanguage(QStringLiteral("en"));
    QCoreApplication::processEvents();
    const QStringList enTexts = gatherAllVisibleUiTexts();
    CHECK(enTexts.size() > 80);
    const QRegularExpression ptDiacritics(QStringLiteral("[áàâãéêíóôõúçÁÀÂÃÉÊÍÓÔÕÚÇ]"));
    const QStringList forbiddenInEn = {
        QStringLiteral("Guardar"), QStringLiteral("Camada"), QStringLiteral("Autocolantes"),
        QStringLiteral("Recortar"), QStringLiteral("Selecionar"), QStringLiteral("Espessura"),
        QStringLiteral("Opacidade"), QStringLiteral("Cancelar"), QStringLiteral("Largura"),
        QStringLiteral("Altura"), QStringLiteral("Efeitos"), QStringLiteral("Tela")
    };
    for (const QString& t : enTexts) {
        if (t == QStringLiteral("Português (PT)") || t == QStringLiteral("Português (Portugal)")) {
            continue;
        }
        if (ptDiacritics.match(t).hasMatch()) {
            std::cerr << "RESIDUAL PORTUGUESE IN EN MODE: \"" << t.toStdString() << "\"\n";
            CHECK(false);
        }
        for (const QString& bad : forbiddenInEn) {
            if (t.contains(bad, Qt::CaseSensitive)) {
                std::cerr << "RESIDUAL PT WORD IN EN MODE: \"" << t.toStdString() << "\"\n";
                CHECK(false);
            }
        }
    }

    // 2. European Portuguese (PT-PT) mode: zero Brazilianisms, authentic PT-PT terms present
    canvasItem->setLanguage(QStringLiteral("pt"));
    QCoreApplication::processEvents();
    const QStringList ptTexts = gatherAllVisibleUiTexts();
    CHECK(ptTexts.size() > 80);
    const QStringList forbiddenPtBr = {
        QStringLiteral("Salvar"), QStringLiteral("Salvando"), QStringLiteral("Arquivo"),
        QStringLiteral("Adesivo"), QStringLiteral("Configurações"), QStringLiteral("Mouse"),
        QStringLiteral("Padrão"), QStringLiteral("Diretório"), QStringLiteral("Pixels"),
        QStringLiteral("Deletar")
    };
    bool foundGuardar = false;
    bool foundAutocolantes = false;
    bool foundDefinicoes = false;
    bool foundCamadas = false;
    bool foundRecortar = false;
    for (const QString& t : ptTexts) {
        for (const QString& br : forbiddenPtBr) {
            if (t.contains(br, Qt::CaseInsensitive)) {
                std::cerr << "FORBIDDEN PT-BR TERM IN PT-PT MODE: \"" << t.toStdString() << "\"\n";
                CHECK(false);
            }
        }
        if (t.contains(QStringLiteral("Guardar"))) foundGuardar = true;
        if (t.contains(QStringLiteral("Autocolantes"))) foundAutocolantes = true;
        if (t.contains(QStringLiteral("Definições"))) foundDefinicoes = true;
        if (t.contains(QStringLiteral("Camadas"))) foundCamadas = true;
        if (t.contains(QStringLiteral("Recortar"))) foundRecortar = true;
    }
    CHECK(foundGuardar);
    CHECK(foundAutocolantes);
    CHECK(foundDefinicoes);
    CHECK(foundCamadas);
    CHECK(foundRecortar);

    // 3. Runtime C++ error message localization (EN vs PT-PT)
    canvasItem->setLanguage(QStringLiteral("en"));
    CHECK(!canvasItem->openFile(QStringLiteral("/nonexistent/golden_paint_missing_file.png")));
    CHECK(canvasItem->lastError() == QStringLiteral("File not found"));

    canvasItem->setLanguage(QStringLiteral("pt"));
    CHECK(!canvasItem->openFile(QStringLiteral("/nonexistent/golden_paint_missing_file.png")));
    CHECK(canvasItem->lastError() == QStringLiteral("Ficheiro inexistente"));

    canvasItem->setLanguage(QStringLiteral("en"));
    QCoreApplication::processEvents();
}

void testFluentToolTips(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QObject* tt = window->property("sharedToolTip").value<QObject*>();
    CHECK(tt != nullptr);
    auto* bgItem = tt->property("background").value<QQuickItem*>();
    auto* contentItem = tt->property("contentItem").value<QQuickItem*>();
    CHECK(bgItem != nullptr && contentItem != nullptr);
    CHECK(std::abs(bgItem->property("radius").toDouble() - 4.0) < 0.01);
    CHECK(bgItem->property("border").value<QObject*>() != nullptr);

    canvasItem->setDarkMode(true);
    QCoreApplication::processEvents();
    const QColor darkBg = bgItem->property("color").value<QColor>();
    const QColor darkFg = contentItem->property("color").value<QColor>();
    CHECK(darkBg == QColor("#2E3440"));
    CHECK(darkFg == QColor("#F0F3F7"));
    CHECK(contrastRatio(darkFg, darkBg) >= 4.5);

    canvasItem->setDarkMode(false);
    QCoreApplication::processEvents();
    const QColor lightBg = bgItem->property("color").value<QColor>();
    const QColor lightFg = contentItem->property("color").value<QColor>();
    CHECK(lightBg == QColor("#FFFFFF"));
    CHECK(lightFg == QColor("#222222"));
    CHECK(contrastRatio(lightFg, lightBg) >= 4.5);

    auto toolTipOf = [&](const QString& name) {
        auto* item = findVisual(window->contentItem(), name);
        CHECK(item != nullptr);
        QQmlProperty prop(item, QStringLiteral("ToolTip.text"), qmlContext(item));
        return prop.read().toString();
    };

    canvasItem->setLanguage(QStringLiteral("en"));
    QCoreApplication::processEvents();
    CHECK(toolTipOf(QStringLiteral("btnToolSelect")).contains(QStringLiteral("(M)")));
    CHECK(toolTipOf(QStringLiteral("btnToolLasso")).contains(QStringLiteral("(Q)")));
    CHECK(toolTipOf(QStringLiteral("btnToolCrop")).contains(QStringLiteral("(C)")));
    CHECK(toolTipOf(QStringLiteral("btnToggleSidePanel")).contains(QStringLiteral("(Tab)")));
    CHECK(toolTipOf(QStringLiteral("btnAddLayer")).contains(QStringLiteral("(Shift+N)")));
    CHECK(toolTipOf(QStringLiteral("btnToolEyeDropper")).contains(QStringLiteral("(I)")));
    CHECK(toolTipOf(QStringLiteral("btnToolCrop")).contains(QStringLiteral("Crop")));

    canvasItem->setLanguage(QStringLiteral("pt"));
    QCoreApplication::processEvents();
    CHECK(toolTipOf(QStringLiteral("btnToolCrop")).contains(QStringLiteral("Recortar")));
    canvasItem->setLanguage(QStringLiteral("en"));
    QCoreApplication::processEvents();
}

void testAsepriteShortcutsAndTextBlocking(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(100, 80);
    window->setProperty("activeTab", 0);
    window->setProperty("sidePanelCollapsed", false);
    QCoreApplication::processEvents();

    canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
    QTest::keyClick(window, Qt::Key_B);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 0);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::PixelPenTool);

    QTest::keyClick(window, Qt::Key_E);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EraserTool);

    QTest::keyClick(window, Qt::Key_G);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::FloodFillTool);

    QTest::keyClick(window, Qt::Key_I);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EyeDropperTool);

    QTest::keyClick(window, Qt::Key_M);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::SelectTool);

    QTest::keyClick(window, Qt::Key_Q);
    QCoreApplication::processEvents();
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::LassoTool);

    QTest::keyClick(window, Qt::Key_C);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropActive());
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->cropActive());

    QTest::keyClick(window, Qt::Key_L);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 4);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::ShapeTool);
    CHECK(canvasItem->shapeType() == 0);

    QTest::keyClick(window, Qt::Key_U);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 4);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::ShapeTool);
    CHECK(canvasItem->shapeType() == 4);

    QTest::keyClick(window, Qt::Key_U, Qt::ShiftModifier);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 4);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::ShapeTool);
    CHECK(canvasItem->shapeType() == 6);

    QTest::keyClick(window, Qt::Key_T);
    QCoreApplication::processEvents();
    CHECK(window->property("activeTab").toInt() == 3);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);

    QTest::keyClick(window, Qt::Key_B);
    QCoreApplication::processEvents();
    canvasItem->setBrushSize(10);
    QTest::keyClick(window, Qt::Key_BracketLeft);
    QCoreApplication::processEvents();
    CHECK(canvasItem->brushSize() == 9);
    QTest::keyClick(window, Qt::Key_BracketRight);
    QTest::keyClick(window, Qt::Key_BracketRight);
    QCoreApplication::processEvents();
    CHECK(canvasItem->brushSize() == 11);

    QTest::keyClick(window, Qt::Key_E);
    QCoreApplication::processEvents();
    canvasItem->setEraserSize(8);
    QTest::keyClick(window, Qt::Key_BracketLeft);
    QCoreApplication::processEvents();
    CHECK(canvasItem->eraserSize() == 7);
    QTest::keyClick(window, Qt::Key_BracketRight);
    QCoreApplication::processEvents();
    CHECK(canvasItem->eraserSize() == 8);

    canvasItem->newDocument(20, 20);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setActiveColor(QColor(255, 0, 0, 255));
    canvasItem->startStroke(2, 3);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(2, 3) == QColor(255, 0, 0, 255));

    QTest::keyClick(window, Qt::Key_H, Qt::ShiftModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(17, 3) == QColor(255, 0, 0, 255));

    QTest::keyClick(window, Qt::Key_V, Qt::ShiftModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(17, 16) == QColor(255, 0, 0, 255));

    QTest::keyClick(window, Qt::Key_U);
    QCoreApplication::processEvents();
    canvasItem->startStroke(2, 2);
    canvasItem->continueStroke(14, 14);
    canvasItem->endStroke();
    CHECK(canvasItem->shapeBoxActive());
    CHECK(!canvasItem->shapeFlipH());
    CHECK(!canvasItem->shapeFlipV());
    QTest::keyClick(window, Qt::Key_H, Qt::ShiftModifier);
    QTest::keyClick(window, Qt::Key_V, Qt::ShiftModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->shapeFlipH());
    CHECK(canvasItem->shapeFlipV());
    canvasItem->cancelActiveShape();

    const int layersBefore = canvasItem->layerCount();
    QTest::keyClick(window, Qt::Key_N, Qt::ShiftModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerCount() == layersBefore + 1);

    const bool gridBefore = canvasItem->showPixelGridSetting();
    QTest::keyClick(window, Qt::Key_Apostrophe, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->showPixelGridSetting() == !gridBefore);
    QTest::keyClick(window, Qt::Key_Apostrophe, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->showPixelGridSetting() == gridBefore);

    const struct { Qt::Key key; double expected; } zoomCases[] = {
        { Qt::Key_1, 1.0 },
        { Qt::Key_2, 2.0 },
        { Qt::Key_3, 3.0 },
        { Qt::Key_4, 4.0 },
        { Qt::Key_5, 8.0 },
        { Qt::Key_6, 16.0 },
    };
    for (const auto& tc : zoomCases) {
        QTest::keyClick(window, tc.key);
        QCoreApplication::processEvents();
        CHECK(std::abs(canvasItem->zoom() - tc.expected) < 0.01);
    }

    QTest::keyClick(window, Qt::Key_1);
    QCoreApplication::processEvents();
    QTest::keyClick(window, Qt::Key_Plus);
    QCoreApplication::processEvents();
    CHECK(canvasItem->zoom() > 1.0);
    const double zoomedIn = canvasItem->zoom();
    QTest::keyClick(window, Qt::Key_Minus);
    QCoreApplication::processEvents();
    CHECK(canvasItem->zoom() < zoomedIn);

    auto* workspace = findVisual(window->contentItem(), QStringLiteral("workspace"));
    CHECK(workspace != nullptr);
    QTest::keyClick(window, Qt::Key_0, Qt::ControlModifier);
    QCoreApplication::processEvents();
    const double expectedFit = std::clamp(
        std::min(workspace->width() / canvasItem->canvasWidth(),
                 workspace->height() / canvasItem->canvasHeight()),
        canvasItem->minZoom(), canvasItem->maxZoom());
    CHECK(std::abs(canvasItem->zoom() - expectedFit) < 0.05);

    CHECK(!window->property("sidePanelCollapsed").toBool());
    QTest::keyClick(window, Qt::Key_Tab);
    QCoreApplication::processEvents();
    CHECK(window->property("sidePanelCollapsed").toBool());
    QTest::keyClick(window, Qt::Key_Tab);
    QCoreApplication::processEvents();
    CHECK(!window->property("sidePanelCollapsed").toBool());

    canvasItem->newDocument(200, 150);
    QTest::keyClick(window, Qt::Key_1);
    QTest::keyClick(window, Qt::Key_T);
    QCoreApplication::processEvents();
    CHECK(canvasItem->beginTextBox(30, 30));
    CHECK(canvasItem->textBoxActive());

    const int layersDuringText = canvasItem->layerCount();
    const double zoomDuringText = canvasItem->zoom();
    QTest::keyClick(window, Qt::Key_B);
    QTest::keyClick(window, Qt::Key_E);
    QTest::keyClick(window, Qt::Key_G);
    QTest::keyClick(window, Qt::Key_M);
    QTest::keyClick(window, Qt::Key_Q);
    QTest::keyClick(window, Qt::Key_C);
    QTest::keyClick(window, Qt::Key_L);
    QTest::keyClick(window, Qt::Key_U);
    QTest::keyClick(window, Qt::Key_2);
    QTest::keyClick(window, Qt::Key_Tab);
    QTest::keyClick(window, Qt::Key_N, Qt::ShiftModifier);
    QCoreApplication::processEvents();

    CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);
    CHECK(!canvasItem->cropActive());
    CHECK(!window->property("sidePanelCollapsed").toBool());
    CHECK(canvasItem->layerCount() == layersDuringText);
    CHECK(std::abs(canvasItem->zoom() - zoomDuringText) < 0.01);

    canvasItem->cancelTextBox();
    CHECK(!canvasItem->textBoxActive());
}

void testActiveShapeAndStickerKeyboardActions(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(120, 100);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    canvasItem->setShapeHasStroke(true);
    canvasItem->setShapeStrokeWidth(4);
    canvasItem->setShapeStrokeColor(QColor(220, 30, 30, 255));
    canvasItem->setShapeHasFill(true);
    canvasItem->setShapeFillColor(QColor(220, 30, 30, 255));
    canvasItem->setShapeFillOpacity(100);
    canvasItem->setShapeStrokeOpacity(100);
    QCoreApplication::processEvents();

    // 1. Delete cancels active shape without rasterizing
    CHECK(canvasItem->beginShapeBox(20, 20, 40, 30));
    CHECK(canvasItem->shapeBoxActive());
    QTest::keyClick(window, Qt::Key_Delete);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->shapeBoxActive());
    CHECK(canvasItem->pixelColor(35, 35) == QColor(255, 255, 255, 255));

    // 2. Backspace cancels active shape without rasterizing
    CHECK(canvasItem->beginShapeBox(20, 20, 40, 30));
    CHECK(canvasItem->shapeBoxActive());
    QTest::keyClick(window, Qt::Key_Backspace);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->shapeBoxActive());
    CHECK(canvasItem->pixelColor(35, 35) == QColor(255, 255, 255, 255));

    // 3. Ctrl+C copies active shape RGBA without canceling it; Ctrl+V pastes valid copy
    CHECK(canvasItem->beginShapeBox(20, 20, 40, 30));
    CHECK(canvasItem->shapeBoxActive());
    QTest::keyClick(window, Qt::Key_C, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->shapeBoxActive());
    if (QClipboard* cb = QGuiApplication::clipboard()) {
        const QImage clipImg = cb->image();
        CHECK(!clipImg.isNull());
        CHECK(clipImg.width() >= 38 && clipImg.height() >= 28);
    }
    canvasItem->cancelActiveShape();
    CHECK(!canvasItem->shapeBoxActive());

    QTest::keyClick(window, Qt::Key_V, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->hasFloatingSelection());
    canvasItem->commitFloatingSelection();
    QCoreApplication::processEvents();
    int redPixels = 0;
    for (int y = 0; y < 100; ++y) {
        for (int x = 0; x < 120; ++x) {
            const QColor c = canvasItem->pixelColor(x, y);
            if (c.red() > 180 && c.green() < 60 && c.blue() < 60) {
                ++redPixels;
            }
        }
    }
    CHECK(redPixels > 600);

    // 4. Ctrl+X copies active shape AND immediately cancels it; Ctrl+V pastes it cleanly
    canvasItem->newDocument(120, 100);
    canvasItem->setShapeStrokeColor(QColor(25, 80, 230, 255));
    canvasItem->setShapeFillColor(QColor(25, 80, 230, 255));
    CHECK(canvasItem->beginShapeBox(16, 18, 36, 28));
    CHECK(canvasItem->shapeBoxActive());
    QTest::keyClick(window, Qt::Key_X, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->shapeBoxActive());
    CHECK(canvasItem->pixelColor(30, 30) == QColor(255, 255, 255, 255));

    QTest::keyClick(window, Qt::Key_V, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->hasFloatingSelection());
    canvasItem->commitFloatingSelection();
    QCoreApplication::processEvents();
    int bluePixels = 0;
    for (int y = 0; y < 100; ++y) {
        for (int x = 0; x < 120; ++x) {
            const QColor c = canvasItem->pixelColor(x, y);
            if (c.blue() > 180 && c.red() < 60) {
                ++bluePixels;
            }
        }
    }
    CHECK(bluePixels > 500);

    // 5. Active custom sticker responds to Delete and Backspace
    QTemporaryDir stickerTmp;
    CHECK(stickerTmp.isValid());
    const QString st1 = stickerTmp.filePath(QStringLiteral("s1.png"));
    const QString st2 = stickerTmp.filePath(QStringLiteral("s2.png"));
    {
        QImage i1(24, 24, QImage::Format_RGBA8888);
        i1.fill(QColor(220, 120, 20, 255));
        CHECK(i1.save(st1, "PNG"));
        QImage i2(24, 24, QImage::Format_RGBA8888);
        i2.fill(QColor(30, 180, 90, 255));
        CHECK(i2.save(st2, "PNG"));
    }
    CHECK(canvasItem->addCustomSticker(st1));
    CHECK(canvasItem->stickerBoxActive());
    QTest::keyClick(window, Qt::Key_Delete);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->stickerBoxActive());

    CHECK(canvasItem->addCustomSticker(st2));
    CHECK(canvasItem->stickerBoxActive());
    QTest::keyClick(window, Qt::Key_Backspace);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->stickerBoxActive());

    // 6. All 26 2D shape buttons render exact vector ShapeIcon and Stamp/predefined sticker controls are removed
    window->setProperty("activeTab", 4);
    QCoreApplication::processEvents();
    for (int st = 0; st <= 25; ++st) {
        auto* icon = findVisual(window->contentItem(), QStringLiteral("shapeIcon_%1").arg(st));
        CHECK(icon != nullptr);
        CHECK(icon->property("shapeType").toInt() == st);
    }
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnShapeStamp")) == nullptr);
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnPanelShapeStamp")) == nullptr);
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnStickerStamp")) == nullptr);
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnPanelStickerStamp")) == nullptr);
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnStickerCatFigurative")) == nullptr);
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnStickerCatTextures")) == nullptr);
    CHECK(findVisual(window->contentItem(), QStringLiteral("btnStickerCatCustom")) == nullptr);
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    g_prevHandler = qInstallMessageHandler(captureWarnings);

    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    QTemporaryDir tmp;
    CHECK(tmp.isValid());
    GoldenCanvasItem::setSettingsFileOverride(tmp.filePath(QStringLiteral("phase8.ini")));
    GoldenCanvasItem::setRecoveryDirOverride(tmp.filePath(QStringLiteral("rec")));
    GoldenCanvasItem::setCustomStickersDirOverride(tmp.filePath(QStringLiteral("stickers")));

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    CHECK(QTest::qWaitForWindowExposed(window));

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);

    testLanguageWelcomeModalFirstRun(window, canvasItem);
    testQuickSwitchersDarkModeAndContrast(window, canvasItem);
    testBilingualAuditAndPtPtPurity(window, canvasItem);
    testFluentToolTips(window, canvasItem);
    testAsepriteShortcutsAndTextBlocking(window, canvasItem);
    testActiveShapeAndStickerKeyboardActions(window, canvasItem);

    GoldenCanvasItem::setSettingsFileOverride(QString());
    GoldenCanvasItem::setRecoveryDirOverride(QString());
    GoldenCanvasItem::setCustomStickersDirOverride(QString());

    qInstallMessageHandler(g_prevHandler);
    if (!g_warnings.isEmpty()) {
        for (const QString& w : g_warnings) {
            std::cerr << "QML/Qt warning: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_warnings.isEmpty());

    std::cout << "test_phase8_theme_aseprite_shortcuts: all Phase 8 tests passed with 0 warnings\n";
    return 0;
}
