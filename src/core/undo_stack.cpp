#include "golden/undo_stack.h"
#include "golden/layer_stack.h"

#include <algorithm>
#include <climits>

namespace golden {

namespace {

Rect computeBoundingRect(int width, int height,
                         const std::vector<uint8_t> &before,
                         const std::vector<uint8_t> &after) {
  if (width <= 0 || height <= 0 || before.size() != after.size()) {
    return {0, 0, 0, 0};
  }
  const uint64_t expectedBytes =
      static_cast<uint64_t>(width) * static_cast<uint64_t>(height) * 4ULL;
  if (before.size() < expectedBytes) {
    return {0, 0, 0, 0};
  }

  int minX = INT_MAX;
  int minY = INT_MAX;
  int maxX = -1;
  int maxY = -1;

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4ULL;
      if (before[offset] != after[offset] ||
          before[offset + 1] != after[offset + 1] ||
          before[offset + 2] != after[offset + 2] ||
          before[offset + 3] != after[offset + 3]) {
        minX = std::min(minX, x);
        minY = std::min(minY, y);
        maxX = std::max(maxX, x);
        maxY = std::max(maxY, y);
      }
    }
  }

  if (maxX < 0) {
    return {0, 0, 0, 0};
  }

  return {minX, minY, maxX - minX + 1, maxY - minY + 1};
}

std::vector<uint8_t>
extractSubRect(int canvasWidth, const std::vector<uint8_t> &pixels, Rect rect) {
  if (canvasWidth <= 0 || rect.width <= 0 || rect.height <= 0 || rect.x < 0 ||
      rect.y < 0 || rect.x > canvasWidth - rect.width) {
    return {};
  }

  const size_t rowBytes = static_cast<size_t>(rect.width) * 4ULL;
  std::vector<uint8_t> result(rowBytes * static_cast<size_t>(rect.height));
  for (int y = 0; y < rect.height; ++y) {
    const size_t srcOffset =
        (static_cast<size_t>(rect.y + y) * static_cast<size_t>(canvasWidth) +
         static_cast<size_t>(rect.x)) * 4ULL;
    if (srcOffset + rowBytes > pixels.size()) {
      return {};
    }
    const size_t dstOffset = static_cast<size_t>(y) * rowBytes;
    std::copy_n(&pixels[srcOffset], rowBytes, &result[dstOffset]);
  }
  return result;
}

void applySubRect(Canvas &canvas, Rect rect,
                  const std::vector<uint8_t> &patch) {
  if (rect.width <= 0 || rect.height <= 0 || patch.empty()) {
    return;
  }

  auto &raw = canvas.rawData();
  const int canvasWidth = canvas.width();
  const int canvasHeight = canvas.height();
  if (canvasWidth <= 0 || canvasHeight <= 0) {
    return;
  }

  const size_t expectedPatchBytes =
      static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height) * 4ULL;
  if (patch.size() < expectedPatchBytes) {
    return;
  }

  const int startX = std::max(0, -rect.x);
  const int endX = std::min(rect.width, canvasWidth - rect.x);
  if (startX >= endX) {
    return;
  }

  const size_t copyBytes = static_cast<size_t>(endX - startX) * 4ULL;
  for (int y = 0; y < rect.height; ++y) {
    const int targetY = rect.y + y;
    if (targetY < 0 || targetY >= canvasHeight) {
      continue;
    }

    const size_t srcOffset =
        (static_cast<size_t>(y) * static_cast<size_t>(rect.width) +
         static_cast<size_t>(startX)) * 4ULL;
    const size_t dstOffset =
        (static_cast<size_t>(targetY) * static_cast<size_t>(canvasWidth) +
         static_cast<size_t>(rect.x + startX)) * 4ULL;
    std::copy_n(&patch[srcOffset], copyBytes, &raw[dstOffset]);
  }
}

} // namespace

PaintStrokeCommand::PaintStrokeCommand(int canvasWidth, int canvasHeight,
                                       const std::vector<uint8_t> &before,
                                       const std::vector<uint8_t> &after,
                                       size_t layerIndex)
    : m_rect(computeBoundingRect(canvasWidth, canvasHeight, before, after)),
      m_before(extractSubRect(canvasWidth, before, m_rect)),
      m_after(extractSubRect(canvasWidth, after, m_rect)),
      m_layerIndex(layerIndex) {}

PaintStrokeCommand::PaintStrokeCommand(std::vector<uint8_t> before,
                                       std::vector<uint8_t> after,
                                       size_t layerIndex)
    : m_rect({0, 0, 0, 0}), m_before(std::move(before)),
      m_after(std::move(after)), m_layerIndex(layerIndex) {}

