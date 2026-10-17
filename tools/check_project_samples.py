"""Confere as amostras de projeto contra o SHA256SUMS.txt.

Escrita porque o `sha256sum -c` do sistema traduz a saida e nao distingue o
`FALHA` de um nome de ficheiro que acontece conter essas letras.

Uso: python3 tools/check_project_samples.py [raiz-das-amostras]
"""

import hashlib
import sys
from pathlib import Path

CHUNK = 1 << 20


def normaliza(nome):
    """O ficheiro pode ter barras de Windows ou de Unix."""
    return nome.strip().replace("\\", "/").lstrip("./")


def digere(caminho):
    h = hashlib.sha256()
    with caminho.open("rb") as fh:
        for bloco in iter(lambda: fh.read(CHUNK), b""):
            h.update(bloco)
    return h.hexdigest()


def main(raiz):
    raiz = Path(raiz)
    lista = raiz / "SHA256SUMS.txt"
    if not lista.exists():
        print("SHA256SUMS.txt nao encontrado em %s" % raiz)
        return 1
    linhas = [l for l in lista.read_text(encoding="utf-8").splitlines() if l.strip()]
    erros = []
    faltam = []
    vistos = set()
    for linha in linhas:
        esperado, _, nome = linha.partition("  ")
        if not esperado or not nome:
            # separador de um espaco so, ou tabs
            partes = linha.split(None, 1)
            if len(partes) != 2:
                erros.append((linha, "linha malformada"))
                continue
            esperado, nome = partes
        rel = normaliza(nome)
        vistos.add(rel)
        caminho = raiz / rel
        if not caminho.exists():
            faltam.append(rel)
            continue
        obtido = digere(caminho)
        if obtido != esperado.strip().lower():
            erros.append((rel, "esperado %s obtido %s" % (esperado.strip()[:16], obtido[:16])))
    presentes = {p.relative_to(raiz).as_posix()
                 for p in raiz.rglob("*") if p.is_file()}
    extra = sorted(presentes - vistos)
    print("linhas na lista: %d" % len(linhas))
    print("confirmados:      %d" % (len(linhas) - len(erros) - len(faltam)))
    print("hash diferente:   %d" % len(erros))
    print("ausentes:         %d" % len(faltam))
    print("nao listados:     %d" % len(extra))
    for nome, porque in erros[:10]:
        print("   ERRO  %s  %s" % (nome, porque))
    for nome in faltam[:10]:
        print("   FALTA %s" % nome)
    for nome in extra[:10]:
        print("   EXTRA %s" % nome)
    print("----")
    print("conferencia: %s" % ("falha" if (erros or faltam) else "tudo coincide"))
    return 1 if (erros or faltam) else 0


if __name__ == "__main__":
    raiz = sys.argv[1] if len(sys.argv) > 1 else "."
    sys.exit(main(raiz))