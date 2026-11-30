#include "file_dialog_provider.h"
#include <QApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QRegularExpression>
#include <QStringList>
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

QStringList extractFilterExtensions(const QString& filter) {
    QStringList exts;
    static const QRegularExpression re(QStringLiteral("\\*\\.([A-Za-z0-9]+)"));
    auto it = re.globalMatch(filter);
    while (it.hasNext()) {
        const QString ext = it.next().captured(1).toLower();
        if (!ext.isEmpty() && !exts.contains(ext)) {
            exts.append(ext);
        }
    }
    return exts;
}

QString fileNameSuffix(const QString& path) {
    const QString fname = QFileInfo(path.trimmed()).fileName();
    const int dot = fname.lastIndexOf(QLatin1Char('.'));
    if (dot > 0 && dot + 1 < fname.size()) {
        return fname.mid(dot + 1).toLower();
    }
    return QString();
}

bool isSupportedSaveExtension(const QString& ext) {
    static const QStringList kSupported = {
        QStringLiteral("ora"), QStringLiteral("png"), QStringLiteral("jpg"),
        QStringLiteral("jpeg"), QStringLiteral("bmp"), QStringLiteral("webp"),
        QStringLiteral("tiff"), QStringLiteral("tif"), QStringLiteral("pdf")
    };
    return kSupported.contains(ext);
}

} // namespace

QString DefaultFileDialogProvider::applyDefaultSaveSuffix(const QString& filePath, const QString& selectedFilter,
                                                          const QString& defaultName) {
    const QString trimmed = filePath.trimmed();
    if (trimmed.isEmpty()) {
        return QString();
    }

    const QString primaryFilter = selectedFilter.section(QStringLiteral(";;"), 0, 0);
    const QStringList filterExts = extractFilterExtensions(primaryFilter);
    const QString existingExt = fileNameSuffix(trimmed);
    if (!existingExt.isEmpty() && (filterExts.contains(existingExt) || isSupportedSaveExtension(existingExt))) {
        return trimmed;
    }

    QString base = trimmed;
    while (base.endsWith(QLatin1Char('.'))) {
        base.chop(1);
    }
    if (base.isEmpty()) {
        return QString();
    }

    const QString defExt = fileNameSuffix(defaultName);

    QString chosenExt;
    if (filterExts.size() == 1 ||
        (filterExts.size() == 2 && filterExts.contains(QStringLiteral("jpg")) && filterExts.contains(QStringLiteral("jpeg"))) ||
        (filterExts.size() == 2 && filterExts.contains(QStringLiteral("tiff")) && filterExts.contains(QStringLiteral("tif")))) {
        chosenExt = filterExts.first();
    } else if (!defExt.isEmpty() && (filterExts.isEmpty() || filterExts.contains(defExt))) {
        chosenExt = defExt;
    } else if (!filterExts.isEmpty()) {
        chosenExt = filterExts.first();
    } else {
        chosenExt = QStringLiteral("ora");
    }

    return base + QLatin1Char('.') + chosenExt;
}

QString DefaultFileDialogProvider::getOpenFileName(const QString& title, const QString& filter) {
    if (!qobject_cast<QApplication*>(QCoreApplication::instance()) ||
        QGuiApplication::platformName() == QStringLiteral("offscreen")) {
        return QString();
    }
    const QString dlgTitle = title.isEmpty() ? QStringLiteral("Abrir ficheiro") : title;
    const QString dlgFilter = filter.isEmpty()
        ? QStringLiteral("Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Imagens BMP (*.bmp);;Imagens WebP (*.webp);;Imagens TIFF (*.tiff *.tif)")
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
        ? QStringLiteral("OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Imagens BMP (*.bmp);;Imagens WebP (*.webp);;Imagens TIFF (*.tiff *.tif)")
        : filter;
    QFileDialog dialog(QApplication::activeWindow(), dlgTitle, QString(), dlgFilter);
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setFileMode(QFileDialog::AnyFile);

    const QString defExt = fileNameSuffix(defaultName);
    const QStringList filters = dlgFilter.split(QStringLiteral(";;"), Qt::SkipEmptyParts);
    if (!defExt.isEmpty()) {
        for (const QString& f : filters) {
            if (extractFilterExtensions(f).contains(defExt)) {
                dialog.selectNameFilter(f);
                break;
            }
        }
    }
    if (!defaultName.isEmpty()) {
        dialog.selectFile(defaultName);
    }
    attachTransientParent(dialog);
    if (dialog.exec() == QDialog::Accepted && !dialog.selectedFiles().isEmpty()) {
        return applyDefaultSaveSuffix(dialog.selectedFiles().first(), dialog.selectedNameFilter(), defaultName);
    }
    return QString();
}
