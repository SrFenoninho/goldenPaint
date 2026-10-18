# Painel de pincéis e ferramentas de arte

Especificação do painel lateral direito de ferramentas de arte, parâmetros de traço e paleta de cores.

## Finalidade

Definir os componentes, a disposição visual e o comportamento do painel lateral direito quando o separador Pincéis está selecionado.

## Marco

Marco M1 para a seleção de pincel simples, borracha, balde, conta-gotas e paleta básica; M3 para a totalidade dos dez tipos de pincel e acabamentos.

## Proporções medidas

Referência: janela padrão de 1917 por 1030 píxeis.

1. **Painel lateral:**
   - Largura: 329 píxeis (17,16 % da largura da janela).
   - Margens internas laterais: 18 píxeis a 24 píxeis (~1,0 % a 1,2 % da largura).
2. **Grelha de ferramentas de arte:**
   - Ocupa a faixa superior do painel, de y=110 a y=260 (cerca de 14,5 % da altura da janela).
   - Arranjo: 10 ícones dispostos em duas linhas horizontais de 5 colunas cada.
   - Cada ícone tem dimensão aproximada de 50 por 50 píxeis, com espaçamento regular entre centros de 60 píxeis.
3. **Controlos de afinação do traço:**
   - Ocupam a faixa de y=270 a y=480 (cerca de 20,4 % da altura da janela).
   - Deslizador de Espessura: barra horizontal com indicador de valor numérico à direita.
   - Deslizador de Opacidade: barra horizontal com percentagem (0 % a 100 %).
   - Menu suspenso de Acabamento: caixa de seleção retangular com altura de 36 píxeis.
4. **Área de cor:**
   - Ocupa a faixa de y=490 a y=780 (cerca de 28,1 % da altura da janela).
   - Mostrador da cor ativa: círculo ou retângulo proeminente de 44 por 44 píxeis.
   - Botão de conta-gotas: botão quadrado de 44 por 44 píxeis contíguo à cor ativa.
   - Grelha da paleta: matriz de 18 amostras de cores predefinidas dispostas em três linhas de seis colunas cada, com amostras de cerca de 44 por 44 píxeis e passo regular de 45 píxeis, ocupando x=1620 a x=1888 e y=805 a y=940.
   - Cores medidas por linha:
     - Linha 1: `#FFFFFF`, `#C3C3C3`, `#585858`, `#000000`, `#88001B`, `#EC1C24`.
     - Linha 2: `#FF7F27`, `#FFCA18`, `#FDECA6`, `#FFF200`, `#C4FF0E`, `#0ED145`.
     - Linha 3: `#8CFFFB`, `#00A8F3`, `#3F48CC`, `#B83DBA`, `#FFAEC8`, `#B97A56`.
   - Botão para adicionar cor personalizada situado abaixo da matriz de cores.

## Componentes por ordem

1. **Título da secção:** texto identificativo no topo do painel.
2. **Grelha de dez ferramentas:**
   - Linha 1: Caneta de marcador, Caneta de caligrafia, Pincel a óleo, Aguarela, Caneta de píxel.
   - Linha 2: Lápis de grafite, Borracha, Giz de cera, Aerógrafo, Balde de preenchimento.
3. **Deslizador de Espessura:** etiqueta, linha de curso e caixa de texto de valor em píxeis.
4. **Deslizador de Opacidade:** etiqueta, linha de curso e percentagem.
5. **Menu de Acabamento:** seletor com quatro opções (Mate, Brilhante, Metal baço, Metal polido).
6. **Bloco de cor:**
   - Amostra da cor ativa.
   - Ferramenta de conta-gotas.
7. **Paleta de cores:**
   - Grelha com amostras circulares de cores predefinidas.
   - Botão para adicionar nova cor personalizada.

## Estados visíveis

- **Ferramenta ativa:** ícone selecionado com contorno de realce azul e fundo branco contrastante.
- **Ferramenta inativa:** ícone sobre fundo cinzento suave do painel, com realce leve ao sobrepor o ponteiro.
- **Conta-gotas em uso:** botão ativado com fundo azul; ponteiro do rato sobre a tela muda para o ícone de pipeta.
- **Acabamento expandido:** menu suspenso aberto sobrepondo os elementos imediatamente inferiores sem deslocar a grelha.

## Comportamento observado

- Clicar num ícone de pincel torna-o imediatamente ativo e atualiza a gama permitida nos deslizadores de espessura e opacidade.
- A ferramenta Borracha oculta os controlos de cor e acabamento, mantendo apenas espessura e opacidade.
- A ferramenta Balde oculta o deslizador de espessura e apresenta o parâmetro de tolerância de preenchimento.
- Clicar numa cor da paleta substitui a cor ativa e aplica-a à ferramenta em utilização.
- Clicar no botão de adicionar cor personalizada abre o diálogo de edição de cor.

## A confirmar

- Limites exatos (mínimo e máximo em píxeis) de espessura para cada um dos dez pincéis.
- Tratamento de acabamentos no motor 2D puro (se afetam reflexo simulado ou apenas parâmetros de traço).

## Critérios de aceitação

1. (T) A grelha de ferramentas contém exatamente dez opções nas duas linhas especificadas.
2. (T) O painel lateral aloja os controlos de espessura, opacidade, acabamento, cor ativa, conta-gotas e paleta com largura fixa de 17,2 % da janela (tolerância de 1 %).
3. (T) O clique na Borracha desativa o seletor de cor no painel.
4. (T) O clique no Conta-gotas ativa a amostragem de cor e altera o ponteiro do rato sobre a tela.
5. (M) A paleta apresenta a grelha de cores com botão de adição que invoca o seletor de cor.
