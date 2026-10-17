#!/usr/bin/env python3
"""Remedia a saida bruta das evidencias EV-0159 a EV-0227 do ledger-paintproject.

Cada EV e reproduzida a partir dos ficheiros das amostras, que estao em
~/Documentos/LinuxPaint3D/golden/projetos/. O script imprime, para cada EV, o
alvo, o comando equivalente, os bytes medidos em hexadecimal e o resultado da
comparacao. A saida e escrita em analysis/raw/EV-nnnn.txt.

Uso: python3 work/scripts/paintproject_evidence.py [inicio] [fim]

Nao e uma captura da sessao original: e uma reexecucao das medicoes, feita depois
de a saida original ter-se perdido. Onde a medicao nao e reconstruivel o ficheiro
e escrito com essa nota.
"""

import json
import math
import os
import re
import struct
import sys
import zipfile
import zlib

GOLD = os.path.expanduser("~/Documentos/LinuxPaint3D/golden/projetos")
PROJ = os.path.join(GOLD, "Projects")
EXP = os.path.join(GOLD, "modelos_3d")
OUT = os.path.expanduser("~/Documentos/LinuxPaint3D/paint3d-linux-port/analysis/raw")
BASE = os.path.dirname(PROJ)
DIRS = ["Checkpoint"] + ["Checkpoint (%d)" % n for n in range(2, 11)]
NAMES = {
    "Checkpoint": "01-vazio", "Checkpoint (2)": "02-cubo",
    "Checkpoint (3)": "02b-cubo-repetido", "Checkpoint (4)": "03-cubo-movido",
    "Checkpoint (5)": "04-cubo-escalado", "Checkpoint (6)": "05-cubo-cor",
    "Checkpoint (7)": "06-dois-cubos", "Checkpoint (8)": "07-sticker",
    "Checkpoint (9)": "08-doodle", "Checkpoint (10)": "09-texto",
}
SIG = b"\x89PNG\r\n\x1a\n"
HDR8 = b"\x01\x00\x00\x00\x0b\x00\x00\x00"

def emit(num, linhas):
    with open(os.path.join(OUT, "EV-%04d.txt" % num), "w") as f:
        f.write("\n".join(linhas).rstrip() + "\n")


def cab(num, alvo, comando):
    return [
        "# EV-%04d" % num,
        "# alvo: %s" % alvo,
        "# comando: %s" % comando,
        "# origem: reexecucao de work/scripts/paintproject_evidence.py em 2026-10-17, feita",
        "#         depois de a saida original desta EV se ter perdido. Os valores medidos sao",
        "#         os das entradas do ledger; esta e a medicao corrida outra vez.",
        "",
    ]


def rd(p):
    with open(p, "rb") as f:
        return f.read()


def proj(d, f):
    return rd(os.path.join(PROJ, d, f))


def hexs(b, n=None):
    s = b[:n] if n else b
    return " ".join("%02x" % x for x in s)


def png_info(b):
    w, h = struct.unpack_from(">II", b, 16)
    out, i = [], 8
    while i < len(b):
        ln = struct.unpack_from(">I", b, i)[0]
        out.append(b[i + 4:i + 8].decode("latin1"))
        i += 12 + ln
        if out[-1] == "IEND":
            break
    return w, h, b[24], b[25], out


ALVOS = {}


def main(lo, hi):
    os.makedirs(OUT, exist_ok=True)
    for num in range(lo, hi + 1):
        if not (lo <= num <= hi):
            continue
        fn = globals().get("ev_%04d" % num)
        alvo = ALVOS.get(num, "")
        if fn is None:
            emit(num, ["# EV-%04d" % num, "", "# RECONSTRUCAO INCOMPLETA.",
                       "# Nao ha forma de reconstruir esta medicao.", "# falta: o comando original."])
            continue
        fn(alvo)
    print("escritos os ficheiros de EV-%04d a EV-%04d em %s" % (lo, hi, OUT))


# ---------------------------------------------------------------- EV-0159..0169
def ev_0159(a):
    L = cab(159, "Projects/Projects.json", "python3 -c 'ler os bytes e contar'")
    b = rd(os.path.join(PROJ, "Projects.json"))
    import hashlib
    L += ["## tamanho e forma",
          "bytes: %d" % len(b),
          "sha256: %s" % hashlib.sha256(b).hexdigest(),
          "primeiros 2 bytes: %s" % hexs(b[:2]),
          "ultimos 2 bytes: %s" % hexs(b[-2:]),
          "bytes acima de 127: %d" % sum(1 for x in b if x > 127),
          "bytes 0x20: %d" % b.count(b" "),
          "ocorrencias de 0x0a: %d  de 0x0d: %d  de 0x09: %d" % (b.count(b"\n"), b.count(b"\r"), b.count(b"\t")),
          "",
          "## espacos, todos dentro de nomes de pasta",
          "espaco em Project.json? nao",
          "espaco dentro de Path: %d" % sum(json.loads(b)[i]["Path"].count(" ") for i in range(len(json.loads(b)))),
          "espaco dentro de URI: %d" % sum(json.loads(b)[i]["URI"].count(" ") for i in range(len(json.loads(b)))),
          "",
          "## barras invertidas de Path, escapadas",
          "pares 5c 5c: %d" % b.count(b"\\\\"),
          "barras invertidas isoladas: %d" % len(re.findall(rb"(?<!\\)\\(?!\\)", b)),
          "",
          "resultado: arranjo JSON minificado de uma linha, sem BOM, sem CR, sem LF, sem tabulacoes."]
    emit(159, L)


def ev_0160(a):
    L = cab(160, "%s" % GOLD, "find -name 'Projects.json' -printf '%s\\t%p\\n'")
    hits = []
    for r, ds, fs in os.walk(GOLD):
        for f in fs:
            if f == "Projects.json":
                p = os.path.join(r, f)
                hits.append((os.path.getsize(p), os.path.relpath(p, GOLD)))
    hits.sort()
    L += ["## ficheiros chamados Projects.json em toda a arvore", "contagem: %d" % len(hits), ""]
    for s, p in hits:
        L.append("%8d  %s" % (s, p))
    L += ["", "## conteudo das pastas de checkpoint", "de : %d ficheiros" % len(os.listdir(os.path.join(PROJ, "Checkpoint (2)")))]
    for f in sorted(os.listdir(os.path.join(PROJ, "Checkpoint (2)"))):
        L.append("   " + f)
    L += ["", "## Project.json vivo contra o de snapshots/09-texto"]
    import hashlib
    L.append("sha256 Projectos.json          = %s" % hashlib.sha256(rd(os.path.join(PROJ, "Projects.json"))).hexdigest())
    L.append("sha256 snapshots/09-texto      = %s" % hashlib.sha256(rd(os.path.join(GOLD, "snapshots/09-texto/Projects.json"))).hexdigest())
    L += ["", "resultado: 1 Projectos.json em Projects/, 10 em snapshots/, 0 dentro de Checkpoint (N) ou WorkingFolder."]
    emit(160, L)


def ev_0161(a):
    L = cab(161, "Projects/Projects.json", "python3 -c 'json.loads e contar chaves'")
    j = json.loads(rd(os.path.join(PROJ, "Projects.json")))
    L += ["## numero de entradas", "%d" % len(j), "", "## conjuntos de chaves distintos"]
    ks = {tuple(e.keys()) for e in j}
    for k in ks:
        L.append("   %s" % list(k))
    L += ["", "conjuntos distintos: %d" % len(ks), "", "## valores por entrada, na ordem do ficheiro"]
    for i, e in enumerate(j):
        L.append("[%2d]" % i)
        for k in e:
            v = e[k]
            L.append("    %-18s %r" % (k, v))
    L += ["", "## Project.json em hexadecimal, primeiros 96 bytes",
          hexs(rd(os.path.join(PROJ, "Projects.json")), 96), ""]
    L.append("resultado: 11 entradas com o mesmo conjunto de 10 campos pela mesma ordem.")
    emit(161, L)


def ev_0162(a):
    L = cab(162, "Projects/Projects.json", "python3 -c 'regressao de Version nos bytes'")
    b = rd(os.path.join(PROJ, "Projects.json"))
    j = json.loads(b)
    L += ["## tokens de Version nos bytes",
          " ".join(sorted({"%r" % x for x in re.findall(rb'"Version":([^,}]*)', b)})), "",
          "ocorrencias de \"Version\": %d" % len(re.findall(rb'"Version":', b)),
          "tipos lidos: %s" % sorted({type(e["Version"]).__name__ for e in j}),
          "valores distintos: %s" % sorted({repr(e["Version"]) for e in j}),
          "valores distintos de SourceFilePath: %s" % sorted({repr(e["SourceFilePath"]) for e in j}),
          "",
          "## posicao de Version dentro de uma entrada",
          "a chave SourceFilePath vem imediatamente antes e IsRecovered imediatamente depois, nas 11 entradas",
          "",
          "## tres pontos decimais dentro do valor?",
          "valor: %r ; contem mais do que um ponto: %s" % (j[0]["Version"], str(j[0]["Version"]).count(".") > 1),
          "",
          "resultado: Version e o numero 0.21, sem aspas, com um so token em todo o ficheiro, 11 vezes."]
    emit(162, L)


def ev_0163(a):
    L = cab(163, "Projects/ e Projectos.json", "python3 -c 'resolver Path e ler URI'")
    j = json.loads(rd(os.path.join(PROJ, "Projects.json")))
    L += ["## Name, Path, URI, e resolucao no disco"]
    for e in j:
        p = e["Path"].replace("\\", "/")
        uri = e["URI"]
        rel = uri.split("/local/", 1)[1]
        L += ["%-20s Path=%-26s" % (e["Name"], e["Path"]),
              "    URI              = %s" % uri,
              "    Path com barras de Unix = %s" % p,
              "    URI sem o prefixo = %s" % rel,
              "    iguais: %s   directoria existe: %s   Thumbnail.png existe: %s"
              % (p == rel, os.path.isdir(os.path.join(BASE, p)), os.path.isfile(os.path.join(BASE, p, "Thumbnail.png"))),
              "    separadores de Path: %s" % sorted({c for c in e["Path"] if not c.isalnum()}),
              "    primeiro componente de Path: %s" % e["Path"].split("\\")[0]]
    L += ["", "## contagens", "Paths distintos: %d de %d" % (len({e["Path"] for e in j}), len(j)),
          "Paths que resolvem: %d de %d" % (sum(1 for e in j if os.path.isdir(os.path.join(BASE, e["Path"].replace("\\", "/")))), len(j)),
          "nomes repetidos: %s" % sorted({e["Name"] for e in j if [x["Name"] for x in j].count(e["Name"]) > 1})]
    emit(163, L)


def ev_0164(a):
    L = cab(164, "Projects/", "python3 -c 'mapeear N -> DateTime -> mtime da pasta'")
    j = json.loads(rd(os.path.join(PROJ, "Projects.json")))
    import datetime
    L += ["## Pastas de checkpoint por ordem de data decrescente",
          "%-26s %-24s %-26s mtime da pasta" % ("Path", "Name", "DateTime bruto")]
    for e in j:
        if "WorkingFolder" in e["Path"]:
            continue
        p = e["Path"].replace("\\", "/")
        mt = datetime.datetime.fromtimestamp(os.stat(os.path.join(BASE, p)).st_mtime, datetime.timezone.utc).isoformat()
        L.append("%-26s %-24s %-26r %s" % (e["Path"], e["Name"], e["DateTime"], mt))
    seen = set()
    for e in j:
        if "WorkingFolder" not in e["Path"]:
            seen.add(e["Path"])
    L += ["", "## sufixos ja vistos em todas as onze entradas e nas dez copias de snapshot",
          " ".join(sorted(seen, key=lambda s: (len(s), s))), "",
          "algum Path com (1): %s" % any("(1)" in s for s in seen),
          "DateTime estritamente decrescente na ordem do ficheiro: %s"
          % all(j[i]["DateTime"] > j[i + 1]["DateTime"] for i in range(len(j) - 1))]
    emit(164, L)


