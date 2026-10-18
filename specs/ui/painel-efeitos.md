# Painel de efeitos e filtros de cor 2D

Especificação do painel lateral de filtros cromáticos e efeitos de tonalidade aplicáveis à tela e camadas.

## Finalidade

Definir as opções e a grelha de filtros visuais de cor para ajuste tonal do documento bidimensional.

## Marco

Marco M3 para os filtros de cor aplicados sobre a composição ou camada ativa.

## Proporções medidas

Referência: janela padrão com painel lateral direito de 17,2 % da largura total da janela.

1. **Painel de efeitos:**
   - Largura: cerca de 329 píxeis (17,16 % da largura da janela).
   - Cor de fundo: cinzento claro `#F0F2F3`.
2. **Grelha de filtros cromáticos:**
   - Ocupa a metade superior do painel, com grelha de miniaturas circulares ou quadradas de amostras tonais.
   - Arranjo: matriz de 4 colunas com cerca de 16 filtros predefinidos.
3. **Controlos de intensidade e iluminação:**
   - No original existia um disco cromático de ângulo de luz 3D; esse elemento fica **marcado como fora de âmbito**.
   - O painel 2D apresenta apenas o deslizador de intensidade do filtro tonal selecionado (0 a 100 %).

## Componentes por ordem

1. **Título da secção:** Efeitos e filtros de cor.
2. **Grelha de filtros:** conjunto de amostras com pré-visualização da tonalidade (Normal, Quente, Frio, Sépia, Monocromático, Alto contraste, Névoa, etc.).
3. **Deslizador de intensidade:** controlo deslizante para graduar a força do efeito sobre os pixéis.
4. **Elementos 3D fora de âmbito:** a rotação de luz direcional e projeção de sombras 3D do original não são implementadas.

## Estados visíveis

- **Filtro ativo:** miniatura destacada com contorno colorido azul e fundo contrastante.
- **Filtro neutro (Normal):** tela com as cores originais sem desvio cromático.

## Comportamento observado

- Clicar numa amostra de filtro aplica imediatamente uma matriz de cor ou curva de transferência sobre o resultado composto da tela.
- Ajustar o deslizador de intensidade interpola linearmente entre a cor original e a cor filtrada.
- A aplicação do efeito é não destrutiva até que a operação seja fundida na camada.

## A confirmar

- Fórmulas matemáticas exatas das matrizes de conversão de cor de cada um dos filtros predefinidos.

## Critérios de aceitação

1. (T) O painel apresenta a grelha de filtros cromáticos 2D e o controlo de intensidade.
2. (T) A seleção de um filtro altera os valores RGB da tela composta conforme a matriz do efeito.
3. (T) A intensidade a 0 % mantém os pixéis originais inalterados.
4. (M) A roda de luzes e sombras tridimensionais do Paint 3D original está ausente e assinalada como fora de âmbito.
