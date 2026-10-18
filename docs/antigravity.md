# Migrar para o Antigravity

O Antigravity lê `AGENTS.md` na raiz, as skills em `.agent/skills/<nome>/SKILL.md` e os comandos em `.agent/workflows/`. Não tem agentes com ferramentas por papel, por isso os papéis passaram a workflows.

## Abrir o projecto

Duas janelas.

**Janela 1, a raiz do repositório.** Serve para o papel lead, o analista e o verificador. Abre a pasta que tem `AGENTS.md`, `GEMINI.md`, `docs/`, `specs/` e `.agent/`.

**Janela 2, o clone do builder.** Serve só para o papel builder, porque o builder não pode ler `analysis/`, `work/` nem `input/`. Cria-o com:

```bash
git clone . ../p3d-builder-clone
cd ../p3d-builder-clone
git checkout builder/dds
```

A branch `builder/dds` tem o leitor e o escritor de DDS com os 42 testes. A branch nova de cada tarefa nasce desta.

Se o link dos ficheiros de referência não tiver chegado ao clone, recria-o:

```bash
ln -sfn <CAMINHO_DOS_FICHEIROS_DE_REFERENCIA> tests/golden
```

## Uma conversa por papel

O Antigravity não troca de papel dentro da conversa. Abre uma conversa nova para cada papel e indica o workflow correspondente no primeiro pedido.

| Papel | Primeiro pedido | O que tem de fazer |
| --- | --- | --- |
| Lead | "Usa o workflow papel-lead" | orquestra, delega, mantém `STATE.md` |
| Analista | "Usa o workflow papel-analista" | o único que usa as ferramentas do servidor `rea` |
| Builder | "Usa o workflow papel-builder" | escreve código, nunca lê o original |
| Verificador | "Usa o workflow papel-verifier" | corre testes, não altera `src/` |

Os comandos `bootstrap.md`, `analisar.md`, `construir.md` e `verificar.md` são a alternativa ao workflow do papel: o comando é o pedido em si, já com o caminho da spec escrito.

## Registar o servidor MCP rea

No ficheiro `~/.gemini/config/mcp_config.json`, acrescenta o servidor:

```json
{
  "mcpServers": {
    "rea": {
      "command": "bash",
      "args": ["-lc", "cd <RAIZ_DO_PROJETO> && source tools/rea-env.sh && exec npx -y rea-agents@latest mcp"],
      "env": {
        "REA_ANALYSIS_PROVIDER": "ghidra",
        "REA_GHIDRA_STARTUP_TIMEOUT_MS": "900000"
      }
    }
  }
}
```

Troca `<RAIZ_DO_PROJETO>` pelo caminho real, sem barras no fim. A shell dos comandos não é interactiva e `~/.bashrc` tem um guard que aborta antes de aplicar as variáveis, por isso o `source` de `tools/rea-env.sh` tem de estar dentro do `args` e não no `command`.

## Variáveis locais

Os caminhos da máquina ficam em `tools/env.local.sh`, fora do git. O `tools/rea-env.sh` carrega-o se existir. Os scripts de `tools/` leem quatro variáveis:

```bash
export P3D_ROOT=<RAIZ_DO_PROJETO>
export P3D_BUILDER_CLONE=<RAIZ_DO_PROJETO>/../p3d-builder-clone
export P3D_GOLDEN=<CAMINHO_DOS_FICHEIROS_DE_REFERENCIA>
export P3D_GOLDEN_PROJETOS=<CAMINHO_DOS_FICHEIROS_DE_REFERENCIA>/projetos
```

## Se o Antigravity limitar o número de ferramentas

O REA tem 207 ferramentas e o analista usa 60. Se houver limite, desliga tudo menos estas. Estão em `tools/analyst_tools.py`, que regenera a lista a partir dos ledgers.

`address_name`, `address_to_file_offset`, `analyze_function`, `annotate_native_function`
`batch_decompile`, `binary_overview`, `binary_session`, `build_call_path`
`close_binary`, `compare_managed_members`, `current_address`, `decompile`
`export_evidence_bundle`, `find_xrefs_to_name`, `function`, `get_call_graph`
`get_evidence_bundle`, `goto_address`, `import_managed_reconstruction`, `inspect_analysis_view`
`inspect_binary_layout`, `inspect_managed_artifact`, `inspect_managed_members`, `inspect_managed_native_boundaries`
`inspect_native_api`, `inspect_native_data_type`, `inspect_native_instruction`, `inspect_native_load_image`
`inspect_pe_resources`, `inspect_with_objdump`, `list_architectures`, `list_documents`
`list_names`, `list_procedures`, `list_segments`, `list_strings`
`list_unknowns`, `next_address`, `open_binary`, `prev_address`
`procedure_address`, `procedure_assembly`, `procedure_callees`, `procedure_callers`
`procedure_info`, `procedure_pseudo_code`, `procedure_references`, `read_bytes`
`read_function_instructions`, `resolve_containing_procedure`, `resolve_native_call_targets`, `search`
`search_bytes`, `search_procedures`, `search_strings`, `trace_call_path`
`trace_feature`, `trace_native_values`, `verify_managed_native_boundaries`, `xrefs`

## Quota

O OpenCode falhou por limite de chamadas a meio de uma delegação ao analista. No primeiro aviso de limite:

1. Grava o ponto exacto em `analysis/STATE.md`, na secção "Retoma rápida": o que a delegação ia fazer, o que ficou feito e o que falta.
2. Para. Não repitas a delegação na mesma sessão.
3. Retoma numa conversa nova.

Uma delegação por vez, sempre. Se uma delegação não responder, pára e diz, não repitas.

## Execução automática

Não uses o modo de execução automática total de comandos. O analista corre comandos que leem o alvo e o ambiente de análise depende de `GHIDRA_INSTALL_DIR` e de `JAVA_HOME`, que vêm de `tools/rea-env.sh`. Sem ver cada comando, um erro de ambiente passa por análise válida.

Deixa a aprovação ao pedido, sobretudo no papel analista.
