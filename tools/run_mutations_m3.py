#!/usr/bin/env python3
import subprocess
import sys
import os

wt_dir = os.environ.get("P3D_WORKTREE", os.path.abspath(os.path.join(os.path.dirname(__file__), "..")))
build_dir = os.path.join(wt_dir, "build")

mutations = [
    # 1. Caixa do segmento sem raio
    (
        "MUT-01-CaixaSegmentoSemRaio",
        f"{wt_dir}/src/core/brush.cpp",
        "const int r = (size <= 1) ? 0 : static_cast<int>(std::ceil(static_cast<float>(size) / 2.0f));",
        "const int r = 0;"
    ),
    # 2. Raio dividido por 8
    (
        "MUT-02-RaioDivididoPorOito",
        f"{wt_dir}/src/core/brush.cpp",
        "const int r = (size <= 1) ? 0 : static_cast<int>(std::ceil(static_cast<float>(size) / 2.0f));",
        "const int r = (size <= 1) ? 0 : static_cast<int>(std::ceil(static_cast<float>(size) / 8.0f));"
    ),
    # 3. Opacidade zero pinta na mesma (remove retorno antecipado)
    (
        "MUT-03-OpacidadeZeroPinta",
        f"{wt_dir}/src/core/brush.cpp",
        "if (effectiveAlpha == 0) {\n        return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);\n    }",
        "// if (effectiveAlpha == 0)"
    ),
    # 4. Opacidade 100% reduzida para 10%
    (
        "MUT-04-OpacidadeCemPorCentoReduzida",
        f"{wt_dir}/src/core/brush.cpp",
        "const uint8_t effectiveAlpha = static_cast<uint8_t>(std::clamp(std::round(static_cast<float>(m_color.a) * m_opacity), 0.0f, 255.0f));",
        "const uint8_t effectiveAlpha = static_cast<uint8_t>(std::clamp(std::round(static_cast<float>(m_color.a) * m_opacity * 0.1f), 0.0f, 255.0f));"
    ),
    # 5. Semente PRNG alterada com XOR
    (
        "MUT-05-SementePrngAlterada",
        f"{wt_dir}/src/core/brush.cpp",
        "m_rngState = (seed != 0) ? seed : 0x12345678;",
        "m_rngState = (seed != 0) ? (seed ^ 0x99999999) : 0x12345678;"
    ),
    # 6. Passos do segmento omitem ponto final (i < steps em vez de i <= steps)
    (
        "MUT-06-PassoFinalOmitido",
        f"{wt_dir}/src/core/brush.cpp",
        "for (int i = 0; i <= steps; ++i) {",
        "for (int i = 0; i < steps; ++i) {"
    ),
    # 7. Limite de tela omitido no calculo de bounds
    (
        "MUT-07-LimiteTelaOmitido",
        f"{wt_dir}/src/core/brush.cpp",
        "const int x0 = std::max(0, minX - r);",
        "const int x0 = minX - r;"
    ),
    # 8. Caneta de pixel com alfa parcial (violando regra de pixel art opaco)
    (
        "MUT-08-PixelPenComAlfaParcial",
        f"{wt_dir}/src/core/brush.cpp",
        "canvas.setPixel(p.x - half + dx, p.y - half + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});",
        "canvas.setPixel(p.x - half + dx, p.y - half + dy, {m_color.r, m_color.g, m_color.b, static_cast<uint8_t>(effectiveAlpha / 2)});"
    ),
    # 9. Aerografo sem dispersao (dist = 0)
    (
        "MUT-09-AerografoSemDispersao",
        f"{wt_dir}/src/core/brush.cpp",
        "const float dist = radius * std::sqrt(static_cast<float>(r2 % 10000) / 10000.0f);",
        "const float dist = 0.0f;"
    ),
    # 10. Marcador sem chanfro obliquo (bladeHalf = 0)
    (
        "MUT-10-MarcadorSemChanfro",
        f"{wt_dir}/src/core/brush.cpp",
        "const int bladeHalf = std::max(1, rCeil / 3);",
        "const int bladeHalf = 0;"
    ),
    # 11. Aguarela sem bordo periferico mais denso
    (
        "MUT-11-AguarelaSemBordoPeriferico",
        f"{wt_dir}/src/core/brush.cpp",
        "const float f = (u > 0.7f) ? (0.35f + 0.55f * ((u - 0.7f) / 0.3f)) : 0.35f;",
        "const float f = 1.0f;"
    ),
    # 12. Lapis de grafite sem textura de probabilidade radial
    (
        "MUT-12-LapisGrafiteSemTextura",
        f"{wt_dir}/src/core/brush.cpp",
        "if ((xorshift32(m_rngState) % 100) < prob) {",
        "if (false) {"
    ),
    # 13. Giz de cera sem descontinuidades aleatorias
    (
        "MUT-13-GizDeCeraSemDescontinuidades",
        f"{wt_dir}/src/core/brush.cpp",
        "if ((((p.x + dx) ^ (p.y + dy)) & 1) == 0 && (xorshift32(m_rngState) % 100) < 65) {",
        "if (true) {"
    ),
    # 14. Gravacao atomica a apagar o destino antes da substituicao
    (
        "MUT-14-GravacaoAtomicaApagaAntes",
        f"{wt_dir}/src/app/ora_io.cpp",
        "std::filesystem::rename(std::filesystem::path(tempPath.toStdString()),\n                            std::filesystem::path(filePath.toStdString()), ec);",
        "QFile::remove(filePath); std::filesystem::rename(std::filesystem::path(tempPath.toStdString()), std::filesystem::path(filePath.toStdString()), ec);"
    ),
    # 15. Grelha com 9 colunas em vez de 5
    (
        "MUT-15-GrelhaNoveColunas",
        f"{wt_dir}/src/app/qml/BrushesPanel.qml",
        "columns: 5",
        "columns: 9"
    ),
    # 16. Grelha sem Borracha
    (
        "MUT-16-GrelhaSemBorracha",
        f"{wt_dir}/src/app/qml/BrushesPanel.qml",
        "objectName: \"btnToolEraser\"",
        "objectName: \"btnToolDesconhecido\""
    ),
    # 17. Grelha sem Marcador
    (
        "MUT-17-GrelhaSemMarcador",
        f"{wt_dir}/src/app/qml/BrushesPanel.qml",
        "objectName: \"btnToolMarker\"",
        "objectName: \"btnToolDesconhecido\""
    ),
    # 18. Caneta de pixel nao selecionavel
    (
        "MUT-18-PixelPenNaoSelecionavel",
        f"{wt_dir}/src/app/qml/BrushesPanel.qml",
        "onClicked: canvasItem.currentTool = GoldenCanvasItem.PixelPenTool",
        "onClicked: canvasItem.currentTool = GoldenCanvasItem.MarkerTool"
    ),
    # 19. Espessura de pincel nao atualizada
    (
        "MUT-19-EspessuraNaoAtualizada",
        f"{wt_dir}/src/app/canvas_item.cpp",
        "m_brushSize = s;",
        "// m_brushSize = s;"
    ),
    # 20. Opacidade de pincel nao atualizada
    (
        "MUT-20-OpacidadeNaoAtualizada",
        f"{wt_dir}/src/app/canvas_item.cpp",
        "m_brushOpacity = op;",
        "// m_brushOpacity = op;"
    ),
    # 21. Caligrafia com angulo invertido
    (
        "MUT-21-CaligrafiaAnguloInvertido",
        f"{wt_dir}/src/core/brush.cpp",
        "if (std::abs(static_cast<float>(dx - dy)) <= (w * 1.414f)) {",
        "if (std::abs(static_cast<float>(dx + dy)) <= (w * 1.414f)) {"
    ),
    # 22. Pincel a oleo sem ranhuras
    (
        "MUT-22-OleoSemRanhuras",
        f"{wt_dir}/src/core/brush.cpp",
        "const bool isGroove = (((p.x + dx + p.y + dy) % 3) == 0);",
        "const bool isGroove = false;"
    ),
    # 23. Passos de interpolacao zero
    (
        "MUT-23-PassosInterpolacaoZero",
        f"{wt_dir}/src/core/brush.cpp",
        "const int steps = std::max(1, static_cast<int>(std::ceil(dist / stepDist)));",
        "const int steps = 0;"
    ),
    # 24. Ponto isolado sem desenhar marca
    (
        "MUT-24-PontoIsoladoSemMarca",
        f"{wt_dir}/src/core/brush.cpp",
        "if (x0 == x1 && y0 == y1) {\n        return paintPoint(target, {x0, y0});\n    }",
        "if (x0 == x1 && y0 == y1) {\n        return {};\n    }"
    ),
    # 25. Traço totalmente fora da tela retorna rectangulo nao-vazio
    (
        "MUT-25-TracoForaRetornaNaoVazio",
        f"{wt_dir}/src/core/brush.cpp",
        "if (x1 <= x0 || y1 <= y0) {\n        return {0, 0, 0, 0};\n    }",
        "if (x1 <= x0 || y1 <= y0) {\n        return {0, 0, 10, 10};\n    }"
    )
]

