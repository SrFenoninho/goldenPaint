# ADR 0007: Especificação matemática limpa para ferramentas determinísticas de arte de píxeis

## Estado

Aprovado.

## Contexto

Para suportar trabalho rigoroso de arte de píxeis sobre a arquitetura em camadas da biblioteca `libgolden`, o `golden_paint` necessita de ferramentas determinísticas ao nível do píxel inteiro: caneta de píxeis sem cantos redundantes em degrau, tinta simples sem sobreposição dupla de alfa no mesmo traço, borracha inteira discreta, preenchimento com tolerância por canal em modos contíguo e global, seleção por laço estritamente binária, reamostragem por vizinho mais próximo e primitivas geométricas inteiras sem suavização de arestas.

Por regra de licenciamento do projeto (licença MIT e protocolo de sala limpa em `docs/clean-room.md`), toda a implementação tem de derivar exclusivamente de algoritmos matemáticos públicos e especificações formais abertas, mantendo `libgolden` em C++20 puro sem dependências do Qt.

## Alternativas avaliadas

1. **Adaptação ou consulta de código de `aseprite/aseprite`:** Rejeitada liminarmente. O repositório moderno do Aseprite é distribuído sob licença proprietária (`Aseprite EULA`), incompatível com redistribuição sob licença aberta MIT e proibida pelas regras de sala limpa do projeto.
2. **Adaptação ou consulta de código de `LibreSprite`:** Rejeitada liminarmente. O projeto LibreSprite deriva de versões antigas sob licença `GPL-2.0`, cuja natureza copyleft é incompatível com a licença MIT do `golden_paint` e violaria a política estrita de zero código copyleft em `src/`.
3. **Implementação limpa de raiz em C++20 a partir da literatura matemática clássica:** Aprovada. Todos os algoritmos necessários (reta e elipse de Bresenham/ponto médio, filtragem de 8-conectividade mínima por janela de 3 píxeis, composição Porter-Duff `src-over`, inundação por intervalos com tabela de visitados e interpolação de ordem zero) pertencem ao domínio público matemático e descrevem-se em poucas dezenas de linhas determinísticas.

## Decisão

Implementar de raiz em `libgolden` (`src/core/`, sob licença MIT) os sete algoritmos determinísticos especificados abaixo, expondo os respetivos controlos e atalhos de produtividade na camada Qt Quick (`src/app/`).

## Especificação algorítmica limpa

### 1. Tinta Simple Ink e composição Porter-Duff na Caneta de Píxeis (`PixelPen`)

- **Composição `src-over`:** Cada carimbo da `PixelPen` compõe a cor de origem sobre o píxel existente através da fórmula padrão de Porter-Duff `src-over` (`blendPixel`), impedindo que traços com opacidade inferior a 100 % substituam o canal alfa de camadas opacas por valores semitransparentes.
- **Máscara de píxeis visitados por traço:** Durante um traço interativo (`beginStroke`, `continueStroke`, `endStroke`), mantém-se um vetor booleano `m_strokeVisited` de dimensão `largura * altura`. Cada célula `(x, y)` atingida pelo carimbo recebe `blendPixel` no máximo uma vez por traço, evitando escurecimento duplo em cruzamentos ou inversões de direção. Em chamadas isoladas a `paintLine` com opacidade parcial fora de um traço interativo, aplica-se uma máscara local temporária com o mesmo efeito.
- **Geometria da ponta para tamanho `N > 1`:** Quando `pixelSquareTip` é verdadeiro (omissão), o carimbo preenche o quadrado inteiro centrado `[p.x - N/2 .. p.x - N/2 + N - 1]`. Quando é falso, preenche o disco inteiro simétrico definido para `dx, dy` em `[0 .. N - 1]` pela inequação inteira `(2 * dx + 1 - N)^2 + (2 * dy + 1 - N)^2 <= N^2`.

### 2. Filtro Pixel-Perfect de remoção de cantos em L em tempo real para qualquer espessura (`m_size >= 1`)

Ativo para `BrushType::PixelPen` com `m_pixelPerfect == true` e qualquer `m_size >= 1` (ponta quadrada ou circular, opaca ou semitransparente) ao longo de `beginStroke`, `continueStroke` e `endStroke`:

- **Estado por traço:** Cópia base da camada no início do traço (`m_strokeBaseRaw`), máscara booleana de píxeis visitados (`m_strokeVisited`) e sequência de centros de carimbo (`m_strokeCenterPoints`).
- **Início (`beginStroke`):** Guarda-se `m_strokeBaseRaw = canvas.rawData()`, inicializa-se `m_strokeVisited` a zeros, regista-se `m_strokeCenterPoints = {p}` e carimba-se `p`.
- **Progressão (`continueStroke`):** Percorrem-se os passos inteiros 8-conexos de Bresenham entre o último ponto recebido e o novo ponto, ignorando coordenadas consecutivas repetidas. Para cada novo passo `s`:
  - Adiciona-se `s` a `m_strokeCenterPoints`.
  - Se `m_pixelPerfect == true` e os últimos três centros `(A, B, C)` formam um canto ortogonal em L (`(|B.x - A.x| + |B.y - A.y| == 1) && (|C.x - B.x| + |C.y - B.y| == 1) && |C.x - A.x| == 1 && |C.y - A.y| == 1`), remove-se `B` de `m_strokeCenterPoints`, calcula-se a caixa local de reparação `repairRect = [B.x - m_size .. B.x + m_size] x [B.y - m_size .. B.y + m_size]` intersetada com a tela, restauram-se os píxeis e as marcas de `m_strokeVisited` dentro de `repairRect` a partir de `m_strokeBaseRaw`, e re-carimbam-se todos os centros de `m_strokeCenterPoints` cuja ponta interseta `repairRect` restringindo a escrita a `repairRect`.
  - Caso contrário, carimba-se apenas `s` usando `m_strokeVisited` (`Simple Ink`).
