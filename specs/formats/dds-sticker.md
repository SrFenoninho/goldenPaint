# Stickers em DDS: formato, validação e leitura

## O que é este documento

Este ficheiro descreve o formato dos oito ficheiros `.dxt` de stickers
predefinidos, o que a aplicação valida ao carregá-los, e o que uma implementação
Linux precisa de ler e de escrever. Escreve-se em prosa a partir das entradas
EV-0104 a EV-0127 de `analysis/ledger-dds.md`, que são a única fonte. Cada afirmação
aponta para uma entrada e é marcada como OBSERVADO, INFERIDO ou DESCONHECIDO.

Não há pseudocode, não há endereços e não há texto da Microsoft. Os endereços das
funções de que a análise fala ficam no ledger e são citados pela entrada. Os
nomes dos campos do cabeçalho e dos bits das flags seguem a especificação pública
do DDS; o que o alvo fixa são os valores em cada posição, e é isso que a tabela
dá. As entradas do ledger que sustentam este ficheiro vão de EV-0104 a EV-0127.

## Os oito ficheiros

OBSERVADO. Os stickers predefinidos são oito ficheiros em
`Assets/Images/Stickers/`, chamados `Sticker_Bark`, `Sticker_Concrete`,
`Sticker_Fur`, `Sticker_Gravel`, `Sticker_Hedge`, `Sticker_Marble`,
`Sticker_Sand` e `Sticker_Wood`, todos com extensão `.dxt`. [EV-0104, EV-0106]

OBSERVADO. Cada ficheiro tem 262272 bytes. [EV-0104]

OBSERVADO. Os 128 bytes do cabeçalho são byte a byte idênticos nos oito
ficheiros: 128 offsets iguais em 128 na comparação com `Sticker_Bark.dxt` e zero
bytes divergentes em cada um dos outros sete. O payload é que difere, e não só de
tom: o canal alfa, que são os bytes 0 a 7 de cada bloco, é igual em cinco dos oito
ficheiros e diferente nos outros três. [EV-0104, EV-0120]

OBSERVADO. Uma única função do binário da interface escreve a lista de stickers
predefinidos, com oito pares compostos por uma chave de recurso para o nome
visível e pelo nome de base do ficheiro. Os oito nomes de base são exactamente
os oito ficheiros `.dxt` do pacote, sem um a mais nem um a menos. [EV-0106]

INFERIDO. A lista é fixa e escrita no código, não descoberta em execução: as
oito referências à cadeia `.dxt` caem todas nessa função e a análise não
encontrou qualquer varrimento da pasta. [EV-0106]

## Quando é lido

OBSERVADO. O ficheiro do sticker é aberto pelo caminho de pacote
`ms-appx:///Assets/Images/Stickers/`. A função que consome esse prefixo de 34
caracteres concatena três partes, o prefixo, o nome de base do sticker e a
extensão, e passa a cadeia obtida a uma fábrica de `Windows.Foundation.Uri`. O
resultado é depois entregue a uma fábrica de `Windows.Storage.StorageFile`. [EV-0107]

INFERIDO. A extensão que a função concatena é `.dxt`: os nomes de base entram na
cadeia do caminho de pacote e a cadeia `.dxt` existe uma única vez no binário, com
as oito referências todas na tabela de stickers predefinidos. [EV-0106, EV-0108]

OBSERVADO. A criação de textura do motor chama um despachante com o valor 1, que
escolhe o leitor de DDS. [EV-0112]

## O cabeçalho de 128 bytes

OBSERVADO. O cabeçalho tem 128 bytes e é lido campo a campo nos oito ficheiros.
Os valores da tabela são os mesmos nos oito. [EV-0104]

| Deslocamento | Tamanho | Tipo | Valor nos stickers | Leitura pelo motor |
| --- | --- | --- | --- | --- |
| 0 | 4 | quatro caracteres | `DDS ` | assinatura, comparada com `DDS ` [EV-0109] |
| 4 | 4 | `uint32` | 124 | tem de valer 124 [EV-0109] |
| 8 | 4 | `uint32` | 528391 | lido, com os bits 0x8, 0x10000 e 0x800000 testados [EV-0109] |
| 12 | 4 | `uint32` | 512 | altura, ramo clássico [EV-0109] |
| 16 | 4 | `uint32` | 512 | largura, ramo clássico [EV-0109] |
| 20 | 4 | `uint32` | 262144 | não lido no ramo clássico [EV-0109] |
| 24 | 4 | `uint32` | 0 | profundidade, só quando o bit 0x800000 das flags está posto [EV-0109] |
| 28 | 4 | `uint32` | 0 | número de níveis, com zero a dar um [EV-0109] |
| 32 a 67 | 36 | reservado | 36 zeros | não lido [EV-0109, EV-0119] |
| 68 a 71 | 4 | quatro caracteres | `NVTT` | não lido [EV-0109, EV-0119] |
| 72 a 75 | 4 | `uint32` | 131080 | não lido [EV-0109, EV-0119] |
| 76 | 4 | `uint32` | 32 | tamanho do descritor de pixel, tem de valer 32 [EV-0109] |
| 80 | 4 | `uint32` | 4 | flags do descritor de pixel, o bit 0x4 decide o ramo [EV-0109] |
| 84 | 4 | quatro caracteres | `DXT5` | código de quatro caracteres, `DX10` muda de ramo [EV-0109] |
| 88 | 4 | `uint32` | 0 | contagem de bits, sem uso no caminho de quatro caracteres [EV-0109] |
| 92 | 4 | `uint32` | 0 | máscara de vermelho, sem uso no caminho de quatro caracteres [EV-0109] |
| 96 | 4 | `uint32` | 0 | máscara de verde, sem uso no caminho de quatro caracteres [EV-0109] |
| 100 | 4 | `uint32` | 0 | máscara de azul, sem uso no caminho de quatro caracteres [EV-0109] |
| 104 | 4 | `uint32` | 0 | máscara de alfa, nunca lida pelo motor [EV-0109, EV-0122] |
| 108 | 4 | `uint32` | 4096 | capacidades, com o valor de textura, que é `0x1000`. Nunca lida pelo motor [EV-0109, EV-0121, EV-0122] |
| 112 | 4 | `uint32` | 0 | capacidades 2, o único dos quatro campos de capacidades que o motor lê. Lida no ramo clássico para o caso do cubemap [EV-0109, EV-0122] |
| 116 | 4 | `uint32` | 0 | capacidades 3, nunca lida pelo motor [EV-0109, EV-0122] |
| 120 | 4 | `uint32` | 0 | capacidades 4, nunca lida pelo motor [EV-0109, EV-0122] |
| 124 a 127 | 4 | reservado | 4 zeros | não lido [EV-0109, EV-0119] |

