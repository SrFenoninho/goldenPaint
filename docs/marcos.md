# Marcos do golden_paint

Cada critério é testável por um teste automático (T) ou por uma verificação manual com passos fixos (M). Um valor que dependa do Paint 3D fica "a confirmar" até haver spec com EV ou captura em `docs/capturas.md`.

## M1. Tela e ferramentas básicas

1. (M) A aplicação abre uma janela com uma tela branca em Linux e em Windows, compilada pela integração contínua nos dois.
2. (T) Uma tela nova tem as dimensões por omissão. Valor: a confirmar.
3. (T) O zoom muda a escala de visualização sem alterar os pixéis do documento. Limites mínimo e máximo e passo: a confirmar.
4. (M) O deslocamento move a vista com a roda, com barras e com arrasto. O documento não muda.
5. (T) Um traço do pincel simples entre dois pontos pinta os pixéis do segmento com a cor e a espessura escolhidas, e não pinta fora da envolvente do traço.
6. (T) A borracha repõe os pixéis na cor de fundo da tela (a limpeza para transparente com alfa 0 transita para o M2 com as camadas).
7. (T) O balde preenche a região conexa de cor igual à do ponto clicado, com vizinhança e tolerância a confirmar, e não passa fronteiras de outra cor.
8. (T) O conta-gotas devolve a cor RGBA exata do pixel clicado e torna-a a cor ativa.
9. (T) Desfazer repõe o documento, byte a byte, no estado anterior a cada operação. Refazer volta ao estado seguinte. Uma operação nova limpa o refazer. Profundidade: a confirmar.
10. (T) Abrir e guardar PNG preserva os pixéis e a alfa em ida e volta.
11. (T) Guardar JPG produz um ficheiro que um descodificador externo abre com as mesmas dimensões. Abrir JPG dá as mesmas dimensões e cores dentro da tolerância de compressão.
12. (T) `libgolden` compila e passa os testes sem Qt instalado.

## M2. Camadas

1. (T) Criar uma camada acrescenta-a acima da ativa, transparente, com as dimensões do documento, respeitando a regra de teto de 1 GiB de memória para píxeis e o limite máximo absoluto de 64 camadas.
2. (T) Apagar remove a camada ativa. O documento tem sempre pelo menos uma camada.
3. (T) Reordenar muda a ordem de composição e o resultado composto muda em conformidade.
4. (T) Uma camada invisível não contribui para o resultado composto.
5. (T) A opacidade multiplica a alfa da camada na composição, de 0 a 100 %.
6. (T) Seis modos de mistura suportados produzem para pares de pixéis de teste o valor da fórmula matemática de referência: Normal (svg:src-over), Multiplicar (svg:multiply), Ecrã (svg:screen), Sobrepor (svg:overlay), Escurecer (svg:darken) e Clarear (svg:lighten).
7. (T) Fundir uma camada com a inferior dá uma camada cujo composto é igual ao composto das duas antes de fundir.
8. (T) Guardar e abrir `.ora` preserva número, ordem, nomes, visibilidade, opacidade, modo e pixéis de cada camada, com `mimetype` como primeira entrada sem compressão no arquivo ZIP.
9. (T) Validador independente em Python confirma a conformidade formal da estrutura do `.ora` e a aplicação lê ficheiros `.ora` externos.
10. (T) Desfazer e refazer cobrem todas as operações de camada (criar, apagar, duplicar, ordenar, visibilidade, opacidade, modo, renomear e fundir).
11. (T) A borracha apaga sempre para transparente (canal alfa 0), em qualquer camada e qualquer posição; a primeira camada de um documento novo é branca e opaca.
12. (T) O balde preenche a camada ativa e o conta-gotas recolhe a cor da composição visível.
13. (T) Testes automatizados com a macro CHECK e eventos reais, aprovados a 100 % nas compilações de depuração e Release.
14. (T) A composição em cache atualiza incrementalmente por região, com resultado idêntico byte a byte à composição total da tela.

## M3. Aspeto e ferramentas do Paint 3D

1. (M) Cada ferramenta, pincel e efeito de `docs/funcionalidades.md` marcado `OBSERVADO` existe, com o nome e o agrupamento da lista.
2. (M) O layout da janela, dos painéis e dos menus coincide com as capturas de `docs/capturas.md` em posição e proporção. Tolerância: a confirmar.
3. (T) Cada pincel, com o traço de teste padronizado de `docs/capturas.md`, dá um resultado comparável à captura do original. Métrica e limiar: a confirmar.
4. (T) A seleção retangular e livre limita a pintura e permite mover, copiar e apagar o conteúdo.
5. (T) Recortar a tela e redimensionar a tela mudam as dimensões do documento em todas as camadas. Opções do painel de tela deixadas do M1: tela transparente (comutador entre fundo branco opaco e canal alfa limpo), rotação em 90 graus, espelhamento horizontal/vertical, unidades em percentagem e comutador de moldura da tela.
6. (T) O texto é rasterizado numa camada com a fonte, o tamanho e a cor escolhidos.
7. (M) Os stickers 2D e os ícones são assets próprios ou de licença aberta, com a licença registada. Nenhum asset da Microsoft no repositório, verificado por `tools/check_no_assets_committed.py`.
8. (T) Cada efeito dá, sobre uma imagem de teste, o resultado descrito na sua spec.

## M4. Empacotamento

1. (M) Um Flatpak instala e abre a aplicação num sistema limpo.
2. (M) Um instalador Windows instala, abre e desinstala a aplicação.
3. (M) A licença do projeto está escolhida, com aconselhamento jurídico, e consta do repositório e dos pacotes.
4. (M) O repositório público só contém `specs/`, `src/`, `tests/`, `docs/` e `tools/`.
5. (T) A integração contínua produz os dois pacotes a partir de uma etiqueta.

## Depois

Funcionalidades novas, sem prazo. Cada uma entra com critérios próprios antes de ser implementada.
