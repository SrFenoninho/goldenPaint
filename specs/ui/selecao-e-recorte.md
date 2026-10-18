# Seleção de área e recorte de tela

Especificação das ferramentas de seleção retangular, manipulação de conteúdo e recorte de documento.

## Finalidade

Definir o comportamento e a interface das ferramentas de demarcação de área, operações de edição de seleção e recorte das dimensões da tela.

## Marco

Marco M3 para a seleção de área, movimentação de conteúdo, corte e redimensionamento por recorte.

## Proporções medidas

Referência: janela padrão de 1920 por 1029 píxeis.

1. **Painel lateral de seleção (quando há área demarcada):**
   - Largura: 329 píxeis (17,16 % da largura da janela).
   - Ocupa a coluna vertical direita em substituição temporária do painel de pincéis.
   - Botão principal "Recortar": botão largo no topo do painel com altura de 40 píxeis.
   - Bloco de edição: botões em grelha para Cortar, Copiar, Colar e Eliminar.
   - Bloco de rotação: botões de rotação e inversão da área recortada.
2. **Caixa de seleção sobre a tela:**
   - Retângulo delimitador com alças quadradas de 8 por 8 píxeis nos vértices e no ponto médio das quatro arestas.
   - Ponto de rotação destacado sobre o bordo superior.
3. **Modo de recorte de tela:**
   - A área exterior ao retângulo de corte surge obscurecida com máscara cinzenta semitransparente.
   - Alças de canto proeminentes com espessura de 4 píxeis para arrasto de fronteira.
   - Painel lateral apresenta botões de "Concluir" (OK) e "Cancelar".

## Componentes por ordem

1. **Painel de ações de seleção:**
   - Botão de recorte para a seleção.
   - Ações de transferência (Cortar, Copiar, Colar).
   - Ação de exclusão (Eliminar conteúdo).
   - Ferramentas de orientação geométrica (inversão e rotação da área selecionada).
2. **Painel de recorte de tela:**
   - Campos de leitura e edição direta da nova largura e altura.
   - Botão de validação de corte.
   - Botão de cancelamento de corte.
3. **Manipulador na tela:**
   - Caixa envolvente com alças ativas de redimensionamento e deslocamento.

## Estados visíveis

- **Seleção ativa:** linha perimetral visível contornando os pixéis selecionados; conteúdo pode ser arrastado deixando o fundo limpo ou na cor de fundo.
- **Recorte ativo:** tela envolta por máscara de escurecimento exterior; alças respondem ao arrasto do rato ajustando a moldura.

## Comportamento observado

- Clicar e arrastar com a ferramenta de seleção cria uma moldura retangular.
- Arrastar o interior da seleção move os pixéis para nova posição na camada ativa.
- Clicar em "Recortar" durante uma seleção reduz imediatamente as dimensões de todo o documento para o tamanho do retângulo delimitado.
- No modo de recorte livre, confirmar o corte redimensiona a tela e descarta os pixéis situados fora da área selecionada.
- Premir Escape ou cancelar restaura as dimensões da tela sem qualquer alteração.

## A confirmar

- Suporte a seleção com canal alfa parcial e suavização de bordas na colagem de conteúdo.

## Critérios de aceitação

1. (T) A demarcação de seleção exibe a caixa delimitadora com alças nos cantos e centros de aresta.
2. (T) O comando Cortar copia os pixéis selecionados para a área de transferência e limpa a região na camada.
3. (T) O comando Recortar ajusta a largura e altura do documento para as dimensões exatas da seleção.
4. (T) O cancelamento do modo de recorte repõe as dimensões anteriores sem perda de dados.
5. (M) A máscara exterior de recorte apresenta atenuação visual distinta da área útil conservada.
