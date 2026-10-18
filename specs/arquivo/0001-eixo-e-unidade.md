# ADR 0001, eixo para cima e unidade

Estado: **aprovado** em 2026-10-18 pelo utilizador, com uma parte em `INFERIDO`.

## Contexto

O Paint 3D trabalha em unidades de motor de jogo, e o campo de rotação da
interface é o único que mostra um número. A aplicação Linux precisa de uma
convenção interna para que cena, Malhas e ficheiros todos falem a mesma língua.

Três factos medidos constrain a escolha:

- O FBX exportado pelo original declara `UpAxis` a 1, que é Y para cima, e não o
  Z por omissão do formato (EV-0223).
- As coordenadas de vértice nos três formatos exportados são as mesmas, 238.68
  em X e 190.35 em Y e em Z, com um factor de 0.001 (EV-0222).
- O glTF não declara eixo nem unidade. O 3MF declara `unit="millimeter"`.

## Decisão, parte 1: eixo

**Y para cima.**

É o que o único dos três formatos que declara eixo declara, e é o que o glTF
assume por omissão. Converter para Z paraumpôr o FBX seria introduzir uma
transformação que o original não tem.

## Decisão, parte 2: unidade interna

**Metro.**

O valor interno é um comprimento em metros, em `double`. A escala entra só na
fronteira, ao ler e ao escrever cada formato.

A medição da face ao mundo real que o Paint 3D assume **não está feita**, e
`specs/formats/paint-project-exportacoes.md` diz isso. Isto é `INFERIDO`: o
metro é a escolha de implementação, não uma medição do original. Se a medição
mostrar outra coisa, muda-se a constante e não a arquitectura.

## Decisão, parte 3: saída do 3MF, ainda em `INFERIDO`

**Não decidido. Não se classifica o ficheiro do original como defeito.**

O 3MF exportado pelo Paint 3D declara `unit="millimeter"` e leva uma escala de
0.001. Lido à letra, dá um cubo com 0,2387 milímetros de aresta, o que é
implausível. Duas leituras são possíveis e a evidência não decide:

1. O original tem um defeito no exportador de 3MF.
2. A escala de 0.001 é a conversão para metros e o `unit="millimeter"` fica para
   baixo, e quem lê o ficheiro com uma implementação independente descobre o que
   sai.

Para decidir é preciso medir:

- A dimensão implícita do mesmo cubo no 3MF e no GLB, lida sem qualquer código
  nosso.
- Como uma implementação independente interpreta a unidade e a transformação de
  build. Se a `lib3mf` estiver instalada, usa-se. Se não, a especificação 3MF.

Só depois de medido é que se escreve a decisão de saída do 3MF, e ela vai para
aqui. Até lá, o nosso escritor de 3MF não está especificado.

## Consequências

- `src/core/` guarda metros, com Y para cima, e não sabe nada de formatos.
- Cada transcoder converte na fronteira, e os testes de ida e volta medem o erro
  de conversão em vez de assumirem que é zero.
- A exportação de GLB e de 3MF da nossa aplicação, decidida pelo utilizador em
  2026-10-18, parte desta convenção e não tenta produzir projectos compatíveis
  com o Paint 3D.

## O que este ADR não decide

- A face ao mundo real que o Paint 3D assume. `INFERIDO`.
- A escala de saída do 3MF. `INFERIDO`, à espera da medição.
- Se o valor interno é `float` ou `double`. Escolha do builder.