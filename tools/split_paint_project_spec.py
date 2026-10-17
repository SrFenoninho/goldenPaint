"""Divide paint-project.md em tres specs, sem perder EV nem criterios.

O ficheiro tem 1479 linhas e 54 criterios, e o builder ia ter de ler tudo para
trabalhar na estrutura. A divisao segue o assunto das seccoes, e nao a ordem
das linhas, para que cada spec fique com o texto que a sustenta.

Tres saidas e nao duas, porque a seccao das exportacoes de modelo 3D nao e
estrutura de projecto nem recurso: e a referencia para os formatos publicos, que
sao especificados na fase 2 ponto 4d.

Uso: python3 tools/split_paint_project_spec.py
"""

import re
import subprocess
from pathlib import Path

ORIGEM = Path("specs/formats/paint-project.md")
ESTRUTURA = Path("specs/formats/paint-project-estrutura.md")
RECURSOS = Path("specs/formats/paint-project-recursos.md")
EXPORTACOES = Path("specs/formats/paint-project-exportacoes.md")

# Cabecalhos que vao para a spec de estrutura, por nome exacto.
SECCOES_ESTRUTURA = [
    "Onde está o ficheiro",
    "Quantas entradas e que campos", "O campo `Version`",
    "A relação entre `Name`, `Path` e a pasta no disco",
    "A numeração das pastas de checkpoint", "Os campos booleanos",
    "A entrada de pasta de trabalho", "A pasta de trabalho não tem nome fixo",
    "O momento da escrita", "O que o índice não tem",
    "O prefixo comum dos ficheiros `.bin`", "O `Canvas_N.bin`",
    "Os ficheiros de nó",
    "O índice não é o ficheiro de projecto", "`Thumbnail.png`",
    "Os dois ficheiros que não são de nó nem de recurso",
    "A gravação, o checkpoint e o motor",
    "As cinco amostras por diferença contra a base",
]

# Cabecalhos que vao para a spec de recursos.
SECCOES_RECURSOS = [
    "Os ficheiros de recurso", "`05-cubo-cor`", "`07-sticker`",
]

# Cabecalhos que vao para a spec de exportacoes.
SECCOES_EXPORTACOES = ["As exportações de modelo 3D"]

# Um criterio que cita um ficheiro de recurso vai para a spec de recursos.
RECURSO = re.compile(r"Resources_|`Surfaces|`SurfaceNormals|`Heirarchies|"
                     r"do `Mesh`|do sticker")

# Numeracao dos criterios na origem, de 1 a 54.
CRITERIO_ESTRUTURA = list(range(1, 32)) + list(range(38, 44)) + [46]
CRITERIO_RECURSOS = list(range(32, 38)) + [44, 45]
CRITERIO_EXPORTACOES = list(range(47, 55))


COMMIT_DA_ORIGEM = "65c34de"


def le():
    """A spec de origem.

    Já não está no disco, porque foi removida depois da divisão. Fica no
    histórico, e é de lá que vem, para a divisão ser reproduzível.
    """
    if ORIGEM.exists():
        return ORIGEM.read_text(encoding="utf-8").splitlines()
    antigo = subprocess.run(
        ["git", "show", "%s:%s" % (COMMIT_DA_ORIGEM, ORIGEM)],
        capture_output=True, text=True, check=True)
    return antigo.stdout.splitlines()


def cabecalhos(linhas):
    """Devolve [(nivel, titulo, indice da linha)] para os titulos de nivel 2 e 3.

    As subseccoes sao separadas tambem, porque duas delas, as que medem a cor e
    o sticker, sao do ficheiro de recurso e o resto e da estrutura.
    """
    out = []
    for i, l in enumerate(linhas):
        if l.startswith("## ") or l.startswith("### "):
            out.append((len(l) - len(l.lstrip("#")), l.lstrip("# ").strip(), i))
    return out


