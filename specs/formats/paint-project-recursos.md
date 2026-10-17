# Projectos do Paint 3D, recursos de cena

> **Fora do âmbito da fase 3, salvo decisão tua.** A fase 3 implementa a estrutura, que é o que o motor grava e o que o utilizador vê. O que está aqui fica escrito e medido, mas não se constrói nada a partir disto sem a tua decisão.

Divide-se de `paint-project.md`, que foi spec única até 2026-10-17. As três partes são `paint-project-estrutura.md`, `paint-project-recursos.md` e `paint-project-exportacoes.md`. As EVs são as mesmas e não mudaram de número, e a numeração dos critérios recomeça em cada parte.

## Finalidade

O Paint 3D grava, para cada nó de cena com textura, cinco ficheiros `Resources_*`. São eles que fazem um cubo ocupar 7,9 MB em vez de 682 bytes de geometria, porque o número de elementos é por texel e não por vértice.

Esta spec cobre os quatro tipos de recurso que há nas amostras: `Resources_Mesh_<id>`, `Resources_Surfaces_N`, `Resources_SurfaceNormals_N` e `Resources_Heirarchies_N`.

Fica por decidir o que se faz com eles. O que se sabe está medido e o que não se sabe está na secção do que fica em aberto, com a tentativa que foi feita.

## Os ficheiros de recurso

Os ficheiros `Resources_*` guardam o que a malha de um nó não guarda, e são
eles que explicam o tamanho de uma pasta de projecto. Esta secção cobre só a
estrutura geral. O conteúdo de cada malha fica para a fase 3.

### Quantos ficheiros e como se chamam

OBSERVADO. `Checkpoint` não tem ficheiro de recurso. As outras nove pastas têm
cinco ficheiros de recurso por nó, e `Checkpoint (7)` e `Checkpoint (10)` têm dois
nós e dez ficheiros (EV-0190).

OBSERVADO. As cinco famílias são `Resources_Mesh_<id do nó>.bin`,
`Resources_Heirarchies_N.bin`, `Resources_SurfaceNormals_N.bin` e dois ficheiros
`Resources_Surfaces_N.bin` (EV-0190).

OBSERVADO. Só o `Mesh` leva o identificador do nó no nome. O `Heirarchies` e o
`SurfaceNormals` de um nó têm sempre o mesmo índice, 1 para o primeiro nó e 2 para
o segundo. Os dois `Surfaces` de um nó têm índices que não são vizinhos dos do
outro nó: em `06-dois-cubos` o primeiro cubo usa 8 e 9 e o segundo usa 41 e 42, e
em `09-texto` os dois nós usam 11 e 12 (EV-0190).

DESCONHECIDO. Como é que os índices de `Surfaces` são atribuídos, quando 8 e 9
num nó e 41 e 42 no seguinte da mesma pasta não são consecutivos. O que se tentou:
ler o índice dos vinte ficheiros `Surfaces` e comparar com os dos outros nós da
mesma pasta. O que falta: a rotina que atribui os índices.

### `Resources_Mesh_<id>`

OBSERVADO. A carga útil começa com o identificador do nó em dois inteiros de 32
bits, o de baixo primeiro, com `0xFFFFFFFF` em cima, e os dois juntos são o mesmo
identificador que está no nome do ficheiro. A seguir vêm dois inteiros de 32 bits:
24 e 36 para o cubo, 212 e 1260 para o doodle, 112 e 216 para a malha de texto
(EV-0191).

| Offset na carga útil | Tamanho | Campo | Valor medido |
| --- | --- | --- | --- |
| 0 | 4 | `uint32`, parte de baixo do identificador do nó | 27, 29 ou 36 |
| 4 | 4 | `uint32`, parte de cima | `0xFFFFFFFF` |
| 8 | 4 | `uint32` | 24, 212 ou 112 |
| 12 | 4 | `uint32` | 36, 1260 ou 216 |

OBSERVADO. O tamanho acompanha o número de vértices da malha e não o número de
nós. O `Mesh` do primeiro cubo tem 682 bytes e é byte a byte igual ao `Mesh` do
segundo cubo de `06-dois-cubos`, também com 682 bytes. O doodle tem 10 162 bytes e
a malha de texto 3154 (EV-0191).

