#pragma once

#include "canvas.h"
#include <memory>
#include <vector>

namespace golden {

class Command {
public:
    virtual ~Command() = default;
    virtual void undo(Canvas& canvas) = 0;
    virtual void redo(Canvas& canvas) = 0;
};

class PaintStrokeCommand : public Command {
public:
    PaintStrokeCommand(std::vector<uint8_t> before, std::vector<uint8_t> after);
    void undo(Canvas& canvas) override;
    void redo(Canvas& canvas) override;

private:
    std::vector<uint8_t> m_before;
    std::vector<uint8_t> m_after;
};

class UndoStack {
public:
    explicit UndoStack(Canvas& canvas);

    void push(std::unique_ptr<Command> command);
    bool canUndo() const;
    bool canRedo() const;
    void undo();
    void redo();
    void clear();

private:
    Canvas& m_canvas;
    std::vector<std::unique_ptr<Command>> m_undoList;
    std::vector<std::unique_ptr<Command>> m_redoList;
};

} // namespace golden
