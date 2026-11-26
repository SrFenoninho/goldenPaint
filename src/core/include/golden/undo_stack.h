#pragma once

#include "canvas.h"
#include "layer.h"
#include "rect.h"
#include <deque>
#include <memory>
#include <string>
#include <vector>

namespace golden {

class LayerStack;

class Command {
public:
    virtual ~Command() = default;
    virtual void undo(Canvas& canvas) { (void)canvas; }
    virtual void redo(Canvas& canvas) { (void)canvas; }
    virtual void undo(LayerStack& stack) { (void)stack; }
    virtual void redo(LayerStack& stack) { (void)stack; }
    virtual size_t memorySize() const = 0;
};

class PaintStrokeCommand : public Command {
public:
    PaintStrokeCommand(int canvasWidth, int canvasHeight,
                       const std::vector<uint8_t>& before,
                       const std::vector<uint8_t>& after,
                       size_t layerIndex = 0);

    PaintStrokeCommand(std::vector<uint8_t> before, std::vector<uint8_t> after, size_t layerIndex = 0);

    PaintStrokeCommand(Rect rect, std::vector<uint8_t> before, std::vector<uint8_t> after, size_t layerIndex = 0);

    void undo(Canvas& canvas) override;
    void redo(Canvas& canvas) override;
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

    Rect rect() const;
    size_t layerIndex() const;

private:
    Rect m_rect;
    std::vector<uint8_t> m_before;
    std::vector<uint8_t> m_after;
    size_t m_layerIndex{0};
};

class CanvasResizeCommand : public Command {
public:
    CanvasResizeCommand(int oldWidth, int oldHeight, std::vector<uint8_t> oldPixels,
                        int newWidth, int newHeight, std::vector<uint8_t> newPixels);
    CanvasResizeCommand(int oldWidth, int oldHeight, std::vector<std::vector<uint8_t>> oldLayers,
                        int newWidth, int newHeight, std::vector<std::vector<uint8_t>> newLayers);

    void undo(Canvas& canvas) override;
    void redo(Canvas& canvas) override;
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    int m_oldWidth;
    int m_oldHeight;
    std::vector<std::vector<uint8_t>> m_oldLayers;
    int m_newWidth;
    int m_newHeight;
    std::vector<std::vector<uint8_t>> m_newLayers;
};

class AddLayerCommand : public Command {
public:
    AddLayerCommand(size_t index, Layer layer, int oldActiveIndex);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_index;
    Layer m_layer;
    int m_oldActiveIndex;
};

class RemoveLayerCommand : public Command {
public:
    RemoveLayerCommand(size_t index, Layer removedLayer, int oldActiveIndex);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_index;
    Layer m_layer;
    int m_oldActiveIndex;
};

class DuplicateLayerCommand : public Command {
public:
    DuplicateLayerCommand(size_t duplicateIndex, Layer layer, int oldActiveIndex);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_duplicateIndex;
    Layer m_layer;
    int m_oldActiveIndex;
};

class ReorderLayerCommand : public Command {
public:
    ReorderLayerCommand(size_t fromIndex, size_t toIndex, int oldActiveIndex, int newActiveIndex);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_fromIndex;
    size_t m_toIndex;
    int m_oldActiveIndex;
    int m_newActiveIndex;
};

class SetLayerVisibilityCommand : public Command {
public:
    SetLayerVisibilityCommand(size_t index, bool oldVisible, bool newVisible);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_index;
    bool m_oldVisible;
    bool m_newVisible;
};

class SetLayerOpacityCommand : public Command {
public:
    SetLayerOpacityCommand(size_t index, float oldOpacity, float newOpacity);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_index;
    float m_oldOpacity;
    float m_newOpacity;
};

class SetLayerBlendModeCommand : public Command {
public:
    SetLayerBlendModeCommand(size_t index, BlendMode oldMode, BlendMode newMode);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_index;
    BlendMode m_oldMode;
    BlendMode m_newMode;
};

class RenameLayerCommand : public Command {
public:
    RenameLayerCommand(size_t index, std::string oldName, std::string newName);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_index;
    std::string m_oldName;
    std::string m_newName;
};

class MergeLayerDownCommand : public Command {
public:
    MergeLayerDownCommand(size_t topIndex, Layer savedBottom, Layer savedTop, int oldActiveIndex);
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;

private:
    size_t m_topIndex;
    Layer m_savedBottom;
    Layer m_savedTop;
    int m_oldActiveIndex;
};

class CanvasTransformCommand : public Command {
public:
    enum class Type {
        Rotate90CW,
        Rotate90CCW,
        FlipHorizontal,
        FlipVertical,
        Crop,
        Resize,
        Resample
    };

    explicit CanvasTransformCommand(Type type);

    CanvasTransformCommand(Type type, int oldWidth, int oldHeight,
                           std::vector<std::vector<uint8_t>> oldPixels,
                           int newWidth, int newHeight,
                           std::vector<std::vector<uint8_t>> newPixels);

    void undo(Canvas& canvas) override;
    void redo(Canvas& canvas) override;
    void undo(LayerStack& stack) override;
    void redo(LayerStack& stack) override;
    size_t memorySize() const override;
    Type type() const { return m_type; }

private:
    Type m_type;
    int m_oldWidth;
    int m_oldHeight;
    std::vector<std::vector<uint8_t>> m_oldPixels;
    int m_newWidth;
    int m_newHeight;
    std::vector<std::vector<uint8_t>> m_newPixels;
};

class UndoStack {
public:
    explicit UndoStack(Canvas& canvas, size_t maxMemoryBytes = 256 * 1024 * 1024);
    explicit UndoStack(LayerStack& stack, size_t maxMemoryBytes = 256 * 1024 * 1024);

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

    Canvas* m_canvas{nullptr};
    LayerStack* m_layerStack{nullptr};
    size_t m_maxMemoryBytes;
    size_t m_memoryUsage{0};
    std::deque<std::unique_ptr<Command>> m_undoList;
    std::vector<std::unique_ptr<Command>> m_redoList;
};

} // namespace golden
