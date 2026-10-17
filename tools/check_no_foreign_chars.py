"""Detecta caracteres de escrita fora do alfabeto latino em specs/ e src/.

Porquê: texto em mandarim, japonês ou coreano num ficheiro do projecto indica
conteúdo colado de fora ou de um resumo de ferramenta, e não deve chegar a uma
spec nem a código. O relatório de um ciclo anterior tinha um carácter perdido
deste tipo, por isso o teste ficou no gate.

Cobre os blocos Unicode de CJK, hangul, kana,.fullwidth, e o ruído do plano privado
e os controladores que aparecem em copypaste.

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
ALVO = ("*.md", "*.cpp", "*.h", "*.hpp", "*.c", "*.py", "*.qml", "*.txt",
        "CMakeLists.txt")


def varre(ficheiro):
    texto = ficheiro.read_text(encoding="utf-8", errors="replace")
    achados = []
    for numero, linha in enumerate(texto.splitlines(), 1):
        for m in list(PADRAO.finditer(linha)) + list(CONTROL.finditer(linha)):
            c = m.group(0)
            nome = unicodedata.name(c, "?")
            achados.append((numero, m.start(), "U+%04X" % ord(c), nome, linha[max(0, m.start()-30):m.start()+30]))
    return achados


def ficheiros(raiz):
    for pasta in ("specs", "src", "tests", "tools", "docs"):
        base = Path(raiz) / pasta
        if not base.exists():
            continue
        for p in base.rglob("*"):
            if p.is_file() and (p.name in ALVO or p.suffix.lstrip(".") in
                                {a.strip("*. ") for a in ALVO}):
                if "__pycache__" in p.parts:
                    continue
                yield p


def main(raiz):
    total = 0
    for f in ficheiros(raiz):
        achados = varre(f)
        if not achados:
            continue
        total += len(achados)
        print("%s" % f)
        for numero, coluna, codigo, nome, janela in achados[:10]:
            print("   linha %d coluna %d  %s %s" % (numero, coluna, codigo, nome))
            print("      ...%s..." % janela.strip())
    print("----")
    print("caracteres fora do alfabeto latino: %d" % total)
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))