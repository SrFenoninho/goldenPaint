# Tarefa M3a-fix: Correção do painel de pincéis, determinismo aritmético do aerógrafo e validação de CI

Tarefa de consolidação e correção do marco M3a. Corrige desvios de especificação na interface do painel de pincéis, remove controlos residuais de 3D, estabelece determinismo em aritmética inteira para o aerógrafo com valores calculados à mão, e valida formalmente a configuração de integração contínua.

## 1. Âmbito da tarefa

- **Remoção de acabamentos tridimensionais:**
  - Remoção completa da secção de seleção de acabamento (Mate, Brilhante, Metal baço, Metal polido) do ficheiro `src/app/qml/BrushesPanel.qml`.
  - Remoção dos testes que exigiam a presença do controlo de acabamento. Trata-se de funcionalidade exclusiva de renderização 3D, sem efeito em pintura bidimensional.
- **Conformidade geométrica da paleta de cores:**
  - A grelha de cores do painel de pincéis regressa estritamente às especificações de `specs/ui/painel-pinceis.md`: 18 amostras dispostas em 3 linhas de 6 colunas.
  - Cada amostra possui formato rigorosamente quadrado com 44 píxeis de lado (eliminação de contornos circulares).
  - Teste de interface dedicado que afere a geometria e falha caso a forma não seja quadrada.
- **Ferramenta inicial predefinida ao arranque:**
  - Como o pincel simples original não dispõe de botão na grelha, a aplicação arranca com o Marcador (`Marker`) selecionado por omissão.
  - Teste que verifica o estado inicial de seleção no arranque do componente.
- **Eventos reais de interação nos deslizadores:**
  - Os testes de interface de espessura e opacidade em `tests/test_ui_tools.cpp` passam a atuar exclusivamente através de eventos de entrada simulados (`QTest::mousePress` e `QTest::mouseMove` sobre as calhas dos deslizadores, ou teclas direcionais `Qt::Key_Left` e `Qt::Key_Right`).
  - Proibição absoluta de chamadas diretas a métodos internos (`setBrushSize`, `setBrushOpacity`) ou `setProperty`.
- **Determinismo estrito em aritmética inteira para o aerógrafo:**
  - O cálculo de dispersão de gotas no aerógrafo (`SprayCan`) é convertido integralmente para aritmética inteira, eliminando funções de vírgula flutuante (`std::sin`, `std::cos`, `std::sqrt`) cujos arredondamentos variam entre arquiteturas e bibliotecas matemáticas.
  - Implementação via amostragem por rejeição num quadrado circunscrito (com verificação de raio ao quadrado `dx*dx + dy*dy <= r*r`) alimentada pelo gerador `xorshift32`, ou através de tabela pré-calculada de constantes inteiras.
  - Os valores de referência dos testes unitários que fixam píxeis são calculados manualmente com base na regra estipulada, e não extraídos da saída do código compilado.
- **Correção e validação do fluxo de trabalho `.github/workflows/ci.yml`:**
  - Correção dos pacotes no Ubuntu 24.04: remoção do pacote espúrio `qt6-quickcontrols2-5-dev` (nomenclatura de Qt 5) e garantia das dependências reais (`qt6-base-dev`, `qt6-declarative-dev`, `qml6-module-qtquick-controls`).
  - Confirmação dos módulos e ferramentas da ação de instalação do Qt no Windows.
  - Validação sintática formal do ficheiro YAML através de analisador Python (`PyYAML`), com registo explícito de itens confirmados e eventuais pendências para validação em execução remota no GitHub.

## 2. Casos limite obrigatórios

1. **Amostra de cor com formato estritamente quadrado:** raio de arredondamento nulo (`radius: 0`) e dimensões fixas de 44x44 píxeis para todas as 18 amostras da paleta.
2. **Arraste do deslizador aos limites:** evento de rato arrastado para além do início ou fim do deslizador fixa respetivamente o valor mínimo e máximo (1 a 100 na espessura, 1 % a 100 % na opacidade).
3. **Dispersão do aerógrafo em raio zero ou unitário:** espessura unitária produz deposição pontual estável sem divisão por zero nem ciclo infinito de rejeição.
4. **Reprodutibilidade multiplataforma:** a sequência de píxeis depositados pelo aerógrafo com semente fixa gera os mesmos valores em sistemas de 32 e 64 bits.

## 3. Critérios de aceitação testáveis

1. (T) O painel de pincéis não contém qualquer elemento com identificador de acabamento (`brushFinish`) e a propriedade foi removida da interface.
2. (T) Teste automatizado confirma que as amostras da paleta possuem largura e altura iguais a 44 píxeis e raio zero, reprovando formatos circulares.
3. (T) Teste de arranque confirma que o `currentTool` inicial corresponde ao Marcador.
4. (T) Teste de deslizadores opera via eventos `QTest` e valida a alteração de espessura e opacidade sem manipulação de propriedades internas.
5. (T) O aerógrafo utiliza aritmética inteira sem chamadas trigonométricas e os testes de fixação de píxeis usam coordenadas deduzidas pela regra formal.
6. (T) O ficheiro `.github/workflows/ci.yml` contém apenas pacotes existentes no Ubuntu 24.04 e passa sem avisos na validação sintática formal de YAML.

## 4. O que não faz parte desta tarefa

- Implementação de transformações de tela ou ferramentas de seleção (reservadas para M3b).
- Alterações aos formatos de arquivo ou ao núcleo da pilha de camadas.
