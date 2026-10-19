#include "golden/undo_stack.h"

#include <cstring>
#include <utility>

namespace golden {

PaintStrokeCommand::PaintStrokeCommand(int canvasWidth, int canvasHeight,
                                       const std::vector<uint8_t>& before,
                                       const std::vector<uint8_t>& after) {
    if (before.size() != after.size() || canvasWidth <= 0 || canvasHeight <= 0) {
        m_rect = {0, 0, canvasWidth, canvasHeight};
        m_before = before;
        m_after = after;
        return;
    }

    int minY = -1;
    int maxY = -1;
    const size_t rowBytesFull = static_cast<size_t>(canvasWidth * 4);

    for (int y = 0; y < canvasHeight; ++y) {
        const size_t rowOffset = static_cast<size_t>(y * canvasWidth * 4);
        if (std::memcmp(&before[rowOffset], &after[rowOffset], rowBytesFull) != 0) {
            if (minY == -1) {
                minY = y;
            }
            maxY = y;
        }
    }

    if (minY == -1) {
        m_rect = {0, 0, 0, 0};
        return;
    }

    int minX = canvasWidth;
    int maxX = -1;

    for (int y = minY; y <= maxY; ++y) {
        for (int x = 0; x < canvasWidth; ++x) {
            const size_t px = static_cast<size_t>((y * canvasWidth + x) * 4);
            if (before[px] != after[px] ||
                before[px + 1] != after[px + 1] ||
                before[px + 2] != after[px + 2] ||
                before[px + 3] != after[px + 3]) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
            }
        }
    }

    const int rectW = maxX - minX + 1;
    const int rectH = maxY - minY + 1;
    m_rect = {minX, minY, rectW, rectH};

    const size_t regionBytes = static_cast<size_t>(rectW * rectH * 4);
    m_before.resize(regionBytes);
    m_after.resize(regionBytes);

    const size_t rowBytes = static_cast<size_t>(rectW * 4);
    for (int y = 0; y < rectH; ++y) {
        const int srcY = minY + y;
        const size_t srcOffset = static_cast<size_t>((srcY * canvasWidth + minX) * 4);
        const size_t dstOffset = static_cast<size_t>(y * rectW * 4);
        std::memcpy(&m_before[dstOffset], &before[srcOffset], rowBytes);
        std::memcpy(&m_after[dstOffset], &after[srcOffset], rowBytes);
    }
}

PaintStrokeCommand::PaintStrokeCommand(std::vector<uint8_t> before, std::vector<uint8_t> after)
    : m_rect{0, 0, 0, 0}, m_before(std::move(before)), m_after(std::move(after)) {
}

PaintStrokeCommand::PaintStrokeCommand(Rect rect, std::vector<uint8_t> before, std::vector<uint8_t> after)
    : m_rect(rect), m_before(std::move(before)), m_after(std::move(after)) {
}

void PaintStrokeCommand::undo(Canvas& canvas) {
    if (m_rect.width <= 0 || m_rect.height <= 0) {
        if (!m_before.empty()) {
            canvas.rawData() = m_before;
        }
        return;
    }

    const int canvasW = canvas.width();
    std::vector<uint8_t>& raw = canvas.rawData();
    const size_t rowBytes = static_cast<size_t>(m_rect.width * 4);

    for (int y = 0; y < m_rect.height; ++y) {
        const int dstY = m_rect.y + y;
        const size_t dstOffset = static_cast<size_t>((dstY * canvasW + m_rect.x) * 4);
        const size_t srcOffset = static_cast<size_t>(y * m_rect.width * 4);
        std::memcpy(&raw[dstOffset], &m_before[srcOffset], rowBytes);
    }
}