A atribuição dos nomes segue a especificação pública do DDS, e a medição é sobre a
posição e não sobre o nome. O alvo lê o cabeçalho por deslocamento e o leitor de
cabeçalho percorre os deslocamentos 8, 12, 16, 24, 28, 80, 84 e 112, mais 0 e 4 no
ponteiro inicial e 76 depois de um ajuste. Os deslocamentos 104, 108, 116 e 120 não
aparecem em nenhuma das 217 instruções dessa função. [EV-0122]

INFERIDO. As posições 32 a 75 formam um único campo reservado de 44 bytes na
especificação pública do DDS, e o alvo escreve nele 36 zeros, a marca e um número,
como se descreve mais abaixo. [EV-0104]

OBSERVADO. Correção importante: o valor do deslocamento 20 é 262144 e não 512.
Uma entrada anterior do ledger dava 512 e fica refutada neste ponto. O 512 é o
que está nos deslocamentos 12 e 16, que são a altura e a largura. [EV-0104]

OBSERVADO. Segunda correção, na mesma tabela: o valor 4096, que é `0x1000`, está no
deslocamento 108 e não no 104, e o deslocamento 112 é que é o das capacidades 2. O
deslocamento 104 é a máscara de alfa e vale zero, como o 112. Nos oito ficheiros os
quatro campos de 104 a 115 são 0, 4096, 0 e 0. [EV-0104, EV-0109, EV-0121]

### As flags do cabeçalho

OBSERVADO. O valor das flags do cabeçalho é 528391 nos oito ficheiros, o que em
hexadecimal é 0x00081007. Os bits postos são 0x1, 0x2, 0x4, 0x1000 e 0x80000. O
bit 0x8 não está posto, o bit 0x10000 não está posto e o bit 0x800000 não está
posto. [EV-0104]

INFERIDO, a partir da especificação pública do DDS e não de uma tabela do alvo:
0x1 são as capacidades presentes, 0x2 a altura, 0x4 a largura, 0x1000 o descritor
de pixel e 0x80000 o tamanho linear. O valor das capacidades, 4096, é 0x1000, que
na especificação pública significa textura. [EV-0104]

INFERIDO. As duas leituras combinam-se sem conflito: como o bit 0x8 não está
posto, o motor não acrescenta os 1024 bytes da paleta, e como o bit 0x10000 também
não está, o ficheiro entra no ramo clássico, com payload a partir do deslocamento
128. [EV-0104, EV-0109]

### Exemplo em hexadecimal

Os 128 bytes de qualquer um dos oito ficheiros, em hexadecimal, com os
deslocamentos 16 em 16: [EV-0104]

Note-se que o valor 4096 aparece no deslocamento 108, que é o das capacidades, e que
os deslocamentos 104, que é a máscara de alfa, e 112, que é o das capacidades 2, são
ambos zero. [EV-0121]

```
0000  44 44 53 20 7c 00 00 00  07 10 08 00 00 02 00 00
0010  00 02 00 00 00 00 04 00  00 00 00 00 00 00 00 00
0020  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00
0030  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00
0040  00 00 00 00 4e 56 54 54  08 00 02 00 20 00 00 00
0050  04 00 00 00 44 58 54 35  00 00 00 00 00 00 00 00
0060  00 00 00 00 00 00 00 00  00 00 00 00 00 10 00 00
0070  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00
```

OBSERVADO. A linha `0060` põe o par `00 10` nos deslocamentos 108 e 109, que é onde
o ficheiro o tem. Uma transcrição anterior desta spec punha esse par nos deslocamentos
104 e 105, e a diferença entre as duas transcrições é de dois bytes, o 105 e o 109. [EV-0121]

## O payload

### Tamanho

