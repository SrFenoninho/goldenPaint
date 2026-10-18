#!/usr/bin/env bash
# Ambiente de analise nativa do REA para este projeto.
# Uso: source tools/rea-env.sh
#
# Regras:
# - Nao escreve caminhos de maquina neste ficheiro.
# - Uma sobreposicao local opcional vive em tools/rea-env.local.sh, que nao e
#   versionada, e tem precedencia sobre tudo o que este ficheito faz.
# - Cada variavel so e definida se ainda nao vier do ambiente.

raiz="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

[ -f "$raiz/tools/env.local.sh" ] && source "$raiz/tools/env.local.sh"
[ -f "$raiz/tools/rea-env.local.sh" ] && source "$raiz/tools/rea-env.local.sh"

# Primeiro candidato existente de uma lista, em $raiz e depois em $HOME.
primeiro() {
  local nome="$1"; shift
  local v
  for v in "$@"; do
    [ -e "$v" ] && { printf '%s' "$v"; return; }
  done
}

export REA_ANALYSIS_PROVIDER="${REA_ANALYSIS_PROVIDER:-ghidra}"
export REA_GHIDRA_STARTUP_TIMEOUT_MS="${REA_GHIDRA_STARTUP_TIMEOUT_MS:-900000}"
export GHIDRA_MAXMEM="${GHIDRA_MAXMEM:-3G}"

if [ -z "${GHIDRA_INSTALL_DIR:-}" ]; then
  GHIDRA_INSTALL_DIR="$(primeiro ghidra \
    "$raiz/opt/ghidra_12.1.4_PUBLIC" \
    "$HOME/opt/ghidra_12.1.4_PUBLIC" \
    "$HOME/opt/ghidra" \
    "/opt/ghidra")"
  export GHIDRA_INSTALL_DIR
fi

if [ -z "${JAVA_HOME:-}" ]; then
  JAVA_HOME="$(primeiro jdk \
    "$raiz/opt/jdk-21" \
    "$HOME/opt/jdk21" \
    "$HOME/opt/jdk-21.0.12.1+1" \
    "$HOME/opt/jdk-21")"
  export JAVA_HOME
fi

if [ -n "${JAVA_HOME:-}" ]; then
  case ":$PATH:" in
    *":$JAVA_HOME/bin:"*) ;;
    *) export PATH="$JAVA_HOME/bin:$PATH" ;;
  esac
fi