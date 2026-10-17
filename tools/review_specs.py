import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from check_pt_accents import varre

FERRAMENTA = re.compile(r"\b(FUN_|DAT_|local_|param_)")
TOKEN = re.compile(r"`?Token\s*`?0x[0-9a-fA-F]{8}`?")
ENDERECO = re.compile(r"0x[0-9a-fA-F]{9,16}\b")


def specs_alvo(raiz):
    specs = []
    for pasta in ("specs/api/*.md", "specs/formats/*.md", "specs/*.md"):
        specs.extend(Path(raiz).glob(pasta))
    return [p for p in sorted(set(specs))
            if p.name not in ("README.md", "PROMPT.md")]


def main(raiz):
    specs = specs_alvo(raiz)
    falhas = 0
    for spec in specs:
        texto = spec.read_text(encoding="utf-8")
        problemas = []

        n = varre(spec)
        if sum(n.values()):
            problemas.append("acentos %d: %s" % (
                sum(n.values()), " ".join("%s=%d" % kv for kv in sorted(n.items()))))

        for nome, rx in (("ferramenta", FERRAMENTA), ("token", TOKEN),
                         ("endereco", ENDERECO)):
            hits = rx.findall(texto)
            if hits:
                problemas.append("%s %d" % (nome, len(hits)))

        if "Crit" not in texto or "ceita" not in texto:
            problemas.append("sem secao de criterios de aceitacao")

        if problemas:
            falhas += 1
            print("REPROVADA  %s" % spec.name)
            for p in problemas:
                print("            %s" % p)
        else:
            print("passa      %s" % spec.name)
    print("----")
    print("%d de %d specs reprovadas" % (falhas, len(specs)))
    return 1 if falhas else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))