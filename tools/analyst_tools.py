#!/usr/bin/env python
"""Lista as tools do REA que o p3d-analyst pode usar.

Reúne três conjuntos:

1. As tools cujo nome aparece no campo "Ferramenta" das entradas de
   `analysis/ledger.md`. Os ledgers escrevem por vezes o nome da CLI, como
   `rea inspect-managed-members`, e por vezes o nome da tool do MCP. O script
   mapeia as duas escritas para o nome real da tool.
2. As tools de descoberta e de listagem, sem as quais o analista não consegue
   orientarse num binário desconhecido.
3. Nada mais. As restantes ficam desligadas para reduzir o contexto.

Uso: python3 tools/analyst_tools.py            lista
     python3 tools/analyst_tools.py --frontmatter  imprime o bloco tools
"""

import re
import sys
from pathlib import Path

# Escritas que aparecem nos ledgers e a tool real a que correspondem.
DOS_NOMES = {
    "rea inspect-managed-members": "inspect_managed_members",
    "inspect-managed-members": "inspect_managed_members",
    "rea doctor": None,
    "objdump": "inspect_with_objdump",
    "find": None,
    "strings": None,
    "xxd": None,
}

DESCUBERTA = [
    "binary_session",
    "open_binary",
    "close_binary",
    "binary_overview",
    "list_segments",
    "list_strings",
    "list_names",
    "list_procedures",
    "list_documents",
    "list_unknowns",
    "search",
    "search_procedures",
    "search_strings",
    "search_bytes",
    "read_bytes",
    "address_name",
    "address_to_file_offset",
    "xrefs",
    "find_xrefs_to_name",
    "goto_address",
    "current_address",
    "next_address",
    "prev_address",
    "list_architectures",
    "inspect_analysis_view",
]

ANALISE = [
    "function",
    "decompile",
    "batch_decompile",
    "analyze_function",
    "procedure_info",
    "procedure_pseudo_code",
    "procedure_assembly",
    "procedure_callers",
    "procedure_callees",
    "procedure_references",
    "procedure_address",
    "read_function_instructions",
    "resolve_containing_procedure",
    "get_call_graph",
    "build_call_path",
    "trace_call_path",
    "trace_feature",
    "trace_native_values",
    "resolve_native_call_targets",
    "inspect_native_data_type",
    "inspect_native_instruction",
    "inspect_native_api",
    "inspect_native_load_image",
    "inspect_binary_layout",
    "inspect_pe_resources",
    "inspect_managed_members",
    "inspect_managed_artifact",
    "inspect_managed_native_boundaries",
    "compare_managed_members",
    "verify_managed_native_boundaries",
    "import_managed_reconstruction",
    "annotate_native_function",
    "get_evidence_bundle",
    "export_evidence_bundle",
]


def dos_ledgers(raiz):
    """Tools cujo nome ou equivalente de CLI aparece nos ledgers."""
    usadas = set()
    ledger = Path(raiz) / "analysis" / "ledger.md"
    if not ledger.exists():
        return usadas
    texto = ledger.read_text(encoding="utf-8")
    for linha in re.findall(r"^- Ferramenta: (.+)$", texto, re.M):
        for escrito, real in DOS_NOMES.items():
            if escrito in linha and real:
                usadas.add(real)
        for cand in re.findall(r"`([a-z][a-z0-9_]{4,})`", linha):
            if cand in set(DESCUBERTA) | set(ANALISE):
                usadas.add(cand)
    return usadas


def lista(raiz):
    return sorted(set(DESCUBERTA) | set(ANALISE) | dos_ledgers(raiz))


def main(raiz):
    ferramentas = lista(raiz)
    if "--frontmatter" in sys.argv:
        print("tools:")
        for t in ferramentas:
            print('  "%s": true' % t)
        print('  "rea_*": false')
        return 0
    print("%d tools activas para o p3d-analyst" % len(ferramentas))
    for t in ferramentas:
        print("  %s" % t)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))