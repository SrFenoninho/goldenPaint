#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/eyedropper.h"
#include "golden/flood_fill.h"
#include "golden/layer.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"

#include <cassert>
#include <iostream>
#include <string>

void testStackInvariantAndEmpty() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    assert(stack.layerCount() == 1);
    assert(stack.activeIndex() == 0);
    assert(stack.activeLayer().name() == "Fundo");

    assert(!stack.removeLayer(0));
    assert(stack.layerCount() == 1);
    assert(!stack.removeActiveLayer());
    assert(stack.layerCount() == 1);
    assert(stack.lastError() == "Não é permitido eliminar a única camada restante");
}

void testAddAndDuplicateLayer() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    assert(stack.addLayer("Linhas"));
    assert(stack.layerCount() == 2);
    assert(stack.activeIndex() == 1);
    assert(stack.activeLayer().name() == "Linhas");
    assert((stack.activeLayer().canvas().pixel(5, 5) == golden::Color{0, 0, 0, 0}));

    assert(stack.duplicateLayer(1));
    assert(stack.layerCount() == 3);
    assert(stack.activeIndex() == 2);
    assert(stack.activeLayer().name() == "Linhas (Cópia)");
}

void testMemoryCeilingAndLimits() {
    golden::LayerStack largeStack(4000, 4000);
    assert(largeStack.bytesPerLayer() == 64000000ULL);
    assert(largeStack.maxAllowedLayers() == 16ULL);

    golden::LayerStack stack(10, 10);
    const size_t bpl = stack.bytesPerLayer();
    assert(bpl == 400);

    stack.setMaxMemoryBytes(16 * bpl);
    assert(stack.maxAllowedLayers() == 16);

    for (int i = 1; i < 16; ++i) {
        assert(stack.addLayer("C" + std::to_string(i)));
    }
    assert(stack.layerCount() == 16);
    assert(stack.memoryUsage() == 16 * bpl);
    assert(!stack.canAddLayer());

    assert(!stack.addLayer("Excesso"));
    assert(stack.layerCount() == 16);
    assert(stack.lastError() == "Limite de memória de camadas atingido (1 GiB)");

    assert(!stack.duplicateActiveLayer());
    assert(stack.layerCount() == 16);

    golden::LayerStack maxStack(4, 4);
    assert(maxStack.maxAllowedLayers() == 64);
    for (int i = 1; i < 64; ++i) {
        assert(maxStack.addLayer());
    }
    assert(maxStack.layerCount() == 64);
    assert(!maxStack.canAddLayer());
    assert(!maxStack.addLayer("65"));
    assert(maxStack.layerCount() == 64);
    assert(!maxStack.duplicateActiveLayer());
    assert(maxStack.layerCount() == 64);

    golden::LayerStack resizeStack(10, 10);
    assert(resizeStack.addLayer());
    assert(resizeStack.addLayer());
    assert(resizeStack.layerCount() == 3);

    resizeStack.setMaxMemoryBytes(3 * 10 * 10 * 4);
    assert(!resizeStack.resize(20, 20));
    assert(resizeStack.width() == 10);
    assert(resizeStack.height() == 10);
    assert(resizeStack.layerCount() == 3);

    assert(resizeStack.resize(10, 8));
    assert(resizeStack.width() == 10);
    assert(resizeStack.height() == 8);
}

void testReorderInvalidIndices() {
    golden::LayerStack stack(10, 10);
    stack.addLayer("C1");
    stack.addLayer("C2");
    assert(stack.layerCount() == 3);

    assert(!stack.reorderLayer(0, 10));
    assert(!stack.reorderLayer(10, 0));
    assert(!stack.reorderLayer(3, 1));
    assert(!stack.reorderLayer(1, 3));

    assert(stack.reorderLayer(0, 2));
    assert(stack.layer(2).name() == "Fundo");
}

void testOpacityClamping() {
    golden::Layer layer(10, 10);
    layer.setOpacity(-0.5f);
    assert(layer.opacity() == 0.0f);
    assert(layer.opacityPercent() == 0);

    layer.setOpacity(1.5f);
    assert(layer.opacity() == 1.0f);
    assert(layer.opacityPercent() == 100);

    layer.setOpacityPercent(-10);
    assert(layer.opacity() == 0.0f);

    layer.setOpacityPercent(120);
    assert(layer.opacity() == 1.0f);

    layer.setOpacityPercent(50);
    assert(layer.opacity() == 0.5f);
    assert(layer.opacityPercent() == 50);
}

