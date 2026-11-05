#!/usr/bin/env python3
"""Bateria completa de mutações do Marco M3 do golden_paint.
27 operadores de mutação cobrindo todas as áreas do M3:
1. Blend modes e opacidade (LayerStack)
2. Pincéis e suavização (Brush)
3. Formas 2D e laço livre (PlutoVG)
4. Autocolantes, transformações e texturas procedimentais
5. Efeitos cromáticos W3C e intensidade
6. Recorte e reamostragem bilinear
7. Texto 2D e caixa delimitadora
8. Pilha de camadas e renderização
9. Ficheiros .ora (geração e integridade zip)
"""

import os
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_DIR = os.path.abspath(os.path.join(SCRIPT_DIR, ".."))
BUILD_DIR = os.path.join(REPO_DIR, "build")

MUTATIONS = [
    # 1. Pincéis e suavização
    (
        "MUT-01-BrushOpacidadeZeroRetornoOmitido",
        "src/core/brush.cpp",
        "if (effectiveAlpha == 0) {\n        return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);\n    }",
        "// if (effectiveAlpha == 0)",
        "test_brushes",
    ),
    (
        "MUT-02-BrushAerografoSemDroplets",
        "src/core/brush.cpp",
        "const int droplets = std::max(6, m_size * 2);",
        "const int droplets = 0;",
        "test_brushes",
    ),
    (
        "MUT-03-BrushPixelPenAlfaParcial",
        "src/core/brush.cpp",
        "blendPixel(canvas, p.x - half + dx, p.y - half + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});",
        "blendPixel(canvas, p.x - half + dx, p.y - half + dy, {m_color.r, m_color.g, m_color.b, static_cast<uint8_t>(effectiveAlpha / 2)});",
        "test_brushes",
    ),
    (
        "MUT-04-BrushMarcadorSemChanfro",
        "src/core/brush.cpp",
        "if (std::abs(dx + dy) <= bladeHalf) {",
        "if (false) {",
        "test_brushes",
    ),
    (
        "MUT-05-BrushAguarelaSemBordoDenso",
        "src/core/brush.cpp",
        "const float f = (u > 0.7f) ? (0.35f + 0.55f * ((u - 0.7f) / 0.3f)) : 0.35f;",
        "const float f = 1.0f;",
        "test_brushes",
    ),
    (
        "MUT-06-BrushLapisGrafiteSemTextura",
        "src/core/brush.cpp",
        "if ((xorshift32(m_rngState) % 100) < prob) {",
        "if (false) {",
        "test_brushes",
    ),
    # 2. Blend modes e opacidade de camadas
    (
        "MUT-07-BlendMultiplyInvertido",
        "src/core/layer_stack.cpp",
        "return (ct * cb) / 255.0f;",
        "return 255.0f;",
        "test_layers",
    ),
    (
        "MUT-08-LayerOpacidadeZeroTop",
        "src/core/layer_stack.cpp",
        "const float a_t = (srcA / 255.0f) * layerOpacity;",
        "const float a_t = 0.0f;",
        "test_layers",
    ),
    (
        "MUT-09-LayerStackMaxLayersOmitido",
        "src/core/layer_stack.cpp",
        "return std::min<size_t>(MAX_LAYERS_LIMIT, dynamicLimit);",
        "return 999999ULL;",
        "test_layers",
    ),
    (
        "MUT-10-LayerStackReorderNoOp",
        "src/core/layer_stack.cpp",
        "m_layers.insert(m_layers.begin() + toIndex, std::move(moved));",
        "// m_layers.insert",
        "test_layers",
    ),
    # 3. Formas 2D e laço livre
    (
        "MUT-11-ShapePlutoVgPreenchimentoDesativado",
        "src/core/shapes.cpp",
        "const bool canFill = !isOpenLineOrCurve(params.type) &&",
        "const bool canFill = false &&",
        "test_shapes_lasso",
    ),
    (
        "MUT-12-ShapePlutoVgContornoDesativado",
        "src/core/shapes.cpp",
        "const bool canStroke = params.hasStroke &&",
        "const bool canStroke = false &&",
        "test_shapes_lasso",
    ),
    (
        "MUT-13-LassoPlutoVgMascaraPreenchimentoZero",
        "src/core/selection.cpp",
        "plutovg_canvas_set_rgba(pluto, 1.0f, 1.0f, 1.0f, 1.0f);",
        "plutovg_canvas_set_rgba(pluto, 0.0f, 0.0f, 0.0f, 0.0f);",
        "test_shapes_lasso",
    ),
    # 4. Autocolantes, transformações e texturas procedimentais
    (
        "MUT-14-StickerStampOpacidadeZero",
        "src/core/stickers.cpp",
        "const double aTop = interpA * clampedOpacity;",
        "const double aTop = 0.0;",
        "test_stickers",
    ),
    (
        "MUT-15-StickerFlipHorizontalInativo",
        "src/core/stickers.cpp",
        "if (transform.flipHorizontal) {\n                u = 1.0 - u;\n            }",
        "// if (transform.flipHorizontal)",
        "test_stickers",
    ),
    (
        "MUT-16-StickerFlipVerticalInativo",
        "src/core/stickers.cpp",
        "if (transform.flipVertical) {\n                v = 1.0 - v;\n            }",
        "// if (transform.flipVertical)",
        "test_stickers",
    ),
    (
        "MUT-17-ProceduralTextureGridCorAlterada",
        "src/core/stickers.cpp",
        "c = {74, 128, 196, 255};",
        "c = {0, 0, 0, 255};",
        "test_stickers",
    ),
    # 5. Efeitos W3C e intensidade
    (
        "MUT-18-EffectSepiaMatrizAlterada",
        "src/core/effects.cpp",
        "0.393f, 0.769f, 0.189f, 0.0f, 0.0f,",
        "0.100f, 0.200f, 0.300f, 0.0f, 0.0f,",
        "test_effects_topbar",
    ),
    (
        "MUT-19-EffectMonochromeRec709Invertido",
        "src/core/effects.cpp",
        "0.2126f, 0.7152f, 0.0722f, 0.0f, 0.0f,",
        "0.7152f, 0.2126f, 0.0722f, 0.0f, 0.0f,",
        "test_effects_topbar",
    ),
    (
        "MUT-20-EffectInvertFormulaSemSubtracao",
        "src/core/effects.cpp",
        "-1.0f,  0.0f,  0.0f, 0.0f, 1.0f,",
        " 1.0f,  0.0f,  0.0f, 0.0f, 0.0f,",
        "test_effects_topbar",
    ),
    (
        "MUT-21-EffectIntensidadeZeroAplicaFull",
        "src/core/effects.cpp",
        "const double t = std::clamp(static_cast<double>(intensity), 0.0, 1.0);",
        "const double t = 1.0;",
        "test_effects_topbar",
    ),
    # 6. Recorte e reamostragem bilinear
    (
        "MUT-22-CropApplyRetornaFalsoSempre",
        "src/app/canvas_item.cpp",
        "bool GoldenCanvasItem::applyCrop() {\n    if (!m_cropActive) {\n        return false;\n    }",
        "bool GoldenCanvasItem::applyCrop() {\n    return false;",
        "test_crop_resample",
    ),
    (
        "MUT-23-ResampleBilinearPesosInvertidos",
        "src/core/canvas.cpp",
        "const double invFx = 1.0 - fx;",
        "const double invFx = fx;",
        "test_crop_resample",
    ),
    # 7. Texto 2D e quebra de linha
    (
        "MUT-24-TextBoxFundoOpacoNaoPreenche",
        "src/app/canvas_item.cpp",
        "textImg.fill(m_textOpaqueBackground ? QColor(255, 255, 255, 255) : QColor(0, 0, 0, 0));",
        "textImg.fill(QColor(0, 0, 0, 0));",
        "test_text_tool",
    ),
    (
        "MUT-25-TextBoxEscapeNaoCancela",
        "src/app/canvas_item.cpp",
        "void GoldenCanvasItem::cancelTextBox() {\n    if (!m_textBoxActive && m_textContent.isEmpty()) {\n        return;\n    }\n    m_textBoxActive = false;",
        "void GoldenCanvasItem::cancelTextBox() {\n    commitTextBox();\n    m_textBoxActive = false;",
        "test_text_tool",
    ),
    # 8. Ficheiros .ora e integridade zip
    (
        "MUT-26-OraMimetypeIncorreto",
        "src/app/ora_io.cpp",
        "const char mimeText[] = \"image/openraster\";",
        "const char mimeText[] = \"application/octet-stream\";",
        "test_ora_io",
    ),
    (
        "MUT-27-OraMimetypeComprimidoInvalido",
        "src/app/ora_io.cpp",
        "zip_set_file_compression(zip, mimeIdx, ZIP_CM_STORE, 0)",
        "zip_set_file_compression(zip, mimeIdx, ZIP_CM_DEFLATE, 0)",
        "test_ora_io",
    ),
]

