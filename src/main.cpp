// Golden Paint - Entry Point (Paint 3D Fluent UI + Krita Core Engine)

#include "ui/paint3d_mainwindow.h"
#include "ui/paint3d_widgets.h"

#include <QApplication>
#include <QDir>
#include <QMouseEvent>
#include <QTimer>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setStyle(new ui::AbsoluteSliderStyle(app.style()));
    app.setApplicationName(QStringLiteral("Golden Paint"));
    app.setOrganizationName(QStringLiteral("GoldenPaint"));
    app.setApplicationVersion(QStringLiteral("2.0.0"));

    ui::Paint3DMainWindow win;
    win.show();

    // Optional offscreen/CI screenshot verification hook:
    //   GOLDEN_DUMP_DIR=/path/to/dir ./goldenPaint
    const QString dumpDir = qEnvironmentVariable("GOLDEN_DUMP_DIR");
    if (!dumpDir.isEmpty()) {
        QDir().mkpath(dumpDir);
        QTimer::singleShot(150, &win, [&win, &app, dumpDir]() {
            // Portuguese (PT) Light Mode captures
            win.setPortuguese(true);
            win.setDarkMode(false);
            win.selectTopTab(0);
            win.canvas()->fitToWindow();
            app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/01_brushes_pt_light.png"));

            win.selectTopTab(1); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/02_shapes_pt_light.png"));

            win.selectTopTab(2); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/03_layers_pt_light.png"));

            win.selectTopTab(3); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/04_stickers_pt_light.png"));

            win.selectTopTab(4); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/05_text_pt_light.png"));

            win.selectTopTab(5); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/06_effects_pt_light.png"));

            win.selectTopTab(6); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/07_canvas_pt_light.png"));

            win.openMenuOverlay(); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/08_menu_pt_light.png"));
            win.closeMenuOverlay();

            // English (EN) Light & Dark Mode captures
            win.setPortuguese(false);
            win.selectTopTab(0); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/09_brushes_en_light.png"));

            win.selectTopTab(2); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/10_layers_en_light.png"));

            win.setDarkMode(true);
            win.selectTopTab(0); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/11_brushes_en_dark.png"));

            win.setPortuguese(true);
            win.selectTopTab(2); app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/12_layers_pt_dark.png"));

            win.setPortuguese(true);
            win.setDarkMode(false);
            win.selectTopTab(6);
            win.document()->setTransparentCanvas(true);
            win.canvas()->setZoom(48.0);
            app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/13_transparent_1px_grid_pt.png"));

            // Small 16x16 transparent canvas with crisp SOLID 2D Circle (zero translucent gray mush!)
            win.document()->reset(16, 16, true);
            win.selectTopTab(1);
            win.canvas()->setShapeKind(krita_engine::Shape2DKind::Circle);
            win.canvas()->shapeStyle().hasFill = false;
            win.canvas()->shapeStyle().hasStroke = true;
            win.canvas()->shapeStyle().strokeColor = QColor(0x11, 0x11, 0x11);
            win.canvas()->shapeStyle().strokeWidth = 1;
            app.processEvents();
            QPoint c(win.canvas()->width() / 2, win.canvas()->height() / 2);
            QMouseEvent press(QEvent::MouseButtonPress, c, c, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
            QMouseEvent release(QEvent::MouseButtonRelease, c, c, Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
            QCoreApplication::sendEvent(win.canvas(), &press);
            QCoreApplication::sendEvent(win.canvas(), &release);
            app.processEvents();
            win.grab().save(dumpDir + QStringLiteral("/14_small_canvas_2dshape_pt.png"));

            app.quit();
        });
    }

    return app.exec();
}
