# Painel de formas 2D

Especificação do painel lateral de desenho vetorial plano de formas, linhas e curvas.

## Finalidade

Definir os componentes, grelhas e opções do painel lateral direito quando o separador Formas 2D se encontra selecionado.

## Marco

Marco M3 para a totalidade das formas geométricas, linhas e respetivos parâmetros de contorno e preenchimento.

## Proporções medidas

Referência: janela padrão com painel lateral ocupando 17,16 % da largura e 90,29 % da altura.

1. **Painel lateral:**
   - Largura correspondente a 17,2 % da largura total da janela.
   - Cor de fundo: cinzento claro `#F0F2F3`.
2. **Grelha de linhas e curvas:**
   - Ocupa a secção superior do painel (altura aproximada de 80 píxeis em janela de referência).
   - Linha reta, curva de 3 pontos, curva de 4 pontos e linha com pontas.
3. **Grelha de formas 2D:**
   - Ocupa a faixa intermédia (altura de cerca de 180 píxeis).
   - Matriz com figuras geométricas planas: círculo, retângulo, triângulo, polígonos regulares, estrelas, setas, coração e balões de diálogo.
4. **Controlos de contorno e preenchimento:**
   - Faixa inferior do painel (cerca de 250 píxeis).
   - Tipo de contorno e deslizador de espessura de traço.
   - Seletor de cor de contorno.
   - Tipo de preenchimento (sem preenchimento ou cor sólida) e respetivo seletor de cor.
   - Deslizadores de opacidade para contorno e preenchimento.

## Componentes por ordem

1. **Subtítulo:** Linhas e curvas.
2. **Grelha de traçados básicos:** conjunto de botões com os tipos de linha vetorial.
3. **Subtítulo:** Formas bidimensionais.
4. **Grelha de geometrias planas:** botões para seleção da forma a inserir.
5. **Opções de estilo da forma:**
   - Seletor de cor e espessura do contorno.
   - Seletor de modo e cor de preenchimento.
   - Deslizador de opacidade (0 a 100 %).
6. **Ações de confirmação na tela:**
   - Ícone de carimbo (duplica a forma mantendo o modo ativo).
   - Botão de confirmação para fixar os pixéis na camada ativa.

## Estados visíveis

- **Forma selecionada:** ícone com rebordo azul no painel; na tela surge a caixa delimitadora com alças de rotação e escala.
- **Forma em edição:** alças nos vértices permitem redimensionar e rodar antes de fixar os pixéis.
- **Preenchimento desativado:** opção "Nenhum" selecionada; o interior da forma mantém-se transparente.

## Comportamento observado

- Clicar numa forma e arrastar o cursor sobre a tela cria a figura vetorial no retângulo de arrasto.
- Enquanto a caixa delimitadora estiver ativa, alterar a cor ou a espessura no painel reflete-se imediatamente na forma.
- Clicar fora da caixa ou no botão de confirmação rasteriza os pixéis na camada ativa.

## A confirmar

- Quantidade exata de pontos de controlo paramétricos nas curvas complexas.
- Tolerância de adesão a ângulos fixos (15°, 45°, 90°) durante a rotação da forma premindo a tecla Shift.

## Critérios de aceitação

1. (T) O painel apresenta a secção de linhas e curvas e a secção de formas bidimensionais.
2. (T) O clique numa forma ativa a ferramenta de inserção sobre a tela.
3. (T) Os controlos permitem definir cor de contorno, cor de preenchimento e espessura da linha.
4. (M) A forma inserida pode ser redimensionada através das alças da envolvente antes da rasterização.
