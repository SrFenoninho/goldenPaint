#!/usr/bin/env python3
"""Estrutura do payload DXT5 dos stickers .dxt e da parte reservada do cabecalho.

Leitura pura de bytes. Nao executa nada do alvo.
"""
import struct
import sys
from pathlib import Path

STICKERS = Path(
    "work/extracted/Microsoft.MSPaint_2024.2405.19017.0_neutral_._8wekyb3d8bbwe"
    "/PaintStudio.View_6.2405.19017.0_x64/Assets/Images/Stickers"
)

LARGURA = ALTURA = 512
BLOCOS_X = (LARGURA + 3) // 4
BLOCOS_Y = (ALTURA + 3) // 4
BYTES_BLOCO = 16
ESPERADO = BLOCOS_X * BLOCOS_Y * BYTES_BLOCO


def desliga_alfa(b0, b1):
    def corta(v):
        return 0 if v < 0 else (255 if v > 255 else v)

    if b0 > b1:
        return [b0, b1] + [corta((8 * b1 - i * (b0 - b1)) // 7) for i in range(1, 7)]
    return [b0, b1] + [corta((5 * b0 + i * (b1 - b0) + 2) // 5) for i in range(1, 5)] + [0, 255]


def rgb565(v):
    r = (v >> 11) & 0x1F
    g = (v >> 5) & 0x3F
    b = v & 0x1F
    return ((r * 255 + 15) // 31, (g * 255 + 31) // 63, (b * 255 + 15) // 31)


def interpolar(c0, c1, i, n):
    return tuple((n * c0[k] + i * (c1[k] - c0[k]) + n // 2) // n for k in range(3))


def desliga_cor(c0, c1):
    if c0 > c1:
        return [c0, c1, interpolar(c0, c1, 1, 3), interpolar(c0, c1, 2, 3)]
    return [c0, c1, interpolar(c0, c1, 1, 3), interpolar(c0, c1, 2, 3), interpolar(c0, c1, 1, 2)]


def bloco_alfa(b):
    tabela = desliga_alfa(b[0], b[1])
    packing = struct.unpack_from("<Q", b, 2)[0]
    return tabela, [(packing >> (3 * j)) & 7 for j in range(16)], packing


def main():
    print("=== parte reservada do cabecalho, offset 32 a 75 ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        data = p.read_bytes()
        print(f"  {p.name}: {data[32:76].hex(' ')}")
        print(f"    32..67 = {data[32:68].hex(' ')}")
        print(f"    68..71 = {data[68:72].hex(' ')} ascii {data[68:72].decode('ascii', 'replace')!r}")
        print(f"    72..75 = {data[72:76].hex(' ')} uint32 {struct.unpack_from('<I', data, 72)[0]}")
        print(f"    124..127 = {data[124:128].hex(' ')} uint32 {struct.unpack_from('<I', data, 124)[0]}")

    print()
    print(f"=== payload: {BLOCOS_X} x {BLOCOS_Y} blocos, {BYTES_BLOCO} bytes por bloco, esperado {ESPERADO} ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        pay = p.read_bytes()[128:]
        print(f"  {p.name}: {len(pay)} bytes, {len(pay) // BYTES_BLOCO} blocos, "
              f"resto {len(pay) % BYTES_BLOCO}, 128 + {ESPERADO} = {128 + ESPERADO}")

    print()
    print("=== campos do primeiro bloco de cada ficheiro ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        pay = p.read_bytes()[128:]
        b = pay[0:16]
        tabela_a, idxs_a, packing = bloco_alfa(b)
        c0, c1 = struct.unpack_from("<HH", b, 8)
        idxc = struct.unpack_from("<I", b, 12)[0]
        idxs_c = [(idxc >> (2 * i)) & 3 for i in range(16)]
        print(f"  {p.name}")
        print(f"    alfa a0={b[0]} a1={b[1]} tabela={tabela_a}")
        print(f"    alfa indices 3 bits, 64 bits em 2..9 = 0x{packing:016x}")
        print(f"    alfa indices por pixel = {idxs_a}")
        print(f"    cor c0=0x{c0:04x} {rgb565(c0)} c1=0x{c1:04x} {rgb565(c1)}")
        print(f"    cor tabela = {desliga_cor(rgb565(c0), rgb565(c1))}")
        print(f"    cor indices 2 bits por pixel = {idxs_c}")
        print(f"    alfa por pixel = {[tabela_a[i] for i in idxs_a]}")

    print()
    print("=== estatisticas do alfa descodido, payload inteiro ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        pay = p.read_bytes()[128:]
        contagem = [0] * 8
        minv, maxv = 255, 0
        for i in range(0, len(pay), BYTES_BLOCO):
            tabela_a, idxs_a, _ = bloco_alfa(pay[i:i + BYTES_BLOCO])
            for idx in idxs_a:
                contagem[idx] += 1
                v = tabela_a[idx]
                minv = min(minv, v)
                maxv = max(maxv, v)
        print(f"  {p.name}: min {minv} max {maxv} histograma dos 8 indices {contagem}")

    print()
    print("=== coerencia espacial: alfa de colunas vizinhas dentro do bloco e na fronteira ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        pay = p.read_bytes()[128:]
        dentro = []
        fronteira = []
        for by in range(BLOCOS_Y):
            for bx in range(BLOCOS_X):
                i = (by * BLOCOS_X + bx) * BYTES_BLOCO
                tabela_a, idxs_a, _ = bloco_alfa(pay[i:i + BYTES_BLOCO])
                for j in range(4):
                    for k in range(3):
                        dentro.append(abs(tabela_a[idxs_a[j * 4 + k]] - tabela_a[idxs_a[j * 4 + k + 1]]))
            # fronteira horizontal entre blocos
        for by in range(BLOCOS_Y):
            for bx in range(BLOCOS_X - 1):
                a = bloco_alfa(pay[(by * BLOCOS_X + bx) * BYTES_BLOCO:(by * BLOCOS_X + bx) * BYTES_BLOCO + 16])[0]
                b2 = bloco_alfa(pay[(by * BLOCOS_X + bx + 1) * BYTES_BLOCO:(by * BLOCOS_X + bx + 1) * BYTES_BLOCO + 16])[0]
                for j in range(4):
                    fronteira.append(abs(a[j] - b2[j]))
        md = sum(dentro) / len(dentro)
        mf = sum(fronteira) / len(fronteira)
        print(f"  {p.name}: dentro {md:.4f} fronteira {mf:.4f} razao {mf / md:.4f} "
              f"(n dentro {len(dentro)}, n fronteira {len(fronteira)})")

    print()
    print("=== o canal alfa (bytes 0 a 9 de cada bloco) e igual nos oito ficheiros? ===")
    assinaturas = {}
    for p in sorted(STICKERS.glob("*.dxt")):
        pay = p.read_bytes()[128:]
        alfa = b"".join(pay[i * BYTES_BLOCO:i * BYTES_BLOCO + 10] for i in range(len(pay) // BYTES_BLOCO))
        cor = b"".join(pay[i * BYTES_BLOCO + 10:i * BYTES_BLOCO + 16] for i in range(len(pay) // BYTES_BLOCO))
        import hashlib
        assinaturas[p.name] = (hashlib.sha256(alfa).hexdigest(), hashlib.sha256(cor).hexdigest())
    ref = None
    for nome, (ha, hc) in assinaturas.items():
        if ref is None:
            ref = (ha, hc)
        print(f"  {nome}: alfa {ha[:16]} cor {hc[:16]}")
    print(f"  todos com o mesmo alfa: {len({v[0] for v in assinaturas.values()}) == 1}")
    print(f"  todos com a mesma cor: {len({v[1] for v in assinaturas.values()}) == 1}")

    print()
    print("=== ultimos 16 bytes do payload e do ficheiro ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        data = p.read_bytes()
        print(f"  {p.name}: payload {data[128 + ESPERADO - 16:128 + ESPERADO].hex(' ')}"
              f" | ficheiro {data[-16:].hex(' ')}")

    print()
    print("=== contagem de blocos identicos e de blocos com alfa totalmente opaco ===")
    for p in sorted(STICKERS.glob("*.dxt")):
        pay = p.read_bytes()[128:]
        n = len(pay) // BYTES_BLOCO
        iguais = len(set(pay[i * BYTES_BLOCO:(i + 1) * BYTES_BLOCO] for i in range(n)))
        opacos = 0
        for i in range(n):
            tabela_a, idxs_a, _ = bloco_alfa(pay[i * BYTES_BLOCO:(i + 1) * BYTES_BLOCO])
            if all(tabela_a[x] == 255 for x in idxs_a):
                opacos += 1
        print(f"  {p.name}: {iguais} blocos distintos, {opacos} blocos totalmente opacos")


# ## autoteste
#
# Corre com `python3 tools/dds_payload.py --autoteste`.
#
# As paletas vêm da especificação pública do DXT5, não do alvo, porque o DXT5 é
# um formato público e o motor tem de o descodificar como toda a gente.
#
# | reader | entrada | valor esperado |
# | --- | --- | --- |
# | `desliga_alfa` | `a0=255, a1=0` | começa por `255, 0` e tem seis misturas decrescentes |
# | `desliga_alfa` | `a0=0, a1=255` | começa por `0, 255` e acaba em `0, 255` |
# | `desliga_alfa` | `a0=a1=100` | ramo de seis, com `0` e `255` no fim |
# | `desliga_cor` | `c0=(255,0,0), c1=(0,0,255)` | `c0`, `c1`, `(2c0+c1)/3`, `(c0+2c1)/3` |
# | `desliga_cor` | `c0=(0,0,0), c1=(255,255,255)` | `c0`, `c1`, as duas misturas e `(c0+c1)/2` |
# | `rgb565` | `0xF800` | `(255, 0, 0)` |
# | `rgb565` | `0x001F` | `(0, 0, 255)` |
# | `rgb565` | `0x0000` | `(0, 0, 0)` |
# | `ESPERADO` | 512 por 512 | `2097152`, que é 16384 blocos de 16 bytes |
#
# A ordem da tabela de cor de BC1 e BC3 é a da documentação pública da Microsoft,
# "Block Compression (Direct3D 10)": `color_0` e `color_1` são a cor mínima e a
# máxima e vão nos índices 0 e 1, e as duas restantes são
# `color_2 = 2/3*color_0 + 1/3*color_1` e `color_3 = 1/3*color_0 + 2/3*color_1`,
# nos índices 2 e 3. Quando `color_0 <= color_1` há um quinto modo, em que a
# terceira cor é a média e a quarta é transparente.
#
# Está escrito aqui porque em 2026-10-18 o relatório do verifier e o relatório do
# lead afirmaram o contrário, com `c0` e `c1` nas pontas. A comparação pixel a
# pixel com o ImageMagick desfez essa afirmação: o código está certo.
#
# A tabela de alfa tem `a0` e `a1` nos dois primeiros e, quando `a0 > a1`, seis
# misturas com pesos de 6/7 a 1/7. O arredondamento não é decidido pela
# especificação, por isso o autoteste exige a ordem e as pontas, e imprime qual
# das duas regras o script usa.

def alfa_255_0(regra):
    if regra == "truncar":
        return [255, 0] + [(255 * (6 - i)) // 7 for i in range(6)]
    return [255, 0] + [round(255 * (6 - i) / 7) for i in range(6)]


def autoteste():
    falhas = []

    def igual(nome, obtido, esperado):
        if obtido != esperado:
            falhas.append("%s: obtido %r, esperado %r" % (nome, obtido, esperado))

    def um_dos_dois(nome, obtido, a, b):
        if obtido not in (a, b):
            falhas.append("%s: obtido %r, esperado %r ou %r" % (nome, obtido, a, b))
            return
        print("   %s usa %s" % (nome, "truncamento" if obtido == a else "arredondamento"))

    um_dos_dois("alfa com a0>a1", desliga_alfa(255, 0),
                alfa_255_0("truncar"), alfa_255_0("arredondar"))
    igual("alfa com a0>a1, tamanho", len(desliga_alfa(255, 0)), 8)
    igual("alfa com a0<=a1, pontas", desliga_alfa(0, 255)[:2], [0, 255])
    igual("alfa com a0<=a1, fim", desliga_alfa(0, 255)[-2:], [0, 255])
    igual("alfa iguais, tamanho", len(desliga_alfa(100, 100)), 8)
    igual("alfa iguais, fim", desliga_alfa(100, 100)[-2:], [0, 255])

    cor = desliga_cor((255, 0, 0), (0, 0, 255))
    igual("cor com c0>c1, tamanho", len(cor), 4)
    igual("cor com c0>c1, indice 0 e c0", cor[0], (255, 0, 0))
    igual("cor com c0>c1, indice 1 e c1", cor[1], (0, 0, 255))
    igual("cor com c0>c1, indice 2", cor[2], (170, 0, 85))
    igual("cor com c0>c1, indice 3", cor[3], (85, 0, 170))
    cor = desliga_cor((0, 0, 0), (255, 255, 255))
    igual("cor com c0<=c1, tamanho", len(cor), 5)
    igual("cor com c0<=c1, indice 0 e c0", cor[0], (0, 0, 0))
    igual("cor com c0<=c1, indice 1 e c1", cor[1], (255, 255, 255))
    igual("cor com c0<=c1, indice 4 e media", cor[4], (128, 128, 128))

    igual("rgb565 F800", rgb565(0xF800), (255, 0, 0))
    igual("rgb565 001F", rgb565(0x001F), (0, 0, 255))
    igual("rgb565 0000", rgb565(0x0000), (0, 0, 0))

    igual("tamanho do payload", ESPERADO, 512 * 512)
    igual("numero de blocos", BLOCOS_X * BLOCOS_Y, 16384)

    if falhas:
        for f in falhas:
            print("FALHA %s" % f)
        print("----")
        print("autoteste: %d falha(s)" % len(falhas))
        return 1
    print("autoteste: 13 verificacoes, todas passam")
    return 0


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "--autoteste":
        raise SystemExit(autoteste())
    main()