def blocos(linhas):
    """Divide o ficheiro em (nivel, titulo, corpo) aos titulos de nivel 2 e 3."""
    limites = cabecalhos(linhas)
    out = []
    for n, (nivel, titulo, ini) in enumerate(limites):
        fim = limites[n + 1][2] if n + 1 < len(limites) else len(linhas)
        out.append((nivel, titulo, linhas[ini + 1:fim]))
    return out


def linhas_da_seccao(blocos_, titulo):
    for _, t, corpo in blocos_:
        if t == titulo:
            return corpo
    raise SystemExit("seccao ausente: %s" % titulo)


def criterios(linhas):
    """[(numero, texto)] dos criterios numerados."""
    out = []
    for l in linhas:
        m = re.match(r"^(\d+)\. (.*)$", l)
        if m and l[:1].isdigit():
            out.append((int(m.group(1)), m.group(2)))
    return out


def tabela_por_topo(linhas):
    """Divide a primeira tabela em (titulo da linha, linhas da linha)."""
    linhas_tab = [l for l in linhas if l.startswith("|")]
    if not linhas_tab:
        return []
    cabecalho = linhas_tab[0]
    ncol = cabecalho.count("|") - 1
    out = []
    for l in linhas_tab[1:]:
        if set(l.replace("|", "").replace(" ", "")) <= {"-", ":"}:
            continue
        celulas = [c.strip() for c in l.strip().strip("|").split("|")]
        celulas += [""] * (ncol - len(celulas))
        out.append((celulas[0], l, celulas))
    return cabecalho, out


def renumera(todos, numeros):
    """Devolve os criterios escolhidos, renumerados a partir de 1."""
    d = dict(todos)
    return ["%d. %s" % (i, d[n]) for i, n in enumerate(numeros, 1)]