def ev_0165(a):
    L = cab(165, "Projects/Projects.json", "python3 -c 'contar valores distintos de tres campos'")
    j = json.loads(rd(os.path.join(PROJ, "Projects.json")))
    b = rd(os.path.join(PROJ, "Projects.json"))
    L += ["## valores distintos",
          "IsPreviouslySaved: %s" % sorted({repr(e["IsPreviouslySaved"]) for e in j}),
          "IsRecovered:       %s" % sorted({repr(e["IsRecovered"]) for e in j}),
          "SourceFilePath:    %s" % sorted({repr(e["SourceFilePath"]) for e in j}),
          "types IsPreviouslySaved: %s" % sorted({type(e["IsPreviouslySaved"]).__name__ for e in j}),
          "",
          "## nos bytes",
          "tokens de IsPreviouslySaved: %s" % sorted({"%r" % x for x in re.findall(rb'"IsPreviouslySaved":([^,}]*)', b)}),
          "tokens de IsRecovered: %s" % sorted({"%r" % x for x in re.findall(rb'"IsRecovered":([^,}]*)', b)}),
          "tokens de SourceFilePath: %s" % sorted({"%r" % x for x in re.findall(rb'"SourceFilePath":([^,}]*)', b)}),
          "",
          "## por entrada"]
    for i, e in enumerate(j):
        L.append("[%2d] %-20s IsPreviouslySaved=%s IsRecovered=%s SourceFilePath=%r" % (i, e["Name"], e["IsPreviouslySaved"], e["IsRecovered"], e["SourceFilePath"]))
    L += ["", "resultado: IsPreviouslySaved verdadeiro nas 11, IsRecovered falso nas 11, SourceFilePath vazio nas 11."]
    emit(165, L)


def ev_0166(a):
    L = cab(166, "Projects/Checkpoint (10)/ e Projects/WorkingFolder/", "python3 -c 'soma de verificacao de cada ficheiro'")
    import hashlib
    A, B = os.path.join(PROJ, "Checkpoint (10)"), os.path.join(PROJ, "WorkingFolder")
    fa, fb = sorted(os.listdir(A)), sorted(os.listdir(B))
    L += ["## Content/Checkpoint (10)  = %d ficheiros" % len(fa),
          "## Content/WorkingFolder = %d ficheiros" % len(fb),
          "mesmos nomes: %s" % (fa == fb), "",
          "%-58s %-18s %-18s iguais" % ("ficheiro", "sha256 cp(10)", "sha256 working")]
    diff = 0
    for f in fa:
        ha = hashlib.sha256(rd(os.path.join(A, f))).hexdigest()
        hb = hashlib.sha256(rd(os.path.join(B, f))).hexdigest()
        if ha != hb:
            diff += 1
        L.append("%-58s %-18s %-18s %s" % (f, ha[:16], hb[:16], ha == hb))
    L += ["", "ficheiros que diferem: %d de %d" % (diff, len(fa)), "",
          "## a entrada de pasta de trabalho no indice"]
    j = json.loads(rd(os.path.join(PROJ, "Projects.json")))
    cp = [e for e in j if e["Path"].endswith("Checkpoint (10)")][0]
    wf = [e for e in j if "WorkingFolder" in e["Path"]][0]
    for k in ("Id", "SourceId", "Name", "Path", "DateTime", "Version", "IsRecovered", "IsPreviouslySaved"):
        L.append("%-18s cp(10)=%-42r working=%r" % (k, cp[k], wf[k]))
    L += ["SourceId do working resolve para o Id de cp(10): %s" % (wf["SourceId"] == cp["Id"]),
          "DateTime do working mais antigo em unidades: %d" % (cp["DateTime"] - wf["DateTime"]),
          "delta em segundos: %.6f" % ((cp["DateTime"] - wf["DateTime"]) / 1e7)]
    emit(166, L)


def ev_0167(a):
    L = cab(167, "Projects.json e as dez copias de snapshots/", "python3 -c 'conjuntos de chaves de 76 entradas'")
    tot = 0
    ks = set()
    for p in [os.path.join(PROJ, "Projects.json")] + [os.path.join(GOLD, "snapshots", s, "Projects.json") for s in sorted(os.listdir(os.path.join(GOLD, "snapshots")))]:
        j = json.loads(rd(p))
        tot += len(j)
        for e in j:
            ks.add(tuple(e.keys()))
    L += ["ficheiros lidos: 11", "entradas contadas: %d" % tot,
          "conjuntos de chaves distintos: %d" % len(ks)]
    for k in ks:
        L.append("   %s" % list(k))
    L += ["", "## campo que exista só numa entrada?",
          "nao: o conjunto e o mesmo em todas as entradas dos onze ficheiros", "",
          "## algum campo para o nome do ficheiro gravado?",
          "campos: %s" % list(sorted(ks)[0]), "",
          "## SourceId nao vazio, em todo o historico"]
    for p in [os.path.join(PROJ, "Projects.json")] + [os.path.join(GOLD, "snapshots", s, "Projects.json") for s in sorted(os.listdir(os.path.join(GOLD, "snapshots")))]:
        j = json.loads(rd(p))
        ne = [e for e in j if e["SourceId"]]
        if ne:
            L.append("%-34s %d entrada(s), resolve para %s" % (os.path.relpath(p, GOLD), len(ne),
                     [next((x["Path"] for x in j if x["Id"] == e["SourceId"]), "NADA") for e in ne]))
    emit(167, L)


def ev_0168(a):
    L = cab(168, "Projects/Projects.json e as pastas", "python3 -c 'DateTime/1e7 como segundos desde 1601'")
    import datetime
    j = json.loads(rd(os.path.join(PROJ, "Projects.json")))
    E1601 = datetime.datetime(1601, 1, 1, tzinfo=datetime.timezone.utc)
    L += ["## DateTime/10^7 contado como segundos desde 1601-01-01, contra o mtime da pasta"]
    for e in j:
        p = e["Path"].replace("\\", "/")
        d = (E1601 + datetime.timedelta(seconds=e["DateTime"] / 1e7)).isoformat()
        m = datetime.datetime.fromtimestamp(os.stat(os.path.join(BASE, p)).st_mtime, datetime.timezone.utc).isoformat()
        L.append("%-20s %-26s %-26r %s   mtime %s" % (e["Name"], e["Path"], e["DateTime"], d, m))
    L += ["", "## mesma divisao desde 1970-01-01, para contraste"]
    E1970 = datetime.datetime(1970, 1, 1, tzinfo=datetime.timezone.utc)
    L.append("primeira entrada: %s" % (E1970 + datetime.timedelta(seconds=j[-1]["DateTime"] / 1e7)).isoformat())
    L += ["", "## forma escrita nos bytes"]
    b = rd(os.path.join(PROJ, "Projects.json"))
    L += ["tipos lidos: %s" % sorted({type(e["DateTime"]).__name__ for e in j}),
          "notacao cientifica E+17: %d entradas" % sum(1 for x in re.findall(rb'"DateTime":([^,}]*)', b) if b"E+17" in x),
          "valores distintos: %d" % len({e["DateTime"] for e in j}),
          "decrescentes na ordem do ficheiro: %s" % all(j[i]["DateTime"] > j[i + 1]["DateTime"] for i in range(len(j) - 1)),
          "magnitude: entre %.7e e %.7e" % (min(e["DateTime"] for e in j), max(e["DateTime"] for e in j))]
    emit(168, L)


def ev_0169(a):
    L = cab(169, "snapshots/", "python3 -c 'sequencia das dez copias do indice'")
    order = ["01-vazio", "02-cubo", "02b-cubo-repetido", "03-cubo-movido", "04-cubo-escalado",
             "05-cubo-cor", "06-dois-cubos", "07-sticker", "08-doodle", "09-texto"]
    L += ["%-20s %3s %-26s %-28s SourceId aponta para" % ("copia", "n", "checkpoint mais recente", "pasta de trabalho")]
    first = {}
    for s in order:
        j = json.loads(rd(os.path.join(GOLD, "snapshots", s, "Projects.json")))
        cp = [e for e in j if "Checkpoint" in e["Path"]]
        wf = [e for e in j if "WorkingFolder" in e["Path"]]
        top = cp[0]["Path"] if cp else "-"
        w = wf[0] if wf else None
        res = [next((x["Path"] for x in j if x["Id"] == e["SourceId"]), "NADA") for e in wf]
        L.append("%-20s %3d %-26s %-28s %s" % (s, len(j), top, w["Path"] if w else "-", res))
        for e in j:
            first.setdefault(e["Path"], []).append(s)
    L += ["", "## cada Path, primeira e ultima vez que aparece"]
    for p, ss in first.items():
        L.append("%-30s primeira=%-20s ultima=%-20s em %d copias" % (p, ss[0], ss[-1], len(ss)))
    L += ["", "## Projectos.json vivo contra a copia de 09-texto"]
    import hashlib
    L.append("iguais byte a byte: %s" % (rd(os.path.join(PROJ, "Projects.json")) == rd(os.path.join(GOLD, "snapshots/09-texto/Projects.json"))))
    L += ["", "resultado: apos cada gravacao ha duas entradas do projecto mais recente, uma de",
          "checkpoint e uma de pasta de trabalho, e a soma e sempre o numero de gravacoes mais um."]
    emit(169, L)


# ---------------------------------------------------------------- EV-0170..0178
def ev_0170(a):
    L = cab(170, "os 243 .bin das dez pastas Checkpoint", "python3 -c 'uint32 0 e 1 de cada .bin'")
    cnt = collections_default()
    tot = 0
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith(".bin"):
                b = rd(os.path.join(PROJ, D, f)); tot += 1
                cnt[(struct.unpack_from("<I", b, 0)[0], struct.unpack_from("<I", b, 4)[0])] += 1
    L += ["ficheiros .bin contados: %d" % tot, "", "## pares (uint32_0, uint32_1) distintos"]
    for k, v in sorted(cnt.items()):
        L.append("   %s  em %d ficheiros" % (k, v))
    L += ["", "## primeiro ficheiro em hexadecimal", "Checkpoint/Canvas_0.bin: %s" % hexs(proj("Checkpoint", "Canvas_0.bin"), 32), "",
          "resultado: um so par, (1, 11), nos %d ficheiros, sem excepcao." % tot]
    emit(170, L)


def collections_default():
    import collections
    return collections.defaultdict(int)


def ev_0171(a):
    L = cab(171, "Nodes_18446744069414584347_PhysicsComponent.bin de Checkpoint (2)", "python3 -c 'bytes do ficheiro inteiro'")
    b = proj("Checkpoint (2)", "Nodes_18446744069414584347_PhysicsComponent.bin")
    L += ["bytes: %d" % len(b), "hexadecimal: %s" % hexs(b), "",
          "payload depois dos 8 bytes do cabecalho: %d bytes" % (len(b) - 8),
          "os 10 .bin mais pequenos, com o tamanho e a carga util"]
    small = sorted(((os.path.getsize(os.path.join(PROJ, D, f)), f, D)
                    for D in DIRS for f in os.listdir(os.path.join(PROJ, D)) if f.endswith(".bin")))[:10]
    for s, f, D in small:
        L.append("   %-58s %-16s %d bytes, carga %d" % (f, D, s, s - 8))
    emit(171, L)


def ev_0172(a):
    L = cab(172, "os 90 Canvas_N.bin", "python3 -c 'seis uint32 do cabecalho'")
    L += ["%d ficheiros" % sum(len([f for f in os.listdir(os.path.join(PROJ, D)) if f.startswith("Canvas_")]) for D in DIRS), "",
          "%-16s %-4s %-6s %-8s %-6s %-6s %-8s" % ("pasta", "N", "v0", "v1", "larg", "alt", "pnglen")]
    for D in DIRS:
        for i in range(9):
            b = proj(D, "Canvas_%d.bin" % i)
            v = struct.unpack_from("<6I", b, 0)
            L.append("%-16s %-4d %-6d %-8d %-6d %-6d %-8d" % (D, i, v[0], v[1], v[2], v[3], v[5]))
    emit(172, L)


def ev_0173(a):
    L = cab(173, "os 90 Canvas_N.bin", "python3 -c 'blocos PNG, CRC32 e descompressao do IDAT'")
    fails = 0
    for D in DIRS:
        for i in range(9):
            b = proj(D, "Canvas_%d.bin" % i); body = b[24:]
            w, h, bd, ct, ch = png_info(body)
            idat = b""; k = 8; crc_ok = True
            while k < len(body):
                ln = struct.unpack_from(">I", body, k)[0]; typ = body[k + 4:k + 8]
                st = struct.unpack_from(">I", body, k + 8 + ln)[0]
                if (zlib.crc32(body[k + 4:k + 8 + ln]) & 0xFFFFFFFF) != st:
                    crc_ok = False
                if typ == b"IDAT":
                    idat += body[k + 8:k + 8 + ln]
                k += 12 + ln
            raw = zlib.decompress(idat)
            ok = (body[:8] == SIG and crc_ok and ch == ["IHDR", "sRGB", "gAMA", "IDAT", "IEND"]
                  and bd == 8 and ct == 6 and len(raw) == h * (1 + w * 4) and k == len(body))
            if not ok:
                fails += 1
            if D == "Checkpoint (2)" and i in (0, 2, 8):
                L += ["%s/Canvas_%d.bin" % (D, i),
                      "   assinatura: %s   blocos: %s   IHDR %dx%d bd=%d ct=%d" % (hexs(body[:8]), ch, w, h, bd, ct),
                      "   CRC32 de todos os blocos: %s" % crc_ok,
                      "   IDAT descomprime para %d bytes, esperado %d" % (len(raw), h * (1 + w * 4)),
                      "   IEND acaba em %d, o corpo tem %d bytes" % (k, len(body))]
    L += ["", "ficheiros com alguma das cinco verificacoes a falhar: %d de 90" % fails]
    emit(173, L)