DESCONHECIDO. O que são os dois inteiros e a divisão da carga útil em secções. O
que se tentou: ler a carga como inteiros e como vírgulas, procurar a maior
sequência de palavras de 16 e de 32 bits todas menores do que 36, que tem 6
palavras de 16 bits, e testar se a carga é um múltiplo de A vezes 12 mais B vezes 2
ou de A vezes 8 mais B vezes 4. O que falta: a rotina que escreve o `Mesh`.

### `Resources_Surfaces_N`

OBSERVADO. O primeiro inteiro da carga útil é igual ao número N do nome do ficheiro,
nos vinte ficheiros. O segundo é zero nos vinte. O terceiro e o quarto crescem
juntos e valem 2048 e 569, 4096 e 1138, 1024 e 465, ou 128 e 84, conforme o caso. O
quinto é 257 nos vinte. O sexto é o campo que muda com a cor. O sétimo é zero e o
oitavo é 105216, 111872, 10496 ou 33792 (EV-0192).

| Offset na carga útil | Tamanho | Campo | Valor medido |
| --- | --- | --- | --- |
| 0 | 4 | `uint32`, índice do recurso | igual ao N do nome |
| 4 | 4 | `uint32` | 0 nos vinte |
| 8 | 4 | `uint32` | 2048, 4096, 1024 ou 128 |
| 12 | 4 | `uint32` | 569, 1138, 465 ou 84 |
| 16 | 4 | `uint32` | 257 nos vinte |
| 20 | 4 | `uint32` | muda com a cor |
| 24 | 4 | `uint32` | 0 nos vinte |
| 28 | 4 | `uint32` | 105216, 111872, 10496 ou 33792 |

DESCONHECIDO. O que são os sete inteiros e o formato da carga que vem a seguir. O
que se tentou: ler a carga como inteiros de 32 bits, procurar as assinaturas de
zstd, lz4, gzip, xz, lzma, bzip2, zlib, brotli, DDS, PNG e ktx2 nos primeiros 4096
bytes, e nenhuma aparece. A carga não é divisível por 4, 8, 12, 16, 24 nem 48. O
que falta: a rotina que escreve o `Surfaces`.

### `Resources_SurfaceNormals_N`

OBSERVADO. A carga útil tem 14 bytes de cabeçalho e depois 4 vezes n bytes, em que
n é o segundo inteiro de 32 bits. A fórmula fecha sem resto nos dez ficheiros:
4 654 030 é 14 mais 4 vezes 1 163 504, 18 628 846 é 14 mais 4 vezes 4 657 208 e
40 734 é 14 mais 4 vezes 10 180 (EV-0193).

| Offset na carga útil | Tamanho | Campo | Valor medido |
| --- | --- | --- | --- |
| 0 | 4 | `uint32` | 2 nos dez |
| 4 | 4 | `uint32`, n | 10 180 a 4 657 208 |
| 8 | 6 | não medido | o terceiro inteiro é zero e o quarto é um |
| 14 | 4 por n | elemento | ver EV-0193 |

OBSERVADO. O mesmo n aparece no `Resources_Heirarchies_N.bin` com o mesmo índice, e
os dois ficheiros descrevem o mesmo conjunto de elementos (EV-0193).

OBSERVADO. O `SurfaceNormals` guarda as normais em ficheiro próprio, separados das
superfícies, e tem o seu próprio índice e o seu próprio tamanho. Nada é partilhado
com o `Surfaces` além do índice (EV-0193).

DESCONHECIDO. O que é um elemento destes 4 bytes. O que se tentou: ler os 4 bytes
como um inteiro e como quatro inteiros com sinal de 8 bits, e contar o quarto byte
de cada grupo, que toma vinte valores com 31, 159, 0 e 63 a dominar. O que falta: um
ficheiro com poucos elementos para comparar com o motor.

### `Resources_Heirarchies_N`

OBSERVADO. A carga útil tem cinco inteiros de 32 bits antes dos dados: 2, depois 9,
10 ou 6 conforme a amostra, depois o n, depois zero, depois 4. O n é o mesmo do
`SurfaceNormals` com o mesmo índice. A seguir vêm trincas de vírgulas flutuantes, e
no primeiro cubo de `02-cubo` começam por -239.382, -239.382, -239.382, 239.382,
239.382, 239.382, 0.00208871 três vezes, e depois bytes iguais a 1 (EV-0194).

