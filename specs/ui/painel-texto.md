# Painel de texto 2D

Especificação do painel lateral de tipografia e formatação de texto bidimensional.

## Finalidade

Definir os componentes e o comportamento do painel lateral quando o separador Texto está ativo para inserção de legendas e tipografia na tela.

## Marco

Marco M3 para a rasterização de texto 2D na camada ativa.

## Proporções medidas

Referência: janela padrão de 1920 por 1030 píxeis com painel lateral ocupando 17,2 % da largura total.

1. **Modo de texto no topo:**
   - No original existiam botões para Texto 2D e Texto 3D; o Texto 3D fica explicitamente fora de âmbito.
   - O painel opera exclusivamente no modo de texto plano 2D.
2. **Controlos tipográficos:**
   - Caixa de seleção de fonte: largura total do painel útil (cerca de 280 píxeis), altura de 36 píxeis.
   - Campo numérico de tamanho da fonte: largura de cerca de 80 píxeis, altura de 36 píxeis.
   - Linha de botões de estilo: botões quadrados de 36 por 36 píxeis para Negrito, Itálico e Sublinhado.
   - Linha de alinhamento: três botões quadrados para alinhamento à Esquerda, Centro e Direita.
3. **Área de cor do texto:**
   - Ocupa a metade inferior do painel com mostrador de cor ativa, conta-gotas e grelha de paleta.

## Componentes por ordem

1. **Seletor de tipo de letra:** menu suspenso com as fontes instaladas no sistema.
2. **Tamanho do texto:** campo de entrada numérica em pontos tipográficos.
3. **Barra de estilo:** botões de alternância para Negrito, Itálico e Sublinhado.
4. **Barra de alinhamento:** botões de alternância exclusiva para Esquerda, Centro e Direita.
5. **Opção de preenchimento de caixa:** alternância para fundo opaco ou transparente da caixa de texto.
6. **Paleta de cores:** seletor de cor com paleta e conta-gotas para a cor dos carateres.

## Estados visíveis

- **Texto em edição na tela:** caixa delimitadora com linha tracejada e cursor intermitente.
- **Botões de estilo ativados:** botão com fundo azul e símbolo branco quando o respetivo atributo está ativo.
- **Alinhamento ativo:** apenas um dos três botões de alinhamento surge em estado selecionado.

## Comportamento observado

- Clicar na tela com a ferramenta ativa cria uma caixa de texto no ponto clicado.
- Digitar introduz carateres renderizados com a fonte e tamanho atuais.
- Clicar fora da caixa de texto ou noutra ferramenta conclui a edição e rasteriza os carateres na camada de destino.
- O redimensionamento da caixa de texto pela alça direita ajusta a quebra automática de linha.

## A confirmar

- Mecanismo exato de renderização de tipos de letra complexos e suporte a ligaduras tipográficas.

## Critérios de aceitação

1. (T) O painel de texto disponibiliza seleção de família de fonte, tamanho numérico, estilos (negrito, itálico, sublinhado) e alinhamentos.
2. (T) A escrita na caixa de texto na tela atualiza os carateres em tempo real.
3. (T) A alteração de estilo ou cor reflete-se no texto selecionado ou na caixa ativa.
4. (M) A confirmação da caixa de texto fixa os pixéis correspondentes na tela.