void testBlendModesFormulas() {
    golden::LayerStack stack(1, 1);
    stack.layer(0).canvas().setPixel(0, 0, {200, 200, 200, 255});

    stack.addLayer("Top");
    stack.layer(1).canvas().setPixel(0, 0, {100, 100, 100, 255});

    stack.layer(1).setBlendMode(golden::BlendMode::Normal);
    assert((stack.compositePixel(0, 0) == golden::Color{100, 100, 100, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Multiply);
    assert((stack.compositePixel(0, 0) == golden::Color{78, 78, 78, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Screen);
    assert((stack.compositePixel(0, 0) == golden::Color{222, 222, 222, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Overlay);
    assert((stack.compositePixel(0, 0) == golden::Color{188, 188, 188, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {50, 50, 50, 255});
    assert((stack.compositePixel(0, 0) == golden::Color{39, 39, 39, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {200, 200, 200, 255});
    stack.layer(1).setBlendMode(golden::BlendMode::Darken);
    assert((stack.compositePixel(0, 0) == golden::Color{100, 100, 100, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Lighten);
    assert((stack.compositePixel(0, 0) == golden::Color{200, 200, 200, 255}));
}

void testAlphaZeroAnd255Mixing() {
    golden::LayerStack stack(1, 1);

    stack.layer(0).canvas().setPixel(0, 0, {255, 0, 0, 255});
    stack.addLayer();
    stack.layer(1).canvas().setPixel(0, 0, {0, 255, 0, 0});
    assert((stack.compositePixel(0, 0) == golden::Color{255, 0, 0, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {255, 0, 0, 0});
    stack.layer(1).canvas().setPixel(0, 0, {0, 255, 0, 255});
    assert((stack.compositePixel(0, 0) == golden::Color{0, 255, 0, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {0, 0, 0, 0});
    stack.layer(1).canvas().setPixel(0, 0, {0, 0, 0, 0});
    assert((stack.compositePixel(0, 0) == golden::Color{0, 0, 0, 0}));
}

void testHiddenLayers() {
    golden::LayerStack stack(2, 2, {255, 255, 255, 255});
    stack.addLayer("C1");
    stack.layer(1).canvas().setPixel(0, 0, {255, 0, 0, 255});

    assert((stack.compositePixel(0, 0) == golden::Color{255, 0, 0, 255}));

    stack.layer(1).setVisible(false);
    assert((stack.compositePixel(0, 0) == golden::Color{255, 255, 255, 255}));

    stack.layer(0).setVisible(false);
    golden::Canvas composite = stack.renderComposite();
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            assert((composite.pixel(x, y) == golden::Color{0, 0, 0, 0}));
        }
    }
}

void testMergeDownWithOpacity() {
    golden::LayerStack stack(4, 4, {255, 255, 255, 255});
    stack.addLayer("Inferior", {100, 100, 100, 255});
    stack.layer(1).setOpacity(1.0f);

    stack.addLayer("Superior", {200, 0, 0, 255});
    stack.layer(2).setOpacity(0.5f);

    assert(!stack.mergeDown(0));

    golden::Canvas before = stack.renderComposite();
    assert(stack.mergeDown(2));
    assert(stack.layerCount() == 2);
    golden::Canvas after = stack.renderComposite();

    assert(before.rawData() == after.rawData());

    golden::LayerStack stack2(4, 4, {255, 255, 255, 255});
    stack2.addLayer("Inf", {100, 100, 100, 255});
    stack2.layer(1).setOpacity(0.5f);
    stack2.addLayer("Sup", {200, 0, 0, 255});
    stack2.layer(2).setOpacity(0.8f);

    golden::Canvas before2 = stack2.renderComposite();
    assert(stack2.mergeDown(2));
    golden::Canvas after2 = stack2.renderComposite();
    assert(before2.rawData().size() == after2.rawData().size());
    for (size_t i = 0; i < before2.rawData().size(); ++i) {
        const int diff = std::abs(static_cast<int>(before2.rawData()[i]) - static_cast<int>(after2.rawData()[i]));
        assert(diff <= 1);
    }
}

void testEmptyAndLongName() {
    golden::Layer layer(10, 10, "");
    assert(layer.name() == "Camada");

    layer.setName("");
    assert(layer.name() == "Camada");

    const std::string longName(5000, 'x');
    layer.setName(longName);
    assert(layer.name().size() == 5000);
}

void testToolsOnActiveLayer() {
    golden::LayerStack stack(20, 20, {255, 255, 255, 255});
    stack.addLayer("Transparente");

    golden::SimpleBrush brush({255, 0, 0, 255}, 2);
    brush.paintPoint(stack.activeLayer().canvas(), {5, 5});
    assert((stack.activeLayer().canvas().pixel(5, 5) == golden::Color{255, 0, 0, 255}));
    assert((stack.layer(0).canvas().pixel(5, 5) == golden::Color{255, 255, 255, 255}));

    golden::Eraser eraser(2);
    eraser.paintPoint(stack.activeLayer().canvas(), {5, 5});
    assert((stack.activeLayer().canvas().pixel(5, 5) == golden::Color{0, 0, 0, 0}));

    eraser.paintPoint(stack.activeLayer().canvas(), {10, 10});
    assert((stack.activeLayer().canvas().pixel(10, 10) == golden::Color{0, 0, 0, 0}));

    golden::floodFill(stack.activeLayer().canvas(), {0, 0}, {0, 255, 0, 255});
    assert((stack.activeLayer().canvas().pixel(0, 0) == golden::Color{0, 255, 0, 255}));

    golden::Color picked = golden::sampleColor(stack, {0, 0});
    assert((picked == golden::Color{0, 255, 0, 255}));
}

void testUndoRedoTwiceForEachOperation() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    {
        undoStack.clear();
        assert(stack.addLayer("Nova"));
        undoStack.push(std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0));
        assert(stack.layerCount() == 2);

        undoStack.undo();
        assert(stack.layerCount() == 1);
        undoStack.undo();
        assert(stack.layerCount() == 1);

        undoStack.redo();
        assert(stack.layerCount() == 2);
    }

    {
        undoStack.clear();
        golden::Layer removed = stack.layer(1);
        assert(stack.removeLayer(1));
        undoStack.push(std::make_unique<golden::RemoveLayerCommand>(1, removed, 1));
        assert(stack.layerCount() == 1);

        undoStack.undo();
        assert(stack.layerCount() == 2);
        undoStack.undo();
        assert(stack.layerCount() == 2);

        undoStack.redo();
        assert(stack.layerCount() == 1);

        undoStack.undo();
        assert(stack.layerCount() == 2);
    }

    {
        undoStack.clear();
        assert(stack.duplicateLayer(1));
        undoStack.push(std::make_unique<golden::DuplicateLayerCommand>(2, stack.layer(2), 1));
        assert(stack.layerCount() == 3);

        undoStack.undo();
        assert(stack.layerCount() == 2);
        undoStack.undo();
        assert(stack.layerCount() == 2);

        undoStack.redo();
        assert(stack.layerCount() == 3);
    }

    {
        undoStack.clear();
        assert(stack.reorderLayer(0, 2));
        undoStack.push(std::make_unique<golden::ReorderLayerCommand>(0, 2, 2, 2));

        undoStack.undo();
        assert(stack.layer(0).name() == "Fundo");
        undoStack.undo();
        assert(stack.layer(0).name() == "Fundo");

        undoStack.redo();
        assert(stack.layer(2).name() == "Fundo");
        undoStack.undo();
    }

    {
        undoStack.clear();
        const bool oldVis = stack.layer(1).isVisible();
        stack.layer(1).setVisible(false);
        undoStack.push(std::make_unique<golden::SetLayerVisibilityCommand>(1, oldVis, false));

        undoStack.undo();
        assert(stack.layer(1).isVisible());
        undoStack.undo();
        assert(stack.layer(1).isVisible());

        undoStack.redo();
        assert(!stack.layer(1).isVisible());
        undoStack.undo();
    }

    {
        undoStack.clear();
        const float oldOp = stack.layer(1).opacity();
        stack.layer(1).setOpacity(0.4f);
        undoStack.push(std::make_unique<golden::SetLayerOpacityCommand>(1, oldOp, 0.4f));

        undoStack.undo();
        assert(stack.layer(1).opacity() == oldOp);
        undoStack.undo();
        assert(stack.layer(1).opacity() == oldOp);

        undoStack.redo();
        assert(stack.layer(1).opacity() == 0.4f);
        undoStack.undo();
    }

    {
        undoStack.clear();
        const golden::BlendMode oldMode = stack.layer(1).blendMode();
        stack.layer(1).setBlendMode(golden::BlendMode::Multiply);
        undoStack.push(std::make_unique<golden::SetLayerBlendModeCommand>(1, oldMode, golden::BlendMode::Multiply));

        undoStack.undo();
        assert(stack.layer(1).blendMode() == oldMode);
        undoStack.undo();
        assert(stack.layer(1).blendMode() == oldMode);

        undoStack.redo();
        assert(stack.layer(1).blendMode() == golden::BlendMode::Multiply);
        undoStack.undo();
    }

    {
        undoStack.clear();
        const std::string oldName = stack.layer(1).name();
        stack.layer(1).setName("Renomeada");
        undoStack.push(std::make_unique<golden::RenameLayerCommand>(1, oldName, "Renomeada"));

        undoStack.undo();
        assert(stack.layer(1).name() == oldName);
        undoStack.undo();
        assert(stack.layer(1).name() == oldName);

        undoStack.redo();
        assert(stack.layer(1).name() == "Renomeada");
        undoStack.undo();
    }

    {
        undoStack.clear();
        golden::Layer bot = stack.layer(1);
        golden::Layer top = stack.layer(2);
        assert(stack.mergeDown(2));
        undoStack.push(std::make_unique<golden::MergeLayerDownCommand>(2, bot, top, 2));
        assert(stack.layerCount() == 2);

        undoStack.undo();
        assert(stack.layerCount() == 3);
        undoStack.undo();
        assert(stack.layerCount() == 3);

        undoStack.redo();
        assert(stack.layerCount() == 2);
    }

    {
        undoStack.clear();
        assert(stack.addLayer("Seq1"));
        undoStack.push(std::make_unique<golden::AddLayerCommand>(stack.layerCount() - 1, stack.activeLayer(), 1));
        assert(stack.addLayer("Seq2"));
        undoStack.push(std::make_unique<golden::AddLayerCommand>(stack.layerCount() - 1, stack.activeLayer(), 2));
        assert(stack.layerCount() == 4);

        undoStack.undo();
        assert(stack.layerCount() == 3);
        undoStack.undo();
        assert(stack.layerCount() == 2);

        undoStack.redo();
        assert(stack.layerCount() == 3);
        undoStack.redo();
        assert(stack.layerCount() == 4);
    }
}


void testDuplicateCopiesPixelsAndBufferIndependence() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    stack.addLayer("Original");
    stack.layer(1).canvas().setPixel(3, 4, {12, 34, 56, 255});

    assert(stack.duplicateLayer(1));
    assert(stack.layerCount() == 3);
    assert(stack.layer(2).name() == "Original (Cópia)");
    assert((stack.layer(2).canvas().pixel(3, 4) == golden::Color{12, 34, 56, 255}));

    // Alterar o duplicado nao altera o original
    stack.layer(2).canvas().setPixel(3, 4, {99, 99, 99, 255});
    assert((stack.layer(1).canvas().pixel(3, 4) == golden::Color{12, 34, 56, 255}));
}

void testRenderCompositeLayerOrder() {
    golden::LayerStack stack(2, 2, {255, 0, 0, 255});
    stack.addLayer("Topo");
    stack.layer(1).canvas().clear({0, 255, 0, 255});

    golden::Canvas comp = stack.renderComposite();
    assert((comp.pixel(0, 0) == golden::Color{0, 255, 0, 255}));
}

void testTightMemoryCeilingBytes() {
    golden::LayerStack tightStack(10, 10);
    const size_t bpl = tightStack.bytesPerLayer(); // 400
    tightStack.setMaxMemoryBytes(2 * bpl - 1); // 799 bytes: so cabe 1 camada
    assert(tightStack.maxAllowedLayers() == 1);
    assert(!tightStack.canAddLayer());
    assert(!tightStack.addLayer("Excesso"));

    tightStack.setMaxMemoryBytes(2 * bpl); // 800 bytes: cabem exatamente 2 camadas
    assert(tightStack.maxAllowedLayers() == 2);
    assert(tightStack.canAddLayer());
    assert(tightStack.addLayer("Camada2"));
    assert(!tightStack.canAddLayer());
    assert(!tightStack.addLayer("Camada3"));
}

void testRedoClearedOnNewPush() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    assert(stack.addLayer("C1"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0));
    assert(undoStack.canUndo());
    assert(!undoStack.canRedo());

    undoStack.undo();
    assert(undoStack.canRedo());
    assert(undoStack.redoCount() == 1);

    // Nova operacao tem de limpar o redo
    assert(stack.addLayer("C2"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0));
    assert(!undoStack.canRedo());
    assert(undoStack.redoCount() == 0);
}

void testUndoBudgetEnforcement() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    // Cada AddLayerCommand ocupa sizeof(AddLayerCommand) + bytes da camada (400) + nome
    assert(stack.addLayer("C1"));
    auto cmd1 = std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0);
    const size_t singleSize = cmd1->memorySize();
    undoStack.setMaxMemoryBytes(singleSize * 2);

    undoStack.push(std::move(cmd1));
    assert(stack.addLayer("C2"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(2, stack.layer(2), 1));
    assert(undoStack.undoCount() == 2);

    // Terceiro comando excede o orcamento de 2 comandos e deve descartar o mais antigo
    assert(stack.addLayer("C3"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(3, stack.layer(3), 2));
    assert(undoStack.undoCount() == 2);
    assert(undoStack.memoryUsage() <= undoStack.maxMemoryBytes());
}

void testBlendModesIndependent30Cases() {
    struct Case {
        golden::Color dst;
        golden::Color src;
        float op;
        golden::Color normal;
        golden::Color multiply;
        golden::Color screen;
        golden::Color overlay;
        golden::Color darken;
        golden::Color lighten;
    };

    std::vector<Case> cases = {
        // Caso 1: alfa 0 no topo
        {{200, 150, 100, 255}, {100, 50, 25, 0}, 1.0f,
         {200, 150, 100, 255}, {200, 150, 100, 255}, {200, 150, 100, 255},
         {200, 150, 100, 255}, {200, 150, 100, 255}, {200, 150, 100, 255}},
        // Caso 2: alfa 255 e cores extremas
        {{0, 255, 0, 255}, {255, 0, 128, 255}, 1.0f,
         {255, 0, 128, 255}, {0, 0, 0, 255}, {255, 255, 128, 255},
         {0, 255, 0, 255}, {0, 0, 0, 255}, {255, 255, 128, 255}},
        // Caso 3: alfa 128 no topo
        {{200, 100, 50, 255}, {50, 150, 200, 128}, 1.0f,
         {125, 125, 125, 255}, {119, 79, 45, 255}, {205, 146, 131, 255},
         {183, 109, 64, 255}, {125, 100, 50, 255}, {200, 125, 125, 255}},
        // Caso 4: opacidade 0.5 e alfa 255
        {{200, 100, 50, 255}, {50, 150, 200, 255}, 0.5f,
         {125, 125, 125, 255}, {120, 79, 45, 255}, {205, 146, 130, 255},
         {183, 109, 64, 255}, {125, 100, 50, 255}, {200, 125, 125, 255}},
        // Caso 5: semitransparente em ambos
        {{100, 200, 50, 128}, {200, 50, 100, 128}, 0.75f,
         {155, 118, 77, 176}, {121, 115, 55, 176}, {161, 162, 86, 176},
         {143, 150, 61, 176}, {127, 118, 64, 176}, {155, 159, 77, 176}}
    };

    std::vector<golden::BlendMode> modes = {
        golden::BlendMode::Normal, golden::BlendMode::Multiply, golden::BlendMode::Screen,
        golden::BlendMode::Overlay, golden::BlendMode::Darken, golden::BlendMode::Lighten
    };

    for (const auto& c : cases) {
        for (auto m : modes) {
            golden::LayerStack stack(1, 1);
            stack.layer(0).canvas().setPixel(0, 0, c.dst);
            stack.addLayer("T");
            stack.layer(1).canvas().setPixel(0, 0, c.src);
            stack.layer(1).setOpacity(c.op);
            stack.layer(1).setBlendMode(m);

            golden::Color expected;
            switch (m) {
            case golden::BlendMode::Normal: expected = c.normal; break;
            case golden::BlendMode::Multiply: expected = c.multiply; break;
            case golden::BlendMode::Screen: expected = c.screen; break;
            case golden::BlendMode::Overlay: expected = c.overlay; break;
            case golden::BlendMode::Darken: expected = c.darken; break;
            case golden::BlendMode::Lighten: expected = c.lighten; break;
            }

            golden::Color actual = stack.compositePixel(0, 0);
            assert(actual == expected);
        }
    }
}

int main() {
    testStackInvariantAndEmpty();
    testAddAndDuplicateLayer();
    testMemoryCeilingAndLimits();
    testReorderInvalidIndices();
    testOpacityClamping();
    testBlendModesFormulas();
    testAlphaZeroAnd255Mixing();
    testHiddenLayers();
    testMergeDownWithOpacity();
    testEmptyAndLongName();
    testToolsOnActiveLayer();
    testUndoRedoTwiceForEachOperation();
    testDuplicateCopiesPixelsAndBufferIndependence();
    testRenderCompositeLayerOrder();
    testTightMemoryCeilingBytes();
    testRedoClearedOnNewPush();
    testUndoBudgetEnforcement();
    testBlendModesIndependent30Cases();
    std::cout << "test_layers: todos os testes passaram com sucesso\n";
    return 0;
}
