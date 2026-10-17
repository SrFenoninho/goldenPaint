"""Actualiza o campo "Usado em" do ledger para as specs onde a EV e citada.

O ledger aponta cada EV para a spec que a sustenta. Quando uma spec e dividida,
o ponteiro fica velho, e a regra do projecto e que uma EV citada sustenta a
frase onde aparece, portanto o caminho tem de dizer a verdade.

Este script le as specs e reescreve so o campo "Usado em" das entradas cujo
EV aparece em specs/formats/*.md. Nao toca em mais nada do ledger.

Uso: python3 tools/fix_ledger_refs.py
"""

import re
import subprocess
import sys
from pathlib import Path

LEDGER = Path("analysis/ledger-paintproject.md")
SPECS = sorted(Path("specs/formats").glob("*.md"))


def onde_e_citada(ev):
    """Os ficheiros de spec que citam a EV, em ordem de nome."""
    return [p.name for p in SPECS if ev in p.read_text(encoding="utf-8")]


def main():
    if not LEDGER.exists():
        print("%s nao existe" % LEDGER)
        return 1
    texto = LEDGER.read_text(encoding="utf-8")
    linhas = texto.splitlines()
    fora = []
    mudados = 0

    for i, linha in enumerate(linhas):
        m = re.match(r"^## (EV-\d{4})$", linha)
        if m:
            fora.append(m.group(1))
            continue
        if not linha.startswith("- Usado em:"):
            continue
        if not fora:
            raise SystemExit("campo Usado em sem EV na linha %d" % (i + 1))
        alvos = onde_e_citada(fora[-1])
        if not alvos:
            fora.append("SEM ESPEC")
            continue
        novo = "- Usado em: %s" % ", ".join("`specs/formats/%s`" % a for a in alvos)
        if novo != linha:
            linhas[i] = novo
            mudados += 1

    LEDGER.write_text("\n".join(linhas) + "\n", encoding="utf-8")

    sem = [e for e in fora if e == "SEM ESPEC"]
    print("entradas: %d" % len([e for e in fora if e != "SEM ESPEC"]))
    print("ponteiros reescritos: %d" % mudados)
    print("EVs sem nenhuma spec: %s" % (sem or "nenhuma"))
    return 1 if sem else 0


if __name__ == "__main__":
    sys.exit(main())