OBSERVADO. O payload são 262144 bytes, exactamente 16384 blocos de 16 bytes, sem
resto. Mais 128 do cabeçalho dá o tamanho do ficheiro. [EV-0104, EV-0120]

OBSERVADO. O tamanho exigido ao payload é calculado, não lido do cabeçalho. O
formato devolvido para `DXT5` está no grupo dos formatos comprimidos de 16 bytes
por bloco e, com o bit 0x1000 posto, que é o que a chamada do leitor DDS passa, a
linha da imagem vale o máximo entre 1 e o produto da largura dividida por 4 com 16,
e o total vale o máximo entre 1 e o produto da altura dividida por 4 com o valor
da linha. Para 512 por 512 isso dá 2048 bytes por linha e 262144 bytes no total. [EV-0111]

OBSERVADO. A validação soma primeiro os bytes de todas as subimagens,
percorrendo as fatias e os níveis de mip, com cada nível a metade do anterior em
largura e em altura e a parar em um. [EV-0111]

INFERIDO. Com um nível e uma fatia, o total é o tamanho de um único nível. Para
uma imagem de 512 por 512 em `DXT5` isso dá 262144 bytes, que é o que os ficheiros
têm. [EV-0111, EV-0104]

OBSERVADO. A imagem de 512 por 512 dá 128 blocos por linha e 128 linhas, e cada
ficheiro do pacote tem 16384 blocos. [EV-0111, EV-0120]

### Dentro de um bloco

OBSERVADO. Cada bloco tem 16 bytes e é um bloco `DXT5` no sentido da
especificação pública do formato. A repartição dos 16 bytes é a seguinte, e fecha
a conta sem resto. [EV-0120]

| Deslocamento | Tamanho | Conteúdo |
| --- | --- | --- |
| 0 e 1 | 2 bytes | os dois valores de alfa, de 8 bits cada |
| 2 a 7 | 6 bytes | índices de alfa, 3 bits por pixel, 16 pixéis dão 48 bits |
| 8 e 9 | 2 bytes | primeiro valor de cor, 16 bits |
| 10 e 11 | 2 bytes | segundo valor de cor, 16 bits |
| 12 a 15 | 4 bytes | índices de cor, 2 bits por pixel, 16 pixéis dão 32 bits |

OBSERVADO. A soma é 16 bytes, sem resto. Os índices de alfa levam 6 bytes porque 16
pixéis a 3 bits dão 48 bits, e 48 bits são 6 bytes e não 8. [EV-0120]

INFERIDO, a partir da especificação pública do `DXT5` e não de uma tabela do
alvo: os valores de cor são de 16 bits com 5 bits de vermelho, 6 de verde e 5 de
azul, e a leitura dos 16 pixéis de cada bloco é de cima para baixo e da esquerda
para a direita. A medição fixa que o valor de cor está nos bytes 8 e 9 e não nos
bytes 10 e 11, e fixa a largura em bits de cada campo, mas não fixa por si a
ordem dos pixéis dentro do bloco. [EV-0120]

OBSERVADO. Os dois valores de alfa de cada bloco dão uma tabela de oito valores
por interpolação, e os descodificados ficam entre 0 e 255. [EV-0120]

OBSERVADO. O teste de compatibilidade da leitura passou: a diferença média entre
pixéis vizinhos dentro de um bloco é de 1,26 a 1,36 conforme o ficheiro, contra
3,58 a 3,63 na fronteira entre blocos, o que é compatível com uma textura e não
com uma leitura deslocada. [EV-0120]

OBSERVADO. Exemplo medido no primeiro bloco de `Sticker_Bark.dxt`, cujos 16
bytes são `00 00 00 00 00 00 00 00 4d bc 00 00 55 aa 00 00`. Os dois valores de alfa
são 0 e 0, o que dá a tabela 0, 0, 0, 0, 0, 0, 0, 255. Os bytes 2 a 7 são seis zeros
e põem os dezasseis índices de alfa a zero. O primeiro valor de cor são os bytes 8 e
9, que lidos como 16 bits dão 0xbc4d, que dá 189, 138, 107. O segundo são os
bytes 10 e 11, que dão 0x0000, que dá 0, 0, 0. Os bytes 12 a 15 dão 0x0000aa55,
que são os 32 bits de índice de cor. [EV-0120]

OBSERVADO. Dois factos independentes apontam para o mesmo corte, no byte 8. Lidos
os 16384 blocos de cada ficheiro, os valores de 16 bits dos bytes 8 e 9 tomam de 62
a 3977 valores distintos conforme o ficheiro, e em sete dos oito ficheiros nenhum
bloco tem esse valor a zero, o que é o que se espera de um valor de cor e não de
ruído. E o canal alfa, que são os bytes 0 a 7 de cada bloco, é byte a byte igual
em `Sticker_Bark`, `Sticker_Concrete`, `Sticker_Fur`, `Sticker_Gravel` e
`Sticker_Hedge`, e difere em `Sticker_Marble`, `Sticker_Sand` e `Sticker_Wood`. Com
o corte no byte 10 nenhum dos oito ficheiros partilharia o canal alfa com outro. O
byte 8 é também o único corte entre 6 e 12 em que o campo de índices de alfa tem um
número de bits divisível por 48. [EV-0120]

