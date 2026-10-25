# golden_paint

Reimplementação nativa do Paint 3D (pacote `Microsoft.MSPaint` 6.2405.19017.0, x64), feita por engenharia reversa com o REA (servidor MCP `rea`). O produto é o `golden_paint`: editor de imagem e cenas 3D de código aberto para Linux e Windows. O código novo não deriva de código copiado. Deriva de especificações escritas em prosa a partir de evidência observada.

O que o produto é, o que fica de fora e os marcos estão em `docs/produto.md`. Este ficheiro trata do processo, não do produto.

## Antes de qualquer pedido

1. Lê `docs/clean-room.md`.
2. Lê `analysis/STATE.md` se existir e retoma a fase indicada em vez de recomeçar.
3. Carrega a skill que corresponde à tarefa (lista no fim).

## Diretórios

| Caminho | Conteúdo | Git |
| --- | --- | --- |
| `input/` | `D.zip` original, só leitura | ignorado |
| `work/` | extração do pacote e saídas brutas das ferramentas | ignorado |
| `analysis/` | ledger de evidência, inventário, hashes, `STATE.md` | ignorado |
| `specs/` | especificações em prosa, única ponte entre análise e código, com `specs/api/README.md` para o critério das marcas | versionado |
| `src/`, `tests/` | implementação do golden_paint e testes | versionado |
| `tools/` | scripts de gate das specs e ambiente de análise | versionado |
| `docs/` | produto, clean-room, ADR e notas de migração | versionado |
| `.agent/` | skills e workflows para o Antigravity, cópia de `.opencode/` | versionado |
| `tests/golden/` | ficheiros de referência fornecidos à mão | ignorado |

## Perguntas obrigatórias antes de escrever código

Por esta ordem, parando na primeira resposta que resolve o problema:

1. Isto precisa de existir? Se não, não se faz (YAGNI).
2. Já existe neste código? Reutiliza.
3. A biblioteca standard resolve? Usa-a.
4. Uma funcionalidade nativa da plataforma resolve? Usa-a.
5. Uma dependência já instalada resolve? Usa-a.
6. Cabe numa linha? Escreve uma linha.
7. Só então: o mínimo que funcione.

## Regras de código

- Sem comentários expositivos ou óbvios.
- O código explica-se pelos nomes, por funções pequenas e por tipagem explícita.
- Comentário só para lógica de negócio complexa ou decisão de arquitetura invulgar. Exceção deste projeto: uma constante recuperada por engenharia reversa leva um comentário com apenas o identificador da evidência, por exemplo `// EV-0042`.
- Entrega código puro e funcional. Explicações ficam fora do bloco de código, e só quando pedidas.
- Identificadores em inglês. Mensagens ao utilizador passam por tabela de strings.
- Os testes nunca usam `assert()` padrão (que é eliminado pelo `NDEBUG` em Release). Usam a macro `CHECK`, definida em `tests/check.h`, que avalia sempre a expressão. A suíte de testes corre e é aprovada nas compilações de depuração e Release.

## Regras de evidência

- Todo o comando bash que use o REA começa por `source tools/rea-env.sh`. A shell dos comandos não é interactiva e `~/.bashrc` aborta na guard `[[ $- != *i* ]] && return`, pelo que `source ~/.bashrc` não aplica as variáveis e não dá erro. Sem o `source` o REA fica sem `GHIDRA_INSTALL_DIR` e sem `JAVA_HOME`.
- Toda a afirmação em `specs/` aponta para uma entrada `EV-nnnn` em `analysis/ledger.md` (modelo em `docs/evidence-template.md`).
- Cada afirmação é marcada `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`. Nunca se preenche uma lacuna com palpite.
- Uma EV citada sustenta a frase onde aparece. Se sustenta outra coisa, cita-se outra EV ou a afirmação muda.
- Saída de decompilador é evidência, não código-fonte. Nomes como `FUN_xxxx` ou `local_xx` não entram em `specs/` nem em `src/`.
- Nomes de ferramentas REA descobrem-se na lista de tools do MCP. Não se inventam.
- Um oráculo independente de um formato externo cita a secção da especificação pública que usa (URL e frase) e nunca se escreve de memória.

## Limites

- Não se executam os binários do alvo.
- Não se contornam assinaturas, licenças nem proteções.
- Não se redistribuem assets da Microsoft (stickers, fontes, ícones, vídeos, logótipos, strings).
- Ficam fora de âmbito: início de sessão Microsoft, comunidade online, telemetria, experimentação, publicação na Store.

## Texto

Comunica e documenta em português de Portugal. Escreve de forma direta: sem travessões, sem frases de enchimento, sem ofertas de ajuda no fim, sem negrito decorativo.

## Agentes, comandos e skills

| Agente | Papel | REA |
| --- | --- | --- |
| `p3d-lead` | Orquestra fases, revê specs, mantém `STATE.md` | não |
| `p3d-analyst` | Analisa o alvo e escreve `analysis/` e `specs/` | sim |
| `p3d-builder` | Implementa a partir de `specs/`, nunca lê `analysis/` nem `work/` | não |
| `p3d-verifier` | Corre testes e confronta código com specs | não |

Comandos: `/p3d-bootstrap`, `/p3d-analyze`, `/p3d-build`, `/p3d-verify`.

Skills: `p3d-package-recon`, `p3d-winrt-metadata`, `p3d-native-analysis`, `p3d-format-recovery`, `p3d-linux-architecture`, `p3d-differential-testing`.

No OpenCode, os papéis são agentes e os comandos são `/p3d-*`. No Antigravity não há agentes com ferramentas por papel, por isso os papéis passaram a workflows em `.agent/workflows/`: `papel-lead.md`, `papel-analista.md`, `papel-builder.md`, `papel-verifier.md` para os papéis, e `bootstrap.md`, `analisar.md`, `construir.md`, `verificar.md` para os comandos. As skills estão copiadas para `.agent/skills/` e as de `.opencode/` ficam intactas. Como abrir, está em `docs/antigravity.md`.

Regras de operação do lead:
- O lead trabalha só na janela do principal.
- Commits só no principal.
- Para trazer código do clone usa `git fetch ../p3d-builder-clone` e nunca `git push` do clone nem `cp` entre repositórios.
- Nunca `git checkout .` sem mostrar antes o `git status`.

## Nomes do produto

Produto `golden_paint`, biblioteca `libgolden`, namespace `golden`, binário `golden_paint`, `project(golden_paint)` no CMake. Estes nomes só valem em documentação. Os agentes, skills e comandos `p3d-*` e as pastas `analysis/` e `work/` mantêm-se. O código existente em `src/` ainda usa os nomes antigos, e a troca é tarefa do builder.
