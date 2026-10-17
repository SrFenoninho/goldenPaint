import re
import sys
from pathlib import Path

MARCAS = ("núcleo", "UI", "fora de âmbito")
RE = "|".join(MARCAS)

# As cinco specs usam quatro formatos de marca diferentes. Cada especificador
# devolve a lista de tipos declarados e a lista de marcas, e o script casa as
# duas para contar. A contagem tem de fechar nos dois lados, senão o formato da
# spec mudou e o script diz que não percebe.

CABECALHO = re.compile(r"^Marca `?(%s)`?\. " % RE)
FAMILIA = re.compile(r"^### .*\((%s)\)\s*$" % RE)
MEMBRO = re.compile(r"^(interface|classe|enumeração|delegado|estrutura|final), (%s)\." % RE)
TABELA_BOLD = re.compile(r"^\|\s*`[^`]+`[^|]*\|\s*\*\*(%s)\*\*\s*\|" % RE)
TABELA_COL = re.compile(r"^\|\s*`[^`]+`[^|]*\|\s*`(%s)`\s*\|" % RE)
NOME = re.compile(r"^\|\s*`([^`]+)`")


def spec_cabecalho(linhas):
    """CoreEngine: um `#### Tipo` seguido de `Marca `x`. Forma: ...`."""
    pares, soltos = [], []
    for i, l in enumerate(linhas, 1):
        m = re.match(r"^#### (\S+)\s*$", l)
        if m:
            soltos.append((i, m.group(1)))
            continue
        m = CABECALHO.match(l)
        if m and soltos:
            pares.append((soltos[-1][0], soltos[-1][1], m.group(1)))
    return pares


def spec_familia(linhas):
    """ViewModel: `### Familia `X` (marca)` e, tres linhas abaixo, `interface, marca.`"""
    pares = []
    for i, l in enumerate(linhas, 1):
        m = FAMILIA.match(l)
        if m:
            nome = re.search(r"`([^`]+)`", l)
            pares.append((i, nome.group(1) if nome else "", m.group(1)))
            continue
        m = MEMBRO.match(l)
        if m:
            pares.append((i, "", m.group(2)))
    return pares


def conta_declarados(linhas, formato):
    """Tipos declarados pela syntaxe de titulo, para conferir com as marcas."""
    if formato == "cabeçalho Marca":
        return sum(1 for l in linhas if re.match(r"^#### \S+\s*$", l))
    if formato == "família e membro":
        subtipos = sum(1 for l in linhas if re.match(r"^#### `[^`]+`\s*$", l))
        familias = sum(1 for l in linhas if FAMILIA.match(l))
        return subtipos + familias
    n = 0
    for l in linhas:
        if not l.startswith("|"):
            continue
        if NOME.match(l) and "---" not in l and "Tipo |" not in l:
            celulas = [c.strip() for c in l.strip().strip("|").split("|")]
            if any(c.strip("*`") in MARCAS for c in celulas[1:]):
                n += 1
    return n


def spec_tabela(linhas):
    """CommonUtils, PaintStudio e ViewElements: tabela com coluna de marca."""
    pares = []
    for i, l in enumerate(linhas, 1):
        if not l.startswith("|"):
            continue
        nome = NOME.match(l)
        if not nome:
            continue
        for rx in (TABELA_BOLD, TABELA_COL):
            m = rx.match(l)
            if m:
                pares.append((i, nome.group(1), m.group(1)))
                break
        else:
            # ViewElements tem a marca na quarta coluna, depois de Natureza e Base.
            celulas = [c.strip() for c in l.strip().strip("|").split("|")]
            for celula in celulas[1:]:
                alvo = celula.strip("*`")
                if alvo in MARCAS:
                    pares.append((i, nome.group(1), alvo))
                    break
    return pares


def deteta(linhas):
    if any(CABECALHO.match(l) for l in linhas):
        return spec_cabecalho, "cabeçalho Marca"
    if any(FAMILIA.match(l) or MEMBRO.match(l) for l in linhas):
        return spec_familia, "família e membro"
    if any(TABELA_BOLD.match(l) or TABELA_COL.match(l) for l in linhas):
        return spec_tabela, "tabela de tipos"
    if any("**%s**" % m in l for l in linhas for m in MARCAS):
        return spec_tabela, "tabela de tipos"
    return None, "desconhecido"


def main(raiz):
    specs = [p for p in sorted(Path(raiz).glob("specs/api/*.md"))
             if p.name != "README.md"]
    falhas = 0
    total_tipos = total_marcados = 0
    for spec in specs:
        linhas = spec.read_text(encoding="utf-8").splitlines()
        fn, formato = deteta(linhas)
        if fn is None:
            print("%s\n   formato: desconhecido" % spec.name)
            falhas += 1
            continue
        pares = fn(linhas)
        contagem = {m: sum(1 for _, _, x in pares if x == m) for m in MARCAS}
        tipos = conta_declarados(linhas, formato)
        total_tipos += tipos
        total_marcados += len(pares)
        print("%s\n   formato: %s" % (spec.name, formato))
        print("   tipos declarados: %d, marcas: %d -> %s"
              % (tipos, len(pares),
                 ", ".join("%s=%d" % (k, contagem[k]) for k in MARCAS)))
        if tipos != len(pares):
            falhas += 1
            print("   DIVERGE: %d declarados contra %d marcas" % (tipos, len(pares)))
    print("----")
    print("total: %d tipos declarados, %d marcas, %d specs com problema"
          % (total_tipos, total_marcados, falhas))
    return 1 if falhas else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))