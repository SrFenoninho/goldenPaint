# Seletor e edição de cor personalizada

Especificação do diálogo flutuante de seleção de cor nos modelos HSV e RGB.

## Finalidade

Definir a geometria, os componentes e o comportamento do diálogo de edição de cor que permite ao utilizador escolher ou afinar uma cor personalizada e adicioná-la à paleta do documento.

## Marco

Marco M1 para a seleção direta de cor e campos numéricos; M3 para o diálogo completo com pré-visualização comparativa.

## Proporções medidas

Referência: janela padrão de 1917 por 1030 píxeis.

1. **Caixa de diálogo modal:**
   - Largura: cerca de 1100 píxeis (57,24 % da largura da janela).
   - Altura: cerca de 845 píxeis (82,04 % da altura da janela).
   - Centrada na área de trabalho da aplicação, com fundo escurecido semitransparente sobre a tela.
2. **Zona de escolha visual (lado esquerdo do diálogo):**
   - Ocupa cerca de 60 % da largura interior do diálogo.
   - Área quadrada de gradiente cromático (saturação e luminosidade) com cerca de 450 por 450 píxeis.
   - Faixa vertical ou arco de seleção de matiz (espectro completo de 0° a 360°).
   - Marcador circular de arrasto sobre a área cromática.
3. **Zona de valores numéricos e amostra (lado direito do diálogo):**
   - Ocupa cerca de 35 % da largura interior do diálogo.
   - Retângulo duplo de comparação: amostra da cor anterior e amostra da nova cor selecionada.
   - Quatro caixas de texto com rótulos correspondentes:
     - Vermelho (0 a 255)
     - Verde (0 a 255)
     - Azul (0 a 255)
     - Código hexadecimal (formato `#RRGGBB`)
4. **Zona de confirmação (base do diálogo):**
   - Dois botões retangulares: OK (Guardar / Adicionar) e Cancelar, alinhados à direita no canto inferior.

## Componentes por ordem

1. **Título:** "Adicionar cor" ou "Editar cor" no topo da caixa de diálogo.
2. **Superfície bidimensional de matiz/saturação:** quadrado interativo com cursor de ponteiro.
3. **Barra de espectro cromático:** deslizador vertical para escolha de matiz global.
4. **Mostrador comparativo:** caixa visual com a cor original e a cor resultante.
5. **Entradas numéricas RGB:** três campos de entrada com limites estritos de 0 a 255.
6. **Entrada de texto hexadecimal:** campo com prefixo `#` aceitando 6 caracteres hexadecimais.
7. **Botões de ação:** botão primário OK e botão secundário Cancelar.

## Estados visíveis

- **Diálogo aberto:** resto da interface obscurecido com máscara semitransparente que bloqueia cliques na tela de desenho.
- **Campo numérico com foco:** contorno de realce azul e texto selecionado para edição rápida.
- **Valor inválido:** se o utilizador inserir um valor fora de 0-255 ou caracteres hexadecimais incorretos, o campo reverte para o último valor válido ou ajusta ao limite mais próximo.

## Comportamento observado

- Arrastar o cursor no quadrado cromático atualiza em tempo real a amostra e os campos RGB e hexadecimal.
- Alterar qualquer dos campos numéricos move instantaneamente a posição do cursor no quadrado cromático.
- Premir OK confirma a nova cor, fecha o diálogo, torna-a a cor ativa da ferramenta e adiciona-a à grelha de cores personalizadas.
- Premir Cancelar ou a tecla Escape fecha o diálogo sem alterar a cor ativa nem a paleta.

## A confirmar

- Persistência das cores personalizadas adicionadas entre diferentes sessões de utilização da aplicação.

## Critérios de aceitação

1. (T) O diálogo de cor apresenta o quadrado cromático, a barra de matiz, os campos numéricos RGB e o campo hexadecimal.
2. (T) A alteração dos valores de Vermelho, Verde e Azul atualiza o valor hexadecimal e vice-versa.
3. (T) Os campos numéricos recusam valores inferiores a 0 e superiores a 255.
4. (T) O botão OK aplica a nova cor à ferramenta ativa e encerra o diálogo.
5. (M) O diálogo posiciona-se de forma centrada com tolerância de 2 % em relação ao centro da janela.