PaintStrokeCommand::PaintStrokeCommand(Rect rect, std::vector<uint8_t> before,
                                       std::vector<uint8_t> after,
                                       size_t layerIndex)
    : m_rect(rect), m_before(std::move(before)), m_after(std::move(after)),
      m_layerIndex(layerIndex) {}

void PaintStrokeCommand::undo(Canvas &canvas) {
  if (m_rect.width > 0 && m_rect.height > 0) {
    applySubRect(canvas, m_rect, m_before);
  } else if (m_before.size() == canvas.rawData().size()) {
    canvas.rawData() = m_before;
  }
}

void PaintStrokeCommand::redo(Canvas &canvas) {
  if (m_rect.width > 0 && m_rect.height > 0) {
    applySubRect(canvas, m_rect, m_after);
  } else if (m_after.size() == canvas.rawData().size()) {
    canvas.rawData() = m_after;
  }
}

void PaintStrokeCommand::undo(LayerStack &stack) {
  if (m_layerIndex >= stack.layerCount()) {
    return;
  }
  if (m_rect.isEmpty() && m_before.empty()) {
    return;
  }
  undo(stack.layer(m_layerIndex).canvas());
  stack.invalidate(m_rect);
}

void PaintStrokeCommand::redo(LayerStack &stack) {
  if (m_layerIndex >= stack.layerCount()) {
    return;
  }
  if (m_rect.isEmpty() && m_after.empty()) {
    return;
  }
  redo(stack.layer(m_layerIndex).canvas());
  stack.invalidate(m_rect);
}

size_t PaintStrokeCommand::memorySize() const {
  return sizeof(PaintStrokeCommand) + m_before.size() + m_after.size();
}

Rect PaintStrokeCommand::rect() const { return m_rect; }

size_t PaintStrokeCommand::layerIndex() const { return m_layerIndex; }

CanvasResizeCommand::CanvasResizeCommand(int oldWidth, int oldHeight,
                                         std::vector<uint8_t> oldPixels,
                                         int newWidth, int newHeight,
                                         std::vector<uint8_t> newPixels)
    : m_oldWidth(oldWidth), m_oldHeight(oldHeight),
      m_oldLayers({std::move(oldPixels)}), m_newWidth(newWidth),
      m_newHeight(newHeight), m_newLayers({std::move(newPixels)}) {}

CanvasResizeCommand::CanvasResizeCommand(
    int oldWidth, int oldHeight, std::vector<std::vector<uint8_t>> oldLayers,
    int newWidth, int newHeight, std::vector<std::vector<uint8_t>> newLayers)
    : m_oldWidth(oldWidth), m_oldHeight(oldHeight),
      m_oldLayers(std::move(oldLayers)), m_newWidth(newWidth),
      m_newHeight(newHeight), m_newLayers(std::move(newLayers)) {}

void CanvasResizeCommand::undo(Canvas &canvas) {
  if (!m_oldLayers.empty()) {
    canvas.restore(m_oldWidth, m_oldHeight, m_oldLayers[0]);
  }
}

void CanvasResizeCommand::redo(Canvas &canvas) {
  if (!m_newLayers.empty()) {
    canvas.restore(m_newWidth, m_newHeight, m_newLayers[0]);
  }
}

void CanvasResizeCommand::undo(LayerStack &stack) {
  if (m_oldLayers.size() == stack.layerCount()) {
    stack.restoreDimensions(m_oldWidth, m_oldHeight, m_oldLayers);
  } else if (!m_oldLayers.empty() && stack.resize(m_oldWidth, m_oldHeight, {0, 0, 0, 0})) {
    undo(stack.activeLayer().canvas());
    stack.invalidate();
  }
}

void CanvasResizeCommand::redo(LayerStack &stack) {
  if (m_newLayers.size() == stack.layerCount()) {
    stack.restoreDimensions(m_newWidth, m_newHeight, m_newLayers);
  } else if (!m_newLayers.empty() && stack.resize(m_newWidth, m_newHeight, {0, 0, 0, 0})) {
    redo(stack.activeLayer().canvas());
    stack.invalidate();
  }
}

size_t CanvasResizeCommand::memorySize() const {
  size_t total = sizeof(CanvasResizeCommand);
  for (const auto &layerPixels : m_oldLayers) {
    total += layerPixels.size();
  }
  for (const auto &layerPixels : m_newLayers) {
    total += layerPixels.size();
  }
  return total;
}