INFERIDO. Cinco dos oito stickers partilham o canal alfa byte a byte, o que é
compatível com uma máscara igual e material diferente, e `Sticker_Concrete`, o único
em que milhares de blocos têm o valor de cor a zero, é o único sem cor de recurso
próprio. [EV-0120]

INFERIDO. Os blocos são percorridos de cima para baixo e da esquerda para a
direita, linha a linha, como manda o `DXT5` da especificação pública. A medição
confirma o tamanho, a contagem, a ausência de índice e a repartição interna, mas
não fixa por medição a ordem dos blocos sobre a imagem. [EV-0111, EV-0120]

### Depois do payload

OBSERVADO. Nos oito ficheiros não há nada entre o fim do payload e o fim do
ficheiro. O ficheiro tem 262272 bytes, o payload previsto começa no deslocamento
128 e acaba exactamente no fim. [EV-0104]

OBSERVADO. O leitor aceita bytes a mais no fim do ficheiro. Não existe comparação
de igualdade entre os bytes que restam e o total calculado, e a comparação que há
é de bytes a menos. [EV-0111]

INFERIDO. Um ficheiro Linux pode ter cauda ou não, e o leitor da aplicação aceita
as duas coisas, mas para bater certo com os ficheiros do pacote a cauda tem zero
bytes. [EV-0104, EV-0111]

## O que a aplicação valida ao carregar

### Ordem das validações

OBSERVADO. A leitura tem três passos, pela ordem seguinte. Primeiro o cabeçalho,
que dá a largura, a altura, a profundidade, o número de níveis e o formato de
pixel. Segundo a escolha do formato, por uma tabela de formatos que recebe as
flags do descritor de pixel e o código de quatro caracteres. Terceiro o tamanho
do payload, calculado a partir do formato e das dimensões e comparado com os bytes
que restam. [EV-0109, EV-0110, EV-0111]

### O cabeçalho

OBSERVADO. O leitor de cabeçalho rejeita o ficheiro em quatro casos, com dois
códigos de erro. Menos de 128 bytes dá 0x8007000d, que é o código de dados
inválidos. Assinatura diferente de `DDS `, tamanho do cabeçalho diferente de 124,
ou tamanho do descritor de pixel diferente de 32 dão 0x80004005, que é o código
de erro genérico. [EV-0109]

OBSERVADO. O número de níveis é lido no deslocamento 28 e, quando vale zero, é
substituído por um, pelo que zero significa um nível. [EV-0109]

OBSERVADO. O ramo clássico entra quando a flag de quatro caracteres do descritor
de pixel não está posta, ou quando o código de quatro caracteres não é `DX10`.
Nesse ramo a largura vem do deslocamento 16, a altura do deslocamento 12 e a
profundidade é um, excepto quando a flag 0x800000 das flags do cabeçalho está
posta, e nesse caso a profundidade vem do deslocamento 24. [EV-0109]

OBSERVADO. Se a flag 0x800000 não estiver posta e o bit 0x200 das capacidades
secundárias estiver posto, o leitor exige que os seis bits de cubemap estejam
todos postos e devolve 0x80070032 caso contrário. [EV-0109]

### O caso do cubemap

OBSERVADO. As capacidades 2 são lidas no deslocamento 112, e é o único dos quatro
campos de capacidades que o motor lê. [EV-0122]

OBSERVADO. A validação tem duas etapas. A primeira testa o bit 9 desse valor, que é o
gatilho, e quando o bit está a zero o leitor salta o caso todo. A segunda, só quando o
gatilho disparou, compara o valor com uma máscara de sete bits: bits 10 a 15, os seis
bits de face, mais o bit 9, que já se sabe posto. O imediato no código é `0xFE00` e a
comparação é por igualdade, não por subconjunto. [EV-0126]

INFERIDO. Os seis bits de face que o leitor exige são os bits 10 a 15, e a máscara
deles sozinha é `0xFC00`. A máscara de sete bits que aparece no código e a de seis
dão o mesmo resultado, porque o bit 9 está garantido posto pela primeira etapa. O que
o leitor implementa, escrito por extenso, é: aceitar quando o bit 0x200 estiver posto e
quando os bits 0x400 a 0x8000 estiverem todos eles postos. [EV-0126]

OBSERVADO. Uma máscara com os bits 8 a 13 não reproduz esta comparação. Na máscara
do código o bit 8 está a zero e os bits 14 e 15 estão a um, e o que impõe o resultado é
a igualdade com o imediato, não um teste de subconjunto. [EV-0126]

OBSERVADO. Quatro consequências medidas, com o ramo clássico e a flag 0x800000 a zero.
Com as capacidades 2 a `0x200`, o gatilho dispara e a igualdade não fecha, e o leitor
recusa com `0x80070032`. Com as capacidades 2 a `0x3F00`, o gatilho dispara, a igualdade
não fecha porque os bits 14 e 15 faltam, e o leitor recusa com `0x80070032`. Com as
capacidades 2 a `0xFC00`, o bit 9 está a zero, o caso é saltado e o leitor aceita,
como se as capacidades 2 fossem zero. Com as capacidades 2 a `0xFE00`, o leitor aceita
e trata o ficheiro como um cubemap de seis faces. [EV-0126]

