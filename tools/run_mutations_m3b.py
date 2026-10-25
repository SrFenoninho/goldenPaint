#!/usr/bin/env python3
import os
import subprocess
import sys

wt_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
build_dir = os.path.join(wt_dir, "build")

mutations = [
    (
        "MUT-01-RotacaoHorariaFormulaX",
        wt_dir + "/src/core/canvas.cpp",
        "const int newX = clockwise ? (m_height - 1 - y) : y;",
        "const int newX = clockwise ? y : (m_height - 1 - y);"
    ),
    (
        "MUT-02-RotacaoHorariaFormulaY",
        wt_dir + "/src/core/canvas.cpp",
        "const int newY = clockwise ? x : (m_width - 1 - x);",
        "const int newY = clockwise ? (m_width - 1 - x) : x;"
    ),
    (
        "MUT-03-EspelhamentoHorizontalFormulaX",
        wt_dir + "/src/core/canvas.cpp",
        "const int newX = horizontal ? (m_width - 1 - x) : x;",
        "const int newX = horizontal ? x : (m_width - 1 - x);"
    ),
    (
        "MUT-04-EspelhamentoVerticalFormulaY",
        wt_dir + "/src/core/canvas.cpp",
        "const int newY = horizontal ? y : (m_height - 1 - y);",
        "const int newY = horizontal ? (m_height - 1 - y) : y;"
    ),
    (
        "MUT-05-DimensoesNaoTrocadasNaRotacao",
        wt_dir + "/src/core/layer_stack.cpp",
        "std::swap(m_width, m_height);",
        "/* swap omitido */"
    ),
    (
        "MUT-06-CamadaZeroIgnoradaNaRotacao",
        wt_dir + "/src/core/layer_stack.cpp",
        "for (auto& layer : m_layers) {",
        "for (size_t _i = 1; _i < m_layers.size(); ++_i) { auto& layer = m_layers[_i];"
    ),
    (
        "MUT-07-VisibilidadePerdidaNaRotacao",
        wt_dir + "/src/core/layer_stack.cpp",
        "layer.canvas().rotate90(clockwise);",
        "layer.canvas().rotate90(clockwise); layer.setVisible(true);"
    ),
    (
        "MUT-08-SelecaoNormalizacaoInvertida",
        wt_dir + "/src/core/selection.cpp",
        "const int left = std::min(x0, x1);",
        "const int left = std::max(x0, x1);"
    ),
    (
        "MUT-09-MoverSemLimparOrigem",
        wt_dir + "/src/core/selection.cpp",
        "clearBlock(canvas, srcRect, {0, 0, 0, 0});",
        "/* clearBlock omitido */"
    ),
    (
        "MUT-10-CortarSemCopiar",
        wt_dir + "/src/app/canvas_item.cpp",
        "copySelection();",
        "/* copySelection omitido */"
    ),
    (
        "MUT-11-CopiarAAlterarCamada",
        wt_dir + "/src/app/canvas_item.cpp",
        "m_clipboardH = m_selectionRect.height();",
        "m_clipboardH = m_selectionRect.height(); layer.canvas().setPixel(0, 0, {0, 0, 0, 0});"
    ),
    (
        "MUT-12-ColarForaDeLimitesSemClipped",
        wt_dir + "/src/core/selection.cpp",
        "const Color src{blockPixels[srcIdx], blockPixels[srcIdx + 1], blockPixels[srcIdx + 2], blockPixels[srcIdx + 3]};",
        "const Color src{0, 0, 0, 0};"
    ),
    (
        "MUT-13-MoverSelecaoCamadaEscondidaAceite",
        wt_dir + "/src/app/canvas_item.cpp",
        "if (!layer.isVisible()) {\n        return;\n    }\n\n    const auto before = layer.canvas().rawData();",
        "const auto before = layer.canvas().rawData();"
    ),
    (
        "MUT-14-CortarSelecaoCamadaEscondidaAceite",
        wt_dir + "/src/app/canvas_item.cpp",
        "if (!layer.isVisible()) {\n        return;\n    }\n\n    copySelection();",
        "copySelection();"
    ),
    (
        "MUT-15-ApagarSelecaoCamadaEscondidaAceite",
        wt_dir + "/src/app/canvas_item.cpp",
        "if (!layer.isVisible()) {\n        return;\n    }\n\n    const auto before = layer.canvas().rawData();\n    const golden::Rect gRect",
        "const auto before = layer.canvas().rawData();\n    const golden::Rect gRect"
    ),
    (
        "MUT-16-ColarSelecaoCamadaEscondidaAceite",
        wt_dir + "/src/app/canvas_item.cpp",
        "if (!layer.isVisible()) {\n        return;\n    }\n\n    std::vector<uint8_t> pastePixels;",
        "std::vector<uint8_t> pastePixels;"
    ),
    (
        "MUT-17-DesfazerRotacaoSemRestaurarCanvas",
        wt_dir + "/src/core/undo_stack.cpp",
        "stack.layer(i).canvas().restore(m_oldWidth, m_oldHeight, m_oldPixels[i]);",
        "/* restore omitido */"
    ),
    (
        "MUT-18-OrcamentoMemoriaRetornaZero",
        wt_dir + "/src/core/undo_stack.cpp",
        "return total;",
        "return 0;"
    ),
    (
        "MUT-19-ColarSemNadaAlteraPixel",
        wt_dir + "/src/core/selection.cpp",
        "if (blockWidth <= 0 || blockHeight <= 0 || blockPixels.size() < static_cast<size_t>(blockWidth * blockHeight * 4)) {\n        return;",
        "if (blockWidth <= 0 || blockHeight <= 0 || blockPixels.size() < static_cast<size_t>(blockWidth * blockHeight * 4)) {\n        canvas.setPixel(0, 0, {1, 2, 3, 255}); return;"
    ),
    (
        "MUT-20-SelecaoLarguraSemMaisUm",
        wt_dir + "/src/core/selection.cpp",
        "const int w = std::abs(x1 - x0) + 1;",
        "const int w = std::abs(x1 - x0);"
    ),
    (
        "MUT-21-IntersectCanvasIgnoraMin",
        wt_dir + "/src/core/selection.cpp",
        "const int x2 = std::min(canvasWidth, rect.x + rect.width);",
        "const int x2 = rect.x + rect.width;"
    ),
    (
        "MUT-22-RotacaoUndoPilhaOmitida",
        wt_dir + "/src/app/canvas_item.cpp",
        "m_undoStack.push(std::make_unique<golden::CanvasTransformCommand>(",
        "/* push omitido */ if (false) m_undoStack.push(std::make_unique<golden::CanvasTransformCommand>("
    ),
    (
        "MUT-23-EspelhamentoUndoPilhaOmitida",
        wt_dir + "/src/app/canvas_item.cpp",
        "m_layerStack.flip(horizontal);",
        "/* m_layerStack.flip omitido */"
    ),
    (
        "MUT-24-SelecaoMoverSemAtualizarRetangulo",
        wt_dir + "/src/app/canvas_item.cpp",
        "setSelection(dstX, dstY, m_selectionRect.width(), m_selectionRect.height());",
        "/* setSelection omitido */"
    ),
    (
        "MUT-25-DesfazerRotacaoSemRedimensionar",
        wt_dir + "/src/core/undo_stack.cpp",
        "stack.rotate90(m_type == Type::Rotate90CW ? false : true);",
        "/* rotate90 omitido */"
    )
]

