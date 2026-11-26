"""Confirma que nenhum asset do original foi versionado.

Os assets de referencia vivem em a pasta indicada em `P3D_GOLDEN` e `tests/golden/`
e um link simbólico para essa pasta. O git nao segue o link, o que e o
comportamento desejado, mas um link pode ser substituido por uma pasta real sem
aviso e o asset passa a ser versionavel sem que ninguem repare.

Este script verifica as tres coisas que interessam:

1. que `tests/golden` e um link simbólico e aponta para a pasta de referencia;
2. que nenhuma extensão de asset do original está na lista de ficheiros
   versionados, no repositório do projeto e no repositório de análise;
3. que a pasta de referencia não está dentro do repositório.

Uso: python3 tools/check_no_assets_committed.py [raiz]
"""

import os
import subprocess
import sys
from pathlib import Path

EXTENSOES = {".dxt", ".dds", ".paint", ".glb", ".gltf", ".3mf", ".fbx",
             ".obj", ".stl", ".ply", ".png", ".jpg", ".jpeg", ".mp4", ".ttf",
             ".xbf", ".pri", ".p7x", ".dll", ".exe", ".winmd"}
REFERENCIA = os.environ.get("P3D_GOLDEN", str(Path.home() / "golden"))
SUBMODULOS = (".", "analysis")


def versionados(raiz, submodulo):
    base = raiz / submodulo if submodulo != "." else raiz
    if not (base / ".git").exists():
        return None
    r = subprocess.run(["git", "-C", str(base), "ls-files"],
                       capture_output=True, text=True)
    if r.returncode != 0:
        return None
    return [l for l in r.stdout.splitlines() if l.strip()]


def main(raiz):
    raiz = Path(raiz).resolve()
    falhas = 0

    link = raiz / "tests" / "golden"
    if link.is_symlink():
        alvo = Path(link.readlink())
        print("tests/golden: link simbólico para %s" % alvo)
        if not alvo.exists():
            print("   FALHA: o alvo não existe")
            falhas += 1
    elif link.exists():
        print("tests/golden: é uma pasta real, não um link simbólico")
        print("   FALHA: substitua por link com ln -sfn")
        falhas += 1
    else:
        print("tests/golden: não existe")
        print("   FALHA: falta o link para a pasta de referência")

    ref = Path(REFERENCIA).expanduser().resolve()
    dentro = ref == raiz or ref in raiz.parents
    print("pasta de referência dentro do repositório: %s" % ("sim" if dentro else "não"))
    if dentro:
        falhas += 1

    licenca_icones_aberta = (raiz / "src/app/assets/LICENSE").is_file()

    total = 0
    for sub in SUBMODULOS:
        ficheiros = versionados(raiz, sub)
        if ficheiros is None:
            print("%s: sem repositório git, nada a verificar" % sub)
            continue
        excecoes_permitidas = {
            "src/app/assets/Phosphor.ttf",
            "src/app/assets/GoldenPaint.png",
            "tools/packaging/linux/io.github.golden_paint.GoldenPaint.png",
            *(f"tools/packaging/linux/icons/{s}x{s}/io.github.golden_paint.GoldenPaint.png"
              for s in (16, 24, 32, 48, 64, 128, 256))
        }
        maus = [
            f for f in ficheiros
            if Path(f).suffix.lower() in EXTENSOES
            and not (sub == "." and f in excecoes_permitidas and licenca_icones_aberta)
        ]
        total += len(maus)
        print("%s: %d ficheiros versionados, %d com extensão de asset"
              % (sub, len(ficheiros), len(maus)))
        for f in maus[:10]:
            print("   FALHA: %s" % f)
    if total:
        falhas += 1

    print("----")
    print("assets versionados: %d" % total)
    return 1 if falhas else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))