def apply_mutation(rel_path, target, replacement):
    full_path = os.path.join(REPO_DIR, rel_path)
    with open(full_path, "r", encoding="utf-8") as f:
        content = f.read()
    if target not in content:
        return False, f"Alvo nao encontrado no ficheiro {rel_path}"
    new_content = content.replace(target, replacement, 1)
    with open(full_path, "w", encoding="utf-8") as f:
        f.write(new_content)
    return True, ""

def revert_mutation(rel_path, target, replacement):
    full_path = os.path.join(REPO_DIR, rel_path)
    with open(full_path, "r", encoding="utf-8") as f:
        content = f.read()
    new_content = content.replace(replacement, target, 1)
    with open(full_path, "w", encoding="utf-8") as f:
        f.write(new_content)

def run_cmd(cmd, env=None):
    res = subprocess.run(cmd, cwd=REPO_DIR, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env)
    return res.returncode == 0, res.stdout.decode("utf-8", errors="replace"), res.stderr.decode("utf-8", errors="replace")

def main():
    total = len(MUTATIONS)
    mortas = 0
    sobreviventes = 0
    erros = 0

    test_env = os.environ.copy()
    test_env["QT_QPA_PLATFORM"] = "offscreen"

    print(f"A executar bateria de {total} mutacoes completas do Marco M3...")

    for name, rel_path, target, replacement, test_target in MUTATIONS:
        applied, err_msg = apply_mutation(rel_path, target, replacement)
        if not applied:
            print(f"[{name}] ERRO ({err_msg})")
            erros += 1
            continue

        build_ok, _, _ = run_cmd(["cmake", "--build", BUILD_DIR, "--target", test_target, "-j2"])
        if not build_ok:
            revert_mutation(rel_path, target, replacement)
            print(f"[{name}] MORTA (falha de compilacao)")
            mortas += 1
            continue

        test_bin = os.path.join(BUILD_DIR, "tests", test_target)
        test_ok, _, _ = run_cmd([test_bin], env=test_env)

        revert_mutation(rel_path, target, replacement)
        # Recompilar limpo apos reverter
        run_cmd(["cmake", "--build", BUILD_DIR, "--target", test_target, "-j2"])

        if not test_ok:
            print(f"[{name}] MORTA (teste {test_target} falhou)")
            mortas += 1
        else:
            print(f"[{name}] SOBREVIVEU")
            sobreviventes += 1

    print("\n==================================================")
    print("RESUMO INTEGRAL DE MUTACOES DO MARCO M3")
    print(f"Total: {total} | Mortas: {mortas} | Sobreviventes: {sobreviventes} | Erros: {erros}")
    print("==================================================")
    if sobreviventes > 0 or erros > 0:
        sys.exit(1)
    sys.exit(0)

if __name__ == "__main__":
    main()
