# Especificação do Formato OpenRaster (.ora)

Especificação do formato de ficheiro OpenRaster adotado pelo golden_paint para a preservação e persistência de projetos bidimensionais com camadas.

## 1. Finalidade e enquadramento

O formato OpenRaster (`.ora`) é um padrão aberto para troca e armazenamento de imagens matriciais com múltiplas camadas, desenhado para interoperabilidade entre aplicações livres como Krita, GIMP e MyPaint. Baseia-se num arquivo no formato contentor ZIP contendo dados estruturados em XML e imagens em formato PNG.

## 2. Estrutura do contentor ZIP

O ficheiro `.ora` segue as seguintes regras estritas de organização:

1. **Entrada `mimetype`:**
   - É obrigatoriamente o primeiro ficheiro do arquivo ZIP (índice 0).
   - O seu conteúdo textual exato é a cadeia `image/openraster` sem quebra de linha.
   - É gravado estritamente sem compressão (modo de armazenamento direto, `STORED` / `ZIP_CM_STORE`), sem dados de cabeçalho extra, permitindo identificação de tipo no deslocamento 30 do contentor.
2. **Descritor da estrutura (`stack.xml`):**
   - Ficheiro XML situado na raiz do arquivo (`stack.xml`) codificado em UTF-8.
   - Declara as dimensões do documento, a hierarquia da pilha de camadas e as propriedades individuais de cada uma.
3. **Imagens das camadas (`data/`):**
   - Cada camada matricial é guardada como um ficheiro PNG individual com compressão sem perdas dentro da pasta interna `data/` (exemplo: `data/layer0.png`, `data/layer1.png`).
4. **Pré-visualização composta (`mergedimage.png`):**
   - Ficheiro PNG situado na raiz do ZIP com a composição completa de todas as camadas visíveis renderizadas, permitindo pré-visualização imediata por gestores de ficheiros e visualizadores simples.
5. **Miniatura (`Thumbnails/thumbnail.png`):**
   - Miniatura em PNG com dimensão máxima de 256 por 256 píxeis preservando as proporções do documento.

## 3. Especificação do ficheiro stack.xml

Estrutura formal em XML:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<image w="800" h="600" version="0.0.1">
  <stack>
    <layer name="Desenho" src="data/layer1.png" opacity="0.85" visibility="visible" composite-op="svg:multiply" x="0" y="0"/>
    <layer name="Fundo" src="data/layer0.png" opacity="1.0" visibility="visible" composite-op="svg:src-over" x="0" y="0"/>
  </stack>
</image>
```

### Atributos da imagem (`<image>`):
- `w`: largura total da tela em píxeis (inteiro positivo).
- `h`: altura total da tela em píxeis (inteiro positivo).
- `version`: versão do formato OpenRaster (o golden_paint escreve `0.0.1` ou `0.0.3` e aceita qualquer versão `0.0.x`).

### Atributos da camada (`<layer>`):
- `src`: caminho relativo dentro do arquivo ZIP para a imagem PNG correspondente.
- `name`: nome amigável da camada apresentado na interface de utilizador.
- `opacity`: valor decimal entre `0.0` (completamente transparente) e `1.0` (completamente opaca). O valor por omissão é `1.0`.
- `visibility`: visibilidade da camada, com valores `visible` (visível) ou `hidden` (oculta).
- `composite-op`: operador de composição e mistura. O golden_paint suporta:
  - `svg:src-over`: modo normal.
  - `svg:multiply`: multiplicar.
  - `svg:screen`: ecrã.
  - `svg:overlay`: sobrepor.
  - `svg:darken`: escurecer.
  - `svg:lighten`: clarear.
- `x`, `y`: coordenadas inteiras de posicionamento do canto superior esquerdo da camada relativamente à tela do documento.

## 4. Política de leitura, escrita e compatibilidade

1. **Gravação pelo golden_paint:**
   - Gera sempre `mimetype` como primeiro ficheiro descompactado.
   - Grava `stack.xml` com a pilha de camadas disposta da superior para a inferior: o primeiro elemento de `<stack>` é o topo da pilha ("The first element in a stack is the uppermost.", conforme a especificação oficial em https://openraster.org/baseline/layer-stack-spec.html).
   - Exporta cada camada como ficheiro PNG RGBA em `data/layer{N}.png`.
   - Gera `mergedimage.png` com a composição exata visível.
   - Gera `Thumbnails/thumbnail.png` redimensionado a um máximo de 256x256 píxeis.
2. **Leitura pelo golden_paint:**
   - Valida a presença de `stack.xml`. Se não existir `stack.xml` mas existir `mergedimage.png`, carrega o documento com uma única camada contendo essa imagem.
   - Extrai as dimensões `w` e `h` do documento.
   - Itera pelos elementos `<layer>` segundo a norma oficial em https://openraster.org/baseline/layer-stack-spec.html ("The first element in a stack is the uppermost."), onde o primeiro elemento lido é a camada de topo, e carrega os píxeis do caminho indicado em `src`.
   - Interpreta deslocamentos `x` e `y`: no modelo de buffer contíguo, o golden_paint copia os píxeis da camada importada para a sua posição correspondente dentro dos limites da tela.
3. **Tratamento de elementos desconhecidos ou não suportados:**
   - **Modos de mistura não reconhecidos:** caso o atributo `composite-op` refira um modo desconhecido, o golden_paint assume `svg:src-over` (modo normal), garantindo a exibição dos píxeis sem perda de dados.
   - **Grupos aninhados (`<stack>` dentro de `<stack>`):** camadas contidas dentro de grupos aninhados são extraídas e aplanadas sequencialmente na ordem em que aparecem.
   - **Elementos estranhos:** nós de texto ou vetores desconhecidos são ignorados sem provocar erro de carregamento das restantes camadas matriciais.

## 5. Critérios de aceitação

1. (T) A primeira entrada do arquivo ZIP gerado é `mimetype`, armazenada sem compressão (`ZIP_CM_STORE`), com o conteúdo exato `image/openraster`.
2. (T) O manifesto `stack.xml` é codificado em UTF-8 válido e descreve todas as camadas com atributos `name`, `opacity`, `visibility` e `composite-op`.
3. (T) A leitura de um ficheiro `.ora` válido reconstitui todas as camadas preservando dimensões, modos e dados de píxeis byte a byte.
4. (T) Modos de mistura desconhecidos no elemento `composite-op` revertem de forma segura para `svg:src-over`.
5. (M) Ficheiro `.ora` gravado pelo golden_paint contém a imagem composta `mergedimage.png` e a miniatura em `Thumbnails/thumbnail.png`.
