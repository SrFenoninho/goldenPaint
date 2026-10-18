# golden_paint

Editor de imagem 2D com camadas de código aberto para Linux e Windows. Recria a tela 2D do Paint 3D com código novo, por engenharia reversa estática do pacote `Microsoft.MSPaint` 6.2405.19017.0 (x64) com o [REA](https://github.com/morluto/rea). Sem copiar código, assets nem texto da Microsoft. O 3D fica fora de âmbito.

O produto, o que fica fora de âmbito e os marcos estão em `docs/produto.md`.

## Ferramentas

O REA no Antigravity, com os papéis em workflows. O OpenCode também serve, e neste caso os papéis são agentes. Nos dois, o servidor MCP `rea` é o mesmo e o analista é o único que o usa.

## Instalação

1. Descomprime o zip na raiz de um repositório novo (`git init`).
2. Cria `input/` e copia `D.zip` para lá.
3. Prepara o provider de análise nativa do REA (Linux x64): Ghidra 12.1.4 e JDK 21 completo, e exporta as variáveis:
   ```
   export GHIDRA_INSTALL_DIR=/caminho/absoluto/ghidra_12.1.4_PUBLIC
   export JAVA_HOME=/caminho/absoluto/jdk-21
   ```
   O REA também aceita Hopper ou IDA. Se usares outro provider, muda `REA_ANALYSIS_PROVIDER` no ficheiro de configuração. No Linux, o REA exige um `ps` compatível com procps no `PATH`.
4. Precisas de Node.js 22.19 ou superior (ou 24.11+). O servidor MCP corre com `npx -y rea-agents@latest mcp`. Depois de confirmares que funciona, fixa uma versão exata.
5. Regista o servidor MCP `rea` no ficheiro de configuração do Antigravity. O trecho está em `docs/antigravity.md`.
6. Abre uma janela para a raiz do repositório e outra para o clone do builder. Como abrir, está em `docs/antigravity.md`.
7. Uma conversa por papel, com o workflow correspondente.

## Conteúdo

```
AGENTS.md                  regras do processo, lidas em todas as sessões
GEMINI.md                  três linhas que mandam ler AGENTS.md, produto e estado
PROMPT.md                  prompt principal, com os marcos
docs/produto.md            o produto, o que fica fora e os marcos
docs/clean-room.md         protocolo de separação entre análise e código, e nota legal
docs/antigravity.md        como abrir no Antigravity, MCP, quota
docs/target-inventory.md   factos verificados no D.zip e perguntas abertas
docs/evidence-template.md  modelo das entradas do ledger
.opencode/agent/           p3d-lead, p3d-analyst, p3d-builder, p3d-verifier
.opencode/command/         /p3d-bootstrap, /p3d-analyze, /p3d-build, /p3d-verify
.opencode/skills/          seis skills, uma pasta por skill com SKILL.md
.agent/skills/             cópia das skills para o Antigravity
.agent/workflows/          papéis e comandos como workflows do Antigravity
```

## Pontos a verificar na tua instalação

- Este kit não foi executado dentro do Antigravity. Se a tua versão rejeitar algum campo do frontmatter dos workflows, remove o campo. As regras continuam escritas no corpo dos ficheiros.
- A separação entre analista e builder assenta em instruções e em não usar as ferramentas `rea_*`. Para garantia real, o builder trabalha num clone novo do repositório, que só traz `specs/`, `src/` e `tests/`.
- O REA tem 207 ferramentas e o analista usa 60. A lista está em `tools/analyst_tools.py` e em `docs/antigravity.md`.
- Os factos de `docs/target-inventory.md` vêm de leitura direta do zip enviado. O resto é hipótese e está assim marcado.