#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/eyedropper.h"
#include "golden/flood_fill.h"
#include "golden/layer.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"

#include "check.h"
#include <iostream>
#include <string>

void testStackInvariantAndEmpty() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    CHECK(stack.layerCount() == 1);
    CHECK(stack.activeIndex() == 0);
    CHECK(stack.activeLayer().name() == "Fundo");

    CHECK(!stack.removeLayer(0));
    CHECK(stack.layerCount() == 1);
    CHECK(!stack.removeActiveLayer());
    CHECK(stack.layerCount() == 1);
    CHECK(stack.lastError() == "Não é permitido eliminar a única camada restante");
}

void testAddAndDuplicateLayer() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    CHECK(stack.addLayer("Linhas"));
    CHECK(stack.layerCount() == 2);
    CHECK(stack.activeIndex() == 1);
    CHECK(stack.activeLayer().name() == "Linhas");
    CHECK((stack.activeLayer().canvas().pixel(5, 5) == golden::Color{0, 0, 0, 0}));

    CHECK(stack.duplicateLayer(1));
    CHECK(stack.layerCount() == 3);
    CHECK(stack.activeIndex() == 2);
    CHECK(stack.activeLayer().name() == "Linhas (cópia)");
}

void testMemoryCeilingAndLimits() {
    golden::LayerStack largeStack(4000, 4000);
    CHECK(largeStack.bytesPerLayer() == 64000000ULL);
    CHECK(largeStack.maxAllowedLayers() == 16ULL);

    golden::LayerStack stack(10, 10);
    const size_t bpl = stack.bytesPerLayer();
    CHECK(bpl == 400);

    stack.setMaxMemoryBytes(16 * bpl);
    CHECK(stack.maxAllowedLayers() == 16);

    for (int i = 1; i < 16; ++i) {
        CHECK(stack.addLayer("C" + std::to_string(i)));
    }
    CHECK(stack.layerCount() == 16);
    CHECK(stack.memoryUsage() == 16 * bpl);
    CHECK(!stack.canAddLayer());

    CHECK(!stack.addLayer("Excesso"));
    CHECK(stack.layerCount() == 16);
    CHECK(stack.lastError() == "Limite de memória de camadas atingido (1 GiB)");

    CHECK(!stack.duplicateActiveLayer());
    CHECK(stack.layerCount() == 16);

    golden::LayerStack maxStack(4, 4);
    CHECK(maxStack.maxAllowedLayers() == 64);
    for (int i = 1; i < 64; ++i) {
        CHECK(maxStack.addLayer());
    }
    CHECK(maxStack.layerCount() == 64);
    CHECK(!maxStack.canAddLayer());
    CHECK(!maxStack.addLayer("65"));
    CHECK(maxStack.layerCount() == 64);
    CHECK(!maxStack.duplicateActiveLayer());
    CHECK(maxStack.layerCount() == 64);

    golden::LayerStack resizeStack(10, 10);
    CHECK(resizeStack.addLayer());
    CHECK(resizeStack.addLayer());
    CHECK(resizeStack.layerCount() == 3);

    resizeStack.setMaxMemoryBytes(3 * 10 * 10 * 4);
    CHECK(!resizeStack.resize(20, 20));
    CHECK(resizeStack.width() == 10);
    CHECK(resizeStack.height() == 10);
    CHECK(resizeStack.layerCount() == 3);

    CHECK(resizeStack.resize(10, 8));
    CHECK(resizeStack.width() == 10);
    CHECK(resizeStack.height() == 8);
}

void testReorderInvalidIndices() {
    golden::LayerStack stack(10, 10);
    stack.addLayer("C1");
    stack.addLayer("C2");
    CHECK(stack.layerCount() == 3);

    CHECK(!stack.reorderLayer(0, 10));
    CHECK(!stack.reorderLayer(10, 0));
    CHECK(!stack.reorderLayer(3, 1));
    CHECK(!stack.reorderLayer(1, 3));

    CHECK(stack.reorderLayer(0, 2));
    CHECK(stack.layer(2).name() == "Fundo");
}

