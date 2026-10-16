# Protocolo clean-room

A engenharia reversa serve para perceber o que o Paint 3D faz. A implementação Linux escreve-se a partir dessa compreensão, nunca a partir do código observado. Para isso, quem lê o original e quem escreve o código novo são papéis separados.

## Papéis e acessos

| Papel | Pode ler | Pode escrever | Ferramentas REA |
| --- | --- | --- | --- |
| `p3d-analyst` | `input/`, `work/`, `analysis/`, `specs/` | `work/`, `analysis/`, `specs/` | sim |
| `p3d-lead` | tudo | `analysis/STATE.md`, `specs/` (revisão) | não |
| `p3d-builder` | `specs/`, `src/`, `tests/`, documentação pública | `src/`, `tests/` | não |
| `p3d-verifier` | `specs/`, `src/`, `tests/` | `tests/` | não |

O `opencode.json` desliga as tools `rea_*` por omissão e só o `p3d-analyst` as reativa. A restrição de leitura de `analysis/` e `work/` para o `p3d-builder` assenta nas instruções do agente. Para uma garantia real, o builder trabalha num clone novo do repositório: como `analysis/` e `work/` estão no `.gitignore`, esse clone só contém `specs/`, `src/` e `tests/`.

## O que uma spec pode conter

- Layouts de bytes e campos de formatos de ficheiro, com exemplos em hexadecimal tirados de ficheiros do próprio pacote.
- Constantes, tabelas e limiares, cada um com o seu `EV-nnnn`.
- Descrição de algoritmos em prosa própria, com entradas, saídas, invariantes e casos limite.
- Comportamento observável: o que acontece quando se usa uma ferramenta, em que ordem, com que limites.
- Nomes de tipos e métodos da API WinRT pública (`.winmd`), apenas como referência de interface.
- Critérios de aceitação testáveis.

## O que uma spec não pode conter

- Saída de decompilador, assembly ou pseudocódigo que siga linha a linha o fluxo de controlo decompilado.
- Nomes gerados pela ferramenta (`FUN_`, `DAT_`, `local_`, `param_`).
- Estruturas de classes C++ reproduzidas campo a campo quando o campo não é observável de fora.
- Texto, strings de interface ou imagens da Microsoft.

## Revisão de specs pelo `p3d-lead`

Uma spec só passa ao builder quando cumpre todos os pontos:

1. Cada afirmação tem `EV-nnnn` e etiqueta `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`.
2. Cada EV citada sustenta a frase onde aparece. Abrir a entrada no ledger e confirmar o âmbito. Se a EV cobre outra coisa, citar outra ou mudar a frase. Uma EV que ainda não existe não conta.
3. O comando `grep -nE "FUN_|DAT_|local_|param_" specs/ficheiro.md` não devolve nada, e endereços de memória do binário não aparecem na spec (ficam no ledger).
4. O comando `python3 work/scripts/check_pt_accents.py .` devolve zero ocorrências sem acento. A lista de palavras está no próprio script, e `--fix` aplica as correções. O script ignora identificadores entre backticks, porque nomes de membros não se traduzem.
5. Os algoritmos estão em prosa e com casos de teste.
6. Há critérios de aceitação.
7. O que é `DESCONHECIDO` diz o que se tentou e o que falta.

## Assets e serviços

Os assets do pacote (stickers `.dxt`, fontes `PaintA.ttf` e `BhaiMDL2`, `Icons.ttf`, ícones do dial, logótipos, vídeos de ajuda, strings em `resources.pri`) servem como fixtures locais em `tests/golden/` e não entram no repositório. A versão Linux usa assets próprios ou com licença aberta.

Não se contornam assinaturas (`AppxSignature.p7x`), licenças ou proteções. O código novo não fala com serviços da Microsoft nem envia telemetria.

## Nota legal

Isto é um procedimento de engenharia e não aconselhamento jurídico. Na União Europeia, a Diretiva 2009/24/CE permite observar e testar o funcionamento de um programa (artigo 5.º, n.º 3) e descompilar para obter interoperabilidade em condições estritas (artigo 6.º). Os termos de licença do Paint 3D e a lei nacional também contam. Antes de publicar o código, confirma a posição com aconselhamento jurídico e escolhe a licença do projeto.