results = []
for name, filepath, target, replacement in mutations:
    if not os.path.exists(filepath):
        print(f"{name}: ERRO - ficheiro nao encontrado {filepath}")
        results.append((name, "ERRO"))
        continue

    with open(filepath, "r") as f:
        content = f.read()

    if target not in content:
        print(f"{name}: ERRO - alvo nao encontrado em {filepath}")
        results.append((name, "ERRO"))
        continue

    mutated = content.replace(target, replacement, 1)
    with open(filepath, "w") as f:
        f.write(mutated)

    build_res = subprocess.run(["cmake", "--build", build_dir, "-j2"], cwd=wt_dir, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    with open(filepath, "w") as f:
        f.write(content)

    if build_res.returncode != 0:
        print(f"{name}: MORTA (falha de compilacao)")
        results.append((name, "MORTA_COMP"))
        continue

    test_res = subprocess.run(["ctest", "--test-dir", build_dir, "--output-on-failure"], cwd=wt_dir, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    subprocess.run(["cmake", "--build", build_dir, "-j2"], cwd=wt_dir, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    if test_res.returncode != 0:
        print(f"{name}: MORTA (teste falhou)")
        results.append((name, "MORTA_TESTE"))
    else:
        print(f"{name}: SOBREVIVEU")
        results.append((name, "SOBREVIVEU"))

mortas = sum(1 for _, s in results if s in ("MORTA_COMP", "MORTA_TESTE"))
sobreviventes = sum(1 for _, s in results if s == "SOBREVIVEU")
erros = sum(1 for _, s in results if s == "ERRO")

print()
print("--- RESUMO DE MUTACOES M3b ---")
print(f"Total: {len(results)} | Mortas: {mortas} | Sobreviventes: {sobreviventes} | Erros: {erros}")
