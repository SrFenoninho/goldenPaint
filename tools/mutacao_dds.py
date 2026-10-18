"""Muta o descodificador e mede quantas mutações a suite apanha.

Porquê: o primeiro relatório do verifier apanhou um defeito que os 42 testes
não viam, porque o teste fixava o mesmo valor errado que o código. Um critério
que compara o código com ele próprio não tem dentes. O critério 13 passou a ser
ancorado no ImageMagick, e isto mede se os dentes chegam.

Uma mutação sobrevive quando a suite continua a passar. Sobreviver não é
necessariamente um defeito, mas é uma zona onde os testes não olham.

Uso: python3 tools/mutacao_dds.py [--manter]
"""

import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import os

CLONE = Path(os.environ.get("P3D_BUILDER_CLONE",
                         Path(__file__).resolve().parents[2] / "p3d-builder-clone"))
BLOCO = CLONE / "src/core/dds/dds_block.cpp"

# (nome, procurar, substituir)
MUTACOES = [
    ("cor: tabela com c0 e c1 trocados",
     "return {first, second, blend(first, second, 2), blend(first, second, 1)};",
     "return {second, first, blend(first, second, 2), blend(first, second, 1)};"),
    ("cor: misturas com os pesos trocados",
     "return {first, second, blend(first, second, 2), blend(first, second, 1)};",
     "return {first, second, blend(first, second, 1), blend(first, second, 2)};"),
    ("cor: peso do segundo misto errado",
     "mixed[channel] = static_cast<Byte>((firstWeight * first[channel] + (3 - firstWeight) * second[channel]) / 3);",
     "mixed[channel] = static_cast<Byte>((firstWeight * first[channel] + (2 - firstWeight) * second[channel]) / 3);"),
    ("cor: divisor 3 em 4",
     "mixed[channel] = static_cast<Byte>((firstWeight * first[channel] + (3 - firstWeight) * second[channel]) / 3);",
     "mixed[channel] = static_cast<Byte>((firstWeight * first[channel] + (3 - firstWeight) * second[channel]) / 4);"),
    ("cor: expansao de cinco bits sem o arredondamento",
     "return Pixel{expandFiveBits(static_cast<std::uint32_t>(value >> 11) & 0x1f),",
     "return Pixel{static_cast<Byte>(((value >> 11) & 0x1f) * 8),"),
    ("cor: expansao de seis bits errada",
     "expandSixBits(static_cast<std::uint32_t>(value >> 5) & 0x3f)",
     "static_cast<Byte>((((value >> 5) & 0x3f) * 4))"),
    ("cor: canal verde trocado com o vermelho",
     "return Pixel{expandFiveBits(static_cast<std::uint32_t>(value >> 11) & 0x1f),\n                 expandSixBits(static_cast<std::uint32_t>(value >> 5) & 0x3f),\n                 expandFiveBits(static_cast<std::uint32_t>(value) & 0x1f), 255};",
     "return Pixel{expandSixBits(static_cast<std::uint32_t>(value >> 5) & 0x3f),\n                 expandFiveBits(static_cast<std::uint32_t>(value >> 11) & 0x1f),\n                 expandFiveBits(static_cast<std::uint32_t>(value) & 0x1f), 255};"),
    ("cor: alfa do pixei sempre opaco",
     "pixels[i] = Pixel{colour[0], colour[1], colour[2], alpha};",
     "pixels[i] = Pixel{colour[0], colour[1], colour[2], static_cast<Byte>(255)};"),
    ("cor: alfa lido do indice mais significativo",
     "const Byte alpha = alphas[(alphaIndices >> (3 * i)) & 0x7];",
     "const Byte alpha = alphas[(alphaIndices >> (3 * (15 - i))) & 0x7];"),
    ("cor: indice de cor lido do bit mais significativo",
     "const Pixel& colour = colours[(block.colourIndices >> (2 * i)) & 0x3];",
     "const Pixel& colour = colours[(block.colourIndices >> (2 * (15 - i))) & 0x3];"),
    ("cor: os dois valores de cor lidos trocados",
     "const Pixel first = unpackColour(block.colour[0]);\n    const Pixel second = unpackColour(block.colour[1]);",
     "const Pixel first = unpackColour(block.colour[1]);\n    const Pixel second = unpackColour(block.colour[0]);"),
    ("cor: alfa trocado com o canal azul",
     "pixels[i] = Pixel{colour[0], colour[1], colour[2], alpha};",
     "pixels[i] = Pixel{colour[0], colour[1], alpha, colour[2]};"),
]


def compila_e_corre(raiz):
    subprocess.run(["cmake", "-S", str(raiz), "-B", str(raiz / "bm")],
                   check=True, capture_output=True)
    subprocess.run(["cmake", "--build", str(raiz / "bm"), "-j"],
                   check=True, capture_output=True)
    r = subprocess.run([str(raiz / "bm/tests/p3d_dds_tests")],
                       capture_output=True, text=True)
    return r.returncode, r.stdout


def main():
    manter = "--manter" in sys.argv
    original = BLOCO.read_text(encoding="utf-8")
    if "blend(first, second, 2), blend(first, second, 1)" not in original:
        print("o codigo do clone nao tem a tabela de cor esperada, sem mutar")
        return 2
    if not (CLONE / "tests/golden").exists():
        (CLONE / "tests/golden").symlink_to(Path(os.environ.get("P3D_GOLDEN",
                                                             Path.home() / "golden")))

    print("base:")
    rc, saida = compila_e_corre(CLONE)
    print("   codigo de saida %d, %s" % (rc, "passa" if rc == 0 else "FALHA"))
    if rc != 0:
        print("a base nao passa, nao se mede mutacao")
        return 2

    print()
    print("%-46s %-10s %s" % ("mutação", "suite", "mortas"))
    sobrevivas = []
    mortas = 0
    backup = BLOCO.read_text(encoding="utf-8")
    try:
        for nome, procura, substitui in MUTACOES:
            if procura not in original:
                print("%-46s %-10s" % (nome, "n/a"))
                continue
            t = original.replace(procura, substitui)
            BLOCO.write_text(t, encoding="utf-8")
            try:
                rc, saida = compila_e_corre(CLONE)
            except subprocess.CalledProcessError:
                rc, saida = 1, "nao compila"
            if rc != 0:
                mortas += 1
                estado = "morta"
            else:
                n = sum(1 for l in saida.splitlines() if l.startswith("ok "))
                sobrevivas.append((nome, n))
                estado = "SOBREVIVEU"
            print("%-46s %-10s" % (nome, estado))
    finally:
        BLOCO.write_text(backup, encoding="utf-8")
        subprocess.run(["rm", "-rf", str(CLONE / "bm")], check=False)

    print("----")
    print("mutações aplicadas: %d, mortas: %d, sobrevividas: %d"
          % (len(MUTACOES), mortas, len(sobrevivas)))
    for nome, n in sobrevivas:
        print("   SOBREVIVEU %-44s %d testes ok" % (nome, n))
    if not manter:
        print("o ficheiro do clone foi reposto")
    return 1 if sobrevivas else 0


if __name__ == "__main__":
    sys.exit(main())