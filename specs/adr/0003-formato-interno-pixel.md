# ADR 0003: Formato interno do pixel e modelo de mistura de camadas

## Estado

Aprovado.

## Contexto

A introducao de camadas com transparencia e modos de mistura exige uma convencao deterministica sobre a representacao do canal alfa em memoria e sobre o processo numerico de fusao dos pixeis sobrepostos.

## Alternativas avaliadas

1. **Alfa pre-multiplicado no armazenamento da camada:**
   - As componentes de cor sao armazenadas ja ponderadas pelo alfa: `(R*A/255, G*A/255, B*A/255, A)`.
   - Vantagem: simplifica o calculo de interpolacao linear e mistura Porter-Duff Over basica.
   - Desvantagem: perda irreversiveis de informacao cromatica quando o alfa e baixo ou nulo, provocando distorcoes de tom ao alterar a opacidade da camada ou ao pintar sucessivamente com tracos translucidos.

2. **Alfa direto (unassociated / straight alpha) no armazenamento da camada:**
   - As componentes RGB mantem os seus valores plenos (0 a 255) independentemente do canal alfa associado.
   - Vantagem: preserva integralmente as cores originais da camada. A alteracao dinamica da opacidade global da camada nao degrada o sinal de cor subjacente. E o formato padrao exigido pelos PNGs das camadas do OpenRaster.
   - Desvantagem: requer atencao matematica no calculo da composicao final para evitar arredondamentos indevidos.

## Decisao

1. **Armazenamento:**
   - Cada pixel de camada e armazenado em memoria no formato **RGBA de 32 bits em alfa direto** (8 bits por canal: Vermelho, Verde, Azul e Alfa, entre 0 e 255).
2. **Opacidade efetiva:**
   - A opacidade efetiva de um pixel e calculada multiplicando o canal alfa individual do pixel pela opacidade global da camada (0,0 a 1,0):
     `A_efetivo = (A_pixel * Opacidade_Camada) / 255`.
3. **Calculo de mistura e composicao:**
   - Durante a composicao vertical das camadas sobre a superficie de destino, as cores sao combinadas segundo os modos de mistura definidos:
     - **Normal (svg:src-over):** operacao padrao Porter-Duff Over.
     - **Multiplicar (svg:multiply):** `C_topo * C_fundo / 255`.
     - **Ecra (svg:screen):** `255 - ((255 - C_topo) * (255 - C_fundo) / 255)`.
     - **Sobrepor (svg:overlay):** se `C_fundo < 128`: `(2 * C_topo * C_fundo) / 255`, caso contrario `255 - (2 * (255 - C_topo) * (255 - C_fundo) / 255)`.
     - **Escurecer (svg:darken):** `min(C_topo, C_fundo)`.
     - **Clarear (svg:lighten):** `max(C_topo, C_fundo)`.
   - A cor mista e entao interpolada com a cor de fundo com base em `A_efetivo`.

## Consequencias

- As camadas mantem total integridade visual ao ajustar a opacidade.
- A exportacao e importacao de ficheiros PNG no formato OpenRaster e direta, sem necessidade de desmultiplicar cores.
