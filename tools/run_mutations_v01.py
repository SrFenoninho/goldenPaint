#!/usr/bin/env python3
import os
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_DIR = os.path.abspath(os.path.join(SCRIPT_DIR, ".."))
BUILD_DIR = os.path.join(REPO_DIR, "build")

# Lista de mutacoes: (nome, caminho_relativo, alvo_original, mutacao, teste_especifico)
MUTATIONS = [
    (
        "MUT-01-ZoomMinimoAlterado",
        "src/app/canvas_item.cpp",
        "const qreal clamped = std::clamp(z, 0.01, 256.0);",
        "const qreal clamped = std::clamp(z, 0.125, 256.0);",
        "test_viewport",
    ),
    (
        "MUT-02-ZoomMaximoAlterado",
        "src/app/canvas_item.cpp",
        "const qreal clamped = std::clamp(z, 0.01, 256.0);",
        "const qreal clamped = std::clamp(z, 0.01, 64.0);",
        "test_viewport",
    ),
    (
        "MUT-03-LimiarGrelhaFisica8x",
        "src/app/canvas_item.cpp",
        "return m_zoom >= 8.0;",
        "return m_zoom >= 16.0;",
        "test_viewport",
    ),
    (
        "MUT-04-AmostragemNearestNeighborDesativada",
        "src/app/canvas_item.cpp",
        "painter->setRenderHint(QPainter::SmoothPixmapTransform, false);",
        "painter->setRenderHint(QPainter::SmoothPixmapTransform, true);",
        "test_v01_verifier",
    ),
    (
        "MUT-05-TruncaturaFloorParaCeil",
        "src/app/canvas_item.cpp",
        "const int ix = static_cast<int>(std::floor(x));",
        "const int ix = static_cast<int>(std::ceil(x));",
        "test_viewport",
    ),
    (
        "MUT-06-ZoomAncoradoPanXInvertido",
        "src/app/canvas_item.cpp",
        "m_panX = anchorX - docX * m_zoom;",
        "m_panX = anchorX + docX * m_zoom;",
        "test_viewport",
    ),
    (
        "MUT-07-ZoomAncoradoPanYInvertido",
        "src/app/canvas_item.cpp",
        "m_panY = anchorY - docY * m_zoom;",
        "m_panY = anchorY + docY * m_zoom;",
        "test_v01_verifier",
    ),
    (
        "MUT-08-GrelhaFisicaEspessuraIncorreta",
        "src/app/canvas_item.cpp",
        "gridPen.setWidth(1);",
        "gridPen.setWidth(8);",
        "test_viewport",
    ),
    (
        "MUT-09-FitToWindowMinParaMax",
        "src/app/canvas_item.cpp",
        "const qreal targetZoom = std::clamp(std::min(scaleX, scaleY), 0.01, 256.0);",
        "const qreal targetZoom = std::clamp(std::max(scaleX, scaleY), 0.01, 256.0);",
        "test_viewport",
    ),
    (
        "MUT-10-FitToWindowCentradoPanXErrado",
        "src/app/canvas_item.cpp",
        "m_panX = (workspaceWidth - m_layerStack.width() * m_zoom) / 2.0;",
        "m_panX = (workspaceWidth - m_layerStack.width() * m_zoom) / 4.0;",
        "test_v01_verifier",
    ),
    (
        "MUT-11-SliderZoomLimiteSuperior800",
        "src/app/qml/ZoomControls.qml",
        "to: 25600.0",
        "to: 800.0",
        "test_v01_verifier",
    ),

    (
        "MUT-12-IconeZoomOutProvisorio",
        "src/app/qml/ZoomControls.qml",
        r'text: "\ue30e"',
        'text: "-"',
        "test_icons",
    ),
    (
        "MUT-13-IconeRotateLeftProvisorio",
        "src/app/qml/CanvasPanel.qml",
        r'text: "\ue038"',
        'text: "L"',
        "test_v01_verifier",
    ),
    (
        "MUT-14-IconeFlipHorizontalProvisorio",
        "src/app/qml/CanvasPanel.qml",
        r'text: "\ueb06"',
        'text: "H"',
        "test_v01_verifier",
    ),
    (
        "MUT-15-IconeMoveLayerUpProvisorio",
        "src/app/qml/LayersPanel.qml",
        r'text: "\ue13c"',
        'text: "U"',
        "test_v01_verifier",
    ),
    (
        "MUT-16-BotaoUndoSemTexto",
        "src/app/qml/Main.qml",
        'id: btnUndo\n                    objectName: "btnUndo"\n                    text: "\\ue038"',
        'id: btnUndo\n                    objectName: "btnUndo"\n                    text: ""',
        "test_icons",
    ),
    (
        "MUT-17-MyPaintRaioLogaritmicoOmitido",
        "src/core/mypaint_engine.cpp",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, std::log(radius));",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, radius);",
        "test_mypaint_brushes",
    ),
    (
        "MUT-18-MyPaintOpacidadeZero",
        "src/core/mypaint_engine.cpp",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, std::clamp(opacity, 0.0f, 1.0f));",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, 0.0f);",
        "test_mypaint_brushes",
    ),
    (
        "MUT-19-MyPaintCorHueZerado",
        "src/core/mypaint_engine.cpp",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_H, h);",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_H, 0.0f);",
        "test_mypaint_brushes",
    ),
    (
        "MUT-20-BorrachaMyPaintSettingEraserZerado",
        "src/core/mypaint_engine.cpp",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ERASER, 1.0f);",
        "mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ERASER, 0.0f);",
        "test_mypaint_brushes",
    ),
    (
        "MUT-21-BorrachaIgnoraAlphaEraser",
        "src/core/mypaint_engine.cpp",
        "if (targetAlpha <= 0.05f) {",
        "if (false) {",
        "test_mypaint_brushes",
    ),
    (
        "MUT-22-BrushDesativaMyPaint",
        "src/core/include/golden/brush.h",
        "void setUseMyPaint(bool u) { m_useMyPaint = u; }",
        "void setUseMyPaint(bool) { m_useMyPaint = false; }",
        "test_mypaint_brushes",
    ),
    (
        "MUT-23-EraserDesativaMyPaint",
        "src/core/include/golden/eraser.h",
        "void setUseMyPaint(bool u) { m_useMyPaint = u; }",
        "void setUseMyPaint(bool) { m_useMyPaint = false; }",
        "test_mypaint_brushes",
    ),


    (
        "MUT-24-PresetMarkerTrocadoPorWatercolor",
        "src/core/mypaint_engine.cpp",
        "loadPreset(BrushType::Marker, presets::marker_json);",
        "loadPreset(BrushType::Marker, presets::watercolor_json);",
        "test_v01_verifier",
    ),
    (
        "MUT-25-AntialiasingAtivadoNoConstrutor",
        "src/app/canvas_item.cpp",
        "setAntialiasing(false);",
        "setAntialiasing(true);",
        "test_v01_verifier",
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

    for name, rel_path, target, replacement, test_target in MUTATIONS:
        applied, err_msg = apply_mutation(rel_path, target, replacement)
        if not applied:
            print(f"{name}: ERRO ({err_msg})")
            erros += 1
            continue

        build_ok, _, _ = run_cmd(["cmake", "--build", BUILD_DIR, "-j2"])
        if not build_ok:
            revert_mutation(rel_path, target, replacement)
            print(f"{name}: MORTA (falha de compilacao)")
            mortas += 1
            continue

        test_bin = os.path.join(BUILD_DIR, "tests", test_target)
        test_ok, _, _ = run_cmd([test_bin], env=test_env)

        revert_mutation(rel_path, target, replacement)
        # Recompilar limpo apos reverter
        run_cmd(["cmake", "--build", BUILD_DIR, "-j2"])

        if not test_ok:
            print(f"{name}: MORTA (teste falhou)")
            mortas += 1
        else:
            print(f"{name}: SOBREVIVEU")
            sobreviventes += 1

    print("\n--- RESUMO DE MUTACOES V0.1 ---")
    print(f"Total: {total} | Mortas: {mortas} | Sobreviventes: {sobreviventes} | Erros: {erros}")

if __name__ == "__main__":
    main()
