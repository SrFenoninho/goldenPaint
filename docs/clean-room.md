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
2. Cada EV citada sustenta a frase onde aparece. Abrir a entrada no ledger e confirmar o âmbito. Se a EV cobre outra coisa, citar outra ou mudar a frase. Uma EV que ainda não existe não conta. Isto revê-se a ler, por âmbito, e não por script: uma verificação automática por parágrafo dá falsos positivos porque as tabelas e as legendas usam as mesmas etiquetas.
3. Os comandos de gate dão o resultado esperado:

   ```bash
   python3 tools/review_specs.py .        # 0 de N specs reprovadas
   python3 tools/check_pt_accents.py .    # total de ocorrencias sem acento: 0
   python3 tools/check_type_marks.py .    # 0 specs com problema
   python3 tools/check_no_foreign_chars.py .  # caracteres fora do alfabeto latino: 0
   python3 tools/check_no_assets_committed.py .  # assets versionados: 0
   python3 tools/check_project_samples.py ~/Documentos/LinuxPaint3D/golden/projetos  # conferencia: tudo coincide
   python3 tools/check_evidence_selftests.py .  # todo o script com saida bruta tem autoteste
   python3 tools/check_pt_hunspell.py "$DIC"   # so falsos positivos, revistos a mao
   ```

   O `check_pt_hunspell.py` aceita caminhos de ficheiros ou pastas depois do
   dicionário. Sem caminhos varre `specs`, `docs`, `analysis`, `.opencode` e
   salta `analysis/raw`.

   O `check_no_foreign_chars.py` apanha escrita CJK, hangul, kana, fullwidth, plano privado e caracteres de controlo. Um carácter destes numa spec ou em `src/` significa conteúdo colado de fora, e tem de sair.

   O `review_specs.py` cobre nomes de ferramenta gerados, `FUN_`, `DAT_`, `local_` e `param_`, tokens de metadados em qualquer forma de escrita, e endereços de memória do binário, que ficam no ledger. Nota: um token de metadados pode aparecer como ``Token 0x02000032`` ou como ``Token `0x02000032` ``. Os dois têm de desaparecer.

   O `check_pt_accents.py` tem a lista de palavras e aceita `--fix` para aplicar as correções. Ignora identificadores entre backticks, porque nomes de membros não se traduzem.

   O `check_type_marks.py` descobre o formato de cada spec, conta os tipos declarados e as marcas, e falha se divergirem. O critério de classificação está em `specs/api/README.md`.

   O `check_pt_hunspell.py` confere a lista de acentos por dicionário `pt_PT`: para cada palavra que o hunspell rejeita, testa se basta inserir um acento para passar. Os candidatos que sobram revê-se a mão e registam-se em `analysis/STATE.md`.

   O `DIC` é a **base sem extensão**, não o caminho do `.dic`. O `hunspell -d` procura o `.dic` e o `.aff` ao lado, e com o `.dic` no caminho ele queixa-se no erro padrão e devolve lista vazia, o que parece um projecto sem erros de ortografia. Foi o que aconteceu até 2026-10-18, e o gate deu zero sempre sem ter corrido. O script agora verifica o código de saída e o erro padrão, e um hunspell que não respondeu conta como falha.

   ```bash
   DIC=$(find /var/lib/flatpak/runtime -name pt_PT.aff | head -1 | sed 's/\.aff$//')
   ```

   O `check_no_assets_committed.py` garante que nenhum ficheiro do Paint 3D foi versionado, e que `tests/golden` continua a ser um link simbólico para `~/Documentos/LinuxPaint3D/golden`. Um link pode ser substituído por uma pasta real sem aviso, e é por isso que se verifica a cada vez.

   O `check_project_samples.py` confere as 1852 amostras de projeto contra `SHA256SUMS.txt`. Não usar o `sha256sum -c` do sistema, que traduz a saída e não distingue o `FALHA` de um nome de ficheiro.
4. Os algoritmos estão em prosa e com casos de teste.
5. Há critérios de aceitação.
6. O que é `DESCONHECIDO` diz o que se tentou e o que falta.
7. Cada número de um cabeçalho de tipo gerado tem uma EV que cobre essa coluna. Uma contagem de métodos vem de uma EV sobre a tabela de métodos, uma contagem de campos vem de uma EV sobre a tabela de campos, e uma marca de compilação vem de uma EV sobre as flags. Citar a EV de uma coluna não autoriza a usar noutra.
8. Cada tipo tem marca `núcleo`, `UI` ou `fora de âmbito`, conforme o critério de `specs/api/README.md`. Uma marca ambígua escreve-se `INFERIDO` com as EVs que a sustentam, ou pede-se evidência ao analista.

## Assets e serviços

Os assets do pacote (stickers `.dxt`, fontes `PaintA.ttf` e `BhaiMDL2`, `Icons.ttf`, ícones do dial, logótipos, vídeos de ajuda, strings em `resources.pri`) servem como fixtures locais em `tests/golden/` e não entram no repositório. A versão Linux usa assets próprios ou com licença aberta.

Não se contornam assinaturas (`AppxSignature.p7x`), licenças ou proteções. O código novo não fala com serviços da Microsoft nem envia telemetria.

## Nota legal

Isto é um procedimento de engenharia e não aconselhamento jurídico. Na União Europeia, a Diretiva 2009/24/CE permite observar e testar o funcionamento de um programa (artigo 5.º, n.º 3) e descompilar para obter interoperabilidade em condições estritas (artigo 6.º). Os termos de licença do Paint 3D e a lei nacional também contam. Antes de publicar o código, confirma a posição com aconselhamento jurídico e escolhe a licença do projeto.
