#include "golden/undo_stack.h"

#include <utility>

namespace golden {

PaintStrokeCommand::PaintStrokeCommand(std::vector<uint8_t> before, std::vector<uint8_t> after)
    : m_before(std::move(before)), m_after(std::move(after)) {
}

void PaintStrokeCommand::undo(Canvas& canvas) {
    canvas.rawData() = m_before;
}

void PaintStrokeCommand::redo(Canvas& canvas) {
    canvas.rawData() = m_after;
}

UndoStack::UndoStack(Canvas& canvas)
    : m_canvas(canvas) {
}

void UndoStack::push(std::unique_ptr<Command> command) {
    m_undoList.push_back(std::move(command));
    m_redoList.clear();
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
}

} // namespace golden
