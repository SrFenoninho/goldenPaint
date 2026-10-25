#pragma once

#include <QString>
#include "golden/layer_stack.h"

namespace golden_app {

bool saveLayerStackToOra(const golden::LayerStack& stack, const QString& filePath, QString* errorMessage = nullptr);

bool loadLayerStackFromOra(golden::LayerStack& stack, const QString& filePath, QString* errorMessage = nullptr);

} // namespace golden_app