AddLayerCommand::AddLayerCommand(size_t index, Layer layer, int oldActiveIndex)
    : m_index(index), m_layer(std::move(layer)),
      m_oldActiveIndex(oldActiveIndex) {}

void AddLayerCommand::undo(LayerStack &stack) {
  if (stack.removeLayer(m_index)) {
    stack.setActiveIndex(m_oldActiveIndex);
  }
}

void AddLayerCommand::redo(LayerStack &stack) {
  if (stack.insertLayer(m_index, m_layer)) {
    stack.setActiveIndex(static_cast<int>(m_index));
  }
}

size_t AddLayerCommand::memorySize() const {
  return sizeof(AddLayerCommand) + m_layer.canvas().rawData().size() +
         m_layer.name().capacity();
}

RemoveLayerCommand::RemoveLayerCommand(size_t index, Layer removedLayer,
                                       int oldActiveIndex)
    : m_index(index), m_layer(std::move(removedLayer)),
      m_oldActiveIndex(oldActiveIndex) {}

void RemoveLayerCommand::undo(LayerStack &stack) {
  if (stack.insertLayer(m_index, m_layer)) {
    stack.setActiveIndex(m_oldActiveIndex);
  }
}

void RemoveLayerCommand::redo(LayerStack &stack) { stack.removeLayer(m_index); }

size_t RemoveLayerCommand::memorySize() const {
  return sizeof(RemoveLayerCommand) + m_layer.canvas().rawData().size() +
         m_layer.name().capacity();
}

DuplicateLayerCommand::DuplicateLayerCommand(size_t duplicateIndex, Layer layer,
                                             int oldActiveIndex)
    : m_duplicateIndex(duplicateIndex), m_layer(std::move(layer)),
      m_oldActiveIndex(oldActiveIndex) {}

void DuplicateLayerCommand::undo(LayerStack &stack) {
  if (stack.removeLayer(m_duplicateIndex)) {
    stack.setActiveIndex(m_oldActiveIndex);
  }
}

void DuplicateLayerCommand::redo(LayerStack &stack) {
  if (stack.insertLayer(m_duplicateIndex, m_layer)) {
    stack.setActiveIndex(static_cast<int>(m_duplicateIndex));
  }
}

size_t DuplicateLayerCommand::memorySize() const {
  return sizeof(DuplicateLayerCommand) + m_layer.canvas().rawData().size() +
         m_layer.name().capacity();
}

ReorderLayerCommand::ReorderLayerCommand(size_t fromIndex, size_t toIndex,
                                         int oldActiveIndex, int newActiveIndex)
    : m_fromIndex(fromIndex), m_toIndex(toIndex),
      m_oldActiveIndex(oldActiveIndex), m_newActiveIndex(newActiveIndex) {}

void ReorderLayerCommand::undo(LayerStack &stack) {
  stack.reorderLayer(m_toIndex, m_fromIndex);
  stack.setActiveIndex(m_oldActiveIndex);
}

void ReorderLayerCommand::redo(LayerStack &stack) {
  stack.reorderLayer(m_fromIndex, m_toIndex);
  stack.setActiveIndex(m_newActiveIndex);
}

size_t ReorderLayerCommand::memorySize() const {
  return sizeof(ReorderLayerCommand);
}

SetLayerVisibilityCommand::SetLayerVisibilityCommand(size_t index,
                                                     bool oldVisible,
                                                     bool newVisible)
    : m_index(index), m_oldVisible(oldVisible), m_newVisible(newVisible) {}

void SetLayerVisibilityCommand::undo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setVisible(m_oldVisible);
    stack.invalidate();
  }
}

void SetLayerVisibilityCommand::redo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setVisible(m_newVisible);
    stack.invalidate();
  }
}

size_t SetLayerVisibilityCommand::memorySize() const {
  return sizeof(SetLayerVisibilityCommand);
}

SetLayerOpacityCommand::SetLayerOpacityCommand(size_t index, float oldOpacity,
                                               float newOpacity)
    : m_index(index), m_oldOpacity(oldOpacity), m_newOpacity(newOpacity) {}

void SetLayerOpacityCommand::undo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setOpacity(m_oldOpacity);
    stack.invalidate();
  }
}

void SetLayerOpacityCommand::redo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setOpacity(m_newOpacity);
    stack.invalidate();
  }
}

size_t SetLayerOpacityCommand::memorySize() const {
  return sizeof(SetLayerOpacityCommand);
}

