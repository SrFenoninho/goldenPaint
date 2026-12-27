// Golden Paint - Krita-Derived OpenRaster (.ora) & Image Export I/O
// Adapted from Krita plugins/impex/ora (Cyrille Berger, Carsten Hartenfels):
//   SPDX-License-Identifier: GPL-2.0-or-later / GPL-3.0-or-later

#pragma once

#include "krita_document.h"
#include <QString>

namespace krita_engine {

class KritaOraIO {
public:
    static bool saveOra(const KritaDocument& doc, const QString& filePath, QString* errorOut = nullptr);
    static bool loadOra(KritaDocument& doc, const QString& filePath, QString* errorOut = nullptr);

    static bool exportImage(const KritaDocument& doc, const QString& filePath,
                            const QString& format, int quality = 92,
                            bool flattenWhite = false, QString* errorOut = nullptr);
    static bool loadImage(KritaDocument& doc, const QString& filePath, QString* errorOut = nullptr);
};

} // namespace krita_engine