def revert_src():
    subprocess.run(["git", "checkout", "src/"], cwd=wt_dir, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

results = []
for name, filepath, target, replacement in mutations:
    revert_src()
    with open(filepath, "r", encoding="utf-8") as f:
        content = f.read()
    if target not in content:
        print(f"[ERRO] Alvo nao encontrado para {name}")
        results.append((name, "ERRO_TARGET"))
        continue
    with open(filepath, "w", encoding="utf-8") as f:
        f.write(content.replace(target, replacement, 1))

    b_res = subprocess.run(["cmake", "--build", build_dir, "-j2"], cwd=wt_dir, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if b_res.returncode != 0:
        print(f"{name}: MORTA (erro compilacao)")
        results.append((name, "MORTA_COMP"))
        continue

    t_res = subprocess.run(["ctest", "--test-dir", build_dir, "--output-on-failure"], cwd=wt_dir, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if t_res.returncode != 0:
        print(f"{name}: MORTA (teste falhou)")
        results.append((name, "MORTA_TESTE"))
    else:
        print(f"{name}: SOBREVIVEU")
        results.append((name, "SOBREVIVEU"))

revert_src()
subprocess.run(["cmake", "--build", build_dir, "-j2"], cwd=wt_dir, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

print("\n--- RESUMO DE MUTACOES M3 ---")
mortas = [r for r in results if r[1].startswith("MORTA")]
sobreviventes = [r for r in results if r[1] == "SOBREVIVEU"]
erros = [r for r in results if r[1] == "ERRO_TARGET"]
print(f"Total: {len(results)} | Mortas: {len(mortas)} | Sobreviventes: {len(sobreviventes)} | Erros: {len(erros)}")