| Offset na carga útil | Tamanho | Campo | Valor medido |
| --- | --- | --- | --- |
| 0 | 4 | `uint32` | 2 nos dez |
| 4 | 4 | `uint32` | 9, 10 ou 6 |
| 8 | 4 | `uint32`, n | o mesmo do `SurfaceNormals` |
| 12 | 4 | `uint32` | 0 |
| 16 | 4 | `uint32` | 4 |
| 20 | variável | elemento | ver EV-0194 |

OBSERVADO. O tamanho não é função só do n. A carga útil menos n vale 29 389 com n
igual a 1 163 504, 37 465 com n igual a 1 252 784, 106 973 com n igual a 474 992 e
8453 com n igual a 10 180, e a razão entre as duas coisas varia entre 0.025 e 0.83
(EV-0194).

OBSERVADO. A hierarquia é de elementos do recurso, e não de nós nem de materiais da
cena. O ficheiro existe uma vez por nó e o seu índice acompanha o nó, e não a cena,
e a carga útil tem o mesmo n do `SurfaceNormals` do mesmo nó (EV-0194).

DESCONHECIDO. O que são os cinco inteiros, em particular o segundo, e a estrutura da
carga útil, cujo elemento é de tamanho variável. O que se tentou: testar se a carga
é um número de bytes mais n vezes um tamanho constante, e a razão não é constante.
O que falta: a rotina que escreve o `Heirarchies` e um nó com um número de filhos
diferente.

### `02-cubo` contra `06-dois-cubos`

OBSERVADO. `02-cubo` tem cinco ficheiros que somam 7 897 259 bytes, e `06-dois-cubos`
tem dez que somam 16 402 950, o que é 2.077 vezes (EV-0195).

| Ficheiro de `02-cubo` | Bytes |
| --- | --- |
| `Resources_SurfaceNormals_1.bin` | 4 654 038 |
| `Resources_Surfaces_8.bin` | 1 316 149 |
| `Resources_Heirarchies_1.bin` | 1 192 901 |
| `Resources_Surfaces_9.bin` | 733 489 |
| `Resources_Mesh_18446744069414584347.bin` | 682 |

OBSERVADO. O maior ficheiro de recurso de `02-cubo` é o `SurfaceNormals`, com
4 654 038 bytes, e é quase 59 por cento do total dos cinco (EV-0195).

OBSERVADO. Os cinco ficheiros do primeiro cubo têm exactamente os mesmos tamanhos em
`06-dois-cubos` que em `02-cubo`, e os cinco do segundo cubo somam 8 505 691 bytes,
o que é 1.077 vezes o conjunto do primeiro. A soma é 2.077 vezes e não o dobro
simples porque o segundo cubo é ligeiramente maior em cada ficheiro: o
`SurfaceNormals` tem 5 011 158 contra 4 654 038, o `Heirarchies` tem 1 290 257 contra
1 192 901, e os `Surfaces` 41 e 42 têm 1 415 481 e 788 113 contra 1 316 149 e 733 489
(EV-0195).

OBSERVADO. A malha dos dois cubos tem 682 bytes cada uma e é byte a byte igual
(EV-0191, EV-0195).

### Por que são grandes para um cubo

OBSERVADO. A geometria é pequena. O `Mesh` do cubo tem 682 bytes, e os dois inteiros
que o cabeçalho traz são 24 e 36, que são 8 vértices por 3 componentes e 12
triângulos por 3 índices (EV-0191, EV-0196).

OBSERVADO. O que é grande é o número n dos ficheiros de recurso, que é 1 163 504 para
esse cubo de 24 vértices. Com 4 bytes por elemento, o `SurfaceNormals` sozinho ocupa
4 654 016 dos seus 4 654 038 bytes (EV-0196).

OBSERVADO. Quando o terceiro inteiro do `Surfaces` passa de 2048 para 4096 e o
quarto de 569 para 1138, o n passa de 1 163 504 para 4 657 208, que é 4.002 vezes, e
o `SurfaceNormals` passa de 4 654 038 para 18 628 854 bytes. No nó de texto o
terceiro inteiro é 128, o quarto é 84, o n é 10 180 e o `SurfaceNormals` tem 40 742
bytes (EV-0196).

INFERIDO. Os elementos destes ficheiros são por texel da textura e não por vértice
da malha. Sustenta EV-0196: o n é 485 vezes maior do que o número de vértices, e
quadruplica quando as duas dimensões da textura duplicam, o que não acontece com
uma contagem de vértices de uma malha de 24 vértices.

