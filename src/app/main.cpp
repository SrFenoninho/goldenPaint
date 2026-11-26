#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QDir>
#include <QImage>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    const QStringList args = app.arguments();

    if (args.contains(QStringLiteral("--self-test"))) {
        auto mock = std::make_shared<MockFileDialogProvider>();
        GoldenCanvasItem::setFileDialogProvider(mock);

        QQmlApplicationEngine engine;
        engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
        if (engine.rootObjects().isEmpty()) {
            return 1;
        }
        auto* win = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
        if (!win) {
            return 1;
        }
        win->setIcon(app.windowIcon());
        win->show();
        QCoreApplication::processEvents();

        win->setProperty("menuOpen", true);
        QCoreApplication::processEvents();

        const char* menuButtons[] = {
            "btnMenuBack", "btnMenuNew", "btnMenuOpen", "btnMenuInsert",
            "btnMenuSave", "btnMenuSaveAs", "btnSaveAsImage", "btnSaveAsProject"
        };
        for (const char* bName : menuButtons) {
            auto* btn = win->findChild<QQuickItem*>(bName);
            if (!btn) {
                std::cerr << "Botao do menu nao encontrado no auto-teste: " << bName << "\n";
                return 1;
            }
            QMetaObject::invokeMethod(btn, "clicked");
            QCoreApplication::processEvents();
        }

        win->setProperty("menuOpen", false);
        QCoreApplication::processEvents();
        GoldenCanvasItem::setFileDialogProvider(nullptr);
        return 0;
    }

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    if (engine.rootObjects().isEmpty()) {
        return -1;
    }
    const bool doGrab = args.contains(QStringLiteral("--screenshot")) || qEnvironmentVariableIsSet("GOLDEN_GRAB_SCREENSHOTS");
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    if (window) {
        window->setIcon(app.windowIcon());
        auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
        const bool openedStartup = openStartupFileFromArgs(args, canvasItem);
        if (!openedStartup && !doGrab && canvasItem) {
            canvasItem->checkRecoverySession();
        }
    }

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
