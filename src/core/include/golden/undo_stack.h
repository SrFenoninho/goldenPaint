#pragma once

#include "canvas.h"
#include <deque>
#include <memory>
#include <vector>

namespace golden {

struct Rect {
    int x{0};
    int y{0};
    int width{0};
    int height{0};

    auto operator<=>(const Rect&) const = default;
};

class Command {
public:
    virtual ~Command() = default;
    virtual void undo(Canvas& canvas) = 0;
    virtual void redo(Canvas& canvas) = 0;
    virtual size_t memorySize() const = 0;
};

class PaintStrokeCommand : public Command {
public:
    PaintStrokeCommand(int canvasWidth, int canvasHeight,
                       const std::vector<uint8_t>& before,
                       const std::vector<uint8_t>& after);

    PaintStrokeCommand(std::vector<uint8_t> before, std::vector<uint8_t> after);

    PaintStrokeCommand(Rect rect, std::vector<uint8_t> before, std::vector<uint8_t> after);

    void undo(Canvas& canvas) override;
    void redo(Canvas& canvas) override;
    size_t memorySize() const override;

    Rect rect() const;

private:
    Rect m_rect;
    std::vector<uint8_t> m_before;
    std::vector<uint8_t> m_after;
};

class CanvasResizeCommand : public Command {
public:
    CanvasResizeCommand(int oldWidth, int oldHeight, std::vector<uint8_t> oldPixels,
                        int newWidth, int newHeight, std::vector<uint8_t> newPixels);

    void undo(Canvas& canvas) override;
    void redo(Canvas& canvas) override;
    size_t memorySize() const override;

private:
    int m_oldWidth;
    int m_oldHeight;
    std::vector<uint8_t> m_oldPixels;
    int m_newWidth;
    int m_newHeight;
    std::vector<uint8_t> m_newPixels;
};

class UndoStack {
public:
    explicit UndoStack(Canvas& canvas, size_t maxMemoryBytes = 256 * 1024 * 1024);

    void push(std::unique_ptr<Command> command);
    bool canUndo() const;
    bool canRedo() const;
    void undo();
    void redo();
    void clear();

    size_t memoryUsage() const;
    size_t maxMemoryBytes() const;
    void setMaxMemoryBytes(size_t bytes);
    size_t undoCount() const;
    size_t redoCount() const;

private:
    void enforceBudget();

    Canvas& m_canvas;
    size_t m_maxMemoryBytes;
    size_t m_memoryUsage{0};
    std::deque<std::unique_ptr<Command>> m_undoList;
    std::vector<std::unique_ptr<Command>> m_redoList;
};

} // namespace golden
