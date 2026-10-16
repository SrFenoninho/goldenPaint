#!/usr/bin/env bash
# Ambiente de analise nativa do REA para este projeto.
# Usa: source tools/rea-env.sh
export GHIDRA_INSTALL_DIR="$HOME/opt/ghidra_12.1.4_PUBLIC"
export JAVA_HOME="$HOME/opt/jdk21"
export PATH="$JAVA_HOME/bin:$PATH"
export REA_ANALYSIS_PROVIDER="ghidra"
export REA_GHIDRA_STARTUP_TIMEOUT_MS="900000"
export GHIDRA_MAXMEM="3G"