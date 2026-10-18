# Notas de Verificacao M1-Fim

## 1. Estado do Ramo
- Ramo: builder/m1-fim (commit 192752f)
- Tarefa m1-03: Implementada (Zoom, deslocamento, redimensionamento de tela, paleta 18 cores em 3x6).
- Tarefa m1-04: Nao implementada. Falta integralmente suporte a PNG/JPG, dialogo de ficheiros e menu principal.

## 2. Testes e Compilacao
- 9 suites de teste compiladas e a passar a 100%.
- test_viewport.cpp testa struct isolada em vez de GoldenCanvasItem (corrigido com cobertura em test_ui_tools).
- test_app_offscreen continua a invocar metodos internos sem eventos QTest.

## 3. Mutacoes
- 22 mutacoes testadas sobre zoom, deslocamento, redimensionamento de tela, memoria e paleta.
- Mutacoes mortas: 20 de 22 (90.9%).
- Sobreviventes: MUT-U02 (anchors QML absorvem setWidth) e MUT-U03 (nucleo protege dimensoes nulas).
- Mutacoes de ficheiros (PNG/JPG): Nao aplicaveis devido a omissao total do codigo de m1-04.

## 4. Conformidade de Interface
- specs/ui/painel-pinceis.md: Paleta conforme (18 amostras, 3x6, cores exatas).
- specs/ui/painel-tela.md: Parcial. Faltam opcoes de rotacao, espelhamento, unidades percentuais e comutador de moldura.
- specs/ui/menu-ficheiro-e-dialogos.md: Nao implementado (0% de conformidade).

## 5. Limites e Memoria
- 100 operacoes de desfazer/refazer sobre redimensionamento de tela executadas com sucesso.
- Memoria do historico estavel.
