# Tarefa Zoom-01: Visualização de alta fidelidade, grelha de píxeis e controlo de zoom

Tarefa do marco v0.1 para dotar o `golden_paint` de um sistema profissional de ampliação e redução da tela. Substitui a filtragem linear da interface por amostragem do vizinho mais próximo com grelha de píxeis em ampliações elevadas e mipmaps em reduções, amplia os limites de escala de 0.01x a 256x e garante conversão matemática rigorosa das coordenadas do rato.

## 1. Âmbito da tarefa

- **Filtragem de amostragem na visualização:**
  - Em ampliações (escala >= 1.0x): utilização estrita de filtragem do vizinho mais próximo (`QQuickPaintedItem::setAntialiasing(false)` e amostragem `Fast` / Nearest Neighbour no shader ou pintura). Eliminação do desfoque linear na ampliação.
  - Em reduções (escala < 1.0x): utilização de mipmaps gerados na imagem composta para prevenir cintilação e distorção em reduções acentuadas.
  - Remoção de qualquer transformação ingénua de suavização linear no ficheiro `Main.qml`.
- **Limites de ampliação:**
  - Limite inferior: 0.01x (1 % do tamanho nominal).
  - Limite superior: 256.0x (25600 % de ampliação).
  - Substituição dos limites atuais de `canvas_item.cpp` (que limitavam entre 0.125x e 8.0x).
- **Grelha de píxeis física:**
  - A grelha de delimitação de píxeis é desenhada automaticamente sempre que o fator de escala for igual ou superior a 8.0x.
  - As linhas da grelha possuem espessura de 1 píxel físico no ecrã (desenhadas com contraste sutil sobre o fundo), alinhadas exatamente aos limites inteiros dos píxeis.
- **Conversão de coordenadas com truncatura para baixo (`floor`):**
  - A conversão das coordenadas de rato do ecrã para as coordenadas da tela utiliza `std::floor(localCoord / zoomFactor)`, garantindo que cada ponto dentro do quadrado do píxel mapeia com rigor para o mesmo índice inteiro.
- **Atalhos e comandos de navegação:**
  - Atalho para repor escala a 100 % (1.0x): `Ctrl + 0` e `Ctrl + 1`.
  - Atalho para ajustar o documento à área visível da janela: `Ctrl + 9`.
  - Manutenção do ponto de ancoragem no zoom com a roda do rato: a coordenada do documento sob o cursor permanece na mesma posição do ecrã após a variação de escala.

## 2. Casos limite obrigatórios

1. **Ampliação extrema a 256x:** o clique com o cursor em qualquer posição do píxel aumentado altera estritamente o píxel pretendido, sem desvios para células vizinhas.
2. **Redução extrema a 0.01x:** uma tela de 4000x4000 é visualizada sem bloqueios, sem estouro de memória e sem divisão por zero no cálculo de coordenadas.
3. **Fronteira com contraste acentuado a 16x:** uma linha divisória entre píxeis pretos (`#000000`) e brancos (`#FFFFFF`) renderiza no ecrã sem quaisquer valores cinzentos intermédios causados por filtragem linear.
4. **Passagem pelo limiar de 8x:** a ativação da grelha de píxeis a 8x não perturba a precisão do desenho e desativa-se de forma limpa abaixo de 8x.

## 3. Critérios de aceitação testáveis

1. (T) Teste automatizado de renderização comprova que, com zoom a 16x, uma transição de preto para branco não contém valores cinzentos intermédios no ecrã.
2. (T) Teste automatizado valida que um clique simulado com o rato a 256x deposita tinta com precisão exata no píxel correspondente ao cursor.
3. (T) A grelha de píxeis torna-se visível a partir de 8.0x e mantém linhas de 1 píxel físico de espessura.
4. (T) A variação de escala através da roda do rato preserva a posição da âncora sob o ponteiro.
5. (T) Os atalhos de teclado `Ctrl + 0` e `Ctrl + 9` ajustam a escala respetivamente para 1.0x e para as dimensões da janela.

## 4. O que não faz parte desta tarefa

- Ferramentas de navegação 3D ou rotação de câmara em espaço tridimensional.
- Filtros bicúbicos de exportação de ficheiros (esta tarefa altera apenas a visualização interativa).
