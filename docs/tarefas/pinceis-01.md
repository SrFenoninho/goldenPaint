# Tarefa Pincéis-01: Integração da libmypaint e predefinições artísticas

Tarefa central do marco v0.1 para migrar o sistema de pintura da `libgolden` para a biblioteca `libmypaint`. Substitui as aproximações preliminares por predefinições artísticas de qualidade em formato `.myb` sob licença CC0, assegura fidelidade de traço na camada ativa sem alterar o sistema de desfazer, e estabelece testes estatísticos de diferenciação entre ferramentas.

## 1. Âmbito da tarefa

- **Integração do motor `libmypaint` na `libgolden`:**
  - Implementação da superfície de desenho `MyPaintSurface` em C++ puro, adaptando as chamadas de desenho da biblioteca para operar diretamente sobre a classe `golden::Canvas` (matriz contígua de píxeis RGBA32 da camada ativa).
  - A `libgolden` permanece estritamente independente de qualquer dependência ou cabeçalho do Qt.
- **Migração das ferramentas para a `libmypaint`:**
  - Os oito tipos de pincel artísticos e a borracha passam a ser executados pelo motor da `libmypaint`:
    1. Marcador (`Marker`)
    2. Caneta de caligrafia (`Calligraphy`)
    3. Pincel a óleo (`OilBrush`)
    4. Aguarela (`Watercolor`)
    5. Caneta de píxel (`PixelPen`)
    6. Lápis de grafite (`GraphitePencil`)
    7. Giz de cera (`Crayon`)
    8. Aerógrafo (`SprayCan`)
    9. Borracha (`Eraser` em modo de apagamento de alfa)
- **Predefinições de pincel em formato `.myb`:**
  - Inclusão de um ficheiro `.myb` por ferramenta proveniente do repositório `mypaint-brushes`, dedicado ao domínio público sob licença Creative Commons Zero (CC0).
  - Todos os ficheiros `.myb` são versionados numa pasta dedicada (ex.: `src/core/brushes/` ou `assets/brushes/`), acompanhados da licença e metadados de proveniência.
- **Ligação de parâmetros dinâmicos:**
  - O deslizador de espessura (1 a 100) mapeia para o raio logarítmico da predefinição (`MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC`).
  - O deslizador de opacidade (1 % a 100 %) modula a propriedade de opacidade base (`MYPAINT_BRUSH_SETTING_OPAQUE`).
  - A cor RGBA ativa ajusta as definições cromáticas do pincel (`MYPAINT_BRUSH_SETTING_COLOR_H`, `MYPAINT_BRUSH_SETTING_COLOR_S`, `MYPAINT_BRUSH_SETTING_COLOR_V`).
  - A borracha atua apagando para canal alfa 0.
- **Preservação integral do histórico (`UndoStack`):**
  - A lógica de gravação do estado anterior e posterior na camada ativa (`CanvasChangeCommand`) mantém-se idêntica, garantindo reversibilidade exata em todas as ferramentas.
- **Regeneração da folha de contacto:**
  - Atualização do utilitário `tools/gera_folha_contacto.cpp` para renderizar os traços utilizando a `libmypaint`, gerando nova folha de contacto de alta resolução para inspeção visual humana.

## 2. Casos limite obrigatórios

1. **Traço rápido com poucos eventos de rato:** interpolação e dinâmica interna da `libmypaint` evitam nós e descontinuidades abruptas entre pontos distantes.
2. **Espessura unitária (tamanho 1):** depósito pontual fino e estável sem erros de divisão por zero na geometria da predefinição.
3. **Borracha sobre fundo colorido:** apaga estritamente os píxeis da camada ativa para transparência total (`alfa = 0`), sem deixar resíduos cinzentos.
4. **Repetibilidade determinística:** verificar se a injeção da mesma sequência de coordenadas e tempo produz o mesmo resultado; caso a `libmypaint` utilize fontes não determinísticas internas, registar documentalmente essa característica.

## 3. Critérios de aceitação testáveis

1. (T) A classe `Brush` da `libgolden` instancia e utiliza a `libmypaint` sem qualquer inclusão de cabeçalhos do Qt.
2. (T) As 9 predefinições `.myb` encontram-se versionadas com licença CC0 e são carregadas com sucesso no arranque.
3. (T) Alterações de espessura, opacidade e cor refletem-se comprovadamente no raio e nos valores depositados no buffer de píxeis.
4. (T) Teste de diferenciação: para traços idênticos de teste, cada par de pincéis produz métricas estatísticas distintas (comparando cobertura de área, variância de alfa e largura efetiva).
5. (T) O comando de desfazer repõe com exatidão byte a byte a camada ativa no estado anterior ao traço.
6. (M) A folha de contacto é regenerada e disponibilizada para validação visual humana.

## 4. O que não faz parte desta tarefa

- Edição interativa de curvas de dinâmica do pincel (as predefinições são estáticas por ferramenta).
- Modos tridimensionais de relevo de tinta (reservados para fase futura de engenharia reversa de shaders).
