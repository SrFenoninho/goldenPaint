#include "file_dialog_provider.h"
#include <QApplication>
#include <QFileDialog>

QString DefaultFileDialogProvider::getOpenFileName(const QString& title, const QString& filter) {
    if (!qobject_cast<QApplication*>(QCoreApplication::instance()) ||
        QGuiApplication::platformName() == QStringLiteral("offscreen")) {
        return QString();
    }
    const QString dlgTitle = title.isEmpty() ? QStringLiteral("Abrir ficheiro") : title;
    const QString dlgFilter = filter.isEmpty()
        ? QStringLiteral("Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg)")
        : filter;
    return QFileDialog::getOpenFileName(nullptr, dlgTitle, QString(), dlgFilter);
}

QString DefaultFileDialogProvider::getSaveFileName(const QString& title, const QString& defaultName, const QString& filter) {
    if (!qobject_cast<QApplication*>(QCoreApplication::instance()) ||
        QGuiApplication::platformName() == QStringLiteral("offscreen")) {
        return QString();
    }
    const QString dlgTitle = title.isEmpty() ? QStringLiteral("Guardar ficheiro") : title;
    const QString dlgFilter = filter.isEmpty()
        ? QStringLiteral("Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg)")
        : filter;
    return QFileDialog::getSaveFileName(nullptr, dlgTitle, defaultName, dlgFilter);
}
