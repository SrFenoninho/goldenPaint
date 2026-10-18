# Janela principal do golden_paint

Especificação da janela principal e da disposição espacial dos seus contentores primários para a interface 2D.

## Finalidade

Definir a geometria, as proporções e a hierarquia da janela principal, compreendendo a barra de título, a barra superior de comandos e separadores, a área central da tela, o painel lateral de ferramentas e a barra de visualização.

## Marco

Marco M1 para a estrutura básica da janela, tela centrada e botões de anulação; M3 para a totalidade dos separadores temáticos.

## Proporções medidas

As proporções têm por referência a janela padrão de 1917 por 1030 píxeis.

1. **Barra superior:**
   - Altura total: 100 píxeis (9,71 % da altura da janela).
   - Linha de topo (título e ações globais): altura de 50 píxeis (4,85 % da altura).
   - Linha de separadores: altura de 50 píxeis (4,85 % da altura).
   - Cor de fundo: cinzento ardósia escuro `#363941`.
2. **Painel lateral direito:**
   - Largura: 329 píxeis (17,16 % da largura da janela).
   - Altura: 930 píxeis (90,29 % da altura da janela, estendendo-se do limite inferior da barra superior até à base da janela).
   - Posição horizontal: de 82,84 % a 100 % da largura.
   - Cor de fundo: cinzento claro `#F0F2F3`.
3. **Área da tela (espaço de trabalho central):**
   - Largura: 1588 píxeis (82,84 % da largura da janela).
   - Altura: 930 píxeis (90,29 % da altura da janela).
   - Cor de fundo da área circundante: cinzento médio texturado `#B5B8B6`.
   - Tela branca inicial: largura de 717 píxeis (37,40 % da largura da janela) e altura de 599 píxeis (58,16 % da altura da janela), centrada na área de trabalho.
4. **Controlos de visualização (zoom):**
   - Deslizador e botões situados no canto inferior direito da área de trabalho, entre 70 % e 80 % da largura da janela e 95 % a 99 % da altura da janela.

## Componentes por ordem

1. **Cabeçalho:**
   - Canto superior esquerdo: botão de menu de ficheiro (largura de 70 píxeis, 3,65 % da largura).
   - Zona central da linha superior: botões de ação rápida: Anular (Ctrl+Z), Refazer (Ctrl+Y) e Histórico.
   - Linha inferior do cabeçalho: separadores horizontais centrados:
     1. Pincéis (ativo por omissão)
     2. Formas 2D
     3. Formas 3D (marcado como fora de âmbito)
     4. Autocolantes
     5. Texto
     6. Efeitos
     7. Tela
2. **Área central:**
   - Superfície de desenho (tela) com margens amplas e sombra projetada nos quatro lados.
   - Indicador de percentagem de ampliação e botões de incremento e decremento.
3. **Painel lateral:**
   - Coluna vertical direita que aloja as opções da ferramenta ou separador ativo.

## Estados visíveis

- **Janela padrão:** separador Pincéis selecionado, painel lateral aberto à direita, tela centrada.
- **Painel recolhido:** quando a janela reduz de largura, o painel mantém proporção ou fixa largura mínima de 300 píxeis.
- **Botões Anular e Refazer:** desativados (aspeto atenuado) quando a respetiva pilha de histórico está vazia; ativos e com realce ao passar o ponteiro quando contêm ações.

## Comportamento observado

- Redimensionar a janela mantém a barra superior com altura fixa e expande a área de trabalho central.
- A tela permanece centrada na área de trabalho, a menos que o utilizador a desloque manualmente.
- O clique num separador alterna imediatamente o conteúdo apresentado no painel lateral direito.

## A confirmar

- Dimensões mínimas absolutas de redimensionamento da janela em sistemas com ecrãs pequenos.
- Resposta exata do centramento da tela perante barras de deslocamento quando a ampliação excede 100 %.

## Critérios de aceitação

1. (T) A barra superior tem altura correspondente a 9,7 % da altura da janela, com tolerância de 1 %.
2. (T) O painel lateral direito ocupa 17,2 % da largura da janela, com tolerância de 1 %.
3. (T) A área de trabalho central preenche o restante espaço entre a margem esquerda e o painel lateral.
4. (T) Os botões Anular e Refazer figuram na barra de topo e alternam entre estado ativo e inativo conforme a pilha do histórico.
5. (M) A cor de fundo da barra superior corresponde ao tom `#363941` com tolerância de desvio de cor delta-E inferior a 3.
