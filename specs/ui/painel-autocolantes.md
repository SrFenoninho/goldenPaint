# Painel de autocolantes e texturas 2D

Especificação do painel lateral de adesivos, texturas de superfície e elementos gráficos reutilizáveis.

## Finalidade

Definir a disposição e a interação com a galeria de autocolantes gráficos e texturas aplicáveis sobre a tela 2D.

## Marco

Marco M3 para o catálogo de autocolantes próprios ou com licença livre e aplicação na tela.

## Proporções medidas

Referência: janela padrão de 1920 por 1026 píxeis com painel lateral ocupando 17,2 % da largura total.

1. **Subnavegação no topo do painel:**
   - Três botões de categoria com altura de cerca de 40 píxeis:
     - Categoria 1: Autocolantes figurativos (desenhos e formas prontas).
     - Categoria 2: Texturas de superfície (madeira, pedra, tecidos).
     - Categoria 3: Autocolantes personalizados (ficheiros do utilizador).
2. **Grelha de miniaturas:**
   - Ocupa a área central do painel em grelha com 3 a 4 colunas de miniaturas quadradas.
   - Cada miniatura tem dimensão aproximada de 64 por 64 píxeis.
3. **Controlos de aplicação (quando um elemento está ativo na tela):**
   - Deslizador de opacidade (0 a 100 %).
   - Botão de carimbo (fixa o autocolante mantendo a ferramenta pronta para nova estampagem).
   - Botão de confirmação para concluir a inserção.

## Componentes por ordem

1. **Barra de categorias de autocolantes:** três ícones de seleção de separador interior.
2. **Botão de adicionar autocolante próprio:** botão retangular proeminente com o texto "Adicionar autocolante" na secção personalizada.
3. **Área de grelha:** lista com barra de rolagem vertical contendo as miniaturas disponíveis.
4. **Opções da instância na tela:**
   - Ajuste de opacidade.
   - Ferramenta de rotação e espelhamento.

## Estados visíveis

- **Navegação de galeria:** miniaturas exibidas com fundo suave; realce visual ao sobrepor o cursor.
- **Autocolante em posicionamento:** na tela surge a imagem cercada por uma envolvente retangular com alças de arrasto nos quatro cantos e botão de rotação superior.
- **Inserção confirmada:** a imagem é convertida em pixéis permanentes na camada ativa.

## Comportamento observado

- Clicar numa miniatura cria uma cópia da imagem centrada na tela de desenho.
- Arrastar as alças permite escalar uniformemente ou distorcer a proporção do autocolante caso a tecla Shift não esteja premida.
- O botão de carimbo estampa os pixéis na tela sem fechar a caixa delimitadora, permitindo repetições rápidas.

## A confirmar

- Formato de armazenamento interno das texturas e catálogo de assets próprios da comunidade aberta.

## Critérios de aceitação

1. (T) O painel apresenta as três categorias de seleção no topo.
2. (T) A grelha exibe miniaturas de autocolantes com suporte a rolagem vertical.
3. (T) A seleção de um autocolante posiciona a imagem na tela com alças de manipulação.
4. (T) O deslizador de opacidade varia a transparência do autocolante entre 0 % e 100 % antes da confirmação.
5. (M) Nenhum asset da Microsoft é utilizado no catálogo de autocolantes.
