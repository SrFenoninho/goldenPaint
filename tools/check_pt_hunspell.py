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
    """As palavras que o hunspell recusa.

    O `hunspell -d` quer a base, sem extensão, porque procura o `.dic` e o
    `.aff` ao lado. Passar o caminho com `.dic` faz o hunspell queixar-se no
    erro padrão e devolver lista vazia, o que parece um-projecto sem erros de
    ortografia. Por isso o código de saída e o erro são verificados, e um
    hunspell que não respondeu conta como falha e não como texto limpo.
    """
    if not lista:
        return set()
    r = subprocess.run(["hunspell", "-d", dicionario, "-l"],
                       input="\n".join(sorted(lista)),
                       capture_output=True, text=True)
    if r.returncode != 0 or r.stderr.strip():
        raise SystemExit(
            "o hunspell nao respondeu com o dicionario %s\n%s"
            % (dicionario, r.stderr.strip()
               or "codigo de saida %d sem mensagem" % r.returncode))
    return set(r.stdout.split())


PASTAS = ("specs", "docs", "analysis", ".opencode")
EXTENSOES = frozenset(("md", "py", "qml", "txt", "json"))
BRUTO = "analysis/raw"


def alvo(raiz, caminhos):
    """Os ficheiros a varrer.

    Sem caminhos, varre os ficheiros de texto do projecto. `analysis/raw` fica
    de fora, porque guarda saída de decompilador e de ferramentas, e aí uma
    palavra estranha é dado medido e não escrita errada.
    """
    if caminhos:
        for c in caminhos:
            p = Path(c)
            yield from ([p] if p.is_file() else sorted(p.rglob("*")))
        return
    vistos = set()
    for pasta in PASTAS:
        base = raiz / pasta
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            rel = p.relative_to(raiz).as_posix()
            if rel == BRUTO or rel.startswith(BRUTO + "/"):
                continue
            if rel in vistos or not p.is_file():
                continue
            if p.suffix.lstrip(".").lower() in EXTENSOES:
                vistos.add(rel)
                yield p


def main(dicionario, caminhos):
    raiz = Path(".").resolve()
    ficheiros = [p for p in alvo(raiz, caminhos) if p.is_file()]
    palavras = prosa(ficheiros)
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
    print("ficheiros varridos: %d" % len(ficheiros))
    print("palavras distintas: %d" % len(palavras))
    print("palavras rejeitadas: %d, com correccao viavel: %d"
          % (len(candidatas), len(fixes)))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2:])