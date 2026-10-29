# ADR 0006: Adoção da biblioteca PlutoVG para formas vetoriais 2D e máscara de laço livre

## Estado

Aprovado.

## Contexto

O marco M3c do `golden_paint` exige a implementação do painel e da ferramenta de Formas 2D (`specs/ui/painel-formas-2d.md`), abrangendo quatro tipos de linhas e curvas (linha reta, curva quadrática de 3 pontos, curva cúbica de 4 pontos e linha com seta) e treze formas geométricas fechadas (retângulo, retângulo arredondado, elipse/círculo, triângulo, pentágono, hexágono, estrela, setas nas quatro direções, coração e balão de fala), com controlo de espessura de contorno, cor e opacidade de contorno, preenchimento sólido com opacidade ou ausente, e rotação arbitrária. Adicionalmente, a ferramenta de seleção por laço livre (`FreeformSelect`) requer a rasterização de um polígono fechado arbitrário numa máscara de cobertura alfa.

Por regra de arquitetura (`docs/produto.md`), a biblioteca nuclear `libgolden` mantém-se em C++20/C puro sem qualquer cabeçalho ou ligação ao Qt, pelo que `QPainterPath` não pode ser utilizado dentro de `libgolden`.

## Alternativas avaliadas

1. **Rasterizador geométrico próprio em C++ (`libgolden`):** Implementação manual de varrimento de polígonos, subdivisão adaptativa de curvas de Bézier, expansão de traços com junções e pontas e suavização subpíxel. Rejeitado pelas sete perguntas do projeto por reinventar algoritmos complexos já resolvidos por bibliotecas abertas compactas.
2. **Cairo (`libcairo`):** Biblioteca vetorial 2D madura, mas distribuída sob licenças LGPL-2.1 ou MPL-1.1, proibidas pelas regras de licenciamento permissivo do projeto.
3. **PlutoVG (`sammycage/plutovg`):** Biblioteca C11 autónoma de gráficos vetoriais 2D, sem dependências externas além da biblioteca matemática padrão (`libm`), distribuída sob licença MIT. Suporta caminhos cúbicos e quadráticos de Bézier, arcos elípticos, preenchimento (regras não-zero e par-ímpar), traçado com espessura, pontas e junções configuráveis, matrizes de transformação afim 2D e suavização analítica de cobertura.

## Confirmação de licença e origem

- **Biblioteca:** PlutoVG, versão 1.3.3.
- **Autor:** Samuel Ugochukwu.
- **Licença:** MIT (`src/core/plutovg/LICENSE`, registada em `THIRD_PARTY`).
- **Origem:** https://github.com/sammycage/plutovg.

## Decisão

Incorporar o código-fonte C de **PlutoVG 1.3.3** (licença MIT) em `src/core/plutovg/`, compilado estaticamente e ligado à `libgolden` sem dependências externas adicionais.

## Arquitetura de integração

1. **Compilação multiplataforma:**
   - Os onze ficheiros `.c` de PlutoVG compilam num alvo estático C11 `plutovg` com as definições `PLUTOVG_BUILD`, `PLUTOVG_BUILD_STATIC`, `PLUTOVG_DISABLE_FONT_FACE_CACHE_LOAD` e `PLUTOVG_DISABLE_IMAGE_WRITE`.
   - A ligação à biblioteca matemática `m` é protegida por expressão geradora `$<$<NOT:$<BOOL:${WIN32}>>:m>` para compatibilidade direta com MSVC no Windows.
2. **Conversão de formato de píxel:**
   - A superfície interna `plutovg_surface_t` opera em ARGB32 pré-multiplicado nativo, enquanto `golden::Canvas` armazena RGBA32 não pré-multiplicado (ADR 0003).
   - Após a rasterização numa superfície circunscrita à caixa delimitadora da forma, `plutovg_convert_argb_to_rgba` converte o bloco para RGBA32 e `golden::pasteBlock` aplica a composição Porter-Duff Over na camada ativa.
3. **Seleção por laço livre (`FreeformSelect`):**
   - O polígono fechado capturado pelo rato é preenchido a branco opaco numa superfície PlutoVG restrita à caixa envolvente do polígono, extraindo-se o canal alfa como máscara de cobertura `[0, 255]` para cortar, copiar, mover e eliminar regiões não retangulares na camada ativa.

## Consequências

- **Positivas:** Geometria vetorial 2D completa com suavização de arestas, curvas de Bézier exatas, rotações afins e laço livre dentro da `libgolden` sem depender do Qt e sem pacotes adicionais em integração contínua.
- **Negativas:** Adição de cerca de onze ficheiros C estáticos ao tempo de compilação inicial de `src/core`, mitigada pela ausência de dependências externas.

## Critérios de aceitação

1. (T) `libgolden` compila com PlutoVG estática em Linux e Windows sem incluir qualquer cabeçalho do Qt.
2. (T) As linhas, curvas, formas 2D fechadas e máscara de laço livre produzem píxeis coerentes com oráculos geométricos independentes.

