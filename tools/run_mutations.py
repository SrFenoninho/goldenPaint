#!/usr/bin/env python3
import subprocess
import sys
import os

repo_root = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
wt_dir = os.environ.get("P3D_WORKTREE", repo_root)
build_dir = f"{wt_dir}/build"

mutations = [
    (
        "MUT-01-OrdemCamadasInvertida",
        f"{wt_dir}/src/app/ora_io.cpp",
        "for (int i = static_cast<int>(stack.layerCount()) - 1; i >= 0; --i)",
        "for (int i = 0; i < static_cast<int>(stack.layerCount()); ++i)"
    ),
    (
        "MUT-02-MimetypeComprimido",
        f"{wt_dir}/src/app/ora_io.cpp",
        "zip_set_file_compression(zip, mimeIdx, ZIP_CM_STORE, 0)",
        "zip_set_file_compression(zip, mimeIdx, ZIP_CM_DEFLATE, 0)"
    ),
    (
        "MUT-03-MimetypeNaoPrimeiro",
        f"{wt_dir}/src/app/ora_io.cpp",
        "const zip_int64_t mimeIdx = zip_file_add(zip, \"mimetype\", mimeSrc, ZIP_FL_OVERWRITE);",
        "zip_source_t* sDummy = zip_source_buffer(zip, \"dummy\", 5, 0); zip_file_add(zip, \"dummy.txt\", sDummy, ZIP_FL_OVERWRITE); const zip_int64_t mimeIdx = zip_file_add(zip, \"mimetype\", mimeSrc, ZIP_FL_OVERWRITE);"
    ),
    (
        "MUT-04-OpacidadeComVirgula",
        f"{wt_dir}/src/app/ora_io.cpp",
        "writer.writeAttribute(QStringLiteral(\"opacity\"), QLocale::c().toString(l.opacity(), 'f', 4));",
        "writer.writeAttribute(QStringLiteral(\"opacity\"), QString::number(l.opacity(), 'f', 4).replace('.', ','));"
    ),
    (
        "MUT-05-AlfaPreMultiplicado",
        f"{wt_dir}/src/app/ora_io.cpp",
        "QImage layerImg(c.rawData().data(), c.width(), c.height(), c.width() * 4, QImage::Format_RGBA8888);",
        "QImage layerImg(c.rawData().data(), c.width(), c.height(), c.width() * 4, QImage::Format_RGBA8888_Premultiplied);"
    ),
    (
        "MUT-06-VisibilidadeInvertida",
        f"{wt_dir}/src/app/ora_io.cpp",
        "writer.writeAttribute(QStringLiteral(\"visibility\"), l.isVisible() ? QStringLiteral(\"visible\") : QStringLiteral(\"hidden\"));",
        "writer.writeAttribute(QStringLiteral(\"visibility\"), (!l.isVisible()) ? QStringLiteral(\"visible\") : QStringLiteral(\"hidden\"));"
    ),
    (
        "MUT-07-OffsetIgnorado",
        f"{wt_dir}/src/app/ora_io.cpp",
        "pl.x = attrs.value(QStringLiteral("x")).toInt();",
        "pl.x = 0; pl.y = 0; const int dummyX = attrs.value(QStringLiteral("x")).toInt();"
    ),
    (
        "MUT-08-CompositeOpTrocado",
        f"{wt_dir}/src/app/ora_io.cpp",
        "case golden::BlendMode::Multiply: return QStringLiteral(\"svg:multiply\");",
        "case golden::BlendMode::Multiply: return QStringLiteral(\"svg:screen\");"
    ),
    (
        "MUT-09-NomeSemEscapeE",
        f"{wt_dir}/src/app/ora_io.cpp",
        "writer.writeAttribute(QStringLiteral(\"name\"), QString::fromStdString(l.name()));",
        "writer.writeAttribute(QStringLiteral(\"name\"), QString::fromStdString(l.name()).replace('&', 'X'));"
    ),
    (
        "MUT-10-LimiteCamadasIgnorado",
        f"{wt_dir}/src/app/ora_io.cpp",
        "if (parsedLayers.size() > golden::LayerStack::MAX_LAYERS_LIMIT) {",
        "if (false && parsedLayers.size() > golden::LayerStack::MAX_LAYERS_LIMIT) {"
    ),
    (
        "MUT-11-LimiteDescompressaoIgnorado",
        f"{wt_dir}/src/app/ora_io.cpp",
        "if (totalUncompressedSize > MaxUncompressedAllowed) {",
        "if (false && totalUncompressedSize > MaxUncompressedAllowed) {"
    ),
    (
        "MUT-12-EntradaPontoPontoAceite",
        f"{wt_dir}/src/app/ora_io.cpp",
        "if (nameStr.contains(QStringLiteral(\"..\")) || nameStr.startsWith('/') || nameStr.startsWith('\\\\')) {",
        "if (false) {"
    ),
    (
        "MUT-13-GravacaoSemRenomear",
        f"{wt_dir}/src/app/ora_io.cpp",
        "const QString tempPath = targetDir + QStringLiteral(\"/.tmp_ora_\") +",
        "const QString tempPath = filePath; const QString dummyTemp ="
    ),
    (
        "MUT-14-MergedimageCopiaPrimeiraCamada",
        f"{wt_dir}/src/app/ora_io.cpp",
        "const auto& comp = const_cast<golden::LayerStack&>(stack).composite();",
        "const auto& comp = stack.layer(0).canvas();"
    ),
    (
        "MUT-15-ThumbnailAcima256",
        f"{wt_dir}/src/app/ora_io.cpp",
        "QImage thumbImg = compImg.scaled(256, 256, Qt::KeepAspectRatio, Qt::SmoothTransformation);",
        "QImage thumbImg = compImg.scaled(512, 512, Qt::KeepAspectRatio, Qt::SmoothTransformation);"
    ),
    (
        "MUT-16-AbrirSemLimparHistorico",
        f"{wt_dir}/src/app/canvas_item.cpp",
        "m_undoStack.clear();",
        "// m_undoStack.clear();"
    ),
    (
        "MUT-17-AvisoAchatamentoPngIgnorado",
        f"{wt_dir}/src/app/qml/FileSaveModal.qml",
        "if (canvasItem.layerCount > 1 && !p.toLowerCase().endsWith(\".ora\")) {",
        "if (false) {"
    ),
    (
        "MUT-18-GuardarPngMudaFicheiroAtual",
        f"{wt_dir}/src/app/canvas_item.cpp",
        "if (m_layerStack.layerCount() <= 1) {",
        "if (true) {"
    ),
    (
        "MUT-19-FallbackMergedImageOmitido",
        f"{wt_dir}/src/app/ora_io.cpp",
        "if (mergedIdx >= 0) {",
        "if (false) {"
    ),
    (
        "MUT-20-ValidacaoFicheiroVazioOmitida",
        f"{wt_dir}/src/app/ora_io.cpp",
        "if (fi.size() == 0) {",
        "if (false) {"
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

print("\n--- RESUMO DE MUTACOES ---")
mortas = [r for r in results if r[1].startswith("MORTA")]
sobreviventes = [r for r in results if r[1] == "SOBREVIVEU"]
erros = [r for r in results if r[1] == "ERRO_TARGET"]
print(f"Total: {len(results)} | Mortas: {len(mortas)} | Sobreviventes: {len(sobreviventes)} | Erros: {len(erros)}")