SetLayerBlendModeCommand::SetLayerBlendModeCommand(size_t index,
                                                   BlendMode oldMode,
                                                   BlendMode newMode)
    : m_index(index), m_oldMode(oldMode), m_newMode(newMode) {}

void SetLayerBlendModeCommand::undo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setBlendMode(m_oldMode);
    stack.invalidate();
  }
}

void SetLayerBlendModeCommand::redo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setBlendMode(m_newMode);
    stack.invalidate();
  }
}

size_t SetLayerBlendModeCommand::memorySize() const {
  return sizeof(SetLayerBlendModeCommand);
}

RenameLayerCommand::RenameLayerCommand(size_t index, std::string oldName,
                                       std::string newName)
    : m_index(index), m_oldName(std::move(oldName)),
      m_newName(std::move(newName)) {}

void RenameLayerCommand::undo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setName(m_oldName);
  }
}

void RenameLayerCommand::redo(LayerStack &stack) {
  if (m_index < stack.layerCount()) {
    stack.layer(m_index).setName(m_newName);
  }
}

size_t RenameLayerCommand::memorySize() const {
  return sizeof(RenameLayerCommand) + m_oldName.capacity() +
         m_newName.capacity();
}

MergeLayerDownCommand::MergeLayerDownCommand(size_t topIndex, Layer savedBottom,
                                             Layer savedTop, int oldActiveIndex)
    : m_topIndex(topIndex), m_savedBottom(std::move(savedBottom)),
      m_savedTop(std::move(savedTop)), m_oldActiveIndex(oldActiveIndex) {}

void MergeLayerDownCommand::undo(LayerStack &stack) {
  if (m_topIndex > 0 && m_topIndex - 1 < stack.layerCount()) {
    if (stack.insertLayer(m_topIndex, m_savedTop)) {
      stack.layer(m_topIndex - 1) = m_savedBottom;
      stack.setActiveIndex(m_oldActiveIndex);
      stack.invalidate();
    }
  }
}

void MergeLayerDownCommand::redo(LayerStack &stack) {
  stack.mergeDown(m_topIndex);
}

size_t MergeLayerDownCommand::memorySize() const {
  return sizeof(MergeLayerDownCommand) +
         m_savedBottom.canvas().rawData().size() +
         m_savedTop.canvas().rawData().size() +
         m_savedBottom.name().capacity() +
         m_savedTop.name().capacity();
}

namespace {

bool isLosslessCanvasTransform(CanvasTransformCommand::Type type) {
  return type == CanvasTransformCommand::Type::Rotate90CW ||
         type == CanvasTransformCommand::Type::Rotate90CCW ||
         type == CanvasTransformCommand::Type::FlipHorizontal ||
         type == CanvasTransformCommand::Type::FlipVertical;
}

} // namespace

CanvasTransformCommand::CanvasTransformCommand(Type type)
    : m_type(type), m_oldWidth(0), m_oldHeight(0), m_newWidth(0), m_newHeight(0) {}

CanvasTransformCommand::CanvasTransformCommand(
    Type type, int oldWidth, int oldHeight,
    std::vector<std::vector<uint8_t>> oldPixels, int newWidth, int newHeight,
    std::vector<std::vector<uint8_t>> newPixels)
    : m_type(type), m_oldWidth(oldWidth), m_oldHeight(oldHeight),
      m_oldPixels(isLosslessCanvasTransform(type) ? std::vector<std::vector<uint8_t>>{} : std::move(oldPixels)),
      m_newWidth(newWidth), m_newHeight(newHeight),
      m_newPixels(isLosslessCanvasTransform(type) ? std::vector<std::vector<uint8_t>>{} : std::move(newPixels)) {}

void CanvasTransformCommand::undo(Canvas &canvas) {
  switch (m_type) {
  case Type::Rotate90CW:
    canvas.rotate90(false);
    return;
  case Type::Rotate90CCW:
    canvas.rotate90(true);
    return;
  case Type::FlipHorizontal:
    canvas.flip(true);
    return;
  case Type::FlipVertical:
    canvas.flip(false);
    return;
  default:
    if (!m_oldPixels.empty()) {
      canvas.restore(m_oldWidth, m_oldHeight, m_oldPixels[0]);
    }
    return;
  }
}

void CanvasTransformCommand::redo(Canvas &canvas) {
  switch (m_type) {
  case Type::Rotate90CW:
    canvas.rotate90(true);
    return;
  case Type::Rotate90CCW:
    canvas.rotate90(false);
    return;
  case Type::FlipHorizontal:
    canvas.flip(true);
    return;
  case Type::FlipVertical:
    canvas.flip(false);
    return;
  default:
    if (!m_newPixels.empty()) {
      canvas.restore(m_newWidth, m_newHeight, m_newPixels[0]);
    }
    return;
  }
}