void PaintStrokeCommand::redo(Canvas& canvas) {
    if (m_rect.width <= 0 || m_rect.height <= 0) {
        if (!m_after.empty()) {
            canvas.rawData() = m_after;
        }
        return;
    }

    const int canvasW = canvas.width();
    std::vector<uint8_t>& raw = canvas.rawData();
    const size_t rowBytes = static_cast<size_t>(m_rect.width * 4);

    for (int y = 0; y < m_rect.height; ++y) {
        const int dstY = m_rect.y + y;
        const size_t dstOffset = static_cast<size_t>((dstY * canvasW + m_rect.x) * 4);
        const size_t srcOffset = static_cast<size_t>(y * m_rect.width * 4);
        std::memcpy(&raw[dstOffset], &m_after[srcOffset], rowBytes);
    }
}

size_t PaintStrokeCommand::memorySize() const {
    return sizeof(*this) + m_before.capacity() + m_after.capacity();
}

Rect PaintStrokeCommand::rect() const {
    return m_rect;
}

CanvasResizeCommand::CanvasResizeCommand(int oldWidth, int oldHeight, std::vector<uint8_t> oldPixels,
                                         int newWidth, int newHeight, std::vector<uint8_t> newPixels)
    : m_oldWidth(oldWidth), m_oldHeight(oldHeight), m_oldPixels(std::move(oldPixels)),
      m_newWidth(newWidth), m_newHeight(newHeight), m_newPixels(std::move(newPixels)) {
}

void CanvasResizeCommand::undo(Canvas& canvas) {
    canvas.restore(m_oldWidth, m_oldHeight, m_oldPixels);
}

void CanvasResizeCommand::redo(Canvas& canvas) {
    canvas.restore(m_newWidth, m_newHeight, m_newPixels);
}

size_t CanvasResizeCommand::memorySize() const {
    return sizeof(*this) + m_oldPixels.capacity() + m_newPixels.capacity();
}

UndoStack::UndoStack(Canvas& canvas, size_t maxMemoryBytes)
    : m_canvas(canvas), m_maxMemoryBytes(maxMemoryBytes) {
}

void UndoStack::enforceBudget() {
    while (m_undoList.size() > 1 && m_memoryUsage > m_maxMemoryBytes) {
        const size_t cmdSize = m_undoList.front()->memorySize();
        m_memoryUsage = (m_memoryUsage >= cmdSize) ? (m_memoryUsage - cmdSize) : 0;
        m_undoList.pop_front();
    }
}

void UndoStack::push(std::unique_ptr<Command> command) {
    if (!command) {
        return;
    }

    for (const auto& redoCmd : m_redoList) {
        const size_t cmdSize = redoCmd->memorySize();
        m_memoryUsage = (m_memoryUsage >= cmdSize) ? (m_memoryUsage - cmdSize) : 0;
    }
    m_redoList.clear();

    const size_t newSize = command->memorySize();
    m_memoryUsage += newSize;
    m_undoList.push_back(std::move(command));

    enforceBudget();
}

bool UndoStack::canUndo() const {
    return !m_undoList.empty();
}

bool UndoStack::canRedo() const {
    return !m_redoList.empty();
}

void UndoStack::undo() {
    if (!canUndo()) {
        return;
    }
    auto command = std::move(m_undoList.back());
    m_undoList.pop_back();
    command->undo(m_canvas);
    m_redoList.push_back(std::move(command));
}

void UndoStack::redo() {
    if (!canRedo()) {
        return;
    }
    auto command = std::move(m_redoList.back());
    m_redoList.pop_back();
    command->redo(m_canvas);
    m_undoList.push_back(std::move(command));
}

void UndoStack::clear() {
    m_undoList.clear();
    m_redoList.clear();
    m_memoryUsage = 0;
}

size_t UndoStack::memoryUsage() const {
    return m_memoryUsage;
}

size_t UndoStack::maxMemoryBytes() const {
    return m_maxMemoryBytes;
}

void UndoStack::setMaxMemoryBytes(size_t bytes) {
    m_maxMemoryBytes = bytes;
    enforceBudget();
}

size_t UndoStack::undoCount() const {
    return m_undoList.size();
}

size_t UndoStack::redoCount() const {
    return m_redoList.size();
}

} // namespace golden