def main():
    linhas = le()
    b = blocos(linhas)
    partes = {t: (n, c) for n, t, c in b}

    # Um titulo de nivel 3 pertence ao de nivel 2 que o precede.
    pai = {}
    atual = None
    for nivel, titulo, _ in b:
        if nivel == 2:
            atual = titulo
        else:
            pai[titulo] = atual

    filhos = {}
    for filho, acima in pai.items():
        filhos.setdefault(acima, []).append(filho)

    movidos = set(SECCOES_RECURSOS) | set(SECCOES_EXPORTACOES)

    crit = criterios(linhas_da_seccao(b, "Critérios de aceitação"))
    if len(crit) != 54:
        raise SystemExit("esperava 54 criterios, achei %d" % len(crit))

    cab_contra, linhas_contra = tabela_por_topo(
        linhas_da_seccao(b, "Contradições com o conjunto de amostras"))
    cab_aberto, linhas_aberto = tabela_por_topo(
        linhas_da_seccao(b, "O que fica em aberto"))

    def para_recursos(celulas):
        return bool(RECURSO.search(" ".join(celulas)))

    def para_exportacoes(celulas):
        return bool(re.search(r"3MF|FBX|glTF|\.glb|\.fbx|\.3mf|exporta", " ".join(celulas)))

    def escrever(caminho, titulo, aviso, finalidade, secs, nums_crit, escolhe):
        corpo = ["# %s" % titulo, ""]
        if aviso:
            corpo += ["> %s" % aviso, ""]
        corpo += [
            "Divide-se de `paint-project.md`, que foi spec única até 2026-10-17."
            " As três partes são `paint-project-estrutura.md`,"
            " `paint-project-recursos.md` e `paint-project-exportacoes.md`."
            " As EVs são as mesmas e não mudaram de número, e a numeração dos"
            " critérios recomeça em cada parte.",
            "",
            "## Finalidade",
            "",
        ]
        corpo += finalidade
        corpo.append("")
        ausentes = [t for t in secs if t not in partes]
        if ausentes:
            raise SystemExit("titulos inexistentes: %s" % ausentes)
        for t in secs:
            nivel, texto = partes[t]
            corpo.append("%s %s" % ("#" * nivel, t))
            corpo += texto
            corpo.append("")
            # As subseccoes seguem o pai, menos as que foram movidas para outra
            # spec.
            for f in filhos.get(t, []):
                if f in movidos:
                    continue
                corpo.append("### %s" % f)
                corpo += partes[f][1]
                corpo.append("")
        corpo.append("## Critérios de aceitação")
        corpo.append("")
        corpo += renumera(crit, nums_crit)
        corpo.append("")
        for titulo_tab, linhas_tab, cab in (
                ("Contradições com o conjunto de amostras", linhas_contra, cab_contra),
                ("O que fica em aberto", linhas_aberto, cab_aberto)):
            corpo.append("## %s" % titulo_tab)
            corpo.append("")
            escolhidas = [l for _, l, c in linhas_tab if escolhe(c)]
            if escolhidas:
                corpo += [cab, "| --- | --- | --- |"] + escolhidas
            corpo.append("")
        caminho.write_text("\n".join(corpo).replace("\n\n\n", "\n\n") + "\n",
                           encoding="utf-8")

    escrever(
        ESTRUTURA,
        "Projectos do Paint 3D, estrutura",
        None,
        linhas_da_seccao(b, "Finalidade") + ["", "## Finalidade da medição", ""] +
        linhas_da_seccao(b, "Finalidade da medição"),
        SECCOES_ESTRUTURA,
        CRITERIO_ESTRUTURA,
        lambda c: not para_recursos(c) and not para_exportacoes(c))

    escrever(
        RECURSOS,
        "Projectos do Paint 3D, recursos de cena",
        "**Fora do âmbito da fase 3, salvo decisão tua.** A fase 3 implementa a"
        " estrutura, que é o que o motor grava e o que o utilizador vê. O que"
        " está aqui fica escrito e medido, mas não se constrói nada a partir"
        " disto sem a tua decisão.",
        [
            "O Paint 3D grava, para cada nó de cena com textura, cinco ficheiros"
            " `Resources_*`. São eles que fazem um cubo ocupar 7,9 MB em vez de"
            " 682 bytes de geometria, porque o número de elementos é por texel e"
            " não por vértice.",
            "",
            "Esta spec cobre os quatro tipos de recurso que há nas amostras:"
            " `Resources_Mesh_<id>`, `Resources_Surfaces_N`,"
            " `Resources_SurfaceNormals_N` e `Resources_Heirarchies_N`.",
            "",
            "Fica por decidir o que se faz com eles. O que se sabe está medido e"
            " o que não se sabe está na secção do que fica em aberto, com a"
            " tentativa que foi feita.",
        ],
        SECCOES_RECURSOS,
        CRITERIO_RECURSOS,
        para_recursos)

    escrever(
        EXPORTACOES,
        "Projectos do Paint 3D, exportações de modelo 3D",
        "Isto não é estrutura de projecto nem recurso. É a medição do que o Paint"
        " 3D escreve quando exporta, e serve de referência às specs dos formatos"
        " públicos, que são da fase 2 ponto 4d e ainda não foram escritas.",
        [
            "O Paint 3D exporta em três formatos e a caixa de exportação não"
            " oferece opções: só o nome e o tipo. O que sai é medido aqui em seis"
            " ficheiros, das amostras `02-cubo` e `06-dois-cubos`.",
            "",
            "O que interessa ao verificador é o que é típico do Paint 3D e não o"
            " que a especificação pública de cada formato diz, porque é o"
            " primeiro que a implementação tem de reproduzir.",
        ],
        SECCOES_EXPORTACOES,
        CRITERIO_EXPORTACOES,
        para_exportacoes)

    for p in (ESTRUTURA, RECURSOS, EXPORTACOES):
        novas = p.read_text(encoding="utf-8").splitlines()
        print("%-46s %4d linhas  %2d critérios"
              % (p.name, len(novas), len(criterios(novas))))


if __name__ == "__main__":
    main()