void CanvasTransformCommand::undo(LayerStack &stack) {
  switch (m_type) {
  case Type::Rotate90CW:
    stack.rotate90(false);
    return;
  case Type::Rotate90CCW:
    stack.rotate90(true);
    return;
  case Type::FlipHorizontal:
    stack.flip(true);
    return;
  case Type::FlipVertical:
    stack.flip(false);
    return;
  default:
    stack.restoreDimensions(m_oldWidth, m_oldHeight, m_oldPixels);
    return;
  }
}

void CanvasTransformCommand::redo(LayerStack &stack) {
  switch (m_type) {
  case Type::Rotate90CW:
    stack.rotate90(true);
    return;
  case Type::Rotate90CCW:
    stack.rotate90(false);
    return;
  case Type::FlipHorizontal:
    stack.flip(true);
    return;
  case Type::FlipVertical:
    stack.flip(false);
    return;
  default:
    stack.restoreDimensions(m_newWidth, m_newHeight, m_newPixels);
    return;
  }
}

size_t CanvasTransformCommand::memorySize() const {
  size_t total = sizeof(*this);
  for (const auto &vec : m_oldPixels)
    total += vec.size();
  for (const auto &vec : m_newPixels)
    total += vec.size();
  return total;
}

UndoStack::UndoStack(Canvas &canvas, size_t maxMemoryBytes)
    : m_canvas(&canvas), m_maxMemoryBytes(maxMemoryBytes) {}

UndoStack::UndoStack(LayerStack &stack, size_t maxMemoryBytes)
    : m_layerStack(&stack), m_maxMemoryBytes(maxMemoryBytes) {}

void UndoStack::enforceBudget() {
  while (m_memoryUsage > m_maxMemoryBytes && m_undoList.size() > 1) {
    const size_t cmdSize = m_undoList.front()->memorySize();
    m_memoryUsage = (cmdSize <= m_memoryUsage) ? (m_memoryUsage - cmdSize) : 0;
    m_undoList.pop_front();
  }
  while (m_memoryUsage > m_maxMemoryBytes && !m_redoList.empty()) {
    const size_t cmdSize = m_redoList.front()->memorySize();
    m_memoryUsage = (cmdSize <= m_memoryUsage) ? (m_memoryUsage - cmdSize) : 0;
    m_redoList.erase(m_redoList.begin());
  }
}

void UndoStack::push(std::unique_ptr<Command> command) {
  if (!command) {
    return;
  }

  for (const auto &redoCmd : m_redoList) {
    const size_t redoSize = redoCmd->memorySize();
    m_memoryUsage = (redoSize <= m_memoryUsage) ? (m_memoryUsage - redoSize) : 0;
  }
  m_redoList.clear();

  const size_t cmdSize = command->memorySize();
  m_undoList.push_back(std::move(command));
  m_memoryUsage += cmdSize;

  enforceBudget();
}

bool UndoStack::canUndo() const { return !m_undoList.empty(); }

bool UndoStack::canRedo() const { return !m_redoList.empty(); }

void UndoStack::undo() {
  if (!canUndo()) {
    return;
  }
  auto command = std::move(m_undoList.back());
  m_undoList.pop_back();
  if (m_layerStack) {
    command->undo(*m_layerStack);
  } else if (m_canvas) {
    command->undo(*m_canvas);
  }
  m_redoList.push_back(std::move(command));
}

void UndoStack::redo() {
  if (!canRedo()) {
    return;
  }
  auto command = std::move(m_redoList.back());
  m_redoList.pop_back();
  if (m_layerStack) {
    command->redo(*m_layerStack);
  } else if (m_canvas) {
    command->redo(*m_canvas);
  }
  m_undoList.push_back(std::move(command));
}

void UndoStack::clear() {
  m_undoList.clear();
  m_redoList.clear();
  m_memoryUsage = 0;
}

size_t UndoStack::memoryUsage() const { return m_memoryUsage; }

size_t UndoStack::maxMemoryBytes() const { return m_maxMemoryBytes; }

void UndoStack::setMaxMemoryBytes(size_t bytes) {
  m_maxMemoryBytes = bytes;
  enforceBudget();
}

size_t UndoStack::undoCount() const { return m_undoList.size(); }

size_t UndoStack::redoCount() const { return m_redoList.size(); }

} // namespace golden
