# Painel de tela e dimensões do documento

Especificação do painel lateral de configuração das propriedades físicas da tela de desenho.

## Finalidade

Definir os controlos de dimensionamento, transparência, rotação e orientação da tela de desenho 2D.

## Marco

Marco M1 para a transparência e dimensões básicas; M3 para o redimensionamento dinâmico e transformações geométricas (rotação e espelhamento).

## Proporções medidas

Referência: janela padrão de 1920 por 1023 píxeis com painel lateral ocupando 17,2 % da largura total.

1. **Painel de tela:**
   - Largura: cerca de 329 píxeis (17,16 % da largura da janela).
   - Altura: 100 % da área útil vertical abaixo da barra superior.
   - Cor de fundo: cinzento claro `#F0F2F3`.
2. **Interruptores de visualização:**
   - Dois seletores de alternância (chave liga/desliga):
     - "Mostrar tela": visibilidade da superfície de desenho.
     - "Tela transparente": alternância entre fundo branco opaco e canal alfa limpo.
3. **Controlos de redimensionamento:**
   - Seletor de unidades: Píxeis e Percentagem.
   - Caixas de texto numérico para Largura e Altura com largura aproximada de 110 píxeis cada.
   - Duas caixas de verificação:
     - Bloquear proporções da tela.
     - Redimensionar imagem com a tela.
4. **Grupo de rotação e inversão:**
   - Quatro botões quadrados de 40 por 40 píxeis dispostos em linha horizontal para:
     - Rodar 90° no sentido anti-horário.
     - Rodar 90° no sentido horário.
     - Espelhar horizontalmente.
     - Espelhar verticalmente.

## Componentes por ordem

1. **Secção de visibilidade da tela:**
   - Comutador para mostrar ou ocultar a moldura da tela.
   - Comutador para ativar a transparência do fundo.
2. **Secção de redimensionamento:**
   - Alternância de unidades (Píxeis versus %).
   - Entrada de Largura.
   - Entrada de Altura.
   - Opção de fixação de proporção.
   - Opção de escalonamento da imagem existente.
3. **Secção de rotação e rotação de eixos:**
   - Botões de rotação de noventa graus à esquerda e à direita.
   - Botões de inversão horizontal e vertical.

## Estados visíveis

- **Tela opaca:** superfície de desenho branca sólida contrastando com o fundo cinzento da área de trabalho.
- **Tela transparente:** superfície de desenho preenchida com padrão quadriculado cinzento e branco para indicar transparência.
- **Proporção bloqueada:** ícone de cadeado fechado unindo as caixas de largura e altura; alterar um valor calcula o outro de imediato.

## Comportamento observado

- Ativar a tela transparente preserva os traços já desenhados e substitui o fundo branco por transparência.
- Alterar as dimensões numéricas com a opção de redimensionar imagem escala os pixéis existentes; sem essa opção, apenas a área útil é expandida ou recortada.
- Os comandos de rotação rodam o documento completo e todas as suas camadas em passos de 90 graus.

## A confirmar

- Dimensões máximas permitidas para a tela em memória sem degradação excessiva de desempenho.

## Critérios de aceitação

1. (T) O painel de tela apresenta os comutadores de transparência e visibilidade.
2. (T) Os campos de Largura e Altura atualizam o tamanho em píxeis do documento.
3. (T) A ativação da transparência expõe o canal alfa nulo no fundo sem alterar os traços já pintados.
4. (T) Os comandos de rotação rodam a imagem em 90 graus exatos e os de espelhamento invertem os eixos horizontal ou vertical.
5. (M) A interface dispõe os quatro botões de rotação alinhados com tolerância de 2 píxeis.