OBSERVADO. Quando o leitor aceita um cubemap, põe o número de subimagens a seis e
marca a textura como cubemap. Quando o gatilho não dispara, o número de subimagens
fica a um e o cálculo do tamanho do payload é o de uma imagem só. [EV-0126]

OBSERVADO. O ramo `DX10` exige pelo menos 148 bytes. O deslocamento do payload é
128 no ramo clássico e 148 no ramo `DX10`, e sobe mais 1024 quando a flag 0x8 das
flags do cabeçalho está posta. [EV-0109]

OBSERVADO. Na saída bruta da mesma entrada aparece mais uma rejeição: um
descritor de pixel que não case com nenhuma linha da tabela de formatos devolve o
código de erro do cubemap incompleto. [EV-0109]

### A escolha do formato

OBSERVADO. A função de escolha percorre a tabela de formatos de pixel linha a
linha. Cada linha tem uma máscara de flags exigidas do descritor de pixel, um
código de quatro caracteres quando a linha usa código de quatro caracteres, e o
formato DXGI que resulta. Uma linha só casa quando os bits exigidos da máscara
estão todos presentes nas flags do descritor de pixel e, nesse caso, o código de
quatro caracteres do ficheiro é igual ao da linha. A entrada do `DXT5` tem a
máscara exigida 4, que é o bit de quatro caracteres, e devolve o formato DXGI 77.
[EV-0110]

OBSERVADO. As entradas vizinhas confirmam a leitura da tabela: `DXT1` devolve 71,
`DXT3` devolve 74, `BC4U` devolve 80, `BC5U` devolve 83, `ATI1` devolve 80 e
`RG7BG` devolve 85. [EV-0110]

INFERIDO. O número 77 é, pela enumeração pública do DXGI, o formato `BC3_UNORM`,
que é o nome público do `DXT5`. O número vem da tabela do motor e o nome vem da
enumeração, e a atribuição fica como inferência. [EV-0110]

### O tamanho do payload

OBSERVADO. A validação do payload calcula a soma dos bytes de todas as
subimagens. Se o número de subimagens calculado não bater com o número que veio
do cabeçalho, ou se a largura, a altura ou a profundidade calculadas forem zero,
devolve 0x80004005. Se os bytes que restam no ficheiro forem menos do que a soma
calculada, devolve 0x80070026. [EV-0111]

OBSERVADO. O número com que a contagem calculada é comparada não vem de
nenhum byte do cabeçalho. Vem do portador de textura que o leitor de DDS
constrói antes de validar o payload, e a construção escreve nesse portador o
resultado da mesma contagem, calculada a partir da mesma estrutura de
metadados que a validação recebe. [EV-0127]

OBSERVADO. A comparação é de 8 bytes, contra o primeiro campo do portador, e
quando ela falha o salto vai para o mesmo bloco que trata a contagem zero, que
devolve 0x80004005. A leitura aborta com o mesmo efeito das outras recusas, e a
contagem que passou na comparação é a que multiplica por 48 para reservar as
entradas de staging. [EV-0127]

INFERIDO. O ramo existe por defeito, como verificação de coerência entre a
contagem que serviu para reservar as entradas e a contagem recalculada na
validação. Para o caminho DDS os dois valores saem da mesma função sobre os
mesmos metadados, pelo que a comparação não tem caso em que falhe. [EV-0127]

OBSERVADO. Não existe comparação de igualdade: bytes a mais depois do payload são
aceites, bytes a menos não são. [EV-0111]

### O que não é validado

OBSERVADO. O ramo clássico não lê nenhum byte entre o deslocamento 28 e o 76, nem
a máscara de alfa do deslocamento 104, nem as capacidades do deslocamento 108, nem
as capacidades 3 e 4 dos deslocamentos 116 e 120, nem as capacidades secundárias do
deslocamento 112 fora do caso do cubemap, nem o tamanho linear do deslocamento 20,
nem a profundidade do deslocamento 24 quando a flag não está posta, nem a parte
reservada de 32 a 75 nem a de 124 a 127. [EV-0109, EV-0122]

OBSERVADO. Nenhum dos 24 campos do cabeçalho é lido como contagem de
subimagens. O que alimenta a contagem são o número de níveis do deslocamento
28, com o zero a contar como um, e o número de fatias, que é um e que passa a
seis no caso de cubemap aceite. A contagem que a validação usa é o produto dos
dois, e não um campo com a contagem. [EV-0109, EV-0126, EV-0127]

OBSERVADO. A largura e a altura aceitas não estão limitadas a 512: o leitor aceita
qualquer largura e qualquer altura que passem as condições do cabeçalho, e o
tamanho do payload é calculado a partir delas. [EV-0109, EV-0111]

INFERIDO. Um ficheiro com a mesma estrutura mas outra dimensão, por exemplo 256
por 256, com o payload correspondente de 65536 bytes, passa a mesma validação. Não
há no leitor nenhuma condição que obrigue a 512. [EV-0109, EV-0111]

### O que acontece quando a carga falha

OBSERVADO. O despachante devolve 2 quando o leitor devolve sucesso e 3 quando
devolve qualquer outra coisa, e esses dois valores correspondem a formatos de
ficheiro diferentes. A criação de textura aceita apenas o valor 2 e, para
qualquer outro, escreve no fluxo de diagnóstico uma linha com o caminho do
ficheiro de origem e lança uma excepção. [EV-0112]