DESCONHECIDO. A relação exacta entre n e as duas dimensões. O que se tentou:
comparar n com o produto das duas dimensões, que dá 1 165 312 contra 1 163 504,
4 661 248 contra 4 657 208, 476 160 contra 474 992 e 10 752 contra 10 180, e n é
sempre um pouco menor, com diferenças de 1808, 4040, 1168 e 572, que não seguem
regra simples. O que falta: saber qual é a contagem que o motor grava.

### A cor de `05-cubo-cor`

OBSERVADO. Entre `02-cubo` e `05-cubo-cor`, o `Mesh`, o `SurfaceNormals_1`, o
`Heirarchies_1` e o `Surfaces_9` são byte a byte iguais, todos com o mesmo tamanho.
Só o `Resources_Surfaces_8.bin` muda: passa de 1 316 149 para 586 301 bytes, e
585 209 dos 586 301 primeiros bytes são diferentes, o que é 99.81 por cento
(EV-0197).

OBSERVADO. No cabeçalho do `Surfaces_8`, o terceiro, o quarto, o quinto, o sétimo e o
oitavo inteiros ficam iguais, e o sexto muda de 336 924 672 para 150 083 584, o que
nos bytes correspondentes vai de `00 10 15 14` para `00 18 f2 08` (EV-0197).

OBSERVADO. Isto confirma o `LEIA-ME.md`, que diz que `05-cubo-cor` altera
`Resources_Surfaces_8.bin` (EV-0197).

### `05-cubo-cor`

OBSERVADO. Nenhum ficheiro aparece, nenhum desaparece, 22 ficam byte a byte
iguais e 3 mudam (EV-0208).

OBSERVADO. Os três que mudam são `Nodes_18446744069414584347_Canvas3d.bin`, que
fica nos mesmos 105 bytes, `Resources_Surfaces_8.bin`, que passa de 1 316 149 para
586 301 bytes, e `Thumbnail.png`, que passa de 697 para 778 bytes (EV-0208).

OBSERVADO. Dos oito inteiros de 32 bits do cabeçalho do `Surfaces_8`, sete ficam
iguais e o sexto muda de 336 924 672 para 150 083 584. O inteiro está no offset 28
do ficheiro e os seus bytes vão de `00 10 15 14` para `00 18 f2 08`, com o byte 28 a
zero nos dois casos. Os três, quatro, cinco, sete e oito ficam em 2048, 569, 257, 0 e
105216 (EV-0209).

OBSERVADO. No corpo do `Surfaces_8`, 585 209 dos 586 301 primeiros bytes são
diferentes, o que é 99.81 por cento. A diferença não é um remendo nem um
acréscimo, é outra sequência (EV-0209).

### `07-sticker`

OBSERVADO. Nenhum ficheiro aparece, nenhum desaparece, 21 ficam byte a byte iguais e
4 mudam: `Canvas3d`, que muda num só byte, o 104; `Resources_Surfaces_8.bin`, que
passa de 1 316 149 para 1 479 229 bytes, mais 163 080;
`Resources_Surfaces_9.bin`, que passa de 733 489 para 756 765 bytes, mais 23 276; e
`Thumbnail.png`, que passa de 697 para 39 328 bytes (EV-0211).

OBSERVADO. O sticker não acrescenta nenhum ficheiro e não usa um índice de recurso
novo. Os dois ficheiros de superfície continuam a ser o 8 e o 9, e o primeiro inteiro
do cabeçalho de cada um continua a ser igual ao N do nome (EV-0212).

OBSERVADO. Nos dois ficheiros de superfície, só o sexto inteiro do cabeçalho muda:
em `Surfaces_8` de 336 924 672 para 378 673 152, com os bytes de `00 10 15 14` para
`00 18 92 16`, e em `Surfaces_9` de 187 763 712 para 193 722 368, com os bytes de
`00 0c 31 0b` para `00 f8 8b 0b`. Os outros sete inteiros ficam iguais em cada
ficheiro, e o terceiro e o quarto, que são 2048 e 569, não mudam (EV-0212).

OBSERVADO. No corpo de `Surfaces_8` diferem 228 323 bytes de 1 316 149, 17.35 por
cento, e no de `Surfaces_9` diferem 125 402 bytes de 733 489, 17.10 por cento. Em
ambos a diferença começa no offset 29 e vai até ao fim, e não é contígua (EV-0212).