- **Fim (`endStroke`):** Libertam-se `m_strokeVisited`, `m_strokeBaseRaw` e `m_strokeCenterPoints`.

### 3. Borracha discreta na grelha inteira (ponta quadrada ou circular)

Quando `Eraser::useMyPaint()` é `false` (modo predefinido na interface gráfica do `golden_paint`), `paintPoint` escreve `m_eraseColor` sem meios-tons no quadrado inteiro centrado `[p.x - N/2 .. p.x - N/2 + N - 1]` quando `pixelSquareTip()` é verdadeiro, ou no disco inteiro `(2 * dx + 1 - N)^2 + (2 * dy + 1 - N)^2 <= N^2` quando `pixelSquareTip()` é falso e `N > 1`. `paintLine` percorre o segmento discreto com o algoritmo inteiro de Bresenham ponto a ponto. O construtor de `golden::Eraser` conserva `m_useMyPaint = true` por compatibilidade com os testes dedicados do motor artístico `libmypaint`.

### 4. Varrimento de balde com tolerância por canal e máscara de visitados

A função `floodFill(canvas, start, fillColor, tolerance, contiguous)` normaliza `tol = clamp(tolerance, 0, 255)` e avalia a distância de Chebyshev em RGBA:
`max(|r - tr|, |g - tg|, |b - tb|, |a - ta|) <= tol`.

- **Modo global (`contiguous == false`):** Varre linearmente todos os píxeis da camada, substituindo por `fillColor` todos os píxeis dentro da tolerância cujo valor difira de `fillColor`.
- **Modo contíguo (`contiguous == true`):** Executa varrimento iterativo por intervalos horizontais 4-conexos apoiado num vetor obrigatório `visited` de tamanho `largura * altura`. O registo explícito de visitados garante terminação em tempo linear `O(W * H)` mesmo quando `fillColor` pertence à vizinhança de tolerância de `targetColor`.

### 5. Máscara de laço binária `{0, 255}`

Em `rasterizeLassoMask`, após a rasterização vetorial do polígono fechado em PlutoVG, cada amostra de cobertura alfa é quantizada por limiar fixo (`alfa >= 128 ? 255 : 0`). Deste modo, cortar ou mover seleções diagonais transporta píxeis inteiros sem deixar resíduos semitransparentes na posição de origem.

### 6. Escala por vizinho mais próximo (interpolação de ordem zero)

Quando `nearestNeighbor == true` em `Canvas::resample` e `LayerStack::resample`, cada coordenada de destino `(x, y)` mapeia por aritmética inteira de 64 bits para:
`srcX = min(int((int64_t(x) * m_width) / newWidth), m_width - 1)` e `srcY = min(int((int64_t(y) * m_height) / newHeight), m_height - 1)`, preservando a paleta original sem criar cores intermédias.

### 7. Primitivas geométricas 2D Pixel-Perfect

Com `ShapeParams::pixelPerfect == true`:

- Sem rotação (`|rotationDeg| <= 1e-4`), para qualquer espessura inteira `sw = max(1, round(strokeWidth))`:
  - `Line`: algoritmo inteiro de Bresenham entre as extremidades arredondadas, carimbando uma máscara inteira centrada de diâmetro `sw` (quadrada quando `sw <= 2`, disco inteiro `(2 * dx + 1 - sw)^2 + (2 * dy + 1 - sw)^2 <= sw^2` quando `sw >= 3`) numa máscara binária sem dupla mistura.
  - `Rectangle`: moldura inteira exata de espessura `sw` dentro da caixa `[round(x) .. round(x + w) - 1, round(y) .. round(y + h) - 1]` após o preenchimento inteiro interior.
  - `Ellipse`: algoritmo inteiro de ponto médio simétrico nos quatro quadrantes inscrito na caixa inteira `[round(x), round(y), round(w), round(h)]`, carimbando simetricamente a máscara inteira de diâmetro `sw` em cada ponto do contorno após o preenchimento por linhas horizontais.
- Nos restantes tipos de forma ou rotações não nulas: a superfície RGBA gerada por PlutoVG é quantizada por limiar `alfa >= 128` para a opacidade exata pretendida ou `0`, eliminando toda a suavização subpíxel nas arestas.

## Consequências

- **Positivas:** Paridade funcional determinística para arte de píxeis e empacotamento limpo sob licença MIT, mantendo compatibilidade integral com as ferramentas artísticas existentes e com a bateria de testes de mutação.
- **Negativas:** Alocação temporária de um byte por píxel da camada durante um traço ativo de `PixelPen` ou uma operação contígua de balde (~0,48 MB numa tela padrão de `800x600`), libertada ou reutilizada de imediato.

## Critérios de aceitação

1. (T) `libgolden` permanece isenta de qualquer cabeçalho ou ligação ao Qt e livre de código sob licenças copyleft.
2. (T) O filtro `Pixel-Perfect`, a tinta `Simple Ink`, a borracha discreta, o balde com tolerância, o laço binário, o vizinho mais próximo e as formas inteiras passam verificações determinísticas byte a byte em Debug, Release e Sanitizers.

