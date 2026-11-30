#include "app_setup.h"
#include <QQuickStyle>
#include <QPalette>
#include <QColor>
#include <QIcon>
#include <QImage>
#include <QPixmap>

#include "canvas_item.h"

void setupGoldenPaintApplication(QApplication& app) {
    QQuickStyle::setStyle("Basic");

    app.setApplicationName("Golden Paint");
    app.setApplicationDisplayName("Golden Paint");
    app.setOrganizationName("golden_paint");
    app.setDesktopFileName(QStringLiteral("io.github.golden_paint.GoldenPaint"));

    QImage baseImg(QStringLiteral(":/assets/GoldenPaint.png"));
    if (!baseImg.isNull()) {
        baseImg = baseImg.convertToFormat(QImage::Format_ARGB32);
        QIcon appIcon;
        const int iconSizes[] = {16, 22, 24, 32, 48, 64, 128, 256, 512};
        for (int s : iconSizes) {
            appIcon.addPixmap(QPixmap::fromImage(baseImg.scaled(s, s, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
        }
        appIcon.addPixmap(QPixmap::fromImage(baseImg));
        app.setWindowIcon(appIcon);
    }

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
    pal.setColor(QPalette::Disabled, QPalette::Highlight, highlightColor);
    pal.setColor(QPalette::Disabled, QPalette::HighlightedText, highlightedTextColor);

    QApplication::setPalette(pal);

    registerGoldenPaintTypes();
}

QString extractStartupFilePath(const QStringList& args) {
    bool endOfOptions = false;
    for (int i = 1; i < args.size(); ++i) {
        if (!endOfOptions) {
            if (args[i] == QStringLiteral("--")) {
                endOfOptions = true;
                continue;
            }
            if (args[i] == QStringLiteral("--screenshot")) {
                if (i + 1 < args.size() && !args[i + 1].startsWith(QLatin1Char('-'))) {
                    ++i;
                }
                continue;
            }
            if (args[i].startsWith(QLatin1Char('-'))) {
                continue;
            }
        }
        if (!args[i].trimmed().isEmpty()) {
            return args[i];
        }
    }
    return QString();
}

bool openStartupFileFromArgs(const QStringList& args, GoldenCanvasItem* canvasItem) {
    if (!canvasItem) {
        return false;
    }
    const QString path = extractStartupFilePath(args);
    if (path.isEmpty()) {
        return false;
    }
    return canvasItem->openFile(path);
}

