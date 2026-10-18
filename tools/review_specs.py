import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from check_pt_accents import varre

FERRAMENTA = re.compile(r"\b(FUN_|DAT_|local_|param_)")
TOKEN = re.compile(r"`?Token\s*`?0x[0-9a-fA-F]{8}`?")
ENDERECO = re.compile(r"0x[0-9a-fA-F]{9,16}\b")
EV_CITADA = re.compile(r"\bEV-\d{4}\b")
EV_ENTRADA = re.compile(r"^#+\s*(EV-\d{4})\b", re.M)


def evs_registadas(raiz):
    ledgers = sorted(Path(raiz).glob("analysis/ledger*.md"))
    if not ledgers:
        return None
    return {ev for f in ledgers
            for ev in EV_ENTRADA.findall(f.read_text(encoding="utf-8"))}


def specs_alvo(raiz):
    specs = []
    for pasta in ("specs/api/*.md", "specs/formats/*.md", "specs/ui/*.md", "specs/*.md"):
        specs.extend(Path(raiz).glob(pasta))
    return [p for p in sorted(set(specs))
            if p.name not in ("README.md", "PROMPT.md")]


def main(raiz):
    specs = specs_alvo(raiz)
    registadas = evs_registadas(raiz)
    if registadas is None:
        print("AVISO      sem analysis/ledger*.md, existencia das EV nao verificada")
    falhas = 0
    for spec in specs:
        texto = spec.read_text(encoding="utf-8")
        problemas = []

        if registadas is not None:
            em_falta = sorted(set(EV_CITADA.findall(texto)) - registadas)
            if em_falta:
                problemas.append("ev inexistente %d: %s" % (
                    len(em_falta), " ".join(em_falta)))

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


# ## autoteste
# Corre com `python3 tools/review_specs.py --autoteste`. Uma spec que cita uma
# EV sem entrada no ledger tem de reprovar, e a mesma spec sem essa EV passa.
def autoteste():
    import contextlib
    import io
    import tempfile
    falhas = []
    for citadas, esperado in (("EV-0001 e EV-9999", 1), ("EV-0001", 0)):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "specs/formats").mkdir(parents=True)
            (Path(d) / "analysis").mkdir()
            (Path(d) / "analysis/ledger-x.md").write_text("## EV-0001\n")
            (Path(d) / "specs/formats/x.md").write_text(
                "Valor 4 (%s).\n\n## Critérios de aceitação\n" % citadas)
            saida = io.StringIO()
            with contextlib.redirect_stdout(saida):
                obtido = main(d)
            if obtido != esperado or (esperado and "EV-9999" not in saida.getvalue()):
                falhas.append(citadas)
    print("autoteste: %s" % ("%d falha(s)" % len(falhas) if falhas else "ok"))
    return 1 if falhas else 0


if __name__ == "__main__":
    if sys.argv[1:] == ["--autoteste"]:
        sys.exit(autoteste())
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))