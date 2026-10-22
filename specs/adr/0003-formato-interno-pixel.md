# ADR 0003: Formato interno do píxel e modelo de mistura de camadas

## Estado

Aprovado.

## Contexto

A introdução de camadas com transparência e modos de mistura exige uma convenção determinística sobre a representação do canal alfa em memória e sobre o processo numérico de fusão dos píxeis sobrepostos.

## Alternativas avaliadas

1. **Alfa pré-multiplicado no armazenamento da camada:**
   - As componentes de cor são armazenadas já ponderadas pelo alfa: `(R*A/255, G*A/255, B*A/255, A)`.
   - Vantagem: simplifica o cálculo de interpolação linear e mistura Porter-Duff Over básica.
   - Desvantagem: perda irreversível de informação cromática quando o alfa é baixo ou nulo, provocando distorções de tom ao alterar a opacidade da camada ou ao pintar sucessivamente com traços translúcidos.

2. **Alfa direto (unassociated / straight alpha) no armazenamento da camada:**
   - As componentes RGB mantêm os seus valores plenos (0 a 255) independentemente do canal alfa associado.
   - Vantagem: preserva integralmente as cores originais da camada. A alteração dinâmica da opacidade global da camada não degrada o sinal de cor subjacente. É o formato padrão exigido pelos PNGs das camadas do OpenRaster.
   - Desvantagem: requer atenção matemática no cálculo da composição final para evitar arredondamentos indevidos.

## Decisão

1. **Armazenamento:**
   - Cada píxel de camada é armazenado em memória no formato **RGBA de 32 bits em alfa direto** (8 bits por canal: Vermelho, Verde, Azul e Alfa, entre 0 e 255).
2. **Opacidade efetiva:**
   - A opacidade efetiva de um píxel é calculada multiplicando o canal alfa individual do píxel pela opacidade global da camada (0,0 a 1,0):
     `A_efetivo = (A_pixel * Opacidade_Camada) / 255`.
3. **Cálculo de mistura e composição:**
   - Durante a composição vertical das camadas sobre a superfície de destino, as cores são combinadas segundo os modos de mistura definidos:
     - **Normal (svg:src-over):** operação padrão Porter-Duff Over.
     - **Multiplicar (svg:multiply):** multiplica o valor do topo pelo fundo e divide por 255 (`C_topo * C_fundo / 255`).
     - **Ecrã (svg:screen):** inverte as cores, multiplica os seus complementos e subtrai a 255 (`255 - ((255 - C_topo) * (255 - C_fundo) / 255)`).
     - **Sobrepor (svg:overlay):** o critério de decisão condicional baseia-se estritamente no valor do canal da camada de baixo (fundo). Se o valor do fundo for inferior a 128 (fundo escuro), multiplica o dobro da cor de topo pela cor de fundo e divide por 255; se o valor do fundo for igual ou superior a 128 (fundo claro), aplica o modo ecrã duplicado, subtraindo a 255 o dobro do produto dos complementos a 255 de ambas as cores dividido por 255.
     - **Escurecer (svg:darken):** seleciona o menor valor entre o topo e o fundo (`min(C_topo, C_fundo)`).
     - **Clarear (svg:lighten):** seleciona o maior valor entre o topo e o fundo (`max(C_topo, C_fundo)`).
   - A cor mista é então interpolada com a cor de fundo com base em `A_efetivo`.

## Consequências

- As camadas mantêm total integridade visual ao ajustar a opacidade.
- A exportação e importação de ficheiros PNG no formato OpenRaster é direta, sem necessidade de desmultiplicar cores.