OBSERVADO. Existe um caminho separado, com a sua própria mensagem de falha, que
cria a textura a partir de um ponteiro e de um tamanho sem passar pelo leitor de
cabeçalho. [EV-0112]

OBSERVADO. Do lado da interface, quando um sticker não carrega, a função recebe um
código de resultado igual a 3, percorre a colecção de stickers e compara por
ordem o nome do ficheiro com o nome e com a descrição de cada sticker. Se nenhum
corresponder, mostra um diálogo cujos textos vêm de recursos da aplicação e
escreve no fluxo de diagnóstico uma linha com o nome do ficheiro. A função não
lança nem devolve erro ao chamador. Para o código de resultado igual a 1, quando
o sticker foi encontrado, escolhe-o. [EV-0115]

INFERIDO. Um ficheiro `.dxt` inválido não derruba a aplicação. O motor propaga a
excepção para quem chamou a criação da textura e a interface transforma-a em
diálogo e linha de diagnóstico. [EV-0112, EV-0115]

## Só lê, ou também escreve

OBSERVADO. O motor escreve textura por um codificador de contentor. A gravação
traduz um formato de saída para um identificador de contentor, chama a criação de um
codificador com esse identificador sobre um fluxo de ficheiro e, se a criação
falhar, escreve uma linha de diagnóstico e lança. [EV-0113]

OBSERVADO. A tradução de formato de saída aceita três valores, 1, 3 e 4, e devolve
três números diferentes. Qualquer outro valor escreve uma linha de diagnóstico e
lança uma excepção. Não há nenhum caminho que produza um contentor DDS. [EV-0113]

OBSERVADO. A cadeia de chamadores dessa gravação chega a uma função que
referencia as extensões dos descritores de textura de material, e não as dos
stickers. [EV-0113]

OBSERVADO. O selector de ficheiro do sticker personalizado é montado com onze
extensões, por esta ordem: `.png`, `.jpg`, `.jpeg`, `.jpe`, `.jfif`, `.bmp`,
`.dib`, `.gif`, `.tif`, `.tiff` e `.ico`, com `.png` em primeiro. Nem `.dxt` nem
`.dds` aparecem na lista. [EV-0108]

OBSERVADO. A extensão `.dxt` aparece como cadeia isolada uma única vez em todo o
pacote, no binário da interface, e é a cadeia da tabela de stickers. A extensão
`.dds` não aparece como cadeia isolada em nenhum binário; a única ocorrência é o
tipo MIME `image/vnd-ms.dds`, numa função que também referencia `image/png` e
`image/jpeg`. O manifesto do pacote só declara extensões de classe ativável e não
declara associação a tipo de ficheiro, e o mapa de tipos de conteúdo regista `dxt`
como `application/octet-stream`. [EV-0116]

INFERIDO. Não há caminho observado de escrita de `.dxt` nem de `.dds`. A aplicação
lê estes ficheiros como assets do pacote e não os oferece ao utilizador nem os
grava. [EV-0106, EV-0108, EV-0113, EV-0116]

OBSERVADO. A fronteira de interface declara, na ferramenta de sticker por
textura, um método `LoadFromFile` que recebe um ficheiro e devolve uma acção
assíncrona, e um método `SaveToFile` com a mesma assinatura, além de um método
`CreateFromFactory` que recebe a saída de uma fábrica de stickers e não devolve
valor. A interface da fábrica tem um método sem parâmetros que devolve essa saída.
A classe de saída é final e tem cinco métodos sem parâmetros: posição no ecrã,
tamanho da textura, dois booleanos de inversão e um valor de rotação. Nenhum destes
métodos tem corpo no assembly. [EV-0114]

DESCONHECIDO. Quem escreve `SaveToFile` da ferramenta de sticker por textura, e o
que esse método escreve. O que se sabe é que o motor escreve textura por um
codificador de contentor, que a tradução de formato de saída aceita três valores e
que a tabela de identificadores a que a gravação passa o resultado não tem cadeia
que a nomeie. O que se tentou: seguir a cadeia de chamadores da gravação de textura
até ao fim, passar da gravação para a implementação nativa de `SaveToFile`, e
procurar a vtable da classe de sticker. O que falta: o percurso pelo descritor de
tipo completo do RTTI, que é o mesmo obstáculo nas duas últimas tentativas. [EV-0117]

INFERIDO. O escritor Linux não é preciso para reproduzir comportamento do alvo,
porque o alvo não escreve este formato. Serve para produzir os assets próprios e
para o teste de ida e volta. [EV-0113, EV-0117]

DESCONHECIDO. Se a restrição aos oito ficheiros é da aplicação ou do motor. O que
se viu é que a aplicação escreve uma tabela fixa de oito pares, que cada nome de
base entra na cadeia do caminho de pacote e que não há varrimento da pasta, e que
do lado do motor o leitor aceita qualquer largura e qualquer altura que passem as
condições do cabeçalho. O que se tentou: ligar a implementação nativa de
`LoadFromFile` e ver o que ela faz com um ficheiro que não é um dos oito. O que
falta: a mesma ligação por descritor de tipo completo do RTTI. [EV-0118]

## A marca na parte reservada

