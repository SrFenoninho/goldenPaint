import re
import sys
from pathlib import Path

ACENTOS = {
    "nucleo": "núcleo",
    "nucleos": "núcleos",
    "metodo": "método",
    "metodos": "métodos",
    "criterio": "critério",
    "criterios": "critérios",
    "ambito": "âmbito",
    "superficie": "superfície",
    "codigo": "código",
    "codigos": "códigos",
    "numero": "número",
    "numeros": "números",
    "proprio": "próprio",
    "propria": "própria",
    "proprios": "próprios",
    "proprias": "próprias",
    "analise": "análise",
    "analises": "análises",
    "nao": "não",
    "sao": "são",
    "tambem": "também",
    "ate": "até",
    "ha": "há",
    "ja": "já",
    "apos": "após",
    "alem": "além",
    "indice": "índice",
    "indices": "índices",
    "funcao": "função",
    "funcoes": "funções",
    "opcao": "opção",
    "opcoes": "opções",
    "versao": "versão",
    "versoes": "versões",
    "sessao": "sessão",
    "sessoes": "sessões",
    "descricao": "descrição",
    "definicao": "definição",
    "informacao": "informação",
    "informacoes": "informações",
    "observacao": "observação",
    "configuracao": "configuração",
    "operacao": "operação",
    "implementacao": "implementação",
    "publicacao": "publicação",
    "sintese": "síntese",
    "declaracao": "declaração",
    "implementacoes": "implementações",
    "semanticas": "semânticas",
    "validas": "válidas",
    "expoe": "expõe",
    "so": "só",
    "referencias": "referências",
    "aceitacao": "aceitação",
    "afirmacao": "afirmação",
    "apresentacao": "apresentação",
    "atraves": "através",
    "assincrono": "assíncrono",
    "assincronos": "assíncronos",
    "camara": "câmera",
    "comeca": "começa",
    "comecado": "começado",
    "conclusao": "conclusão",
    "consequencia": "consequência",
    "constroi": "constrói",
    "conteudo": "conteúdo",
    "correcao": "correção",
    "destinacao": "destinação",
    "dimensoes": "dimensões",
    "distincao": "distinção",
    "divergencias": "divergências",
    "enderecos": "endereços",
    "enumeracao": "enumeração",
    "enumeracoes": "enumerações",
    "espaco": "espaço",
    "especificacao": "especificação",
    "estao": "estão",
    "excluido": "excluído",
    "fiavel": "fiável",
    "gravavel": "gravável",
    "heranca": "herança",
    "indicacao": "indicação",
    "instancia": "instância",
    "ligacoes": "ligações",
    "mantem": "mantém",
    "maximo": "máximo",
    "minimo": "mínimo",
    "mudanca": "mudança",
    "necessaria": "necessária",
    "numeracao": "numeração",
    "numerico": "numérico",
    "observacao": "observação",
    "observacoes": "observações",
    "omissao": "omissão",
    "posicao": "posição",
    "razao": "razão",
    "saida": "saída",
    "servico": "serviço",
    "systematica": "sistemática",
    "testaveis": "testáveis",
    "transferencia": "transferência",
    "util": "útil",
    "verificacao": "verificação",
    "unico": "único",
    "modulo": "módulo",
    "modulos": "módulos",
    "area": "área",
    "areas": "áreas",
    "asincrono": "assíncrono",
    "asincronos": "assíncronos",
    "sequencia": "sequência",
    "experiencia": "experiência",
    "politica": "política",
    "logica": "lógica",
    "estatistica": "estatística",
    "automatica": "automática",
    "automatico": "automático",
    "automaticamente": "automaticamente",
    "basico": "básico",
    "basica": "básica",
    "generico": "genérico",
    "generica": "genérica",
    "unico": "único",
    "modulo": "módulo",
    "modulos": "módulos",
    "area": "área",
    "areas": "áreas",
    "unica": "única",
    "ultimo": "último",
    "ultima": "última",
    "util": "útil",
    "possivel": "possível",
    "impossivel": "impossível",
    "ausencia": "ausência",
    "presenca": "presença",
    "ciencia": "ciência",
    "consciencia": "consciência",
    "diferenca": "diferença",
    "consequencia": "consequência",
    "consequencias": "consequências",
    "frequencia": "frequência",
    "semantica": "semântica",
    "pratica": "prática",
    "pratico": "prático",
    "teorica": "teórica",
    "teorico": "teórico",
    "grafico": "gráfico",
    "logico": "lógico",
    "logica": "lógica",
    "geometrico": "geométrico",
    "parametro": "parâmetro",
    "parametros": "parâmetros",
    "simetrico": "simétrico",
    "assimetrico": "assimétrico",
    "formula": "fórmula",
    "formulas": "fórmulas",
}

CODIGO = re.compile(r"`[^`]*`|```.*?```", re.S)
IDENTIFICADOR = re.compile(r"^\s*[\w.]+[\w.]*\s*$")
PALAVRA = re.compile(r"\b(%s)\b" % "|".join(sorted(ACENTOS, key=len, reverse=True)))


def sem_codigo(texto):
    """Mascara spans de codigo inline sem espaco, que sao identificadores.

    Spans com espaco, como ` | metodo | `, sao etiquetas de tabela e contam como
    prosa.
    """

    def mascara(m):
        conteudo = m.group(0)
        interno = conteudo.strip("`").strip()
        if not interno or IDENTIFICADOR.match(interno):
            return " " * len(conteudo)
        return conteudo

    return CODIGO.sub(mascara, texto)


def varre(caminho):
    texto = sem_codigo(caminho.read_text(encoding="utf-8"))
    contagem = {}
    for m in PALAVRA.finditer(texto):
        contagem[m.group(1)] = contagem.get(m.group(1), 0) + 1
    return contagem


def corrige(caminho):
    texto = caminho.read_text(encoding="utf-8")
    original = texto
    for errado in sorted(ACENTOS, key=len, reverse=True):
        certo = ACENTOS[errado]
        texto = re.sub(r"\b%s\b" % errado, certo, texto)
    if texto != original:
        caminho.write_text(texto, encoding="utf-8")
        return True
    return False


def main(raiz, corrigir=False):
    specs = sorted({*Path(raiz).glob("specs/api/*.md"),
                    *Path(raiz).glob("specs/formats/*.md"),
                    *Path(raiz).glob("specs/ui/*.md"),
                    *Path(raiz).glob("specs/*.md")})
    specs = [p for p in specs if p.name not in ("README.md", "PROMPT.md")]
    if corrigir:
        for spec in specs:
            if corrige(spec):
                print("corrigido  %s" % spec.name)
        print("----")
    total = 0
    for spec in specs:
        contagem = varre(spec)
        soma = sum(contagem.values())
        total += soma
        detalhe = " ".join(
            "%s=%d" % (w, n) for w, n in sorted(contagem.items(), key=lambda kv: -kv[1]))
        print("%5d  %s  %s" % (soma, spec.name, detalhe))
    print("----")
    print("total de ocorrencias sem acento: %d" % total)
    return 1 if total else 0


if __name__ == "__main__":
    args = sys.argv[1:]
    sys.exit(main(args[0] if args else ".", "--fix" in args))