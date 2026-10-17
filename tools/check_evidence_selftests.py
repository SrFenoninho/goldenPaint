"""Verifica que todo o script que produz saida bruta tem autoteste.

Porquê: em 2026-10-17 o parser de FBX de `paintproject_evidence.py` leu o
comprimento dos dados no deslocamento errado e produziu duas EVs que nao
sustentavam o que o ledger dizia. Nao foi apanhado porque ninguem comparou a
saida gerada com um valor que soubesse de antemao. O registo esta em
`analysis/registo-regeneracao.md`.

Regra: um script que escreva em `analysis/raw/` tem de ter um autoteste com
valores conhecidos. O autoteste e um bloco marcado com `## autoteste` no proprio
script, que declara os valores que tem de dar.

Como verificar:
1. Extrai de cada `analysis/raw/EV-nnnn.txt` o comando e a origem.
2. Descobre o script a partir do comando e da origem.
3. Se o comando for um REA, o script nao e um ficheiro e nao ha o que testar.
4. Se o comando chamar um script de `tools/` ou `work/scripts/`, esse script
   tem de ter um bloco `## autoteste`.
5. Um ficheiro marcado como reconstrucao na origem nao conta, porque nao foi
   gerado por script.

Uso: python3 tools/check_evidence_selftests.py [raiz]
"""

import re
import sys
from pathlib import Path

BRUTO = Path("analysis/raw")
# `tools/` vem primeiro de propósito: é o sítio versionado, e `work/` é ignorado
# pelo git. Um script que produziu evidência e depois foi copiado para `tools/`
# tem de ser o de `tools/` que se testa.
SCRIPTS = ("tools", "work/scripts")
MARCA = "## autoteste"
REE = re.compile(r"\b(rea|ghidra|hopper|ida)\b", re.I)
SCRIPT = re.compile(r"[\w./-]+\.py\b")


def cabecalho(f):
    """O bloco de comentario inicial, que é onde estão o comando e a origem.

    Devolve None quando o ficheiro não segue a convenção de cabeçalho. Isso
    acontece nos EV da fase 1, que são a saída crua da ferramenta e não têm
    cabeçalho. Não é defeito: é o formato de antes de a convenção existir.
    """
    linhas = []
    for l in f.read_text(encoding="utf-8", errors="replace").splitlines():
        if not l.startswith("#"):
            break
        linhas.append(l.lstrip("# ").strip())
    if not linhas or not linhas[0].startswith("EV-"):
        return None
    return " ".join(linhas)


def scripts_mencionados(texto):
    return [m for m in SCRIPT.findall(texto)]


def tem_autoteste(caminho):
    if not caminho.is_file():
        return False
    return MARCA in caminho.read_text(encoding="utf-8", errors="replace")


def main(raiz):
    raiz = Path(raiz).resolve()
    if not (raiz / BRUTO).is_dir():
        print("analysis/raw nao existe em %s" % raiz)
        return 1

    com_script = []
    reconstruidos = []
    so_rea = []
    sem_cabecalho = []

    for f in sorted((raiz / BRUTO).glob("EV-*.txt")):
        cab = cabecalho(f)
        if cab is None:
            sem_cabecalho.append(f.stem)
            continue
        if "reconstru" in cab.lower():
            reconstruidos.append(f.stem)
            continue
        mencionados = scripts_mencionados(cab)
        if not mencionados:
            if REE.search(cab):
                so_rea.append(f.stem)
            else:
                so_rea.append(f.stem + "?")
            continue
        for s in mencionados:
            # Procura primeiro pelo nome, na ordem de SCRIPTS, para que a cópia
            # versionada em tools/ ganhe à de work/, que o git ignora. Se não
            # houver em lado nenhum, fica o caminho literal para o relatório
            # mostrar que não foi encontrado.
            achado = next((raiz / d / Path(s).name for d in SCRIPTS
                           if (raiz / d / Path(s).name).is_file()), None)
            if achado is None:
                achado = Path(s) if s.startswith("/") else raiz / s
            com_script.append((f.stem, achado))

    print("ficheiros em analysis/raw: %d" % len(list((raiz / BRUTO).glob("EV-*.txt"))))
    print("  sem convencao de cabecalho, formato da fase 1: %d" % len(sem_cabecalho))
    print("  so com chamada ao REA, sem script:               %d" % len(so_rea))
    print("  marcados como reconstrucao:                      %d" % len(reconstruidos))
    print("----")

    por_script = {}
    for ev, c in com_script:
        por_script.setdefault(c.name, []).append((ev, c))

    faltam = 0
    for nome in sorted(por_script):
        entradas = por_script[nome]
        caminho = entradas[0][1]
        ok = tem_autoteste(caminho)
        if not ok:
            faltam += 1
        onde = caminho if caminho.is_file() else "NAO ENCONTRADO"
        print("   %-32s %3d EV(s)  %s  %s"
              % (nome, len(entradas), "com autoteste " if ok else "SEM AUTOTESTE",
                 ""))
    print("----")
    if faltam:
        print("scripts a produzir saida bruta sem autoteste: %d de %d"
              % (faltam, len(por_script)))
        for nome in sorted(por_script):
            caminho = por_script[nome][0][1]
            if not tem_autoteste(caminho):
                print("   %-32s %d EV(s), caminho %s"
                      % (nome, len(por_script[nome]), caminho))
        return 1
    print("todos os scripts com saida bruta tem autoteste: %d de %d"
          % (len(por_script), len(por_script)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))