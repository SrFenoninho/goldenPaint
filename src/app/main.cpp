#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QQuickStyle>
#include <QPalette>
#include <QColor>
#include <QDir>
#include <QImage>

#include "canvas_item.h"

int main(int argc, char* argv[]) {
    // Forcar estilo Basic para nao herdar temas escuros do ambiente de trabalho
    QQuickStyle::setStyle("Basic");

    QGuiApplication app(argc, argv);
    app.setApplicationName("golden_paint");
    app.setOrganizationName("golden_paint");

    // Paleta clara completa e uniforme em todos os grupos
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

    // Grupo Disabled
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
    pal.setColor(QPalette::Disabled, QPalette::Highlight, highlightColor);
    pal.setColor(QPalette::Disabled, QPalette::HighlightedText, highlightedTextColor);

    QGuiApplication::setPalette(pal);

    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));

    const QStringList args = app.arguments();
    const bool doGrab = args.contains(QStringLiteral("--screenshot")) || qEnvironmentVariableIsSet("GOLDEN_GRAB_SCREENSHOTS");
    if (doGrab) {
        QString outDir = qEnvironmentVariable("P3D_GOLDEN");
        for (int i = 1; i < args.size(); ++i) {
            if (args[i] == "--screenshot" && i + 1 < args.size()) {
                outDir = args[i + 1];
                break;
            }
        }
        if (outDir.isEmpty()) {
            outDir = QStringLiteral("/tmp/p3d-golden");
        }
        const QString targetDir = outDir + QStringLiteral("/saidas/ui-m3");
        QDir().mkpath(targetDir);

        if (!engine.rootObjects().isEmpty()) {
            auto* win = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
            if (win) {
                win->show();
                QCoreApplication::processEvents();

                struct TabInfo { int tab; const char* name; };
                const TabInfo tabs[] = {
                    { 0, "01_pinceis" },
                    { 4, "02_formas_2d" },
                    { 5, "03_autocolantes" },
                    { 3, "04_texto" },
                    { 6, "05_efeitos" },
                    { 1, "06_tela" },
                    { 2, "07_camadas" }
                };

                for (const auto& t : tabs) {
                    win->setProperty("activeTab", t.tab);
                    QCoreApplication::processEvents();
                    QImage img = win->grabWindow();
                    img.save(targetDir + "/" + t.name + ".png");
                }

                win->setProperty("activeTab", 3);
                QCoreApplication::processEvents();
                auto* combo = win->findChild<QQuickItem*>("comboFontFamily");
                if (combo) {
                    QVariant popupVar = combo->property("popup");
                    if (popupVar.isValid()) {
                        QObject* popupObj = popupVar.value<QObject*>();
                        if (popupObj) {
                            QMetaObject::invokeMethod(popupObj, "open");
                        }
                    }
                }
                QCoreApplication::processEvents();
                QImage imgFont = win->grabWindow();
                imgFont.save(targetDir + "/08_texto_fontes_aberto.png");

                return 0;
            }
        }
    }

    return app.exec();
}
