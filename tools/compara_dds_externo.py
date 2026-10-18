"""Conta os pixéis em que o descodificador do projecto e o ImageMagick diferem.

Porquê: o primeiro relatório do verifier affirmede que a tabela de cor do BC3
estava trocada, com `c0` e `c1` nos dois primeiros índices. A documentação
pública da Microsoft põe `color_0` e `color_1` nos índices 0 e 1 e as misturas
nos 2 e 3, o que é o que o código faz. Esta comparação é o arbítrio.

O ImageMagick é a fonte independente. O nosso sai de `descarrega`, compilado com
a biblioteca do projecto, que é o que o builder escreveu.

Uso: python3 tools/compara_dds_externo.py <binario-descarrega>
"""

import subprocess
import sys
import tempfile
from pathlib import Path

import os

GOLDEN = Path(os.environ.get("P3D_GOLDEN", Path.home() / "golden"))
STICKERS = sorted(GOLDEN.glob("Sticker_*.dxt"))


def magick(ficheiro, destino):
    """RGBA de 8 bits por canal, um byte por componente, alfa incluído.

    O `-alpha off` não pode ser usado: os stickers têm canal alfa e forcê-lo a
    255 faz 67,69% dos pixéis divergirem sem que haja nenhum defeito. Foi o que
    aconteceu na primeira medição, e é a razão de a comparação estar escrita
    com a opção explícita.
    """
    subprocess.run(["magick", str(ficheiro), "-alpha", "on", "-depth", "8",
                    "rgba:" + str(destino)], check=True,
                   stderr=subprocess.DEVNULL)
    return Path(destino).read_bytes()


def nosso(ficheiro, destino, descarrega):
    subprocess.run([str(descarrega), str(ficheiro), str(destino)], check=True)
    return Path(destino).read_bytes()


def compara(a, b):
    """Conta pixéis com algum canal diferente, e o maior desvio num canal."""
    n = min(len(a), len(b)) // 4
    diferentes = 0
    maximo = 0
    por_canal = [0, 0, 0, 0]
    for i in range(n):
        pa = a[i * 4:i * 4 + 4]
        pb = b[i * 4:i * 4 + 4]
        if pa == pb:
            continue
        diferentes += 1
        for c in range(4):
            d = abs(pa[c] - pb[c])
            if d:
                por_canal[c] += 1
                if d > maximo:
                    maximo = d
    return diferentes, n, maximo, por_canal


def main(descarrega):
    descarrega = Path(descarrega)
    if not descarrega.is_file():
        print("%s nao existe. Compila com:" % descarrega)
        print("  g++ -std=c++20 -O2 -I src -o descarrega tests/descarrega_pixeis.cpp src/core/dds/*.cpp")
        return 2
    stickers = STICKERS
    if len(sys.argv) > 2:
        stickers = [GOLDEN / n for n in sys.argv[2:]]
    if not stickers:
        print("nenhum sticker em %s" % GOLDEN)
        return 2

    print("descodificador do projecto: %s" % descarrega)
    print("descodificador externo: ImageMagick")
    print()
    print("%-24s %10s %10s %10s %6s" % ("ficheiro", "pixéis", "diferentes", "fracção", "desvio"))
    total_dif = 0
    total_px = 0
    with tempfile.TemporaryDirectory() as tmp:
        for s in stickers:
            a = nosso(s, Path(tmp) / "nosso.rgba", descarrega)
            b = magick(s, Path(tmp) / "magick.rgba")
            dif, n, maximo, canais = compara(a, b)
            total_dif += dif
            total_px += n
            print("%-24s %10d %10d %9.4f%% %6d"
                  % (s.name, n, dif, 100.0 * dif / n if n else 0, maximo))
    print("----")
    print("total de pixéis: %d, diferentes: %d, fracção %.4f%%"
          % (total_px, total_dif, 100.0 * total_dif / total_px if total_px else 0))
    return 0 if total_dif == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "/tmp/opencode/descarrega"))