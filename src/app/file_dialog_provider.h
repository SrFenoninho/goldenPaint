#pragma once

#include <QString>
#include <memory>

class FileDialogProvider {
public:
    virtual ~FileDialogProvider() = default;
    virtual QString getOpenFileName(const QString& title, const QString& filter) = 0;
    virtual QString getSaveFileName(const QString& title, const QString& defaultName, const QString& filter) = 0;
};

class DefaultFileDialogProvider : public FileDialogProvider {
public:
    QString getOpenFileName(const QString& title, const QString& filter) override;
    QString getSaveFileName(const QString& title, const QString& defaultName, const QString& filter) override;
    static QString applyDefaultSaveSuffix(const QString& filePath, const QString& selectedFilter,
                                          const QString& defaultName = QString());
};

class MockFileDialogProvider : public FileDialogProvider {
public:
    QString nextOpenFile;
    QString nextSaveFile;
    QString lastOpenTitle;
    QString lastOpenFilter;
    QString lastSaveTitle;
    QString lastSaveDefaultName;
    QString lastSaveFilter;

    QString getOpenFileName(const QString& title, const QString& filter) override {
        lastOpenTitle = title;
        lastOpenFilter = filter;
        return nextOpenFile;
    }

    QString getSaveFileName(const QString& title, const QString& defaultName, const QString& filter) override {
        lastSaveTitle = title;
        lastSaveDefaultName = defaultName;
        lastSaveFilter = filter;
        return nextSaveFile;
    }
};