void testOpacityClamping() {
    golden::Layer layer(10, 10);
    layer.setOpacity(-0.5f);
    CHECK(layer.opacity() == 0.0f);
    CHECK(layer.opacityPercent() == 0);

    layer.setOpacity(1.5f);
    CHECK(layer.opacity() == 1.0f);
    CHECK(layer.opacityPercent() == 100);

    layer.setOpacityPercent(-10);
    CHECK(layer.opacity() == 0.0f);

    layer.setOpacityPercent(120);
    CHECK(layer.opacity() == 1.0f);

    layer.setOpacityPercent(50);
    CHECK(layer.opacity() == 0.5f);
    CHECK(layer.opacityPercent() == 50);
}

void testBlendModesFormulas() {
    golden::LayerStack stack(1, 1);
    stack.layer(0).canvas().setPixel(0, 0, {200, 200, 200, 255});

    stack.addLayer("Top");
    stack.layer(1).canvas().setPixel(0, 0, {100, 100, 100, 255});

    stack.layer(1).setBlendMode(golden::BlendMode::Normal);
    CHECK((stack.compositePixel(0, 0) == golden::Color{100, 100, 100, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Multiply);
    CHECK((stack.compositePixel(0, 0) == golden::Color{78, 78, 78, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Screen);
    CHECK((stack.compositePixel(0, 0) == golden::Color{222, 222, 222, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Overlay);
    CHECK((stack.compositePixel(0, 0) == golden::Color{188, 188, 188, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {50, 50, 50, 255});
    CHECK((stack.compositePixel(0, 0) == golden::Color{39, 39, 39, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {200, 200, 200, 255});
    stack.layer(1).setBlendMode(golden::BlendMode::Darken);
    CHECK((stack.compositePixel(0, 0) == golden::Color{100, 100, 100, 255}));

    stack.layer(1).setBlendMode(golden::BlendMode::Lighten);
    CHECK((stack.compositePixel(0, 0) == golden::Color{200, 200, 200, 255}));
}

void testAlphaZeroAnd255Mixing() {
    golden::LayerStack stack(1, 1);

    stack.layer(0).canvas().setPixel(0, 0, {255, 0, 0, 255});
    stack.addLayer();
    stack.layer(1).canvas().setPixel(0, 0, {0, 255, 0, 0});
    CHECK((stack.compositePixel(0, 0) == golden::Color{255, 0, 0, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {255, 0, 0, 0});
    stack.layer(1).canvas().setPixel(0, 0, {0, 255, 0, 255});
    CHECK((stack.compositePixel(0, 0) == golden::Color{0, 255, 0, 255}));

    stack.layer(0).canvas().setPixel(0, 0, {0, 0, 0, 0});
    stack.layer(1).canvas().setPixel(0, 0, {0, 0, 0, 0});
    CHECK((stack.compositePixel(0, 0) == golden::Color{0, 0, 0, 0}));
}

void testHiddenLayers() {
    golden::LayerStack stack(2, 2, {255, 255, 255, 255});
    stack.addLayer("C1");
    stack.layer(1).canvas().setPixel(0, 0, {255, 0, 0, 255});

    CHECK((stack.compositePixel(0, 0) == golden::Color{255, 0, 0, 255}));

    stack.layer(1).setVisible(false);
    CHECK((stack.compositePixel(0, 0) == golden::Color{255, 255, 255, 255}));

    stack.layer(0).setVisible(false);
    golden::Canvas composite = stack.renderComposite();
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            CHECK((composite.pixel(x, y) == golden::Color{0, 0, 0, 0}));
        }
    }
}

void testMergeDownWithOpacity() {
    golden::LayerStack stack(4, 4, {255, 255, 255, 255});
    stack.addLayer("Inferior", {100, 100, 100, 255});
    stack.layer(1).setOpacity(1.0f);

    stack.addLayer("Superior", {200, 0, 0, 255});
    stack.layer(2).setOpacity(0.5f);

    CHECK(!stack.mergeDown(0));

    golden::Canvas before = stack.renderComposite();
    CHECK(stack.mergeDown(2));
    CHECK(stack.layerCount() == 2);
    golden::Canvas after = stack.renderComposite();

    CHECK(before.rawData() == after.rawData());

    golden::LayerStack stack2(4, 4, {255, 255, 255, 255});
    stack2.addLayer("Inf", {100, 100, 100, 255});
    stack2.layer(1).setOpacity(0.5f);
    stack2.addLayer("Sup", {200, 0, 0, 255});
    stack2.layer(2).setOpacity(0.8f);

    golden::Canvas before2 = stack2.renderComposite();
    CHECK(stack2.mergeDown(2));
    golden::Canvas after2 = stack2.renderComposite();
    CHECK(before2.rawData().size() == after2.rawData().size());
    for (size_t i = 0; i < before2.rawData().size(); ++i) {
        const int diff = std::abs(static_cast<int>(before2.rawData()[i]) - static_cast<int>(after2.rawData()[i]));
        CHECK(diff <= 1);
    }
}

void testEmptyAndLongName() {
    golden::Layer layer(10, 10, "");
    CHECK(layer.name() == "Camada");

    layer.setName("");
    CHECK(layer.name() == "Camada");

    const std::string longName(5000, 'x');
    layer.setName(longName);
    CHECK(layer.name().size() == 5000);
}

void testToolsOnActiveLayer() {
    golden::LayerStack stack(20, 20, {255, 255, 255, 255});
    stack.addLayer("Transparente");

    golden::SimpleBrush brush({255, 0, 0, 255}, 2);
    brush.paintPoint(stack.activeLayer().canvas(), {5, 5});
    CHECK((stack.activeLayer().canvas().pixel(5, 5) == golden::Color{255, 0, 0, 255}));
    CHECK((stack.layer(0).canvas().pixel(5, 5) == golden::Color{255, 255, 255, 255}));

    golden::Eraser eraser(2);
    eraser.paintPoint(stack.activeLayer().canvas(), {5, 5});
    CHECK((stack.activeLayer().canvas().pixel(5, 5) == golden::Color{0, 0, 0, 0}));

    eraser.paintPoint(stack.activeLayer().canvas(), {10, 10});
    CHECK((stack.activeLayer().canvas().pixel(10, 10) == golden::Color{0, 0, 0, 0}));

    golden::floodFill(stack.activeLayer().canvas(), {0, 0}, {0, 255, 0, 255});
    CHECK((stack.activeLayer().canvas().pixel(0, 0) == golden::Color{0, 255, 0, 255}));

    golden::Color picked = golden::sampleColor(stack, {0, 0});
    CHECK((picked == golden::Color{0, 255, 0, 255}));
}

void testUndoRedoTwiceForEachOperation() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    {
        undoStack.clear();
        CHECK(stack.addLayer("Nova"));
        undoStack.push(std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0));
        CHECK(stack.layerCount() == 2);

        undoStack.undo();
        CHECK(stack.layerCount() == 1);
        undoStack.undo();
        CHECK(stack.layerCount() == 1);

        undoStack.redo();
        CHECK(stack.layerCount() == 2);
    }

    {
        undoStack.clear();
        golden::Layer removed = stack.layer(1);
        CHECK(stack.removeLayer(1));
        undoStack.push(std::make_unique<golden::RemoveLayerCommand>(1, removed, 1));
        CHECK(stack.layerCount() == 1);

        undoStack.undo();
        CHECK(stack.layerCount() == 2);
        undoStack.undo();
        CHECK(stack.layerCount() == 2);

        undoStack.redo();
        CHECK(stack.layerCount() == 1);

        undoStack.undo();
        CHECK(stack.layerCount() == 2);
    }

    {
        undoStack.clear();
        CHECK(stack.duplicateLayer(1));
        undoStack.push(std::make_unique<golden::DuplicateLayerCommand>(2, stack.layer(2), 1));
        CHECK(stack.layerCount() == 3);

        undoStack.undo();
        CHECK(stack.layerCount() == 2);
        undoStack.undo();
        CHECK(stack.layerCount() == 2);

        undoStack.redo();
        CHECK(stack.layerCount() == 3);
    }

    {
        undoStack.clear();
        CHECK(stack.reorderLayer(0, 2));
        undoStack.push(std::make_unique<golden::ReorderLayerCommand>(0, 2, 2, 2));

        undoStack.undo();
        CHECK(stack.layer(0).name() == "Fundo");
        undoStack.undo();
        CHECK(stack.layer(0).name() == "Fundo");

        undoStack.redo();
        CHECK(stack.layer(2).name() == "Fundo");
        undoStack.undo();
    }

    {
        undoStack.clear();
        const bool oldVis = stack.layer(1).isVisible();
        stack.layer(1).setVisible(false);
        undoStack.push(std::make_unique<golden::SetLayerVisibilityCommand>(1, oldVis, false));

        undoStack.undo();
        CHECK(stack.layer(1).isVisible());
        undoStack.undo();
        CHECK(stack.layer(1).isVisible());

        undoStack.redo();
        CHECK(!stack.layer(1).isVisible());
        undoStack.undo();
    }

    {
        undoStack.clear();
        const float oldOp = stack.layer(1).opacity();
        stack.layer(1).setOpacity(0.4f);
        undoStack.push(std::make_unique<golden::SetLayerOpacityCommand>(1, oldOp, 0.4f));

        undoStack.undo();
        CHECK(stack.layer(1).opacity() == oldOp);
        undoStack.undo();
        CHECK(stack.layer(1).opacity() == oldOp);

        undoStack.redo();
        CHECK(stack.layer(1).opacity() == 0.4f);
        undoStack.undo();
    }

    {
        undoStack.clear();
        const golden::BlendMode oldMode = stack.layer(1).blendMode();
        stack.layer(1).setBlendMode(golden::BlendMode::Multiply);
        undoStack.push(std::make_unique<golden::SetLayerBlendModeCommand>(1, oldMode, golden::BlendMode::Multiply));

        undoStack.undo();
        CHECK(stack.layer(1).blendMode() == oldMode);
        undoStack.undo();
        CHECK(stack.layer(1).blendMode() == oldMode);

        undoStack.redo();
        CHECK(stack.layer(1).blendMode() == golden::BlendMode::Multiply);
        undoStack.undo();
    }

    {
        undoStack.clear();
        const std::string oldName = stack.layer(1).name();
        stack.layer(1).setName("Renomeada");
        undoStack.push(std::make_unique<golden::RenameLayerCommand>(1, oldName, "Renomeada"));

        undoStack.undo();
        CHECK(stack.layer(1).name() == oldName);
        undoStack.undo();
        CHECK(stack.layer(1).name() == oldName);

        undoStack.redo();
        CHECK(stack.layer(1).name() == "Renomeada");
        undoStack.undo();
    }

    {
        undoStack.clear();
        golden::Layer bot = stack.layer(1);
        golden::Layer top = stack.layer(2);
        CHECK(stack.mergeDown(2));
        undoStack.push(std::make_unique<golden::MergeLayerDownCommand>(2, bot, top, 2));
        CHECK(stack.layerCount() == 2);

        undoStack.undo();
        CHECK(stack.layerCount() == 3);
        undoStack.undo();
        CHECK(stack.layerCount() == 3);

        undoStack.redo();
        CHECK(stack.layerCount() == 2);
    }

    {
        undoStack.clear();
        CHECK(stack.addLayer("Seq1"));
        undoStack.push(std::make_unique<golden::AddLayerCommand>(stack.layerCount() - 1, stack.activeLayer(), 1));
        CHECK(stack.addLayer("Seq2"));
        undoStack.push(std::make_unique<golden::AddLayerCommand>(stack.layerCount() - 1, stack.activeLayer(), 2));
        CHECK(stack.layerCount() == 4);

        undoStack.undo();
        CHECK(stack.layerCount() == 3);
        undoStack.undo();
        CHECK(stack.layerCount() == 2);

        undoStack.redo();
        CHECK(stack.layerCount() == 3);
        undoStack.redo();
        CHECK(stack.layerCount() == 4);
    }
}


void testDuplicateCopiesPixelsAndBufferIndependence() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    stack.addLayer("Original");
    stack.layer(1).canvas().setPixel(3, 4, {12, 34, 56, 255});

    CHECK(stack.duplicateLayer(1));
    CHECK(stack.layerCount() == 3);
    CHECK(stack.layer(2).name() == "Original (cópia)");
    CHECK((stack.layer(2).canvas().pixel(3, 4) == golden::Color{12, 34, 56, 255}));

    // Alterar o duplicado nao altera o original
    stack.layer(2).canvas().setPixel(3, 4, {99, 99, 99, 255});
    CHECK((stack.layer(1).canvas().pixel(3, 4) == golden::Color{12, 34, 56, 255}));
}

void testRenderCompositeLayerOrder() {
    golden::LayerStack stack(2, 2, {255, 0, 0, 255});
    stack.addLayer("Topo");
    stack.layer(1).canvas().clear({0, 255, 0, 255});

    golden::Canvas comp = stack.renderComposite();
    CHECK((comp.pixel(0, 0) == golden::Color{0, 255, 0, 255}));
}

void testTightMemoryCeilingBytes() {
    golden::LayerStack tightStack(10, 10);
    const size_t bpl = tightStack.bytesPerLayer(); // 400
    tightStack.setMaxMemoryBytes(2 * bpl - 1); // 799 bytes: so cabe 1 camada
    CHECK(tightStack.maxAllowedLayers() == 1);
    CHECK(!tightStack.canAddLayer());
    CHECK(!tightStack.addLayer("Excesso"));

    tightStack.setMaxMemoryBytes(2 * bpl); // 800 bytes: cabem exatamente 2 camadas
    CHECK(tightStack.maxAllowedLayers() == 2);
    CHECK(tightStack.canAddLayer());
    CHECK(tightStack.addLayer("Camada2"));
    CHECK(!tightStack.canAddLayer());
    CHECK(!tightStack.addLayer("Camada3"));
}

void testRedoClearedOnNewPush() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    CHECK(stack.addLayer("C1"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0));
    CHECK(undoStack.canUndo());
    CHECK(!undoStack.canRedo());

    undoStack.undo();
    CHECK(undoStack.canRedo());
    CHECK(undoStack.redoCount() == 1);

    // Nova operacao tem de limpar o redo
    CHECK(stack.addLayer("C2"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0));
    CHECK(!undoStack.canRedo());
    CHECK(undoStack.redoCount() == 0);
}

void testUndoBudgetEnforcement() {
    golden::LayerStack stack(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    // Cada AddLayerCommand ocupa sizeof(AddLayerCommand) + bytes da camada (400) + nome
    CHECK(stack.addLayer("C1"));
    auto cmd1 = std::make_unique<golden::AddLayerCommand>(1, stack.layer(1), 0);
    const size_t singleSize = cmd1->memorySize();
    undoStack.setMaxMemoryBytes(singleSize * 2);

    undoStack.push(std::move(cmd1));
    CHECK(stack.addLayer("C2"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(2, stack.layer(2), 1));
    CHECK(undoStack.undoCount() == 2);

    // Terceiro comando excede o orcamento de 2 comandos e deve descartar o mais antigo
    CHECK(stack.addLayer("C3"));
    undoStack.push(std::make_unique<golden::AddLayerCommand>(3, stack.layer(3), 2));
    CHECK(undoStack.undoCount() == 2);
    CHECK(undoStack.memoryUsage() <= undoStack.maxMemoryBytes());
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
            case golden::BlendMode::Difference: break;
            }

            golden::Color actual = stack.compositePixel(0, 0);
            CHECK(actual == expected);
        }
    }
}

void testRectOperations() {
    golden::Rect r1{10, 10, 20, 30};
    golden::Rect r2{20, 20, 30, 40};
    CHECK(!r1.isEmpty());
    CHECK(r1.contains(15, 15));
    CHECK(!r1.contains(5, 5));
    CHECK(!r1.contains(30, 40));

    golden::Rect empty{0, 0, 0, 0};
    CHECK(empty.isEmpty());

    golden::Rect inter = r1.intersect(r2);
    CHECK(inter == golden::Rect(20, 20, 10, 20));

    golden::Rect un = r1.unite(r2);
    CHECK(un == golden::Rect(10, 10, 40, 50));
}

void testToolInvalidationRegion() {
    golden::Canvas canvas(100, 100, {255, 255, 255, 255});
    golden::SimpleBrush brush({0, 0, 0, 255}, 4);
    golden::Rect strokeRect = brush.paintLine(canvas, {20, 30}, {50, 30});
    CHECK(strokeRect == golden::Rect(18, 28, 35, 5));

    golden::Eraser eraser(6);
    eraser.setUseMyPaint(false);
    golden::Rect eraseRect = eraser.paintPoint(canvas, {10, 10});
    CHECK(eraseRect == golden::Rect(7, 7, 7, 7));

    golden::Canvas fillCanvas(20, 20, {255, 255, 255, 255});
    brush.paintLine(fillCanvas, {5, 5}, {15, 5});
    golden::Rect fillRect = golden::floodFill(fillCanvas, {0, 0}, {255, 0, 0, 255});
    CHECK(!fillRect.isEmpty());
    CHECK(fillRect.width == 20);
    CHECK(fillRect.height == 20);
}

void testRenderCompositeRegionByteForByte() {
    golden::LayerStack stack(60, 60, {255, 255, 255, 255});
    stack.addLayer("Meio", {100, 150, 200, 255});
    stack.layer(1).setOpacity(0.6f);
    stack.layer(1).setBlendMode(golden::BlendMode::Multiply);

    stack.addLayer("Topo", {255, 50, 0, 255});
    stack.layer(2).setOpacity(0.7f);
    stack.layer(2).setBlendMode(golden::BlendMode::Overlay);

    stack.composite();

    golden::SimpleBrush brush({0, 255, 0, 255}, 4);
    golden::Rect dirty = brush.paintLine(stack.activeLayer().canvas(), {20, 20}, {35, 25});

    golden::Rect recomposed = stack.renderCompositeRegion(dirty);
    CHECK(recomposed == dirty);

    golden::Canvas full = stack.renderComposite();
    CHECK(stack.composite().rawData() == full.rawData());
}

void testRenderCompositeRegionEdgeCases() {
    golden::LayerStack stack(20, 20, {255, 255, 255, 255});
    stack.addLayer("L1", {200, 100, 50, 255});
    stack.composite();

    golden::Rect onePx = stack.renderCompositeRegion({5, 5, 1, 1});
    CHECK(onePx == golden::Rect(5, 5, 1, 1));
    CHECK(stack.lastCompositePixelCount() == 1);
    CHECK(stack.composite().pixel(5, 5) == stack.layer(1).canvas().pixel(5, 5));

    golden::Rect corner = stack.renderCompositeRegion({0, 0, 2, 2});
    CHECK(corner == golden::Rect(0, 0, 2, 2));
    CHECK(stack.lastCompositePixelCount() == 4);

    golden::Rect margin = stack.renderCompositeRegion({18, 18, 5, 5});
    CHECK(margin == golden::Rect(18, 18, 2, 2));
    CHECK(stack.lastCompositePixelCount() == 4);

    golden::Rect outside = stack.renderCompositeRegion({-10, -10, 5, 5});
    CHECK(outside.isEmpty());
    CHECK(stack.lastCompositePixelCount() == 0);

    golden::Rect partiallyOutside = stack.renderCompositeRegion({-5, -5, 10, 10});
    CHECK(partiallyOutside == golden::Rect(0, 0, 5, 5));
    CHECK(stack.lastCompositePixelCount() == 25);

    golden::Rect empty = stack.renderCompositeRegion({5, 5, 0, 10});
    CHECK(empty.isEmpty());
    CHECK(stack.lastCompositePixelCount() == 0);

    golden::LayerStack transparentStack(10, 10, {0, 0, 0, 0});
    transparentStack.composite();
    golden::Rect transRegion = transparentStack.renderCompositeRegion({2, 2, 4, 4});
    CHECK(transRegion == golden::Rect(2, 2, 4, 4));
    for (int y = 2; y < 6; ++y) {
        for (int x = 2; x < 6; ++x) {
            CHECK((transparentStack.composite().pixel(x, y) == golden::Color{0, 0, 0, 0}));
        }
    }
}

void testPixelCountTracking() {
    golden::LayerStack stack(50, 50);
    stack.renderCompositeRegion({10, 10, 15, 20});
    CHECK(stack.lastCompositePixelCount() == 300);
}

void testVisibilityInvalidation() {
    golden::LayerStack stack(40, 30);
    stack.addLayer();
    stack.composite();
    CHECK(stack.dirtyRect().isEmpty());

    stack.setLayerVisibility(1, false);
    CHECK(stack.dirtyRect() == golden::Rect(0, 0, 40, 30));
}


#include <random>

void testPropertyComposition500() {
    std::mt19937 rng(424242);
    std::uniform_int_distribution<int> distByte(0, 255);
    std::uniform_int_distribution<int> distOp(0, 11);
    std::uniform_int_distribution<int> distMode(0, 5);
    std::uniform_real_distribution<float> distFloat(0.0f, 1.0f);

    const int W = 25;
    const int H = 25;
    golden::LayerStack stack(W, H, {255, 255, 255, 255});

    auto verify = [&]() {
        golden::Canvas full = stack.renderComposite();
        CHECK(stack.composite().rawData() == full.rawData());
    };

    stack.composite();
    verify();

    for (int seq = 0; seq < 500; ++seq) {
        int op = distOp(rng);
        int curW = stack.width();
        int curH = stack.height();

        switch (op) {
        case 0: { // Traço
            if (stack.layerCount() > 0) {
                int x1 = std::uniform_int_distribution<int>(0, curW - 1)(rng);
                int y1 = std::uniform_int_distribution<int>(0, curH - 1)(rng);
                int x2 = std::uniform_int_distribution<int>(0, curW - 1)(rng);
                int y2 = std::uniform_int_distribution<int>(0, curH - 1)(rng);
                golden::Color col{(uint8_t)distByte(rng), (uint8_t)distByte(rng), (uint8_t)distByte(rng), (uint8_t)distByte(rng)};
                golden::SimpleBrush brush(col, std::uniform_int_distribution<int>(1, 4)(rng));
                golden::Rect dirty = brush.paintLine(stack.activeLayer().canvas(), {x1, y1}, {x2, y2});
                stack.renderCompositeRegion(dirty);
            }
            break;
        }
        case 1: { // Balde
            if (stack.layerCount() > 0) {
                int x = std::uniform_int_distribution<int>(0, curW - 1)(rng);
                int y = std::uniform_int_distribution<int>(0, curH - 1)(rng);
                golden::Color col{(uint8_t)distByte(rng), (uint8_t)distByte(rng), (uint8_t)distByte(rng), (uint8_t)distByte(rng)};
                golden::Rect dirty = golden::floodFill(stack.activeLayer().canvas(), {x, y}, col);
                stack.renderCompositeRegion(dirty);
            }
            break;
        }
        case 2: { // Borracha
            if (stack.layerCount() > 0) {
                int x = std::uniform_int_distribution<int>(0, curW - 1)(rng);
                int y = std::uniform_int_distribution<int>(0, curH - 1)(rng);
                golden::Eraser eraser(std::uniform_int_distribution<int>(1, 4)(rng), {0, 0, 0, 0});
                golden::Rect dirty = eraser.paintPoint(stack.activeLayer().canvas(), {x, y});
                stack.renderCompositeRegion(dirty);
            }
            break;
        }
        case 3: { // Visibilidade
            if (stack.layerCount() > 0) {
                size_t idx = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                bool vis = !stack.layer(idx).isVisible();
                stack.setLayerVisibility(idx, vis);
                stack.composite();
            }
            break;
        }
        case 4: { // Opacidade
            if (stack.layerCount() > 0) {
                size_t idx = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                stack.setLayerOpacity(idx, distFloat(rng));
                stack.composite();
            }
            break;
        }
        case 5: { // Modo de mistura
            if (stack.layerCount() > 0) {
                size_t idx = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                stack.setLayerBlendMode(idx, static_cast<golden::BlendMode>(distMode(rng)));
                stack.composite();
            }
            break;
        }
        case 6: { // Ordem
            if (stack.layerCount() > 1) {
                size_t from = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                size_t to = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                stack.reorderLayer(from, to);
                stack.composite();
            }
            break;
        }
        case 7: { // Criar camada (até 8)
            if (stack.layerCount() < 8 && stack.canAddLayer()) {
                stack.addLayer("Nova", {(uint8_t)distByte(rng), (uint8_t)distByte(rng), (uint8_t)distByte(rng), (uint8_t)distByte(rng)});
                stack.composite();
            }
            break;
        }
        case 8: { // Duplicar
            if (stack.layerCount() < 8 && stack.canAddLayer()) {
                size_t idx = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                stack.duplicateLayer(idx);
                stack.composite();
            }
            break;
        }
        case 9: { // Apagar
            if (stack.layerCount() > 1) {
                size_t idx = std::uniform_int_distribution<size_t>(0, stack.layerCount() - 1)(rng);
                stack.removeLayer(idx);
                stack.composite();
            }
            break;
        }
        case 10: { // Fundir
            if (stack.layerCount() > 1) {
                size_t idx = std::uniform_int_distribution<size_t>(1, stack.layerCount() - 1)(rng);
                stack.mergeDown(idx);
                stack.composite();
            }
            break;
        }
        case 11: { // Região nos cantos, 1 px e fora dos limites
            int rx = std::uniform_int_distribution<int>(-5, curW + 5)(rng);
            int ry = std::uniform_int_distribution<int>(-5, curH + 5)(rng);
            int rw = std::uniform_int_distribution<int>(0, 6)(rng);
            int rh = std::uniform_int_distribution<int>(0, 6)(rng);
            stack.renderCompositeRegion({rx, ry, rw, rh});
            break;
        }
        }

        verify();
    }
}


void testReorderInvalidation() {
    golden::LayerStack stack(10, 10, {255, 0, 0, 255});
    stack.addLayer("Top", {0, 255, 0, 255});
    stack.composite();
    CHECK(stack.dirtyRect().isEmpty());
    stack.reorderLayer(0, 1);
    CHECK(!stack.dirtyRect().isEmpty());
}


void testResizeCacheInvalidation() {
    golden::LayerStack stack(20, 20, {255, 255, 255, 255});
    stack.composite();
    CHECK(stack.dirtyRect().isEmpty());
    stack.resize(30, 25);
    CHECK(!stack.dirtyRect().isEmpty());
}

void testInsertLayerInvalidation() {
    golden::LayerStack stack(20, 20);
    stack.composite();
    CHECK(stack.dirtyRect().isEmpty());
    golden::Layer l(20, 20);
    stack.insertLayer(1, std::move(l));
    CHECK(!stack.dirtyRect().isEmpty());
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
    testRectOperations();
    testToolInvalidationRegion();
    testRenderCompositeRegionByteForByte();
    testRenderCompositeRegionEdgeCases();
    testPixelCountTracking();
    testVisibilityInvalidation();
    testReorderInvalidation();
    testResizeCacheInvalidation();
    testInsertLayerInvalidation();
    testPropertyComposition500();
    std::cout << "test_layers: todos os testes passaram com sucesso\n";
    return 0;
}
