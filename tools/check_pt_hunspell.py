import re
import subprocess
import sys
from pathlib import Path

ACENTOS = "áàâãéêíóôõúüç"
CODIGO = re.compile(r"`[^`]*`|```.*?```", re.S)
IDENT = re.compile(r"^\s*[\w.]+\s*$")
PLURAL = {"oes": "ões", "aos": "ãos", "eis": "éis", "ois": "óis", "ais": "áis"}


def prosa(caminhos):
    palavras = set()
    for p in caminhos:
        t = CODIGO.sub(
            lambda m: " " if IDENT.match(m.group(0).strip("`").strip()) else m.group(0),
            p.read_text(encoding="utf-8"))
        palavras.update(re.findall(r"\b\w{2,}\b", t.lower()))
    return palavras


def variantes(palavra):
    for i in range(len(palavra) + 1):
        for a in ACENTOS:
            yield palavra[:i] + a + palavra[i:]
    for errado, certo in PLURAL.items():
        if palavra.endswith(errado):
            yield palavra[: -len(errado)] + certo


def rejeitadas(dicionario, lista):
    r = subprocess.run(["hunspell", "-d", dicionario, "-l"],
                       input="\n".join(sorted(lista)),
                       capture_output=True, text=True)
    return set(r.stdout.split())


def main(dicionario):
    palavras = prosa(sorted(Path("specs/api").glob("*.md")))
    candidatas = {w for w in palavras if re.fullmatch(r"[a-z]{3,20}", w)}
    invalidas_origem = rejeitadas(dicionario, candidatas)
    candidatas = invalidas_origem
    todas = {v for w in candidatas for v in variantes(w) if v != w}
    invalidas = rejeitadas(dicionario, todas)
    fixes = {}
    for w in sorted(candidatas):
        achados = sorted(v for v in variantes(w) if v != w and v not in invalidas)
        if achados:
            fixes[w] = achados
    for w, achados in fixes.items():
        print("%-26s -> %s" % (w, ", ".join(achados[:4])))
    print("----")
    print("palavras rejeitadas: %d, com correccao viavel: %d"
          % (len(candidatas), len(fixes)))


if __name__ == "__main__":
    main(sys.argv[1])