OBSERVADO. A parte reservada de 32 a 75 tem 36 zeros de 32 a 67, a marca `NVTT` de
68 a 71 e o valor 131080 de 72 a 75, idênticos nos oito ficheiros. [EV-0104]

OBSERVADO. A cadeia `NVTT` só existe nos oito ficheiros `.dxt` e em nenhum
binário do pacote. A única ocorrência de uma marca da NVIDIA em código é
`NVIDIA_FXCOMPOSER`, duas vezes no motor, numa função que também referencia nomes de
técnicas de material, o que é um nome de perfil e não metadados de compressão de
textura. As cadeias `NVCMP` e `nvcompress` não existem. [EV-0116]

DESCONHECIDO. O que significam os quatro bytes `NVTT` e o valor 131080 que os
seguem. O que se viu é que a parte reservada é idêntica nos oito ficheiros, que o
leitor de cabeçalho do motor não lê nenhum byte dessa parte, que o cálculo do
tamanho do payload também não a lê e que nenhum binário do pacote contém a cadeia
`NVTT`. O que se tentou: procurar a cadeia e nomes de ferramentas de compressão da
NVIDIA em todos os binários do pacote, pelas duas codificações. O que falta: o
ficheiro produzido pela ferramenta externa, que não está no pacote, ou
documentação dessa ferramenta, que o ficheiro original não traz. [EV-0119]

INFERIDO. A versão Linux não precisa de ler a marca para ler o ficheiro. O
payload tem exactamente o tamanho que o formato exige e o leitor valida o
cabeçalho pelos campos que importam, nenhum dos quais está na parte reservada. Um
leitor Linux que descarte os 44 bytes continua a ler os oito ficheiros. [EV-0119,
EV-0109, EV-0111]

INFERIDO. Um escritor Linux pode escrever zeros nos 44 bytes e continuar a ser
lido pela aplicação, porque nenhuma das validações observadas toca essa parte.
Escrever a marca exigiria saber o que ela significa, o que é desconhecido, e não
traz nenhuma vantagem observável. [EV-0119, EV-0109]

## O que a versão Linux precisa

Um leitor, com a mesma tolerância que o original: aceita dimensões diferentes de
512, aceita cauda no ficheiro e recusa cabeçalho incompleto, assinatura errada,
tamanho de descritor de pixel errado, payload curto e formato desconhecido, sempre
com erro explícito e sem falhar o processo. [EV-0109, EV-0111, EV-0112]

Um escritor, com a mesma estrutura de cabeçalho e o mesmo cálculo do payload, para
os assets próprios e para o teste de ida e volta. O bloco tem 16 bytes com os
campos nas posições da tabela da secção do bloco, e o escritor não precisa de
descobrir nada mais. [EV-0104, EV-0111, EV-0120]

Uma lista de assets próprios em vez dos oito ficheiros do pacote, que não entram
no repositório e servem de fixtures em `tests/golden/`. [EV-0104]

Uma linha de registo e um diálogo para a falha de carga, sem excepção que chegue
ao utilizador. [EV-0112, EV-0115]

## Critérios de aceitação

Leitor.

1. Lê os 128 bytes do cabeçalho e devolve os 24 campos da tabela, e para cada um
   dos oito ficheiros do pacote usados como fixture o valor lido é o da tabela. [EV-0104]
2. Um ficheiro com menos de 128 bytes é recusado com 0x8007000d, e um ficheiro com
   assinatura, tamanho do cabeçalho ou tamanho do descritor de pixel alterado é
   recusado com 0x80004005. [EV-0109]
3. Um número de níveis igual a zero é lido como um nível. [EV-0109]
4. No ramo clássico a largura vem do deslocamento 16, a altura do 12 e a
   profundidade é um; com a flag 0x800000 posta a profundidade vem do
   deslocamento 24. [EV-0109]
5. As capacidades 2 são lidas no deslocamento 112, e os deslocamentos 104, 108, 116 e
   120 nunca são lidos. [EV-0122]
6. A máscara dos seis bits de face de cubemap é `0xFC00`, que são os bits 10 a 15, e o
   gatilho é o bit 9, que é `0x200`. Com o bit 0x200 posto e sem os seis bits todos
   postos, a leitura é recusada com 0x80070032. [EV-0126]
7. Com as capacidades 2 a `0x200` ou a `0x3F00` a leitura é recusada com 0x80070032,
   com as capacidades 2 a `0x7E00` também é recusada porque falta o bit 15, com as
   capacidades 2 a `0xFC00` a leitura é aceite como imagem de uma face e com as
   capacidades 2 a `0xFE00` é aceite como cubemap de seis faces. [EV-0126]
8. O ramo `DX10` exige pelo menos 148 bytes, e o deslocamento do payload é 128 no
   ramo clássico, 148 no ramo `DX10` e acrescido de 1024 com a flag 0x8 posta. [EV-0109]
9. Um descritor de pixel com `DXT5` e o bit de quatro caracteres posto resolve para
   o formato DXGI 77, e um descritor que não case com nenhuma linha da tabela é
   recusado. [EV-0110]
10. O tamanho do payload é calculado a partir do formato e das dimensões, dá
    262144 bytes para 512 por 512 em `DXT5`, e um ficheiro com menos bytes é
    recusado com 0x80070026. [EV-0111]
