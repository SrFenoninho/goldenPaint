#pragma once

#include <QApplication>
#include <QPalette>
#include <QString>
#include <QStringList>

class GoldenCanvasItem;

void setupGoldenPaintApplication(QApplication& app);
QString extractStartupFilePath(const QStringList& args);
bool openStartupFileFromArgs(const QStringList& args, GoldenCanvasItem* canvasItem);

