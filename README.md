# Kit OpenCode: Paint 3D para Linux

Prompt, agentes, comandos e skills para portar o Paint 3D para Linux por engenharia reversa estática com o [REA](https://github.com/morluto/rea), dentro do OpenCode.

## Instalação

1. Descomprime o zip na raiz de um repositório novo (`git init`).
2. Cria `input/` e copia `D.zip` para lá.
3. Prepara o provider de análise nativa do REA (Linux x64): Ghidra 12.1.4 e JDK 21 completo, e exporta as variáveis:
   ```
   export GHIDRA_INSTALL_DIR=/caminho/absoluto/ghidra_12.1.4_PUBLIC
   export JAVA_HOME=/caminho/absoluto/jdk-21
   ```
   O REA também aceita Hopper ou IDA. Se usares outro provider, muda `REA_ANALYSIS_PROVIDER` em `opencode.json`. No Linux, o REA exige um `ps` compatível com procps no `PATH`.
4. Precisas de Node.js 22.19 ou superior (ou 24.11+). O `opencode.json` regista o MCP com `npx -y rea-agents@latest mcp`. Depois de confirmares que funciona, fixa uma versão exata.
5. Opcional: copia as skills do próprio REA (pasta `.agents/skills` do repositório) para `.agents/skills/` deste projeto. O OpenCode lê essa localização.
6. Abre o OpenCode na raiz, escolhe o agente `p3d-lead` e cola o bloco de `PROMPT.md`.

## Conteúdo

```
AGENTS.md                  regras do projeto, lidas em todas as sessões
PROMPT.md                  prompt principal
opencode.json              MCP rea, desativação das tools rea_* por omissão, permissões
docs/clean-room.md         protocolo de separação entre análise e código, e nota legal
docs/target-inventory.md   factos verificados no D.zip e perguntas abertas
docs/evidence-template.md  modelo das entradas do ledger
.opencode/agent/           p3d-lead, p3d-analyst, p3d-builder, p3d-verifier
.opencode/command/         /p3d-bootstrap, /p3d-analyze, /p3d-build, /p3d-verify
.opencode/skills/          seis skills, uma pasta por skill com SKILL.md
```

## Pontos a verificar na tua instalação

- Este kit não foi executado dentro do OpenCode. Se a tua versão rejeitar algum campo do frontmatter dos agentes ou do `opencode.json`, remove o campo. As regras continuam escritas no corpo dos ficheiros.
- A separação entre analista e builder assenta em instruções e na desativação das tools `rea_*`. Para garantia real, faz o trabalho do builder num clone novo do repositório, que só traz `specs/`, `src/` e `tests/`.
- Os nomes das tools do REA aparecem como `rea_<tool>` no OpenCode. Confirma a lista na primeira sessão.
- Os factos de `docs/target-inventory.md` vêm de leitura direta do zip enviado. O resto é hipótese e está assim marcado.