11. A contagem de subimagens calculada é comparada com o primeiro campo do
    portador de textura, que a mesma função de contagem preencheu a partir dos
    mesmos metadados no passo anterior, pelo que num ficheiro lido pelo caminho
    DDS a comparação é sempre verdadeira. Se a contagem for zero ou divergir do
    portador, a validação devolve 0x80004005, com o mesmo efeito das outras
    recusas: linha de diagnóstico, excepção para quem chamou a criação da
    textura e diálogo do lado da interface. [EV-0127, EV-0112, EV-0115]
12. Um ficheiro com bytes a mais depois do payload é aceite. [EV-0111]
13. Descodificar cada um dos oito ficheiros do pacote dá 262144 pixéis RGBA, e o
    resultado é byte a byte o mesmo que o do ImageMagick 7.1.2-34, que é uma
    implementação independente. As oito somas sha256 dos pixéis são
    `4ed53d18d940eb4d7ec245fc015443890bf85cecbc5c329d15bdc136d060b7be`,
    `9fbd7f859b3ca728720445c4c1224c6a0fece2365c59b5e23f0ab6a2e2b07568`,
    `d2cf40d340ab3aff364cf09d03868211a6da1eb8d1532b1b0260d1ec6124ba5b`,
    `27b85baaa417ffb77395a8bb6a344042f50c517ca5fa44a117f3504122642a0b`,
    `012fc8beec5a6b952306cdd8a10522fd56ff51ede70f08a9e41f290cc32319a7`,
    `90fd2a28644041a74d9865577a7d482ba40b488dfb31d1b9da06bb53e9768dbc`,
    `89a70f9870776aeef7ebb493b489911aa849a183286979d4b910f6e809d8b3df` e
    `fd23bcbe8ebb22f35ec0308128d9fb93c50f7e4cc97b0cb4f2813ab924f8b02c`, por
    `Sticker_Bark`, `Concrete`, `Fur`, `Gravel`, `Hedge`, `Marble`, `Sand` e
    `Wood`. [EV-0240, INCOMPLETO]

    **EV-0240 não existe ainda.** As oito somas foram medidas a 2026-10-18 por
    `tools/compara_dds_externo.py` contra o ImageMagick 7.1.2-34, e a medição
    está em `analysis/d1-d2-verificados.md`, mas ninguém a registou como EV com
    saída bruta própria. Enquanto a EV não existir, este critério é
    `INCOMPLETO` e a implementação não conta como verificada.

    A versão anterior deste critério comparava campos lidos do ficheiro com bytes
    do ficheiro, o que qualquer descodificador satisfaz. Está registado em
    `analysis/d1-d2-verificados.md` e a troca é justificada ali.
14. Um ficheiro com os 44 bytes da parte reservada a zeros é lido com o mesmo
    resultado que o ficheiro original, porque o leitor não consulta essa parte. [EV-0109, EV-0119]
15. Uma carga inválida não termina o processo: o motor escreve a linha de
    diagnóstico e lança uma excepção para quem chamou a criação da textura, e o
    caminho da interface transforma o resultado num diálogo e numa linha de
    diagnóstico com o nome do ficheiro, sem devolver erro ao utilizador. [EV-0112, EV-0115]
16. Uma imagem de 256 por 256 em `DXT5` com 65536 bytes de payload é lida sem
    qualquer ajuste, porque nenhuma das validações impõe 512. [EV-0109, EV-0111]

Escrita.

17. O escritor produz um cabeçalho de 128 bytes em que cada um dos 24 campos tem o
    valor da tabela. [EV-0104]
18. Para 512 por 512 em `DXT5` o escritor produz 16384 blocos de 16 bytes, 262144
    bytes de payload e 262272 bytes de ficheiro. [EV-0104, EV-0111, EV-0120]
19. O escritor não escreve nada depois do payload, para bater certo com os
    ficheiros do pacote. [EV-0104]
20. O escritor escreve zeros nos 44 bytes da parte reservada, e nenhuma das
    validações observadas consulta essa parte. [EV-0109, EV-0119]
21. O bloco escrito tem 16 bytes com os campos nas posições da tabela da secção do
    bloco: os dois valores de alfa nos bytes 0 e 1, os índices de alfa de 3 bits
    por pixel nos bytes 2 a 7, o primeiro valor de cor nos bytes 8 e 9, o segundo
    nos bytes 10 e 11 e os índices de cor de 2 bits por pixel nos bytes 12 a 15,
    com 5 bits de vermelho, 6 de verde e 5 de azul nos valores de cor, e a soma dos
    campos dá 16 bytes. [EV-0120]
22. Escrever uma imagem e voltar a lê-la devolve a mesma imagem, com igualdade
    exacta nos bytes dos blocos, e o ficheiro relido passa todos os critérios do
    leitor acima. [EV-0111, EV-0120]
23. O escritor não escreve a marca `NVTT`, porque o significado dela é desconhecido
    e nenhuma validação a consulta. [EV-0119]

## O que ficou por decidir

1. Quem escreve `SaveToFile` da ferramenta de sticker e o que escreve. [EV-0117]
2. Se a restrição aos oito ficheiros é da aplicação ou do motor. [EV-0118]
3. O significado dos quatro bytes `NVTT` e do valor que os segue. [EV-0119]