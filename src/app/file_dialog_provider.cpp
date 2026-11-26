#include "file_dialog_provider.h"
#include <QApplication>
#include <QFileDialog>
#include <QWindow>

namespace {

void attachTransientParent(QFileDialog& dialog) {
    QWindow* parentWindow = QGuiApplication::focusWindow();
    if (!parentWindow) {
        for (QWindow* candidate : QGuiApplication::topLevelWindows()) {
            if (candidate && candidate->isVisible()) {
                parentWindow = candidate;
                break;
            }
        }
    }
    if (!parentWindow) {
        return;
    }
    dialog.createWinId();
    if (QWindow* dlgWindow = dialog.windowHandle(); dlgWindow && dlgWindow != parentWindow) {
        dlgWindow->setTransientParent(parentWindow);
    }
}

} // namespace

QString DefaultFileDialogProvider::getOpenFileName(const QString& title, const QString& filter) {
    if (!qobject_cast<QApplication*>(QCoreApplication::instance()) ||
        QGuiApplication::platformName() == QStringLiteral("offscreen")) {
        return QString();
    }
    const QString dlgTitle = title.isEmpty() ? QStringLiteral("Abrir ficheiro") : title;
    const QString dlgFilter = filter.isEmpty()
        ? QStringLiteral("Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg)")
        : filter;
    QFileDialog dialog(QApplication::activeWindow(), dlgTitle, QString(), dlgFilter);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setFileMode(QFileDialog::ExistingFile);
    attachTransientParent(dialog);
    if (dialog.exec() == QDialog::Accepted && !dialog.selectedFiles().isEmpty()) {
        return dialog.selectedFiles().first();
    }
    return QString();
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
    QFileDialog dialog(QApplication::activeWindow(), dlgTitle, QString(), dlgFilter);
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setFileMode(QFileDialog::AnyFile);
    if (!defaultName.isEmpty()) {
        dialog.selectFile(defaultName);
    }
    attachTransientParent(dialog);
    if (dialog.exec() == QDialog::Accepted && !dialog.selectedFiles().isEmpty()) {
        return dialog.selectedFiles().first();
    }
    return QString();
}
