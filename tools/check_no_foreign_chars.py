"""Detecta caracteres de escrita fora do alfabeto latino no projecto.

Porquê: texto em mandarim, japonês ou coreano num ficheiro do projecto indica
conteúdo colado de fora ou de um resumo de ferramenta, e não deve chegar a uma
spec nem a código. Um relatório de um ciclo anterior tinha um carácter perdido
deste tipo, por isso o teste ficou no gate.

Cobre os blocos Unicode de CJK, hangul, kana, fullwidth, e o ruído do plano
privado e os controladores que aparecem em copypaste.

Cobre specs/, src/, tests/, tools/, docs/ e analysis/, com as extensões de
texto do projecto.

`analysis/raw/` é varrido à parte e o resultado é contado no mesmo total. Aí
guarda saída de decompilador e extração de literais do alvo, e um carácter de
fora seria dado medido e não contaminação, mas o facto de estar varrido
aparece no relatório para a exclusão não ser um ponto cego.

Uso: python3 tools/check_no_foreign_chars.py [raiz]
"""

import re
import sys
import unicodedata
from pathlib import Path

PADRAO = re.compile(
    "["
    "\u2e80-\u2eff"   # radicals CJK
    "\u3000-\u303f"   # pontuação CJK
    "\u3040-\u30ff"   # kana
    "\u3100-\u312f"   # hangul jamo
    "\u3130-\u318f"   # compatibilidade hangul
    "\u3400-\u4dbf"   # CJK extensão A
    "\u4e00-\u9fff"   # CJK unificado
    "\ua960-\ua97f"   # hangul jamo estendido
    "\uac00-\ud7af"   # hangul silabas
    "\uf900-\ufaff"   # compatibilidade CJK
    "\ufe30-\ufe4f"   # formas de compatibilidade
    "\uff00-\uffef"   # fullwidth
    "\ue000-\uf8ff"   # plano privado
    "\U000f0000-\U0010ffff"  # planos suplementares
    "]")
CONTROL = re.compile(r"[\x00-\x08\x0b\x0c\x0e-\x1f\x7f]")

EXTENSOES = frozenset(("md", "cpp", "h", "hpp", "c", "py", "qml", "txt", "json"))
PASTAS = ("specs", "src", "tests", "tools", "docs", "analysis")
BRUTO = "analysis/raw"


def varre(ficheiro):
    """Devolve as ocorrencias de caracteres proibidos, por linha e coluna."""
    texto = ficheiro.read_text(encoding="utf-8", errors="replace")
    achados = []
    for numero, linha in enumerate(texto.splitlines(), 1):
        for m in list(PADRAO.finditer(linha)) + list(CONTROL.finditer(linha)):
            achados.append((numero, m.start(), m.group(0)))
    return achados


def texto_do_projecto(raiz):
    """Ficheiros de texto do projecto, sem os ficheiros brutos de análise."""
    for pasta in PASTAS:
        base = raiz / pasta
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            rel = p.relative_to(raiz).as_posix()
            if rel == BRUTO or rel.startswith(BRUTO + "/"):
                continue
            if p.is_file() and p.suffix.lstrip(".").lower() in EXTENSOES:
                yield p


def ficheiros_brutos(raiz):
    base = raiz / BRUTO
    if not base.is_dir():
        return
    for p in sorted(base.rglob("*")):
        if p.is_file() and p.suffix.lstrip(".").lower() in EXTENSOES:
            yield p


def imprime(raiz, ficheiros, por_ficheiro, total):
    for f in ficheiros:
        achados = varre(f)
        if not achados:
            continue
        total[0] += len(achados)
        print("%s" % f.relative_to(raiz))
        if por_ficheiro > 1:
            print("   %d ocorrencias" % len(achados))
        texto = f.read_text(encoding="utf-8", errors="replace").splitlines()
        for numero, coluna, c in achados[:por_ficheiro]:
            linha = texto[numero - 1]
            janela = linha[max(0, coluna - 30):coluna + 30].strip()
            print("   linha %d coluna %d  U+%04X %s"
                  % (numero, coluna, ord(c), unicodedata.name(c, "?")))
            print("      ...%s..." % janela)


def main(raiz):
    raiz = Path(raiz).resolve()
    total = [0]

    imprime(raiz, texto_do_projecto(raiz), 10, total)
    n_bruto = len(list(ficheiros_brutos(raiz)))
    imprime(raiz, ficheiros_brutos(raiz), 3, total)

    print("----")
    print("caracteres fora do alfabeto latino: %d" % total[0])
    print("ficheiros de texto varridos: %d, dos quais %d brutos de análise"
          % (len(list(texto_do_projecto(raiz))) + n_bruto, n_bruto))
    return 1 if total[0] else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))