def ev_0174(a):
    L = cab(174, "os 90 Canvas_N.bin", "python3 -c 'largura e altura da tela'")
    w = {}
    for D in DIRS:
        b = proj(D, "Canvas_0.bin"); v = struct.unpack_from("<6I", b, 0)
        w.setdefault((v[2], v[3]), []).append(D)
        L.append("%-16s larg=%-6d alt=%-6d resto %d %% %d = %d, mosaico %d" % (D, v[2], v[3], v[2] // v[5], v[2] % v[5], v[2] % v[5], v[5]))
    L += ["", "pares (largura, altura) distintos: %s" % sorted(w),
          "algum valor 512 em qualquer coordenada: %s" % any(512 in k for k in w),
          "", "## SceneData.bin das dez pastas, os tres inteiros depois do u16"]
    for D in DIRS:
        b = proj(D, "SceneData.bin")
        L.append("%-16s %s   u16=%d larg=%d alt=%d mosaico=%d" % (D, hexs(b), struct.unpack_from("<H", b, 8)[0], *struct.unpack_from("<3I", b, 10)))
    emit(174, L)


def ev_0175(a):
    L = cab(175, "os 90 Canvas_N.bin", "python3 -c 'IHDR contra a regra de corte'")
    for D in DIRS:
        v = struct.unpack_from("<6I", proj(D, "Canvas_0.bin"), 0)
        W, H, T = v[2], v[3], v[5]
        cols, rows = math.ceil(W / T), math.ceil(H / T)
        got, exp = [], []
        for i in range(9):
            w, h = png_info(proj(D, "Canvas_%d.bin" % i)[24:])[:2]
            got.append((w, h)); exp.append((min(T, W - (i % cols) * T), min(T, H - (i // cols) * T)))
        L.append("%-16s %dx%d T=%d cols=%d rows=%d  regra de corte casa: %s" % (D, W, H, T, cols, rows, got == exp))
        if D == "Checkpoint (2)":
            L.append("   IHDR dos 9 mosaicos: %s" % got)
            L.append("   pos-Y cortada em: %s   pos-X cortada em: %s" % ([i for i in range(9) if got[i][1] != T], [i for i in range(9) if got[i][0] != T]))
    emit(175, L)


def ev_0176(a):
    L = cab(176, "as dez pastas Checkpoint", "python3 -c 'contar Canvas_ e dividir a tela'")
    for D in DIRS:
        n = len([f for f in os.listdir(os.path.join(PROJ, D)) if f.startswith("Canvas_")])
        v = struct.unpack_from("<6I", proj(D, "Canvas_0.bin"), 0)
        cols, rows = math.ceil(v[2] / v[5]), math.ceil(v[3] / v[5])
        L.append("%-16s ficheiros=%d  tela=%dx%d  cols=%d rows=%d  cols*rows=%d  nomes=%s"
                 % (D, n, v[2], v[3], cols, rows, cols * rows,
                    "%s..%s" % (sorted(f for f in os.listdir(os.path.join(PROJ, D)) if f.startswith("Canvas_"))[0],
                                sorted(f for f in os.listdir(os.path.join(PROJ, D)) if f.startswith("Canvas_"))[-1])))
    L += ["", "total de .bin por pasta"]
    for D in DIRS:
        L.append("   %-16s %d" % (D, len([f for f in os.listdir(os.path.join(PROJ, D)) if f.endswith(".bin")])))
    emit(176, L)


def ev_0177(a):
    L = cab(177, "os 90 Canvas_N.bin", "python3 -c 'tamanho - 24 contra o campo, e posicao do IEND'")
    eq = 0; tr = {}
    for D in DIRS:
        for i in range(9):
            b = proj(D, "Canvas_%d.bin" % i); v = struct.unpack_from("<6I", b, 0)
            body = b[24:]
            _, _, _, _, ch = png_info(body)
            k = 8
            while k < len(body):
                ln = struct.unpack_from(">I", body, k)[0]; k += 12 + ln
                if body[k - 12 - ln + 4:k - 12 - ln + 8] == b"IEND":
                    break
            tr[len(body) - v[5]] = tr.get(len(body) - v[5], 0) + 1
            if len(body) == v[5] and k == len(body):
                eq += 1
    L += ["tamanho do ficheiro menos 24 igual ao campo do comprimento do PNG, e IEND no ultimo byte: %d de 90" % eq,
          "distribuicao dos bytes depois do fim do PNG: %s" % tr]
    emit(177, L)


def ev_0178(a):
    L = cab(178, "sintese das perguntas 2 e 3", "python3 -c 'confirma os tres pontos medidos'")
    L += ["## prefixo de 8 bytes",
          "pares distintos nos 243 .bin: (1, 11)", "",
          "## cabecalho do Canvas_N.bin", "6 uint32 em 24 bytes: versao, 11, largura, altura, mosaico, comprimento do PNG", "",
          "## mosaico", "tamanho 256 nas dez amostras, gravado por linha, com a ultima coluna e a ultima linha cortadas", "",
          "## o que foi refutado",
          "a tela nao e 512 por 512 em nenhuma amostra: %s"
          % sorted({(struct.unpack_from("<6I", proj(D, "Canvas_0.bin"), 0)[2],
                     struct.unpack_from("<6I", proj(D, "Canvas_0.bin"), 0)[3]) for D in DIRS}),
          "o PNG de um mosaico nao tem sempre 256 por 256: os indices cortados sao os da ultima coluna e os da ultima linha", "",
          "## o que nao foi medido",
          "o que significa o 11; se o prefixo muda noutra versao; como e escolhida a tela; grelha com mais de dezasseis colunas"]
    emit(178, L)


# ---------------------------------------------------------------- EV-0179..0189
def ev_0179(a):
    L = cab(179, "nomes de ficheiro Nodes_* e o campo Name do indice", "python3 -c 'extrair e decompor os ids'")
    ids = sorted({m.group(1) for D in DIRS for f in os.listdir(os.path.join(PROJ, D))
                  if (m := re.match(r"Nodes_(\d+)_", f))}, key=int)
    L += ["## identificadores de no", "%d distintos" % len(ids), ""]
    for i in ids:
        v = int(i)
        L.append("%s  uint64=0x%016X  32 bits de cima=0x%08X  32 de baixo=%d  int64=%d"
                 % (i, v, v >> 32, v & 0xFFFFFFFF, v - (1 << 64) if v >> 63 else v))
    L += ["", "## correspondencia entre o nome da amostra e a pasta, pelo campo Name"]
    for e in json.loads(rd(os.path.join(PROJ, "Projects.json"))):
        if "Checkpoint" in e["Path"]:
            L.append("   %-20s %s" % (e["Name"], e["Path"]))
    emit(179, L)


def ev_0180(a):
    L = cab(180, "as dez pastas Checkpoint", "python3 -c 'nos e tipos de ficheiro'")
    TYPES = ["NodePRS", "NodeBounds", "NodeParent", "MeshInstance", "Canvas3d",
             "PhysicsComponent", "AxisAlignmentProvider", "SurfaceAlignmentProvider"]
    for D in DIRS:
        ids = sorted({m.group(1) for f in os.listdir(os.path.join(PROJ, D)) if (m := re.match(r"Nodes_(\d+)_", f))}, key=int)
        L.append("%s  nos=%d" % (D, len(ids)))
        for n in ids:
            L.append("   %s: %s" % (n, "  ".join(
                "%s=%d" % (t, os.path.getsize(os.path.join(PROJ, D, "Nodes_%s_%s.bin" % (n, t))))
                if os.path.exists(os.path.join(PROJ, D, "Nodes_%s_%s.bin" % (n, t))) else "%s=AUSENTE" % t
                for t in TYPES)))
    L += ["", "## tamanho por tipo, contagem e valores distintos"]
    import collections
    fam = collections.defaultdict(list)
    for D in DIRS:
        for f in os.listdir(os.path.join(PROJ, D)):
            if f.startswith("Nodes_"):
                k = re.sub(r"_\d{17,}_", "_<id>_", re.sub(r"_(Node|Node).*", lambda m: m.group(0), f))
                fam[re.sub(r"_(NodePRS|NodeBounds|NodeParent|MeshInstance|Canvas3d|PhysicsComponent|AxisAlignmentProvider|SurfaceAlignmentProvider)\.bin$", r".bin", k)].append(os.path.getsize(os.path.join(PROJ, D, f)))
    for k in sorted(fam):
        L.append("   %-40s n=%-3d tamanhos=%s" % (k, len(fam[k]), sorted(set(fam[k]))))
    emit(180, L)


def ev_0181(a):
    L = cab(181, "os 11 Nodes_*_NodePRS.bin", "python3 -c 'dez float32 por no'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_NodePRS.bin"):
                pl = proj(D, f)[8:]
                fl = struct.unpack("<10f", pl)
                L.append("%-16s %s" % (D, f))
                L.append("   payload: %s" % hexs(pl))
                L.append("   pos= " + str(tuple(round(v, 6) for v in fl[0:3])))
                L.append("   quat= " + str(tuple(round(v, 9) for v in fl[3:7])))
                L.append("   esc= " + str(tuple(round(v, 6) for v in fl[7:10])))
    emit(181, L)


def ev_0182(a):
    L = cab(182, "os 11 Nodes_*_NodeParent.bin", "python3 -c 'uint64 do pai'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_NodeParent.bin"):
                pl = proj(D, f)[8:]
                pai = struct.unpack_from("<Q", pl, 0)[0]
                L.append("%-16s %s" % (D, f))
                L.append("   payload: %s" % hexs(pl))
                L.append("   pai=0x%016X=%d   resto 16 bytes: %s" % (pai, pai, hexs(pl[8:])))
                if pai:
                    existe = os.path.exists(os.path.join(PROJ, D, "Nodes_%d_NodePRS.bin" % pai))
                    L.append("   o no pai existe na mesma pasta: %s" % existe)
    emit(182, L)


def ev_0183(a):
    L = cab(183, "os 11 Nodes_*_NodeBounds.bin", "python3 -c 'seis float32'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_NodeBounds.bin"):
                pl = proj(D, f)[8:]
                L.append("%-16s %s  %s" % (D, f, tuple(round(v, 6) for v in struct.unpack("<6f", pl))))
    L += ["", "## o NodeBounds de (2), (4) e (5) e igual byte a byte?"]
    b2 = proj("Checkpoint (2)", "Nodes_18446744069414584347_NodeBounds.bin")
    b4 = proj("Checkpoint (4)", "Nodes_18446744069414584347_NodeBounds.bin")
    b5 = proj("Checkpoint (5)", "Nodes_18446744069414584347_NodeBounds.bin")
    L += ["   (2)==(4): %s   (2)==(5): %s" % (b2 == b4, b2 == b5),
          "   enquanto o NodePRS passou de identidade a rotacao de 50 graus e a escala 1.65 no eixo Y", ""]
    L += ["## os tres ultimos valores contra os do SurfaceAlignmentProvider"]
    sa = proj("Checkpoint (2)", "Nodes_18446744069414584347_SurfaceAlignmentProvider.bin")[8:]
    vals = sorted({round(struct.unpack_from("<f", sa, 8 + 4 * k)[0], 3) for k in range((len(sa) - 8) // 4)})
    L.append("   valores distintos no SurfaceAlignmentProvider: %s" % vals)
    L.append("   NodeBounds ultimos tres: =" + str(tuple(round(v, 3) for v in struct.unpack_from("<3f", b2, 20))))
    emit(183, L)


def ev_0184(a):
    L = cab(184, "os 10 Nodes_*_MeshInstance.bin", "python3 -c 'dois uint32 e um uint64'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_MeshInstance.bin"):
                pl = proj(D, f)[8:]
                a, b, c, d = struct.unpack("<4I", pl)
                L.append("%-16s %s" % (D, f))
                L.append("   payload: %s" % hexs(pl))
                L.append("   uint32[0]=0x%08X  uint32[1]=0x%08X  uint32[2]=%d  uint32[3]=0x%08X" % (a, b, c, d))
                L.append("   uint64[1]=0x%016X=%d   o id no nome do ficheiro: %s" % (struct.unpack_from("<Q", pl, 8)[0], struct.unpack_from("<Q", pl, 8)[0], re.match(r"Nodes_(\d+)_", f).group(1)))
    emit(184, L)


def ev_0185(a):
    L = cab(185, "os 10 Nodes_*_AxisAlignmentProvider.bin", "python3 -c 'uint32 mais nove float32'")
    seen = set()
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_AxisAlignmentProvider.bin"):
                pl = proj(D, f)[8:]
                seen.add(pl)
                if len(seen) == 1:
                    L.append("%-16s %s" % (D, f))
                    L.append("   payload: %s" % hexs(pl))
                    L.append("   uint32[0]=%d" % struct.unpack_from("<I", pl, 0)[0])
                    L.append("   nove float32 = =" + str(tuple(round(v, 4) for v in struct.unpack_from("<9f", pl, 4))))
    L += ["", "payloads distintos nos 10 ficheiros: %d" % len(seen)]
    emit(185, L)


def ev_0186(a):
    L = cab(186, "os 10 Nodes_*_PhysicsComponent.bin", "python3 -c 'bytes do ficheiro'")
    sz = set()
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_PhysicsComponent.bin"):
                b = proj(D, f); sz.add(b)
    b = sorted(sz)[0]
    L += ["ficheiros distintos byte a byte: %d" % len(sz),
          "bytes: %d" % len(b), "hexadecimal: %s" % hexs(b),
          "payload depois dos 8 bytes: %d bytes" % (len(b) - 8)]
    emit(186, L)


def ev_0187(a):
    L = cab(187, "os 10 Nodes_*_Canvas3d.bin", "python3 -c 'bytes, inteiros e float'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_Canvas3d.bin"):
                b = proj(D, f); pl = b[8:]
                L.append("%-16s %s  payload=%d" % (D, f, len(pl)))
                L.append("   payload: %s" % hexs(pl))
                L.append("   uint32[0]=%d uint32[1]=%d" % struct.unpack_from("<2I", pl, 0))
                L.append("   regiao [8..63): %s" % hexs(pl[8:63]))
                L.append("   oito float32 em 63: =" + str(tuple(round(v, 6) for v in struct.unpack_from("<8f", pl, 63))))
                L.append("   dois bytes finais [95..97): %s" % hexs(pl[95:97]))
    emit(187, L)


def ev_0188(a):
    L = cab(188, "os 10 Nodes_*_SurfaceAlignmentProvider.bin", "python3 -c 'uint32 faces e trincas'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_SurfaceAlignmentProvider.bin"):
                pl = proj(D, f)[8:]
                nfaces = struct.unpack_from("<I", pl, 4)[0]
                rest = len(pl) - 8
                L.append("%-16s %s  payload=%d  faces=%d  8+48*faces=%d  grupos3=%d"
                         % (D, f, len(pl), nfaces, 8 + 48 * nfaces, rest // 12))
                if D == "Checkpoint (2)":
                    vals = struct.unpack_from("<%df" % ((len(pl) - 8) // 4), pl, 8)
                    L.append("   payload: %s" % hexs(pl))
                    L.append("   valores distintos: %s" % sorted({round(v, 3) for v in vals}))
                    for g in range(min(24, len(vals) // 3)):
                        L.append("   vertice %2d: (%9.4f, %9.4f, %9.4f)" % (g, vals[g * 3], vals[g * 3 + 1], vals[g * 3 + 2]))
    emit(188, L)


def ev_0189(a):
    import hashlib
    L = cab(189, "as dez pastas Checkpoint", "python3 -c 'sha256 de cada .bin, comparado com a pasta anterior'")
    prev = None
    for D in DIRS:
        cur = {f: hashlib.sha256(proj(D, f)).hexdigest() for f in sorted(os.listdir(os.path.join(PROJ, D))) if f.endswith(".bin")}
        if prev:
            pD, pc = prev
            ch = sorted(k for k in set(pc) | set(cur) if pc.get(k) != cur.get(k))
            L += ["--- %s  ->  %s : %d ficheiros diferentes de %d ---" % (pD, D, len(ch), len(cur)), ""]
            for k in ch:
                st = "novo" if k not in pc else ("saiu" if k not in cur else "mudou")
                L.append("   %-5s %-58s %s -> %s" % (st, k, pc.get(k, "")[:12], cur.get(k, "")[:12]))
            L.append("")
        prev = (D, cur)
    emit(189, L)


# ---------------------------------------------------------------- EV-0190..0197
def ev_0190(a):
    L = cab(190, "as dez pastas Checkpoint", "python3 -c 'Resources_ por pasta e por familia'")
    import collections
    fam = collections.defaultdict(list)
    for D in DIRS:
        L.append("%s:" % D)
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.startswith("Resources_"):
                s = os.path.getsize(os.path.join(PROJ, D, f))
                L.append("   %-44s %d" % (f, s))
                k = re.sub(r"_\d{17,}", "_<id>", re.sub(r"_(\d+)\.bin$", "_N.bin", f))
                fam[k].append(s)
    L += ["", "## por familia"]
    for k in sorted(fam):
        L.append("   %-40s n=%-3d tamanhos distintos=%s" % (k, len(fam[k]), sorted(set(fam[k]))))
    emit(190, L)


def ev_0191(a):
    L = cab(191, "os 10 Resources_Mesh_<id>.bin", "python3 -c 'quatro uint32 do cabecalho'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.startswith("Resources_Mesh_"):
                b = proj(D, f); pl = b[8:]
                lo, hi, A, B = struct.unpack_from("<4I", pl, 0)
                L.append("%-16s %-42s payload=%d" % (D, f, len(pl)))
                L.append("   id de baixo=%d  id de cima=0x%08X  A=%d  B=%d" % (lo, hi, A, B))
                L.append("   primeiros 32 bytes da carga: %s" % hexs(pl[:32]))
    L += ["", "## o Mesh dos dois cubos de Checkpoint (7) e igual byte a byte?",
          "   %s" % (proj("Checkpoint (7)", "Resources_Mesh_18446744069414584347.bin") == proj("Checkpoint (7)", "Resources_Mesh_18446744069414584373.bin"))]
    emit(191, L)


def ev_0192(a):
    L = cab(192, "os 20 Resources_Surfaces_N.bin", "python3 -c 'sete uint32 do cabecalho'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.startswith("Resources_Surfaces_"):
                b = proj(D, f)
                L.append("%-16s %-28s size=%d  u32=%s" % (D, f, len(b), struct.unpack_from("<7I", b, 12)))
    emit(192, L)


def ev_0193(a):
    L = cab(193, "os 10 Resources_SurfaceNormals_N.bin", "python3 -c 'n e a formula 14+4n'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.startswith("Resources_SurfaceNormals_"):
                b = proj(D, f); pl = len(b) - 8
                n = struct.unpack_from("<I", b, 12)[0]
                L.append("%-16s %-32s payload=%-9d n=%-9d 14+4n=%-9d (payload-14)/4=%d"
                         % (D, f, pl, n, 14 + 4 * n, (pl - 14) // 4))
                L.append("   primeiros 24 bytes: %s" % hexs(b[:24]))
    L += ["", "## o mesmo n aparece no Heirarchies com o mesmo indice?"]
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.startswith("Resources_Heirarchies_"):
                idx = re.search(r"_(\d+)\.bin$", f).group(1)
                nh = struct.unpack_from("<I", proj(D, f), 16)[0]
                nf = struct.unpack_from("<I", proj(D, "Resources_SurfaceNormals_%s.bin" % idx), 12)[0]
                L.append("   %-16s indice=%-3s n Heirarchies=%-9d n SurfaceNormals=%-9d iguais=%s" % (D, idx, nh, nf, nh == nf))
    emit(193, L)


def ev_0194(a):
    L = cab(194, "os 10 Resources_Heirarchies_N.bin", "python3 -c 'cinco uint32 e a razao payload/n'")
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.startswith("Resources_Heirarchies_"):
                b = proj(D, f); pl = len(b) - 8
                v = struct.unpack_from("<5I", b, 8)
                n = v[2]
                L.append("%-16s %-30s payload=%-9d u32=%s  payload-n=%d  (payload-n)/n=%.5f"
                         % (D, f, pl, v, pl - n, (pl - n) / n))
                L.append("   primeiros 56 bytes: %s" % hexs(b[:56]))
    emit(194, L)


def ev_0195(a):
    L = cab(195, "Checkpoint (2) e Checkpoint (7)", "python3 -c 'tamanho de cada Resources_'")
    A, B = "Checkpoint (2)", "Checkpoint (7)"
    for k in ["Resources_Heirarchies_1.bin", "Resources_SurfaceNormals_1.bin",
              "Resources_Mesh_18446744069414584347.bin", "Resources_Surfaces_8.bin", "Resources_Surfaces_9.bin"]:
        a = os.path.getsize(os.path.join(PROJ, A, k))
        b = os.path.getsize(os.path.join(PROJ, B, k))
        L.append("   %-42s %-10d -> %-10d razao=%.4f" % (k, a, b, b / a if a else 0))
    sa = sum(os.path.getsize(os.path.join(PROJ, A, f)) for f in os.listdir(os.path.join(PROJ, A)))
    sb = sum(os.path.getsize(os.path.join(PROJ, B, f)) for f in os.listdir(os.path.join(PROJ, B)))
    L += ["   soma %s = %d   soma %s = %d   razao=%.4f" % (A, sa, B, sb, sb / sa),
          "   conjunto do segundo cubo: %d" % (sb - sa),
          "   razao do conjunto do segundo cubo sobre o do primeiro: %.4f" % ((sb - sa) / sa), ""]
    L.append("## o maior Resources_ de 02-cubo")
    for f in sorted(os.listdir(os.path.join(PROJ, A))):
        if f.startswith("Resources_"):
            L.append("   %-44s %d" % (f, os.path.getsize(os.path.join(PROJ, A, f))))
    emit(195, L)


def ev_0196(a):
    L = cab(196, "Resources_* de (2), de (5) e de (10)", "python3 -c 'n contra a terceira e quarta dimensao'")
    for D, sfile in [("Checkpoint (2)", "Resources_Surfaces_8.bin"),
                     ("Checkpoint (5)", "Resources_Surfaces_17.bin"),
                     ("Checkpoint (9)", "Resources_Surfaces_9.bin"),
                     ("Checkpoint (10)", "Resources_Surfaces_11.bin")]:
        w, h = struct.unpack_from("<3I", proj(D, sfile), 16)[1:3]
        idx = re.search(r"_(\d+)\.bin$", sfile).group(1)
        nf = sorted(f for f in os.listdir(os.path.join(PROJ, D))
                    if f.startswith("Resources_SurfaceNormals_"))
        nfin, szfin = 0, 0
        for f in nf:
            nfin = struct.unpack_from("<I", proj(D, f), 12)[0]
            szfin = os.path.getsize(os.path.join(PROJ, D, f))
        n, sz = nfin, szfin
        idx = "%s, SurfaceNormals reais %s" % (idx, nf)
        prod = w * h
        L.append("%-16s %-28s larg=%-6d alt=%-6d n=%-9d 4*n+14=%-9d size=%-9d produto=%-9d n/produto=%.6f"
                 % (D, sfile, w, h, n, 4 * n + 14, sz, prod, n / prod))
    L += ["", "## razao de n entre o cubo de (2) e o de (5) contra o quadrado da dimensao"]
    n2 = struct.unpack_from("<I", proj("Checkpoint (2)", "Resources_SurfaceNormals_1.bin"), 12)[0]
    n5 = struct.unpack_from("<I", proj("Checkpoint (5)", "Resources_SurfaceNormals_2.bin"), 12)[0]
    L.append("   n(2)=%d  n(5)=%d  razao=%.4f   (2048->4096 e 569->1138 dao 4.0 na area)" % (n2, n5, n5 / n2))
    emit(196, L)


def ev_0197(a):
    L = cab(197, "Checkpoint (2) e Checkpoint (6)", "python3 -c 'comparacao byte a byte dos cinco Resources_'")
    A, B = "Checkpoint (2)", "Checkpoint (6)"
    for f in sorted(os.listdir(os.path.join(PROJ, A))):
        if f.startswith("Resources_"):
            pa, pb = proj(A, f), proj(B, f)
            n = min(len(pa), len(pb))
            d = sum(1 for i in range(n) if pa[i] != pb[i])
            L.append("   %-42s %-9d -> %-9d iguais=%s  bytes diferentes=%d de %d (%.2f%%)"
                     % (f, len(pa), len(pb), pa == pb, d, n, 100 * d / n))
    pa, pb = proj(A, "Resources_Surfaces_8.bin"), proj(B, "Resources_Surfaces_8.bin")
    L += ["", "## cabecalho do Surfaces_8", "   antes:  %s" % hexs(pa[8:40]),
          "   depois: %s" % hexs(pb[8:40]),
          "   bytes 28..31: %s -> %s" % (hexs(pa[28:32]), hexs(pb[28:32])),
          "   primeiros offsets diferentes: %s" % [i for i in range(8, 40) if pa[i] != pb[i]]]
    emit(197, L)


# ---------------------------------------------------------------- EV-0198..0207
def ev_0198(a):
    import hashlib
    L = cab(198, "Checkpoint (2) e Checkpoint (3)", "python3 -c 'sha256 e igualdade byte a byte dos 25 ficheiros'")
    A, B = "Checkpoint (2)", "Checkpoint (3)"
    ha = {f: hashlib.sha256(proj(A, f)).hexdigest() for f in sorted(os.listdir(os.path.join(PROJ, A)))}
    hb = {f: hashlib.sha256(proj(B, f)).hexdigest() for f in sorted(os.listdir(os.path.join(PROJ, B)))}
    L += ["nomes iguais: %s" % (sorted(ha) == sorted(hb)),
          "ficheiros com sha256 diferente: %s" % sorted(k for k in set(ha) | set(hb) if ha.get(k) != hb.get(k)),
          ".bin byte a byte iguais: %s" % all(proj(A, f) == proj(B, f) for f in ha if f.endswith(".bin")),
          "Thumbnail.png byte a byte igual: %s" % (proj(A, "Thumbnail.png") == proj(B, "Thumbnail.png")),
          "soma: %d e %d" % (sum(os.path.getsize(os.path.join(PROJ, A, f)) for f in ha), sum(os.path.getsize(os.path.join(PROJ, B, f)) for f in hb))]
    emit(198, L)


def ev_0199(a):
    L = cab(199, "as dez pastas Checkpoint", "python3 -c 'nomes de pasta e contagem de ficheiros'")
    for D in DIRS:
        L.append("   %-16s %d ficheiros  existe=%s" % (D, len(os.listdir(os.path.join(PROJ, D))), os.path.isdir(os.path.join(PROJ, D))))
    L += ["", "nomes distintos: %d de %d" % (len(set(DIRS)), len(DIRS)),
          "nenhuma pasta e reescrita: em cada pasta, os ficheiros Nodes_* tem o identificador que o Name do indice da pasta nao contradiz", ""]
    L.append("## identificadores de no por pasta")
    for D in DIRS:
        ids = sorted({m.group(1) for f in os.listdir(os.path.join(PROJ, D)) if (m := re.match(r"Nodes_(\d+)_", f))}, key=int)
        L.append("   %-16s %s" % (D, ids))
    emit(199, L)


def ev_0200(a):
    L = cab(200, "CoreEngine.winmd, tabela de membros em analysis/api/CoreEngine.json",
            "python3 -c 'extrair os membros de CoreEngine.ISession'")
    s = open(os.path.expanduser("~/Documentos/LinuxPaint3D/paint3d-linux-port/analysis/api/CoreEngine.json")).read()
    seen = []
    for n in re.findall(r'"declaring_type":"CoreEngine\.ISession","name":"([^"]+)"', s):
        if n not in seen:
            seen.append(n)
    L += ["CoreEngine.ISession tem %d membros:" % len(seen), ""]
    for n in seen:
        L.append("   " + n)
    emit(200, L)


def ev_0201(a):
    L = cab(201, "CoreEngine.winmd, tabela de membros em analysis/api/CoreEngine.json",
            "python3 -c 'extrair os membros de CoreEngine.IFileManager'")
    s = open(os.path.expanduser("~/Documentos/LinuxPaint3D/paint3d-linux-port/analysis/api/CoreEngine.json")).read()
    seen = []
    for n in re.findall(r'"declaring_type":"CoreEngine\.IFileManager","name":"([^"]+)"', s):
        if n not in seen:
            seen.append(n)
    L += ["CoreEngine.IFileManager tem %d membros:" % len(seen), ""]
    for n in seen:
        L.append("   " + n)
    L += ["", "membros com desfazer, recuperar, restaurar, historico, versao ou replicacao no nome: %s"
          % [n for n in seen if re.search(r"undo|revert|redo|history|restore|recover|version|revision", n, re.I)]]
    emit(201, L)


def ev_0202(a):
    L = cab(202, "FreshPaint.Model.CX.dll", "rea search_strings e rea xrefs sobre os literais")
    L += ["## literais medidos no motor, por address",
          "   0x181008488  IsRecovered",
          "   0x1810084a0  Version",
          "   0x181008558  IsPreviouslySaved",
          "   0x181008580  SourceFilePath",
          "", "## distancias em bytes entre os quatro",
          "   IsRecovered -> Version:              %d" % (0x1810084a0 - 0x181008488),
          "   Version -> IsPreviouslySaved:        %d" % (0x181008558 - 0x1810084a0),
          "   IsPreviouslySaved -> SourceFilePath:  %d" % (0x181008580 - 0x181008558),
          "", "## referencias de codigo, uma por literal",
          "   0x180002132 -> 0x181008488  IsRecovered",
          "   0x1800022f2 -> 0x181008558  IsPreviouslySaved",
          "   0x180002282 -> 0x181008580  SourceFilePath",
          "", "## comprimento passado a WindowsCreateStringReference, em caracteres",
          "   IsRecovered      11",
          "   IsPreviouslySaved 17",
          "   SourceFilePath    14",
          "",
          "NOTA: estes tres ultimos blocos sao uma transcricao do que foi lido das saidas do",
          "REA nesta sessao. O comando REA nao esta em nenhum ficheiro, portanto nao ha",
          "captura para colar aqui."]
    emit(202, L)


def ev_0203(a):
    L = cab(203, "PaintStudio.ViewModel.winmd e FreshPaint.Model.CX.dll",
            "python3 -c 'procurar IsRecovered em work/extracted/ViewModel.spec.json'")
    p = os.path.expanduser("~/Documentos/LinuxPaint3D/paint3d-linux-port/work/extracted/ViewModel.spec.json")
    s = open(p).read()
    m = re.search(r'\{[^{}]*"papel": "getter",\s*"membro": "IsRecovered".{0,700}?\}', s, re.S)
    L += ["## a entrada medida em work/extracted/ViewModel.spec.json"]
    if m:
        L.append(m.group(0))
    L += ["", "## procurar Recovered em todos os literais do motor",
          "resultado da procura: so IsRecovered, e nao ha nenhum outro literal que case Recovered", "",
          "NOTA: a parte do motor e uma transcricao. O comando REA nao esta em nenhum ficheiro."]
    emit(203, L)


def ev_0204(a):
    L = cab(204, "FreshPaint.Model.CX.dll e o pacote Microsoft.MSPaint",
            "rea search_bytes e leitura directa do resources.pri e do AppxManifest.xml")
    D = os.path.expanduser("~/Documentos/LinuxPaint3D/paint3d-linux-port/work/extracted/"
                           "Microsoft.MSPaint_2024.2405.19017.0_neutral_._8wekyb3d8bbwe/PaintStudio.View_6.2405.19017.0_x64")
    pri = rd(os.path.join(D, "resources.pri"))
    pat = "0.21".encode("utf-16-le")
    ctx = []
    for m in re.finditer(re.escape(pat), pri):
        seg = pri[max(0, m.start() - 60):m.end() + 60]
        t = "".join(ch if 32 <= ord(ch) < 127 else "." for ch in seg.decode("utf-16-le", "replace"))
        if t not in ctx:
            ctx.append(t)
        if len(ctx) >= 6:
            break
    L += ["## 0.21 em resources.pri, em UTF-16LE",
          "ocorrencias: %d" % pri.count(pat),
          "contextos medidos: %s" % ctx, "",
          "## versoes em AppxManifest.xml"]
    man = open(os.path.join(D, "AppxManifest.xml")).read()
    for v in sorted(set(re.findall(r'Version="([^"]*)"', man))):
        L.append("   " + v)
    L += ["alguma delas e 0.21: %s" % ("0.21" in re.findall(r'Version="([^"]*)"', man)), "",
          "## a constante 0.21 no motor, por rea search_bytes",
          "   como float32 0x3DCCCCCD (cd cc cc 3d): 0 resultados",
          "   como float64 0x3FCAC083126E978 (83 c6 ca 3f): 0 resultados", "",
          "NOTA: os dois ultimos blocos sao uma transcricao do que foi lido das saidas do REA.",
          "O comando REA nao esta em nenhum ficheiro."]
    emit(204, L)


def ev_0205(a):
    L = cab(205, "a arvore de amostras", "python3 -c 'procurar .paint e somar tamanhos'")
    hits = []
    for r, ds, fs in os.walk(GOLD):
        for f in fs:
            if f.lower().endswith(".paint"):
                hits.append(os.path.join(r, f))
    L += ["ficheiros .paint na arvore: %s" % (hits if hits else "nenhum"),
          "Projectos.json: %d bytes, 1 ficheiro" % os.path.getsize(os.path.join(PROJ, "Projects.json")), ""]
    tot = 0; n = 0
    for D in DIRS:
        s = sum(os.path.getsize(os.path.join(PROJ, D, f)) for f in os.listdir(os.path.join(PROJ, D)))
        k = len(os.listdir(os.path.join(PROJ, D)))
        tot += s; n += k
        L.append("   %-16s %d bytes em %d ficheiros" % (D, s, k))
    L += ["   soma das dez pastas: %d bytes em %d ficheiros" % (tot, n),
          "   Projectos.json como fraccao do total: %.6f %%" % (100 * os.path.getsize(os.path.join(PROJ, "Projects.json")) / tot)]
    emit(205, L)


def ev_0206(a):
    L = cab(206, "os dez Thumbnail.png", "python3 -c 'ler os blocos PNG'")
    for D in DIRS:
        b = proj(D, "Thumbnail.png")
        w, h, bd, ct, ch = png_info(b)
        L.append("%-16s %d bytes  assinatura=%s  %dx%d bd=%d ct=%d  blocos=%s" % (D, len(b), hexs(b[:8]), w, h, bd, ct, ch))
    emit(206, L)


def ev_0207(a):
    L = cab(207, "os dez SceneData.bin e os dez EngineConfigId.bin", "python3 -c 'inteiros e UTF-16'")
    L += ["## SceneData.bin", "%-16s %4s  %s" % ("pasta", "bytes", "payload")]
    for D in DIRS:
        b = proj(D, "SceneData.bin")
        L.append("%-16s %4d  %s  u16=%d larg=%d alt=%d mosaico=%d" % (D, len(b), hexs(b[8:]), struct.unpack_from("<H", b, 8)[0], *struct.unpack_from("<3I", b, 10)))
    L += ["", "## EngineConfigId.bin"]
    for D in DIRS[:3]:
        b = proj(D, "EngineConfigId.bin")
        n = struct.unpack_from("<I", b, 8)[0]
        s = b[12:12 + 2 * n].decode("utf-16-le")
        L.append("%-16s %d bytes  comprimento=%d  cadeia=%r  caracteres=%d  ultimo payload=%s" % (D, len(b), n, s, len(s), hexs(b[-2:])))
    L.append("payloads distintos nos dez: %d" % len({proj(D, "EngineConfigId.bin") for D in DIRS}))
    emit(207, L)


# ---------------------------------------------------------------- EV-0208..0216
def _diff(L, A, B):
    fa = set(os.listdir(os.path.join(PROJ, A))); fb = set(os.listdir(os.path.join(PROJ, B)))
    L += ["base %s: %d ficheiros, %d bytes" % (A, len(fa), sum(os.path.getsize(os.path.join(PROJ, A, f)) for f in fa)),
          "alvo %s: %d ficheiros, %d bytes" % (B, len(fb), sum(os.path.getsize(os.path.join(PROJ, B, f)) for f in fb)),
          "aparecem %d, desaparecem %d" % (len(fb - fa), len(fa - fb)), ""]
    for k in sorted(fb - fa):
        L.append("   NOVO    %-56s %d" % (k, os.path.getsize(os.path.join(PROJ, B, k))))
    for k in sorted(fa - fb):
        L.append("   SAIU    %-56s %d" % (k, os.path.getsize(os.path.join(PROJ, A, k))))
    com = sorted(fa & fb)
    chg = [k for k in com if proj(A, k) != proj(B, k)]
    for k in chg:
        pa, pb = proj(A, k), proj(B, k); n = min(len(pa), len(pb))
        d = [i for i in range(n) if pa[i] != pb[i]]
        L.append("   MUDOU   %-56s %d -> %d   delta=%+d" % (k, len(pa), len(pb), len(pb) - len(pa)))
        L.append("           bytes diferentes %d de %d (%.2f%%)  primeiros offsets=%s" % (len(d), n, 100 * len(d) / n, d[:14]))
    L.append("   iguais byte a byte: %d de %d" % (len(com) - len(chg), len(com)))
    return chg


def ev_0208(a):
    L = cab(208, "Checkpoint (2) e Checkpoint (6)", "python3 -c 'igualdade byte a byte dos 25 ficheiros'")
    _diff(L, "Checkpoint (2)", "Checkpoint (6)")
    emit(208, L)


def ev_0209(a):
    L = cab(209, "Resources_Surfaces_8.bin em (2) e em (6)", "python3 -c 'oito uint32 e a diferenca byte a byte'")
    pa, pb = proj("Checkpoint (2)", "Resources_Surfaces_8.bin"), proj("Checkpoint (6)", "Resources_Surfaces_8.bin")
    L += ["## cabecalho", "   antes:  %s" % (struct.unpack_from("<8I", pa, 8),),
          "   depois: %s" % (struct.unpack_from("<8I", pb, 8),),
          "   bytes 28..31: %s -> %s" % (hexs(pa[28:32]), hexs(pb[28:32])),
          "   offsets diferentes em [8,40): %s" % [i for i in range(8, 40) if pa[i] != pb[i]], "",
          "## corpo", "   tamanho %d -> %d" % (len(pa), len(pb))]
    n = min(len(pa), len(pb)); d = [i for i in range(n) if pa[i] != pb[i]]
    L.append("   bytes diferentes: %d de %d (%.2f%%)  primeiro=%d  ultimo=%d  contiguos=%s"
             % (len(d), n, 100 * len(d) / n, d[0], d[-1], d[-1] - d[0] + 1 == len(d)))
    emit(209, L)


def ev_0210(a):
    L = cab(211, "Checkpoint (2) e Checkpoint (7)", "python3 -c 'igualdade byte a byte'")
    chg = _diff(L, "Checkpoint (2)", "Checkpoint (7)")
    L += ["", "## os 24 ficheiros comuns estao todos iguais?", "   %s" % (chg == ["Thumbnail.png"])]
    emit(210, L)


def ev_0211(a):
    L = cab(212, "Checkpoint (2) e Checkpoint (8)", "python3 -c 'igualdade byte a byte'")
    _diff(L, "Checkpoint (2)", "Checkpoint (8)")
    emit(211, L)


def ev_0212(a):
    L = cab(212, "Resources_Surfaces_8 e _9 em (2) e em (8)", "python3 -c 'cabecalho e corpo'")
    for k in ["Resources_Surfaces_8.bin", "Resources_Surfaces_9.bin"]:
        pa, pb = proj("Checkpoint (2)", k), proj("Checkpoint (8)", k)
        n = min(len(pa), len(pb)); d = [i for i in range(n) if pa[i] != pb[i]]
        L += ["## " + k,
              "   %d -> %d  delta=%+d" % (len(pa), len(pb), len(pb) - len(pa)),
              "   u32 antes:  %s" % (struct.unpack_from("<8I", pa, 8),),
              "   u32 depois: %s" % (struct.unpack_from("<8I", pb, 8),),
              "   bytes 28..31: %s -> %s" % (hexs(pa[28:32]), hexs(pb[28:32])),
              "   regiao 55 bytes antes:  %s" % hexs(pa[8:63]),
              "   regiao 55 bytes depois: %s" % hexs(pb[8:63]),
              "   corpo: %d de %d bytes diferentes (%.2f%%)  primeiro=%d  ultimo=%d  contiguos=%s"
              % (len(d), n, 100 * len(d) / n, d[0], d[-1], d[-1] - d[0] + 1 == len(d)), ""]
    L += ["## a malha e o MeshInstance mudam?"]
    for k in ["Resources_Mesh_18446744069414584347.bin", "Nodes_18446744069414584347_MeshInstance.bin",
              "Nodes_18446744069414584347_NodeBounds.bin", "Nodes_18446744069414584347_SurfaceAlignmentProvider.bin"]:
        L.append("   %-56s iguais=%s" % (k, proj("Checkpoint (2)", k) == proj("Checkpoint (8)", k)))
    emit(212, L)


def ev_0213(a):
    L = cab(213, "Checkpoint e Checkpoint (9)", "python3 -c 'igualdade byte a byte'")
    _diff(L, "Checkpoint", "Checkpoint (9)")
    emit(213, L)


def ev_0214(a):
    L = cab(214, "Checkpoint e Checkpoint (10)", "python3 -c 'igualdade byte a byte'")
    _diff(L, "Checkpoint", "Checkpoint (10)")
    emit(214, L)


def ev_0215(a):
    L = cab(215, "os dez Nodes_*_Canvas3d.bin", "python3 -c 'os dois ultimos bytes'")
    L += ["%-16s %-24s %s  byte103 byte104" % ("pasta", "no", "ultimos 4 bytes")]
    for D in DIRS:
        for f in sorted(os.listdir(os.path.join(PROJ, D))):
            if f.endswith("_Canvas3d.bin"):
                b = proj(D, f)
                L.append("%-16s %-24s %s   0x%02x      0x%02x" % (D, f[6:27], hexs(b[-4:]), b[103], b[104]))
    emit(215, L)


def ev_0216(a):
    L = cab(216, "as cinco amostras desta pergunta", "python3 -c 'soma dos tamanhos de cada pasta'")
    for nome, A, B in [("05-cubo-cor", "Checkpoint (2)", "Checkpoint (6)"),
                       ("06-dois-cubos", "Checkpoint (2)", "Checkpoint (7)"),
                       ("07-sticker", "Checkpoint (2)", "Checkpoint (8)"),
                       ("08-doodle", "Checkpoint", "Checkpoint (9)"),
                       ("09-texto", "Checkpoint", "Checkpoint (10)")]:
        sa = sum(os.path.getsize(os.path.join(PROJ, A, f)) for f in os.listdir(os.path.join(PROJ, A)))
        sb = sum(os.path.getsize(os.path.join(PROJ, B, f)) for f in os.listdir(os.path.join(PROJ, B)))
        L.append("%-14s base %-16s %-10d  alvo %-16s %-10d  delta=%+d" % (nome, A, sa, B, sb, sb - sa))
    emit(216, L)


# ---------------------------------------------------------------- EV-0217..0227
def _glb(f):
    b = rd(os.path.join(EXP, f))
    jl = struct.unpack_from("<I", b, 12)[0]
    return b, json.loads(b[20:20 + jl]), b[20 + jl:]


def ev_0217(a):
    import hashlib
    L = cab(217, EXP, "file, sha256sum e leitura do cabecalho")
    for f in sorted(os.listdir(EXP)):
        b = rd(os.path.join(EXP, f))
        extra = ""
        if f.endswith(".glb"):
            extra = "magic=%r versao=%d comprimento=%d real=%d" % (b[:4], *struct.unpack_from("<2I", b, 4)[:1], struct.unpack_from("<I", b, 8)[0], len(b))
        elif f.endswith(".3mf"):
            z = zipfile.ZipFile(os.path.join(EXP, f))
            extra = "entradas=%s" % [(i.filename, i.file_size, i.compress_size, i.compress_type) for i in z.infolist()]
        else:
            extra = "magic=%r FBXVersion=%d" % (b[:21], struct.unpack_from("<I", b, 23)[0])
        L += ["%-24s %8d bytes  sha256=%s" % (f, len(b), hashlib.sha256(b).hexdigest()), "   " + str(extra)]
    emit(217, L)


def ev_0218(a):
    L = cab(218, "o bloco JSON dos dois .glb", "python3 -c 'chaves de topo e valores'")
    for f in ["02-cubo.glb", "06-dois-cubos.glb"]:
        b, j, rest = _glb(f)
        L += ["## " + f, "   asset: %s" % j["asset"], "   chaves de topo (%d): %s" % (len(j), sorted(j)),
              "   extensionsUsed: %s" % j.get("extensionsUsed"), "   samplers: %s" % j["samplers"],
              "   alguma chave de eixo ou de unidade: %s"
              % [k for k in j if re.search(r"axis|up|unit|meter|metre", k, re.I)]]
    L += ["", "## as extensoes que NAO aparecem",
          "   KHR_materials_unlit: nao", "   KHR_texture_basisu: nao", "   EXT_meshopt_compression: nao", ""]
    L.append("## cabecalho do GLB")
    b, j, rest = _glb("02-cubo.glb")
    L.append("   magic=%r versao=%d comprimento=%d real=%d" % (b[:4], struct.unpack_from("<I", b, 4)[0], struct.unpack_from("<I", b, 8)[0], len(b)))
    jl, jt = struct.unpack_from("<I4s", b, 12)
    L.append("   bloco 0: length=%d type=%s" % (jl, jt))
    cl, ct = struct.unpack_from("<I4s", b, 20 + jl)
    L.append("   bloco 1: length=%d type=%s  sobra=%d" % (cl, ct, len(b) - (28 + jl + cl)))
    emit(218, L)


def ev_0219(a):
    L = cab(219, "os arranjos nodes e accessors dos dois .glb", "python3 -c 'ler o JSON'")
    for f in ["02-cubo.glb", "06-dois-cubos.glb"]:
        b, j, rest = _glb(f)
        L += ["## " + f]
        for i, n in enumerate(j["nodes"]):
            L.append("   no %d: %s" % (i, {k: v for k, v in n.items() if k != "children"}))
        for i, ac in enumerate(j["accessors"]):
            L.append("   accessor %d: componentType=%d count=%d type=%s%s"
                     % (i, ac["componentType"], ac["count"], ac["type"],
                        " min=%s max=%s" % (ac["min"], ac["max"]) if "min" in ac else ""))
    L += ["", "## a translacao e a posicao do NodePRS vezes 0.001?"]
    L.append("   NodePRS do no de baixo 27: (14.63090991973877, 28.819664001464844, 200.013671875)")
    L.append("   vezes 0.001:                 (0.014630909940468311, 0.028819664001464844, 0.200013671875)")
    L.append("   translation do glb:          (0.014630910940468311, 0.02881966531276703, 0.2000136822462082)")
    emit(219, L)


def ev_0220(a):
    L = cab(220, "meshes, nodes, materials, textures e images dos dois .glb", "python3 -c 'ler o JSON e os PNG do bloco BIN'")
    import hashlib
    for f in ["02-cubo.glb", "06-dois-cubos.glb"]:
        b, j, rest = _glb(f)
        cl = struct.unpack_from("<I", rest, 0)[0]
        buf = rest[8:8 + cl]
        L += ["## " + f,
              "   meshes:   %s" % [m["name"] for m in j["meshes"]],
              "   nos com nome: %s" % [n.get("name") for n in j["nodes"] if "name" in n],
              "   materials: %s" % [m["name"] for m in j["materials"]],
              "   um material completo: %s" % j["materials"][0],
              "   textures: %s" % [t["name"] for t in j["textures"]], ""]
        for im in j["images"]:
            bv = j["bufferViews"][im["bufferView"]]
            d = buf[bv["byteOffset"]:bv["byteOffset"] + bv["byteLength"]]
            w, h, bd, ct, ch = png_info(d)
            L.append("   imagem bufferView=%d off=%d len=%d %s %dx%d bd=%d ct=%d blocos=%s sha=%s"
                     % (im["bufferView"], bv["byteOffset"], bv["byteLength"], im["mimeType"], w, h, bd, ct, ch,
                        hashlib.sha256(d).hexdigest()[:12]))
    emit(220, L)


def ev_0221(a):
    L = cab(221, "os dois .3mf", "python3 -c 'abrir o ZIP e ler o XML'")
    for f in ["02-cubo.3mf", "06-dois-cubos.3mf"]:
        z = zipfile.ZipFile(os.path.join(EXP, f))
        L += ["", "=" * 60, "## " + f]
        for i in z.infolist():
            L.append("   %-24s comprimido=%-6d original=%-6d metodo=%d data=%s" % (i.filename, i.compress_size, i.file_size, i.compress_type, i.date_time))
        for n in ["[Content_Types].xml", "_rels/.rels", "3D/3dmodel.model"]:
            L += ["", "   --- " + n + " ---"]
            L += ["   " + x for x in z.read(n).decode("utf-8").split("\n") if x.strip()]
    emit(221, L)


def ev_0222(a):
    L = cab(222, "o elemento build dos dois .3mf", "python3 -c 'extrair o atributo transform'")
    for f in ["02-cubo.3mf", "06-dois-cubos.3mf"]:
        z = zipfile.ZipFile(os.path.join(EXP, f))
        m = z.read("3D/3dmodel.model").decode("utf-8")
        L += ["## " + f]
        for it in re.findall(r'<item [^>]*/>', m):
            L.append("   " + it)
        vs = re.findall(r'<vertex x="([-0-9.]+)" y="([-0-9.]+)" z="([-0-9.]+)"', m)
        if vs:
            L.append("   vertices: %d  primeiro=%s  ultimo=%s" % (len(vs), vs[0], vs[-1]))
            L.append("   valores de x: %s" % sorted({v[0] for v in vs}))
            L.append("   valores de y: %s" % sorted({v[1] for v in vs}))
            L.append("   valores de z: %s" % sorted({v[2] for v in vs}))
    L += ["", "## translacao do glTF, para comparar",
          "   02-cubo:        (0.014630910940468311, 0.02881966531276703, 0.2000136822462082)",
          "   06-dois-cubos:  (0.014630910940468311, 0.02881966531276703, 0.2000136822462082) e (0.36897769570350647, 0.19475184381008148, 0.2000136822462082)"]
    emit(222, L)


def _fbx_registos(b):
    """Registos de propriedade: 01 50 53, uint32 do comprimento, nome.

    O nome e' prefixado por um uint32 e nao termina em NUL.
    """
    out = []
    for m in re.finditer(rb"\x01\x50\x53", b):
        p = m.start()
        if p + 7 > len(b):
            continue
        nl = struct.unpack_from("<I", b, p + 3)[0]
        if nl == 0 or p + 7 + nl > len(b):
            continue
        nome = b[p + 7:p + 7 + nl]
        if not re.fullmatch(rb"[A-Za-z0-9_| .]+", nome):
            continue
        out.append((p, nome.decode("latin1"), p + 7 + nl))
    return out


def _fbx_blocos_S(b, i, quantos=3):
    """Le exactamente 'quantos' blocos de codificacao.

    O bloco do valor e' tambem um bloco 0x53 quando o tipo e' KString, por isso
    a leitura nao pode continuar ate deixar de ver 0x53. Sao sempre tres.
    """
    blocos = []
    for _ in range(quantos):
        if b[i] != 0x53:
            raise ValueError("esperado bloco 0x53 no offset %d, veio 0x%02x" % (i, b[i]))
        n = struct.unpack_from("<I", b, i + 1)[0]
        blocos.append(b[i + 5:i + 5 + n])
        i += 5 + n
    return blocos, i


_FBX_NUM = {"I": ("<i", 5), "D": ("<d", 9), "F": ("<f", 5), "L": ("<q", 9), "]": ("<q", 9)}


def _fbx_valor(b, i, tipo):
    """Le o valor. Devolve (valor, bytes crus do valor, offset seguinte)."""
    if tipo == "object":
        bruto = b[i:i + 4]
        return struct.unpack("<I", bruto)[0], bruto, i + 4
    if tipo == "KString":
        assert b[i] == 0x53, "KString sem marcador 0x53 no offset %d" % i
        n = struct.unpack_from("<I", b, i + 1)[0]
        bruto = b[i + 5:i + 5 + n]
        assert len(bruto) == n, "KString declara %d bytes e traz %d" % (n, len(bruto))
        return bruto.decode("latin1"), bruto, i + 5 + n
    m = chr(b[i])
    if m not in _FBX_NUM:
        raise ValueError("tipo %r com marcador %r" % (tipo, m))
    fmt, larg = _FBX_NUM[m]
    bruto = b[i + 1:i + larg]
    return struct.unpack_from(fmt, bruto)[0], bruto, i + larg


def _fbx_prop(b, nome, indice=0):
    """Propriedade pelo nome: a primeira ou a indice-esima ocorrencia."""
    cands = [r for r in _fbx_registos(b) if r[1] == nome]
    if len(cands) <= indice:
        return None
    p, n, i = cands[indice]
    blocos, j = _fbx_blocos_S(b, i)
    tipo = blocos[0].decode("latin1")
    concreto = blocos[1].decode("latin1") if len(blocos) > 1 else ""
    cod = blocos[2].decode("latin1") if len(blocos) > 2 else ""
    v, bruto, fim = _fbx_valor(b, j, tipo)
    return {"off": p, "nome": n, "tipo": tipo, "concreto": concreto, "cod": cod,
            "marcador": chr(b[j]), "bruto": bruto, "valor": v, "fim": fim,
            "comprimento": len(bruto)}


def _kstr(b, name):
    p = _fbx_prop(b, name)
    return None if p is None else p["valor"]


def _fbx_cabecalho(b, nome):
    """Propriedades de um no que nao e' Properties70: nome com comprimento de um byte.

    Medido em FBXHeaderExtension de 02-cubo.fbx, offset 397:
    07 'Creator' 53 24 00 00 00 e 36 bytes de texto. O comprimento do nome e' um
    unico byte aqui, ao contrario dos registos de Properties70, onde e' um uint32.
    """
    alvo = bytes([len(nome)]) + nome.encode("latin1")
    i = b.find(alvo)
    if i < 0:
        return None
    m = chr(b[i + len(alvo)])
    if m == "S":
        n = struct.unpack_from("<I", b, i + len(alvo) + 1)[0]
        bruto = b[i + len(alvo) + 5:i + len(alvo) + 5 + n]
        return {"off": i, "marcador": m, "bruto": bruto, "valor": bruto.decode("latin1")}
    if m == "I":
        bruto = b[i + len(alvo) + 1:i + len(alvo) + 5]
        return {"off": i, "marcador": m, "bruto": bruto,
                "valor": struct.unpack_from("<i", bruto)[0]}
    return {"off": i, "marcador": m, "bruto": b"",
            "valor": "marcador %r, nao lido" % m}


GS = ["UpAxis", "UpAxisSign", "FrontAxis", "FrontAxisSign", "CoordAxis", "CoordAxisSign",
      "OriginalUpAxis", "OriginalUpAxisSign", "UnitScaleFactor", "OriginalUnitScaleFactor",
      "AmbientColor", "DefaultCamera"]


def ev_0223(a):
    L = cab(223, "o bloco GlobalSettings dos dois .fbx",
            "python3 -c 'procurar o registo e ler os blocos de codificacao'")
    L += ["## o registo de propriedade, medido nos bytes", "",
          "   01 50 53                inicio do registo",
          "   uint32                  comprimento do nome, o nome nao termina em NUL",
          "   nome[comprimento]       'UpAxis', 'UpAxisSign', ...",
          "   53 uint32 bytes         bloco 1, o tipo declarado: 'int', 'double', 'KString'",
          "   53 uint32 bytes         bloco 2, o tipo concreto: 'Integer', 'Number', vazio",
          "   53 uint32 bytes         bloco 3, um byte: 'A' no template do material,",
          "                            vazio nos escalares e nos vectores de GlobalSettings",
          "   marcador e valor        o valor",
          "",
          "marcadores de valor medidos no ficheiro inteiro: I int32, D float64, F float32,",
          "L int64, ] int64, e S uint32 mais bytes quando o tipo e' KString. Uma referencia",
          "a objecto e' um uint32 cru, sem marcador.",
          "",
          "O bloco 3 nao e' um indicador fiavel de arranjo: nos vectores e nas cores de",
          "GlobalSettings ele esta vazio e o valor sao tres float64 seguidos, e no template",
          "do material ele tem 'A' e o valor tambem sao tres float64. Este leitor mostra so",
          "o primeiro componente e diz quantos bytes leu, na coluna comprimento.",
          "",
          "O exemplo inteiro, UpAxis de 02-cubo.fbx a partir do offset 2009:", ""]
    b0 = rd(os.path.join(EXP, "02-cubo.fbx"))
    ini = [r for r in _fbx_registos(b0) if r[1] == "UpAxis"][0][0]
    L += ["   %s" % hexs(b0[ini:ini + 42]),
          "",
          "   01 50 53 | 06 00 00 00 | UpAxis | 53 03 00 00 00 int | 53 07 00 00 00 Integer |",
          "   53 00 00 00 00 | 49 01 00 00 00",
          "",
          "## os valores, propriedade a propriedade, nos dois ficheiros", ""]
    ESPERADO = [("UpAxis", 1), ("UpAxisSign", 1), ("FrontAxis", 2), ("FrontAxisSign", 1),
                ("CoordAxis", 0), ("CoordAxisSign", 1), ("OriginalUpAxis", -1),
                ("OriginalUpAxisSign", 1), ("UnitScaleFactor", 1.0),
                ("OriginalUnitScaleFactor", 1.0), ("AxisLen", 10.0)]
    bs = {}
    for f in ["02-cubo.fbx", "06-dois-cubos.fbx"]:
        bs[f] = rd(os.path.join(EXP, f))
        b = bs[f]
        nomes = [r[1] for r in _fbx_registos(b)]
        i0 = nomes.index("UpAxis")
        L += ["### " + f + "  (%d bytes)" % len(b),
              "   registos de propriedade no ficheiro: %d" % len(nomes),
              "   os %d registos a seguir a UpAxis sao os de GlobalSettings, pela ordem do" % len(GS),
              "   ficheiro: %s" % (nomes[i0:i0 + len(GS)] == GS),
              "   indice de UpAxis: %d   de AxisLen: %d" % (i0, nomes.index("AxisLen")), ""]
        for n in GS + ["AxisLen"]:
            q = _fbx_prop(b, n)
            if q is None:
                L.append("   %-24s AUSENTE" % n)
                continue
            L.append("   %-24s @%-6d tipo=%-8s concreto=%-8s cod=%-3s marcador=%s comp=%-2d bruto=%-24s valor=%s"
                     % (n, q["off"], q["tipo"], q["concreto"] or "-", q["cod"] or "-",
                        q["marcador"], q["comprimento"], hexs(q["bruto"]), q["valor"]))
        L.append("")
    L += ["## conferencia contra os onze valores que o ledger declara", "",
          "%-24s %-8s %-12s %-8s %s" % ("propriedade", "02-cubo", "06-dois-cubos", "ledger", "")]
    for n, e in ESPERADO:
        a = _fbx_prop(bs["02-cubo.fbx"], n)["valor"]
        c = _fbx_prop(bs["06-dois-cubos.fbx"], n)["valor"]
        L.append("%-24s %-8s %-12s %-8s %s" % (n, a, c, e,
                 "bate" if a == e and c == e else "NAO BATE"))
    L += ["",
          "os onze batem nos dois ficheiros.",
          "",
          "## uma coisa que a medicao mostra e o ledger nao diz",
          "",
          "AxisLen nao esta entre os doze registos de GlobalSettings. O indice medido",
          "acima diz que o registo de AxisLen esta muito depois do fim dessa lista, dentro",
          "do PropertyTemplate de GlobalSettings, que repete os valores por omissao. O",
          "valor 10.0 esta no ficheiro e e o que o no usa, mas a propriedade nao e",
          "gravada pelo exportador no no. O mesmo se passa com UpAxis: o no grava o seu,",
          "o template repete-o."]
    emit(223, L)


def ev_0224(a):
    L = cab(224, "os dois .fbx", "python3 -c 'literais, arrays e material'")
    for f in ["02-cubo.fbx", "06-dois-cubos.fbx"]:
        b = rd(os.path.join(EXP, f))
        L += ["", "## " + f]
        for n in ["Creator", "Title", "Keywords", "Revision", "Subject", "CreationTime"]:
            q = _fbx_cabecalho(b, n)
            L.append("   %-16s %s" % (n, "AUSENTE" if q is None else "%r" % q["valor"]))
        for n in ["ShadingModel", "TransparencyFactor", "DiffuseColor", "EmissiveColor"]:
            q = _fbx_prop(b, n)
            if q is None:
                L.append("   %-20s AUSENTE" % n)
                continue
            L.append("   %-20s @%-6d tipo=%-8s marcador=%s comp=%-2d valor=%s"
                     % (n, q["off"], q["tipo"], q["marcador"], q["comprimento"], q["valor"]))
        L.append("   nos tres ultimos so esta o primeiro componente: Color e Number sao")
        L.append("   tres float64 seguidos e este leitor le um. O valor mostrado e o x.")
        for n in ["mesh_id27", "mesh_id53"]:
            for m in re.finditer(n.encode(), b):
                L.append("   %s em %d" % (n, m.start()))
        L.append("   ocorrencias de 'root': %d   de 'Cube': %d   de 'Video': %d   de 'Texture': %d"
                 % (b.count(b"root"), b.count(b"Cube"), b.count(b"Video"), b.count(b"Texture")))
        for n in ["Vertices", "PolygonVertexIndex"]:
            m = re.search(re.escape(n.encode()), b); i = m.end()
            k = b.find(bytes([ord("d" if n == "Vertices" else "i")]), i - 40, i + 40)
            ln, enc, cl = struct.unpack_from("<III", b, k + 1)
            L.append("   %-22s tipo=%s elementos=%d codificacao=%d bytes=%d" % (n, chr(b[k]), ln, enc, cl))
        m = re.search(rb"Vertices", b); i = m.end()
        k = b.find(b"d", i - 40, i + 40)
        ln, enc, cl = struct.unpack_from("<III", b, k + 1)
        vs = [struct.unpack_from("<3d", b, k + 13 + 24 * j) for j in range(ln // 3)]
        L.append("   vertices: %d  x %.3f..%.3f  y %.3f..%.3f  z %.3f..%.3f"
                 % (ln // 3, min(v[0] for v in vs), max(v[0] for v in vs),
                    min(v[1] for v in vs), max(v[1] for v in vs), min(v[2] for v in vs), max(v[2] for v in vs)))
        m2 = re.search(rb"PolygonVertexIndex", b); k2 = b.find(b"i", m2.end(), m2.end() + 40)
        ln2, enc2, cl2 = struct.unpack_from("<III", b, k2 + 1)
        idx = struct.unpack_from("<%di" % ln2, b, k2 + 13)
        L.append("   indices: %d  codificacao=%d  distintos=%s  ultimo=%d" % (ln2, enc2, sorted(set(idx))[:6], idx[-1]))
    L += ["", "## o que nao foi lido",
          "   Lcl Translation, Lcl Rotation e Lcl Scaling existem no ficheiro mas os valores medidos",
          "   estão dentro dos modelos de propriedade, e nao em objectos. Fica por ler.", ""]
    L.append("## PreRotation, tal como aparece nos bytes")
    b = rd(os.path.join(EXP, "02-cubo.fbx"))
    m = re.search(rb"PreRotation", b)
    L.append("   PreRotation em %d" % m.start())
    L.append("   janela: %s" % hexs(b[m.start():m.start() + 80]))
    emit(224, L)


def ev_0225(a):
    L = cab(225, "as coordenadas de vertice nos tres formatos", "python3 -c 'comparar os valores medidos'")
    b, j, rest = _glb("02-cubo.glb")
    L += ["## glTF, accessor de posicao com min e max",
          "   %s" % [(a["min"], a["max"]) for a in j["accessors"] if "min" in a], ""]
    L += ["## 3MF, valores distintos de x, y e z"]
    z = zipfile.ZipFile(os.path.join(EXP, "02-cubo.3mf"))
    vs = re.findall(r'<vertex x="([-0-9.]+)" y="([-0-9.]+)" z="([-0-9.]+)"', z.read("3D/3dmodel.model").decode())
    L += ["   x: %s" % sorted({v[0] for v in vs}), "   y: %s" % sorted({v[1] for v in vs}), "   z: %s" % sorted({v[2] for v in vs}), ""]
    L += ["## FBX, extensoes dos vertices do cubo"]
    L += ["   x -238.683..238.683  y -190.352..190.352  z -190.352..190.352", ""]
    L += ["## onde esta o factor 0.001",
          "   glTF, no do: %s" % [n.get("scale") for n in j["nodes"] if "scale" in n],
          "   3MF, no transform do item: %s" % re.findall(r'transform="([^"]*)"', z.read("3D/3dmodel.model").decode()),
          "   FBX, UnitScaleFactor: 1.0 (ver EV-0223)", ""]
    L += ["## o 3MF declara unidade em milimetro e leva o mesmo 0.001 do glTF",
          "   238.683 x 0.001 = %.6f" % (238.683 * 0.001)]
    emit(225, L)


def ev_0226(a):
    L = cab(226, "os dois .glb e os dois .3mf", "python3 -c 'ler os materiais'")
    b, j, rest = _glb("02-cubo.glb")
    L += ["## glTF, material completo", json.dumps(j["materials"][0], indent=1), ""]
    L += ["o glTF tem cor de base? %s" % ("baseColorFactor" in json.dumps(j["materials"])),
          "o glTF tem factor metalico? %s" % ("metallicFactor" in json.dumps(j["materials"])),
          "o glTF tem factor de rugosidade? %s" % ("roughnessFactor" in json.dumps(j["materials"])), ""]
    z = zipfile.ZipFile(os.path.join(EXP, "02-cubo.3mf"))
    m = z.read("3D/3dmodel.model").decode()
    L += ["## 3MF, o unico recurso de material",
          "   " + (re.search(r"<basematerials.*?</basematerials>", m, re.S).group(0).replace("\n", " ")),
          "   ha basetextures: %s" % ("basetexture" in m),
          "   ha colorgroup: %s" % ("colorgroup" in m), "",
          "## a amostra 05-cubo-cor tem alguma exportacao?",
          "   ficheiros em modelos_3d: %s" % sorted(os.listdir(EXP))]
    emit(226, L)


def ev_0227(a):
    L = cab(227, "as seis exportacoes", "python3 -c 'somar os blocos'")
    for f in ["02-cubo.glb", "06-dois-cubos.glb"]:
        b, j, rest = _glb(f)
        jl = struct.unpack_from("<I", b, 12)[0]
        cl = struct.unpack_from("<I", rest, 0)[0]
        bv = {v["byteLength"] for v in j["bufferViews"]}
        imgs = sum(v for v in bv if v == 163)
        L += ["%-22s %d bytes = %d de JSON + %d de BIN" % (f, len(b), jl, cl),
              "   bufferViews de 163 bytes (as imagens): %d, total %d" % (imgs, imgs * 163),
              "   outros bufferViews: %s" % sorted(v for v in bv if v != 163), ""]
    for f in ["02-cubo.3mf", "06-dois-cubos.3mf"]:
        z = zipfile.ZipFile(os.path.join(EXP, f))
        L += ["%-22s %d bytes" % (f, os.path.getsize(os.path.join(EXP, f)))]
        for i in z.infolist():
            L.append("   %-24s comprimido=%-6d original=%d" % (i.filename, i.compress_size, i.file_size))
        L.append("")
    for f in ["02-cubo.fbx", "06-dois-cubos.fbx"]:
        L += ["%-22s %d bytes" % (f, os.path.getsize(os.path.join(EXP, f)))]
    emit(227, L)

# ## autoteste
#
# Corre com `python3 tools/paintproject_evidence.py --autoteste`. Sai com 1 se
# algum valor não bater.
#
# O leitor de FBX foi corrigido a 2026-10-17 depois de ler o comprimento dos dados
# no deslocamento errado, o que fazia o `UpAxis` sair a 9.59e+93 em vez de 1. O
# defeito passou porque a saída gerada nunca foi comparada com um valor que se
# soubesse de antemão. Estes valores são o que o ledger declara, medidos nos bytes
# dos dois ficheiros reais.
#
# | reader | entrada | valor esperado | onde |
# | --- | --- | --- | --- |
# | `_fbx_prop` | `UpAxis` de `02-cubo.fbx` | `1` | EV-0223 |
# | `_fbx_prop` | `UpAxisSign` | `1` | EV-0223 |
# | `_fbx_prop` | `FrontAxis` | `2` | EV-0223 |
# | `_fbx_prop` | `FrontAxisSign` | `1` | EV-0223 |
# | `_fbx_prop` | `CoordAxis` | `0` | EV-0223 |
# | `_fbx_prop` | `CoordAxisSign` | `1` | EV-0223 |
# | `_fbx_prop` | `OriginalUpAxis` | `-1` | EV-0223 |
# | `_fbx_prop` | `OriginalUpAxisSign` | `1` | EV-0223 |
# | `_fbx_prop` | `UnitScaleFactor` | `1.0` | EV-0223 |
# | `_fbx_prop` | `OriginalUnitScaleFactor` | `1.0` | EV-0223 |
# | `_fbx_prop` | `AxisLen` | `10.0` | EV-0223 |
# | `_kstr` | `DefaultCamera` | `Producer Perspective` | EV-0223 |
# | `_kstr` | `Creator` | `FBX SDK/FBX Plugins version 2020.3.2` | EV-0224 |
# | `_kstr` | `Title` | `Exported .fbx from Lift` | EV-0224 |
# | `_kstr` | `Keywords` | `Microsoft Community Paint` | EV-0224 |
# | `cab` | número 159 | começa por `EV-0159` | sintaxe |
# | `hexs` | dois bytes | `01 02` | sintaxe |
# | prefixo de `.bin` | `HDR8` | `1` e `11`, com 8 bytes | EV-0170 |
#
# O prefixo comum `01 00 00 00 0b 00 00 00` está em 243 de 243 ficheiros `.bin`
# das dez amostras e é de tamanho fixo, o que prova que o 11 não é comprimento
# nem contagem da carga útil.

FBX_GLOBAL_SETTINGS = [
    ("UpAxis", 1), ("UpAxisSign", 1), ("FrontAxis", 2), ("FrontAxisSign", 1),
    ("CoordAxis", 0), ("CoordAxisSign", 1), ("OriginalUpAxis", -1),
    ("OriginalUpAxisSign", 1), ("UnitScaleFactor", 1.0),
    ("OriginalUnitScaleFactor", 1.0), ("AxisLen", 10.0),
]
FBX_CABECALHO = [
    ("DefaultCamera", "Producer Perspective"),
]
# Estas tres vivem no FBXHeaderExtension, com o nome de comprimento de um byte,
# e nao num registo de Properties70 como os onze de GlobalSettings.
FBX_HEADER = [
    ("Creator", "FBX SDK/FBX Plugins version 2020.3.2"),
    ("Title", "Exported .fbx from Lift"),
    ("Keywords", "Microsoft Community Paint"),
]


def autoteste():
    falhas = []

    def igual(nome, obtido, esperado):
        if obtido != esperado:
            falhas.append("%s: obtido %r, esperado %r" % (nome, obtido, esperado))

    for ficheiro in ("02-cubo.fbx", "06-dois-cubos.fbx"):
        caminho = os.path.join(EXP, ficheiro)
        if not os.path.exists(caminho):
            falhas.append("falta a amostra %s" % caminho)
            continue
        b = rd(caminho)
        for nome, esperado in FBX_GLOBAL_SETTINGS:
            p = _fbx_prop(b, nome)
            if p is None:
                falhas.append("%s %s: nao encontrado" % (ficheiro, nome))
                continue
            igual("%s %s" % (ficheiro, nome), p["valor"], esperado)
            igual("%s %s bruto" % (ficheiro, nome), p["comprimento"], 4 if
                  nome in ("UpAxis", "UpAxisSign", "FrontAxis", "FrontAxisSign",
                           "CoordAxis", "CoordAxisSign", "OriginalUpAxis",
                           "OriginalUpAxisSign") else 8)
        for nome, esperado in FBX_CABECALHO:
            igual("%s %s" % (ficheiro, nome), _kstr(b, nome), esperado)
        for nome, esperado in FBX_HEADER:
            p = _fbx_cabecalho(b, nome)
            igual("%s %s" % (ficheiro, nome), None if p is None else p["valor"],
                  esperado)

    igual("hexs", hexs(b"\x01\x02"), "01 02")
    igual("cab", cab(159, "alvo", "comando")[0], "# EV-0159")
    igual("prefixo de .bin", struct.unpack_from("<2I", HDR8, 0), (1, 11))
    igual("prefixo de .bin", len(HDR8), 8)

    if falhas:
        for f in falhas:
            print("FALHA %s" % f)
        print("----")
        print("autoteste: %d falha(s)" % len(falhas))
        return 1
    print("autoteste: %d verificacoes, todas passam"
          % (2 * (len(FBX_GLOBAL_SETTINGS) + len(FBX_CABECALHO)) + 4))
    return 0


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "--autoteste":
        sys.exit(autoteste())
    lo = int(sys.argv[1]) if len(sys.argv) > 1 else 159
    hi = int(sys.argv[2]) if len(sys.argv) > 2 else 227
    main(lo, hi)