OBSERVADO. O `Resources_Mesh_18446744069414584347.bin` é byte a byte igual nos dois
projectos, e o mesmo acontece com o `MeshInstance`, o `NodeBounds` e o
`SurfaceAlignmentProvider` do nó (EV-0212).

OBSERVADO. Isto contraria o `LEIA-ME.md`, que escreve que em `07-sticker` o
autocolante foi carimbado na malha. A malha do nó não muda, e o que muda são os dois
ficheiros de superfície e um byte do `Canvas3d` (EV-0212).

DESCONHECIDO. Se os bytes que entram são uma textura nova, um índice de material ou
outra coisa. O que se tentou: comparar os dois ficheiros de superfície byte a byte, ver
que nenhum índice de recurso novo aparece e que só o sexto inteiro do cabeçalho muda, e
comparar com o `Resources_Mesh` do mesmo nó, que não muda. O que falta: decifrar o
formato do ficheiro de superfície e o DDS do sticker, que a fase 3 trata.

## Critérios de aceitação

1. Ler um `Resources_Mesh_<id>.bin` devolve, nos 16 bytes seguintes ao cabeçalho, o identificador do nó em dois inteiros de 32 bits e mais dois inteiros de 32 bits, e os dois primeiros reconstituem o identificador do nome do ficheiro.
2. Ler um `Resources_Surfaces_N.bin` devolve, no primeiro inteiro de 32 bits da carga útil, o mesmo N que está no nome do ficheiro.
3. Ler um `Resources_SurfaceNormals_N.bin` de tamanho T confirma que T menos 8 é 14 mais quatro vezes o segundo inteiro de 32 bits, e um ficheiro que não feche a conta é recusado com erro explícito.
4. O `Resources_Heirarchies_N.bin` com o mesmo índice do `SurfaceNormals_N.bin` tem no terceiro inteiro de 32 bits o mesmo n, e os dois ficheiros são lidos como um conjunto só.
5. Uma cena com dois nós tem o dobro dos ficheiros de recurso de uma cena com um, e a soma dos tamanhos é mais do que o dobro quando o segundo nó tem texturas maiores.
6. Aplicar cor a um nó altera o `Resources_Surfaces_N.bin` do nó e não toca no `Mesh`, nem no `SurfaceNormals`, nem no `Heirarchies`, nem no segundo `Surfaces`.
7. Aplicar cor a um nó altera o byte 104 do `Canvas3d` desse nó e o sexto inteiro do `Surfaces` correspondente, e não altera nenhum outro ficheiro além da miniatura.
8. Aplicar um sticker a um nó altera os dois ficheiros de superfície desse nó e o byte 104 do `Canvas3d`, sem acrescentar ficheiro nenhum e sem mudar a malha.

## Contradições com o conjunto de amostras

| Afirmação no `LEIA-ME.md` | Medição | EV |
| --- | --- | --- |
| `05-cubo-cor` altera `Resources_Surfaces_8.bin` | Confirmado. É o único dos cinco ficheiros de recurso que muda, e muda de 1 316 149 para 586 301 bytes | EV-0197 |
| `07-sticker` carimba o autocolante na malha | O `Resources_Mesh` é byte a byte igual. O que muda são os dois ficheiros de superfície e o byte 104 do `Canvas3d` | EV-0212 |
| `05-cubo-cor` só mexe no `Resources_Surfaces_8.bin` | Confirmado, e o `Canvas3d` muda num byte e a miniatura muda | EV-0208, EV-0209 |

## O que fica em aberto

| Lacuna | O que se tentou | O que falta |
| --- | --- | --- |
| Os dois inteiros e as secções do `Mesh` | ler como inteiros e como vírgulas, procurar a secção de índices | a rotina que escreve o `Mesh` |
| Os sete inteiros e a carga do `Surfaces` | ler como `uint32`, procurar doze assinaturas de compressão, medir divisibilidade | a rotina que escreve o `Surfaces` |
| O elemento de 4 bytes do `SurfaceNormals` | ler como `int32` e como quatro `int8` | um ficheiro com poucos elementos |
| A estrutura da carga do `Heirarchies` | testar tamanho de elemento constante | a rotina que escreve o `Heirarchies` |
| A atribuição dos índices de `Surfaces` | ler os índices dos vinte ficheiros | a rotina que atribui índices |
| O que entra no sticker dentro do `Surfaces` | comparar os dois ficheiros byte a byte e ver que o índice de recurso não muda | o formato do ficheiro de superfície e o DDS do sticker |

