# Projectos do Paint 3D, estrutura

Divide-se de `paint-project.md`, que foi spec única até 2026-10-17. As três partes são `paint-project-estrutura.md`, `paint-project-recursos.md` e `paint-project-exportacoes.md`. As EVs são as mesmas e não mudaram de número, e a numeração dos critérios recomeça em cada parte.

## Finalidade

O Paint 3D não abre ficheiros de projeto por um caminho escolhido pelo
utilizador. Ele mantém um catálogo de projectos guardados, cada um numa pasta
dentro da área de dados da aplicação, e um índice JSON que diz quais são, como se
chamam e onde estão. O índice vive em `Projects/Projects.json`, na raiz da mesma
área, e tem uma entrada por pasta de projecto existente.

Esta spec descreve o índice: quantas entradas tem, que campos cada uma tem, o
que vale cada campo e como é que o índice cresce quando o utilizador guarda um
projecto novo.

## Finalidade da medição

As medidas vêm de um conjunto de dez projectos que uma pessoa construiu no Paint
3D 6.2405.19017.0 em Windows 10 19045, por passos mínimos e incrementais, desde
um projecto em branco até um com texto 3D. Cada gravação deixou uma pasta
`Checkpoint` na área de dados, e o conjunto guarda o índice como estava logo
depois de cada gravação.

Só a última cópia do índice interessa a esta spec, em `Projects/Projects.json`.
As cópias anteriores servem para mostrar como o índice cresce, e estão em
EV-0169.

## Onde está o ficheiro

OBSERVADO. O índice é `Projects/Projects.json`, na raiz da área de dados da
aplicação, ao lado das pastas de projecto (EV-0159).

OBSERVADO. Não há um índice dentro de cada pasta de projecto. As pastas
`Checkpoint` e `WorkingFolder` contêm ficheiros `.bin` e um `Thumbnail.png` e
nada mais. Os onze ficheiros com o nome `Projects.json` que existem no conjunto
de amostras são o índice vivo e as dez cópias de snapshot (EV-0160).

OBSERVADO. O ficheiro é um arranjo JSON minificado numa linha só, sem BOM, sem
bytes acima de 127, sem tabulação, sem CR e sem LF, e sem marca de fim de linha.
Os dezoito espaços que tem estão todos dentro de nomes de pasta, nove no valor
de `Path` e nove no valor de `URI`. As barras invertidas de `Path` aparecem
escapadas, dois bytes 0x5c seguidos, e não há nenhuma barra invertida isolada
(EV-0159).

## Quantas entradas e que campos

OBSERVADO. O índice medido tem onze entradas e as onze têm exactamente o mesmo
conjunto de dez campos, pela mesma ordem (EV-0161). Não há nenhum campo que
exista só numa entrada, nem em nenhuma das dez cópias de snapshot (EV-0167).

As onze entradas correspondem aos dez projectos da amostra mais uma pasta de
trabalho. A ordem no ficheiro é por `DateTime` estritamente decrescente, e o
projecto mais recente está na posição 0 (EV-0161, EV-0168).

| Campo | Tipo | O que é |
| --- | --- | --- |
| `Id` | texto | identificador único da entrada |
| `SourceId` | texto | identificador da entrada de que esta deriva, ou string vazia |
| `Name` | texto | nome do projecto dado pelo utilizador |
| `URI` | texto | caminho da miniatura, com barras normais |
| `DateTime` | número | momento da escrita da pasta |
| `Path` | texto | caminho da pasta, com barras invertidas, relativo à área de dados |
| `SourceFilePath` | texto | vazio em todas as entradas medidas |
| `Version` | número | versão do formato de pasta |
| `IsRecovered` | lógico | falso em todas as entradas medidas |
| `IsPreviouslySaved` | lógico | verdadeiro em todas as entradas medidas |

O `Id` é um GUID na forma canónica, entre chavetas, e os onze do índice medido
são distintos entre si. O `SourceId` ou é a string vazia ou é o `Id` de outra
entrada do mesmo ficheiro. Só a entrada de pasta de trabalho tem `SourceId` não
vazio (EV-0167).

## O campo `Version`

OBSERVADO. `Version` vale `0.21` nas onze entradas (EV-0162).

OBSERVADO. O valor é um número, não uma string. Nos bytes não há aspas à volta
e a análise sintáctica devolve vírgula flutuante. Não é uma versão com três
partes: dentro do valor há um ponto e é o ponto decimal (EV-0162).

OBSERVADO. O valor aparece uma vez por entrada, sempre no mesmo sítio, entre
`SourceFilePath` e `IsRecovered` (EV-0161, EV-0162).

INFERIDO. O `0.21` é a versão do formato da pasta de projecto, e não a versão da
aplicação nem a versão do índice. Sustenta EV-0162: o valor é idêntico nas onze
entradas de pastas criadas em passos diferentes, e a versão da aplicação é
6.2405.19017.0, que não aparece em lado nenhum do ficheiro. A parte que falta
para isto passar a OBSERVADO é a rotina que escreve o valor.

## A relação entre `Name`, `Path` e a pasta no disco

OBSERVADO. `Path` é relativo, começa sempre pelo componente `Projects`, usa
barra invertida como separador, e resolve para um directório existente nos onze
casos (EV-0163).

OBSERVADO. `URI` tem sempre o prefixo `ms-appdata:///local/` e o sufixo
`/Thumbnail.png`, e o que está a meio é o `Path` com as barras invertidas
trocadas por barras normais. As duas representações do mesmo caminho não
coincidem byte a byte, e uma não pode ser usada no lugar da outra porque uma usa
`\` e a outra usa `/` (EV-0163).

OBSERVADO. Dentro de cada uma das onze pastas resolvidas existe um
`Thumbnail.png`, que é o ficheiro a que o `URI` aponta (EV-0163).

OBSERVADO. `Name` é o nome que o utilizador deu ao projecto, com hífen e sem
extensão. O único nome repetido é `09-texto`, que aparece duas vezes, na pasta
de checkpoint e na pasta de trabalho (EV-0163).

OBSERVADO. `Path` de `02-cubo` é `Projects\Checkpoint (2)`, como o conjunto de
amostras diz (EV-0163).

OBSERVADO. Não há campo para o nome do ficheiro gravado. O único nome guardado é
`Name`, e o caminho no disco é `Path`. O `Path` não leva extensão nenhuma
(EV-0167).

## A numeração das pastas de checkpoint

OBSERVADO. A primeira gravação cria uma pasta `Checkpoint` sem sufixo. As
gravações seguintes criam `Checkpoint (2)`, `Checkpoint (3)` e assim por diante
até `Checkpoint (10)`. O sufixo `(1)` não aparece em nenhum dos onze ficheiros
medidos (EV-0164).

OBSERVADO. O sufixo é sequencial e coincide com a ordem de criação. O `DateTime`
é estritamente decrescente na ordem do ficheiro, e as datas dos directórios
crescem pela mesma ordem (EV-0164).

OBSERVADO. Uma pasta de checkpoint, uma vez criada, nunca muda de nome nem é
reaproveitada. Nas dez cópias de snapshot, o `Path` do checkpoint mais recente
avança uma unidade de cada vez, e a pasta anterior continua lá com o mesmo nome
(EV-0164, EV-0169).

INFERIDO. O sufixo é o número da gravação, contado a partir de um, com o
primeiro caso a ficar sem sufixo em vez de `(1)`. Sustenta EV-0164 e EV-0169.
Não se sabe se a aplicação conta as gravações todas ou só as dodirectório, e
também não se sabe o que acontece quando o número já passou de `(10)`, porque
não há amostra com isso.

## Os campos booleanos

OBSERVADO. `IsPreviouslySaved` é verdadeiro nas onze entradas, sem excepção, e
o conjunto de valores distintos do campo tem um só elemento (EV-0165).

OBSERVADO. `IsRecovered` é falso nas onze entradas e `SourceFilePath` é a
string vazia nas onze (EV-0165).

DESCONHECIDO. O que valem `IsPreviouslySaved` a falso, `IsRecovered` a verdadeiro
e `SourceFilePath` com um caminho. O que se tentou: ler os onze ficheiros de
índice do conjunto de amostras, com atenção a cada um dos três campos em cada
entrada. O que falta: um projecto que nunca tenha sido guardado, ou uma entrada
recuperada depois de um encerramento anormal, o que exigiria o alvo a correr.

## A entrada de pasta de trabalho

OBSERVADO. Há uma entrada de pasta de trabalho, com `Path` igual a
`Projects\WorkingFolder`, e é a cópia de trabalho do projecto mais recente
(EV-0166).

OBSERVADO. Ela distingue-se das outras por quatro coisas, todas medidas. Tem
`Path` diferente. Tem `SourceId` não vazio, e é o único valor não vazio de
`SourceId` em todo o ficheiro, apontando para o `Id` da entrada de `Checkpoint
(10)`. Tem `Id` próprio, distinto do da entrada de origem. E tem `DateTime`
anterior ao da entrada de origem, por 476,997 segundos (EV-0166).

OBSERVADO. Ela não tem campos a mais nem a menos, e o `Version`, o `IsRecovered`,
o `IsPreviouslySaved` e o `SourceFilePath` são iguais aos da entrada de origem.
O `Name` é igual ao da entrada de origem, `09-texto`, e é o `SourceId` que faz a
ligação ao projecto concreto (EV-0166).

OBSERVADO. A pasta é mesmo uma cópia. A pasta de trabalho e `Checkpoint (10)`
têm a mesma lista de nomes de ficheiro, e para cada nome o tamanho e a soma de
verificação são iguais, sem uma diferença sequer (EV-0166).

OBSERVADO. O `DateTime` da entrada de pasta de trabalho é sempre anterior ao da
entrada de checkpoint de que deriva, nas dez cópias de snapshot (EV-0169).

DESCONHECIDO. O que a pasta de trabalho contém em cima do checkpoint, ou seja, se
é sempre o mesmo conjunto de ficheiros e se alguma vez diverge. O que se tentou:
comparar o conteúdo das duas pastas e das dez cópias de snapshot. O que falta: um
estado que só existe na pasta de trabalho, por exemplo o projecto aberto sem ter
sido guardado, e esse estado não está no conjunto de amostras.

DESCONHECIDO. Quando é que a entrada de pasta de trabalho é substituída. O que se
mediu: em cada cópia de snapshot há sempre uma entrada de pasta de trabalho, e
sempre com o `Name` do projecto mais recente (EV-0169). O que falta: o que se
passa entre duas gravações sem que o índice seja copiado, o que exigiria o alvo
a correr.

## A pasta de trabalho não tem nome fixo

OBSERVADO. A pasta de trabalho chama-se `Projects\WorkingFolder` na cópia do
índice depois de `01-vazio`, `Projects\WorkingFolder (2)` nas cópias depois de
`02-cubo`, `02b-cubo-repetido` e `03-cubo-movido`, e volta a
`Projects\WorkingFolder` nas cópias depois de `04-cubo-escalado` a `09-texto`
(EV-0169).

OBSERVADO. Isto contraria o `LEIA-ME.md` do conjunto de amostras, que escreve
que a pasta de trabalho se chama `WorkingFolder`. A medição dos dois lados está
em EV-0169.

INFERIDO. O nome da pasta de trabalho segue a mesma regra de nome livre que não
se viu aplicada a lado nenhum: usa-se `WorkingFolder` enquanto estiver livre e,
se não estiver, o primeiro `WorkingFolder (N)` que estiver livre. Sustenta
EV-0169 e EV-0164: as pastas de checkpoint nunca mudam de nome, e as de pasta de
trabalho mudam duas vezes nas sete primeiras gravações. A parte que falta para
isto passar a OBSERVADO é ver uma pasta `WorkingFolder` ocupada no momento em
que é preciso o nome, o que não se vê porque o conteúdo das cópias só dá o nome
final de cada gravação.

## O momento da escrita

OBSERVADO. `DateTime` é um número JSON sem aspas, em notação científica com o
expoente `E+17` e dezassete algarismos significativos (EV-0168).

OBSERVADO. Dividir o valor por 10 milhões e contar os segundos desde 1601-01-01
às 00:00 dá, para cada uma das onze entradas, uma data de 2026-10-17 que coincide
com a data do directório correspondente dentro de dois segundos. A mesma divisão
contando desde 1970-01-01 dá 2395-10-17, que não é uma data plausível (EV-0168).

INFERIDO. O valor é o número de intervalos de 100 nanossegundos desde 1601-01-01,
que é a unidade de tempo do Windows. Sustenta EV-0168: onze pontos
independentes batem dentro de dois segundos e a leitura alternativa dá um ano
impossível.

INFERIDO. Com o valor gravado como número, e não como inteiro, a resolução fica
limitada pela vírgula flutuante, e a magnitude medida está no intervalo de 2
elevado a 56, onde o espaçamento entre dois números vizinhos é 16. Ou seja, o
momento guardado tem resolução de 1,6 microssegundos, e o valor é único por
pasta. Sustenta EV-0168 e EV-0161: os onze valores são distintos entre si e não
se repetem. Não se sabe se a aplicação grava o número em vírgula flutuante ou em
outro tipo, porque o ficheiro é lido sem esquema.

## O que o índice não tem

OBSERVADO. Não há campo para o nome do ficheiro gravado, nem para o caminho de um
ficheiro `.paint` exterior ao catálogo. `SourceFilePath` existe mas está vazio nas
onze entradas (EV-0165, EV-0167).

OBSERVADO. Não há campo de identificador de sessão além de `Id` e `SourceId`, e
as entradas de checkpoint não têm `SourceId` que aponte para nada (EV-0167).

OBSERVADO. O índice não guarda a cena, os materiais nem as definições. Nada
disso aparece em nenhum dos onze ficheiros medidos, que são dezoito bytes por
entrada de índice mais o texto dos campos (EV-0161, EV-0159).

DESCONHECIDO. O que o índice escreve quando o utilizador guarda um projecto com
`Guardar como`, e se `SourceFilePath` é onde entra o caminho do ficheiro de
origem. O que se tentou: procurar um valor não vazio em `SourceFilePath` nos
onze ficheiros de índice medidos. O que falta: um projecto importado de um
ficheiro `.paint` que já existia, que o conjunto de amostras não tem.

DESCONHECIDO. Quantos ficheiros de índice o Paint 3D escreve e se reescreve o
mesmo ficheiro por inteiro. O que se mediu: cada cópia de snapshot é o ficheiro
completo no estado da altura, com o mesmo nome e o mesmo caminho, e o ficheiro
vivo é idêntico byte a byte à cópia mais recente (EV-0160, EV-0169). O que
falta: ver a escrita.

## O prefixo comum dos ficheiros `.bin`

OBSERVADO. Todos os ficheiros `.bin` de uma pasta de projecto começam com oito
bytes, `01 00 00 00 0b 00 00 00`, que são dois inteiros de 32 bits little-endian
com os valores 1 e 11 (EV-0170). Nos 243 ficheiros `.bin` das dez amostras não há
uma única excepção, e o par lido tem um só valor distinto (EV-0170). A medição
cobre quinze famílias de nome de ficheiro, de `Canvas_N.bin` a
`Resources_SurfaceNormals_N.bin` (EV-0170).

OBSERVADO. O prefixo é de tamanho fixo e o ficheiro pode acabar aí. O ficheiro
`Nodes_18446744069414584347_PhysicsComponent.bin` de `Checkpoint (2)` tem oito
bytes e são exactamente esses oito, sem nenhuma carga útil atrás (EV-0171).

INFERIDO. O 11 é constante e é um identificador de formato ou de versão, e não
um comprimento nem uma contagem. Sustenta EV-0170 e EV-0171: o mesmo valor
aparece em 243 ficheiros de quinze famílias, de 8 bytes a 18 MB, e continua 11 no
ficheiro sem carga útil nenhuma. Não muda com o tipo de ficheiro, nem com a
amostra, nem com o tamanho.

DESCONHECIDO. O que o 11 significa. O que se tentou: ler os dois primeiros
inteiros nos 243 ficheiros das dez amostras, e comparar o 11 com o tamanho da
carga útil, que vai de zero a 4 654 030 bytes. O que falta: a rotina que escreve
o prefixo, ou a tabela de formatos do motor, para saber se o 11 é uma versão,
um tipo de bloco ou uma contagem de outra coisa. Também não se sabe se o valor
muda noutra versão do formato ou noutra versão da aplicação.

## O `Canvas_N.bin`

### Cabeçalho

OBSERVADO. O `Canvas_N.bin` tem 24 bytes de cabeçalho, seis inteiros de 32 bits
little-endian seguidos (EV-0172).

| Posição | Tamanho | Tipo | Campo | Valor medido |
| --- | --- | --- | --- | --- |
| 0 | 4 | `uint32` | versão | 1 nos 90 ficheiros |
| 4 | 4 | `uint32` | o mesmo 11 do prefixo | 11 nos 90 ficheiros |
| 8 | 4 | `uint32` | largura da tela | 710 ou 717 |
| 12 | 4 | `uint32` | altura da tela | 599 nos 90 ficheiros |
| 16 | 4 | `uint32` | tamanho do mosaico | 256 nos 90 ficheiros |
| 20 | 4 | `uint32` | comprimento do PNG | 176 a 363, igual ao resto do ficheiro |

OBSERVADO. Os dois primeiros campos são os mesmos oito bytes de prefixo comum
que todos os `.bin` têm, e os quatro seguintes são do mosaico (EV-0170,
EV-0172).

### O PNG

OBSERVADO. Depois dos 24 bytes vem um PNG. Não se confirma só pela assinatura:
em cada um dos 90 ficheiros os oito bytes no offset 24 são a assinatura do PNG,
e para além disso cada ficheiro tem os cinco blocos pela ordem `IHDR`, `sRGB`,
`gAMA`, `IDAT`, `IEND`, com um único `IDAT` (EV-0173).

OBSERVADO. Cada um dos cinco blocos dos 90 ficheiros tem a soma de verificação
CRC32 gravada certa. O `IHDR` diz profundidade 8 e tipo de cor 6, que é RGBA com
alfa. O `gAMA` vale 45455 e o `sRGB` vale 0. O `IDAT` descomprime para
exatamente o número de bytes que a altura vezes um mais a largura vezes quatro,
que é o tamanho do pix de um RGBA de 8 bits com filtragem de linha. O `IEND`
acaba no último byte do ficheiro (EV-0173).

OBSERVADO. Não há bytes entre o fim do PNG e o fim do ficheiro, em nenhum dos 90
ficheiros. O tamanho do ficheiro menos 24 é igual ao valor do campo do
comprimento do PNG nos 90, e o `IEND` acaba no último byte nos 90. Não há
enchimento, nem tabela de cores, nem bloco privado (EV-0177).

### A tela

OBSERVADO. A altura da tela é 599 nas dez amostras. A largura não é constante: é
710 em `Checkpoint`, `Checkpoint (9)` e `Checkpoint (10)`, e 717 em
`Checkpoint (2)` a `Checkpoint (8)` (EV-0174).

OBSERVADO. A tela não é 512 por 512 em nenhuma das dez amostras, e nenhuma das
noventa medidas de tela dá 512 em lado nenhum (EV-0174, EV-0178).

OBSERVADO. A altura é sempre dois mosaicos inteiros mais 87, e a largura é sempre
dois mosaicos inteiros mais 198, quando é 710, ou mais 205, quando é 717
(EV-0174).

DESCONHECIDO. Como é que o Paint 3D escolhe a largura e a altura da tela. O que se
mediu: os dois valores nas dez amostras (EV-0174). O que falta: saber se vêm da
resolução do ecrã, da janela, ou de um valor guardado, e o que os faz mudar de
710 para 717 entre `Checkpoint` e `Checkpoint (2)` e voltar a 710 em
`Checkpoint (9)`.

### O mosaico

OBSERVADO. O tamanho do mosaico é 256 nas dez amostras (EV-0172).

OBSERVADO. Um mosaico não tem sempre 256 por 256. O PNG do mosaico é cortado ao
que resta da tela: a largura do PNG é o menor de 256 e da largura da tela menos a
coluna vezes 256, e a altura é o menor de 256 e da altura da tela menos a linha
vezes 256. Esta regra bate com as dimensões dos 90 mosaicos sem uma excepção
(EV-0175).

OBSERVADO. Os mosaicos são gravados por linha, ou seja, o índice é a linha vezes o
número de colunas mais a coluna. Com uma tela de 710 por 599 o mosaico de índice
2 tem 198 por 256, o de índice 6 tem 256 por 87 e o de índice 8 tem 198 por 87
(EV-0175).

OBSERVADO. A ordem por linha prova-se pelo padrão das dimensões e não pelo
tamanho comprimido, que muda com o conteúdo. Os mosaicos 2, 5 e 8 têm a largura
cortada e a altura inteira, o que faz deles os da última coluna numa ordem por
linha; os mosaicos 6, 7 e 8 têm a altura cortada e a largura inteira, o que faz
deles os da última linha. Se a ordem fosse por coluna, os mosaicos 2, 5 e 8 seriam
os da última linha e teriam a altura cortada, e não a largura (EV-0175).

OBSERVADO. O mesmo padrão diz que o terceiro campo é a largura e o quarto é a
altura. É o resto do terceiro campo, 198 ou 205, que aparece na largura dos PNG,
e é o resto do quarto campo, 87, que aparece na altura (EV-0175).

INFERIDO. O campo da largura é a largura e o da altura é a altura, e não o
contrário. Sustenta EV-0175 e EV-0174.

### Quantos mosaicos há

OBSERVADO. As dez amostras têm exactamente nove ficheiros `Canvas_N.bin`, de
`Canvas_0.bin` a `Canvas_8.bin`, e mais nenhum ficheiro de canvas (EV-0176).

OBSERVADO. As dez telas, seja 710 por 599, seja 717 por 599, dão três colunas e
três linhas, e três por três são nove. O número de mosaicos não mudou em nenhuma
das dez amostras, apesar de o conteúdo ter mudado, e é o mesmo no projecto vazio
`Checkpoint` e no projecto com texto 3D `Checkpoint (10)` (EV-0176).

OBSERVADO. O número total de ficheiros `.bin` por amostra varia muito, de 11 em
`Checkpoint` a 37 em `Checkpoint (7)`, e essa variação vem dos ficheiros de nós
e de recursos (EV-0176).

INFERIDO. O número de ficheiros de canvas é o produto do número de colunas pelo
número de linhas. Sustenta EV-0176 e EV-0174: as dez telas dão três por três e
há sempre nove ficheiros.

DESCONHECIDO. O que acontece com uma tela que não caiba em dezasseis colunas, ou
com uma tela mais estreita que um mosaico. O que se tentou: contar os ficheiros
`Canvas_` nas dez amostras e comparar com a divisão da tela pelo mosaico. O que
falta: uma amostra com outra resolução, que o conjunto não tem.

## Os ficheiros de nó

### Os identificadores de nó

OBSERVADO. Há cinco identificadores de nó em todas as amostras, e nenhum ficheiro
tem um identificador fora desta lista. Cada um tem os 32 bits de cima iguais a
`0xFFFFFFFF` e os 32 bits de baixo iguais a um inteiro pequeno (EV-0179). O mesmo
identificador 18446744069414584373 é o segundo cubo de `06-dois-cubos`, que é
`Checkpoint (7)`, como o conjunto de amostras diz (EV-0179).

OBSERVADO. O campo `Name` do índice dá a correspondência entre o nome da amostra e
a pasta: `01-vazio` é `Checkpoint`, `02-cubo` é `Checkpoint (2)`,
`02b-cubo-repetido` é `Checkpoint (3)`, `03-cubo-movido` é `Checkpoint (4)`,
`04-cubo-escalado` é `Checkpoint (5)`, `05-cubo-cor` é `Checkpoint (6)`,
`06-dois-cubos` é `Checkpoint (7)`, `07-sticker` é `Checkpoint (8)`,
`08-doodle` é `Checkpoint (9)` e `09-texto` é `Checkpoint (10)` (EV-0179).

### Quantos ficheiros e de que tamanho

OBSERVADO. `Checkpoint` não tem ficheiro de nó. As outras nove pastas têm um ou
dois nós, e cada nó tem no máximo oito ficheiros e nunca menos de quatro
(EV-0180).

OBSERVADO. O tamanho dos ficheiros de um nó não depende de haver mais nós na
cena. O identificador de baixo 27 aparece em sete pastas com um só nó e em
`Checkpoint (7)` com dois nós, e o tamanho dos ficheiros dele é o mesmo nas oito
(EV-0180).

| Tipo | Tamanho | Ocorrências | Depende do conteúdo |
| --- | --- | --- | --- |
| `NodePRS` | 48 | 11 | não |
| `NodeBounds` | 32 | 11 | não |
| `NodeParent` | 32 | 11 | não |
| `MeshInstance` | 24 | 10 | não |
| `Canvas3d` | 105 | 10 | não |
| `PhysicsComponent` | 8 | 10 | não |
| `AxisAlignmentProvider` | 48 | 10 | não |
| `SurfaceAlignmentProvider` | 304, 64 ou 160 | 10 | sim, pelo número de faces |

OBSERVADO. Só o `SurfaceAlignmentProvider` muda de tamanho, e o seu tamanho segue
o número de faces gravado no próprio ficheiro (EV-0180, EV-0188).

OBSERVADO. Em `Checkpoint (10)` os dois nós não têm o mesmo conjunto de ficheiros.
O nó de baixo 33 tem `Canvas3d`, `NodeBounds`, `NodeParent`, `NodePRS`,
`PhysicsComponent` e `SurfaceAlignmentProvider`, e o nó de baixo 36 tem
`MeshInstance`, `NodeBounds`, `NodeParent` e `NodePRS` e mais nada (EV-0180).

### `NodePRS`

OBSERVADO. O `NodePRS` tem 48 bytes, dos quais 8 são o cabeçalho comum e 40 são
dez vírgulas flutuantes de 32 bits: três de posição, quatro de quaternion e três
de escala (EV-0181).

| Offset | Tamanho | Campo | Unidade |
| --- | --- | --- | --- |
| 0 | 12 | posição | três `float32` em x, y, z |
| 12 | 16 | quaternion | quatro `float32` em x, y, z, w |
| 28 | 12 | escala | três `float32` em x, y, z |

OBSERVADO. Os valores medidos por nó estão em EV-0181. O nó de baixo 27 em
`Checkpoint (2)` dá posição 14.630910, 28.819664 e 200.013672, quaternion de
identidade e escala 1, 1 e 1. O nó de baixo 53 em `Checkpoint (7)` dá a mesma
forma com posição 368.977692, 194.751831 e 200.013672. O nó de baixo 29 em
`Checkpoint (9)` dá posição zero. O nó de baixo 33 em `Checkpoint (10)` dá
posição -176.463989, 154.967117 e 250.057648 e escala 1.25, 1.25 e 1.25, e o nó de
baixo 36 dá posição -20.573441, -22.350235 e 7.5 (EV-0181).

OBSERVADO. O quaternion de identidade não tem um valor único. Grave-se como
`(-0.0, 0.0, -0.0, 1.0)` em sete nós e como `(0.0, 0.0, 0.0, 1.0)` em três, e
são valores diferentes de vírgula flutuante, porque o sinal do zero está gravado
(EV-0181).

OBSERVADO. O nó de baixo 33 de `Checkpoint (10)` tem um quaternion que não é
identidade mas está dentro: os seus valores são -3.402823e-45, 2.35099e-07,
-2.35099e-07 e 1.0, em que o primeiro é o menor número denormal que existe
(EV-0181).

### `NodeParent`

OBSERVADO. A carga útil tem 24 bytes. Os 8 primeiros são o identificador do nó pai,
lido como inteiro de 64 bits, e valem zero em nove nós, que é a raiz da cena. Os 16
seguintes são zero nos onze nós (EV-0182).

OBSERVADO. O único nó com pai é o de baixo 36 em `Checkpoint (10)`, e o pai é o nó
de baixo 33, que está no mesmo directório. É o único par pai e filho das onze
amostras (EV-0182).

### `NodeBounds`

OBSERVADO. A carga útil tem 24 bytes e são seis vírgulas flutuantes. Os três
primeiros são zero em nove dos onze nós, e os três últimos, pelo nó de baixo 27 em
`Checkpoint (2)`, são 238.68316650390625, 190.3516082763672 e 190.3516082763672
(EV-0183).

OBSERVADO. O ficheiro não muda com a rotação nem com a escala do próprio nó. Os
ficheiros deste nó em `Checkpoint (2)`, `Checkpoint (4)` e `Checkpoint (5)` são
idênticos byte a byte, apesar de o nó passar de identidade a uma rotação de 50
graus e depois a uma escala de 1.65 no eixo Y, o que mostra que não é uma caixa em
coordenadas de mundo (EV-0183).

DESCONHECIDO. O que significam os seis valores. O que se tentou: ler os 24 bytes
como seis vírgulas flutuantes e como três inteiros de 64 bits, comparar com a
posição e a escala do `NodePRS` do mesmo nó, e comparar os três últimos com os
valores do `SurfaceAlignmentProvider` do mesmo nó. O que falta: o sentido dos dois
primeiros números, que só diferem de zero em dois dos onze nós, e a razão de serem
zero nos outros nove.

### `MeshInstance`

OBSERVADO. A carga útil tem 16 bytes: dois inteiros de 32 bits e um inteiro de 64
bits (EV-0184). O primeiro vale `0xFF0C109C` em nove ficheiros e `0xFF000000` num,
o do nó de baixo 36 em `Checkpoint (10)`. O segundo vale `0x66090909` nos dez. O
terceiro é o identificador do próprio nó, com os 32 bits de cima iguais a
`0xFFFFFFFF` (EV-0184).

DESCONHECIDO. O que são os dois primeiros inteiros e porque é que um deles muda.
O que se tentou: comparar os valores nos dez ficheiros e ver que só o nó com pai
tem o valor diferente. O que falta: o que o índice de malha ou a referência de
recurso que estes números designam.

### `AxisAlignmentProvider`

OBSERVADO. A carga útil tem 40 bytes: um inteiro de 32 bits que vale 3 nos dez
ficheiros, seguido de nove vírgulas flutuantes com os valores 0.0, 1.0, 0.0, 1.0,
0.0, 0.0, 0.0, 0.0 e 1.0, que lidos por linhas de três dão a matriz `(0, 1, 0)`,
`(1, 0, 0)`, `(0, 0, 1)` (EV-0185).

OBSERVADO. Os dez ficheiros têm a carga útil idêntica byte a byte, desde o
primeiro cubo até ao nó de texto, pelo que não varia com o tipo de nó, nem com a
transformação, nem com a amostra (EV-0185).

DESCONHECIDO. O que é o 3 e o que é a matriz. O que se tentou: ler a carga útil
como dez vírgulas flutuantes, o que dá um número sem sentido no primeiro, e como um
inteiro seguido de nove vírgulas, o que dá uma matriz que troca as duas primeiras
componentes. O que falta: o que o motor precisa desta matriz, e porque é que o
primeiro número é 3 e não 1, que seria o número de eixos.

### `PhysicsComponent`

OBSERVADO. Cada ficheiro tem 8 bytes, que são exactamente o cabeçalho comum, e
não tem carga útil nenhuma. Os dez são idênticos byte a byte (EV-0186).

DESCONHECIDO. O que seria a carga útil de um `PhysicsComponent` com algum
parâmetro. O que se tentou: procurar nós com física em todas as amostras, e os dez
que existem estão vazios. O que falta: um projecto com física activa.

### `Canvas3d`

OBSERVADO. A carga útil tem 97 bytes em todos os dez ficheiros. Os 4 primeiros
bytes são um inteiro de 32 bits que vale 4, e os 4 seguintes um que vale 10. Do
offset 63 ao 94 há oito vírgulas flutuantes, e os 2 bytes finais vão do offset 95
ao 96 (EV-0187).

| Offset na carga útil | Tamanho | Campo | Valor medido |
| --- | --- | --- | --- |
| 0 | 4 | `uint32` | 4 nos dez |
| 4 | 4 | `uint32` | 10 nos dez |
| 8 | 55 | região sem alinhamento de quatro | ver EV-0187 |
| 63 | 32 | oito `float32` | 1.0, 0.247059, 0.282353, 0.8, 0.4, 0.219608, 0.219608, 0.219608 |
| 95 | 2 | dois bytes | `01 00` em sete, `00 00` num, `01 01` num |

OBSERVADO. Os dois bytes finais são o que muda quando se aplica cor. O ficheiro do
nó de baixo 27 tem `01 00` em `Checkpoint (2)` e `01 01` em `Checkpoint (6)`, que é
a amostra da cor, e a diferença é o byte do offset 96 (EV-0187).

OBSERVADO. A região de 55 bytes contém inteiros que são o número de um ficheiro de
recurso: 8 e 9 em `Checkpoint (2)`, 17 e 18 em `Checkpoint (5)`, 8 e 9 em
`Checkpoint (6)`, 41 e 42 no nó de baixo 53 de `Checkpoint (7)`, 9 e 10 em
`Checkpoint (9)` e 11 e 12 em `Checkpoint (10)`. Esses números são exactamente os
dos nomes dos ficheiros `Resources_Surfaces_N.bin` da mesma pasta (EV-0187).

DESCONHECIDO. As fronteiras de campo dos 55 bytes. O que se tentou: ler a região
como pares de inteiros de 32 bits a partir do offset 0, do offset 8 e do offset 18,
e nenhuma leitura chega ao offset 63 sem sobrar ou sem transbordar. O que falta: a
rotina que escreve o `Canvas3d`, ou um modelo com mais e menos superfícies.

### `SurfaceAlignmentProvider`

OBSERVADO. A carga útil começa com dois inteiros de 32 bits, o primeiro sempre zero
e o segundo igual ao número de faces. A seguir vêm grupos de três vírgulas
flutuantes, e há exactamente quatro grupos por face, o que dá uma carga útil de 8
mais 48 vezes o número de faces bytes. Fecha nas sete ocorrências: seis faces dão
296 bytes, uma face dá 56 e três faces dão 152 (EV-0188).

| Offset na carga útil | Tamanho | Campo | Valor medido |
| --- | --- | --- | --- |
| 0 | 4 | `uint32` | 0 sempre |
| 4 | 4 | `uint32` | número de faces |
| 8 | 48 por face | quatro grupos de três `float32` | ver EV-0188 |

OBSERVADO. Os valores distintos no nó de baixo 27 são 0.0, 1.0, -1.0,
190.3516082763672, -190.3516082763672, 238.68316650390625 e -238.68316650390625. Os
dois últimos números são exactamente os três últimos valores do `NodeBounds` do
mesmo nó, com sinal. Seis dos grupos têm uma componente igual a 1.0 ou a -1.0 e as
outras duas a zero, e são os vectores dos eixos dos seis sentidos (EV-0188).

DESCONHECIDO. Qual dos quatro grupos de cada face é a normal e qual é um canto. O
que se tentou: ler as 24 trincas do cubo e comparar com o `NodeBounds` do mesmo nó,
e os números batem, mas a ordem em que eixos e cantos se misturam não fecha com uma
caixa de seis cantos por face. O que falta: um nó com mais de uma face e com
cantos que não sejam simétricos.

### O que muda de amostra para amostra

OBSERVADO. `Checkpoint (2)` e `Checkpoint (3)` não têm nenhum ficheiro `.bin` em
comum que difira, nos 24 ficheiros, e `Checkpoint (3)` é a amostra
`02b-cubo-repetido`, que o conjunto de amostras diz ser uma gravação sem tocar em
nada (EV-0189).

OBSERVADO. De `Checkpoint (3)` para `Checkpoint (4)`, que é `03-cubo-movido`, muda
um só ficheiro, o `NodePRS` do nó de baixo 27. Os bytes que mudam são os do
quaternion, e os 12 bytes da posição e os 12 bytes da escala são idênticos aos da
base (EV-0189).

OBSERVADO. O quaternion de `03-cubo-movido` é `(0.0, 0.4252091646194458, 0.0,
0.905095100402832)`. O eixo é o Y, com componente 0 nas outras duas, e o ângulo é
50.327811 graus (EV-0181).

OBSERVADO. `03-cubo-movido` é uma rotação de 50.327811 graus em torno do eixo Y, com
a posição igual à da base. Isto contraria o `LEIA-ME.md`, que escreve que em
`03-cubo-movido` houve um movimento do cubo de 50 graus. A medição dos dois lados
está em EV-0181 e EV-0189.

OBSERVADO. De `Checkpoint (4)` para `Checkpoint (5)`, que é `04-cubo-escalado`, o
`NodePRS` muda nos 4 bytes da posição em Y e nos 4 bytes da escala em Y. A posição
Y passa de 28.819664 para 152.788300, uma diferença de 123.968636, e o X e o Z
ficam iguais. A escala passa de 1, 1 e 1 para 1, 1.6512612104415894 e 1. O
quaternion não muda (EV-0181, EV-0189).

OBSERVADO. `04-cubo-escalado` é um estiramento no eixo Y com factor 1.651261 e com
a posição Y alterada, como se suspeita. O `LEIA-ME.md` acertou na direcção e no
eixo, e não diz os valores (EV-0181).

OBSERVADO. De `Checkpoint (5)` para `Checkpoint (6)`, que é `05-cubo-cor`, o
`NodePRS` volta ao valor byte a byte de `Checkpoint (2)`, e o `Canvas3d` muda num
só byte, o offset 104, que passa de 0x00 a 0x01. Não muda mais nada dos ficheiros
do nó (EV-0189).

INFERIDO. A cor de um nó é o byte do offset 104 do `Canvas3d`, e não a transformação
do nó. Sustenta EV-0189 e EV-0187: o `NodePRS` de `05-cubo-cor` é o da base e a
única diferença no `Canvas3d` é esse byte.

OBSERVADO. De `Checkpoint (6)` para `Checkpoint (7)` entram os oito ficheiros do nó
de baixo 53, que é o segundo cubo, e mais recursos, e não sai nada. De
`Checkpoint (7)` para `Checkpoint (8)` saem os oito ficheiros desse nó e os recursos
dele. De `Checkpoint (8)` para `Checkpoint (9)` sai o nó de baixo 27 e entra o nó
de baixo 29. De `Checkpoint (9)` para `Checkpoint (10)` sai o nó de baixo 29 e
entram os nós de baixo 33 e de baixo 36 (EV-0189).

DESCONHECIDO. O que o Paint 3D faz quando um nó passa a zero faces, quando um nó
tem de ser apagado e quando um nó fica com menos ficheiros do que os oito. O que se
tentou: comparar as dez pastas. O que falta: um projecto com mais de dois nós e um
nó com geometria de mais de uma forma.

### O índice não é o ficheiro de projecto

OBSERVADO. Não há um único ficheiro `.paint` na árvore de amostras, o que confirma
EV-0151 por um segundo caminho (EV-0205).

OBSERVADO. O `Projects.json` tem 3 298 bytes e é um ficheiro. As dez pastas de
checkpoint somam 90 697 906 bytes em 208 ficheiros. A pasta mais pequena é
`Checkpoint`, o projecto vazio, com 3 628 bytes em 12 ficheiros, e a maior é
`Checkpoint (5)`, com 31 866 793 bytes em 25 ficheiros. O índice é 0.0036 por cento do
total das pastas (EV-0205).

INFERIDO. O `Projects.json` é o índice de projecto, e o ficheiro de projecto é a pasta
que o `Path` aponta. Sustenta EV-0205 e EV-0163: o índice tem uma entrada por pasta, e
o conteúdo está na pasta.

### `Thumbnail.png`

OBSERVADO. Cada uma das dez pastas de checkpoint tem um `Thumbnail.png`, e é o
ficheiro a que o `URI` da entrada do índice aponta (EV-0206, EV-0163).

OBSERVADO. Os dez são PNG válidos com a assinatura `89 50 4e 47 0d 0a 1a 0a` e os
blocos pela ordem `IHDR`, `sRGB`, `gAMA`, `pHYs`, `IDAT` e `IEND`, com um único bloco
`IDAT`. Todos os dez têm 294 por 165, profundidade 8 e tipo de cor 6, que é RGBA com
alfa (EV-0206).

OBSERVADO. O tamanho é o único que muda, de 672 bytes no projecto vazio a 39 328 em
`07-sticker`, e os intermediários são 697, 786, 2255, 778, 1978, 3780 e 857
(EV-0206).

OBSERVADO. O motor tem dois literais para isto, `/Thumbnail.png`, que é o sufixo do
`URI`, e `Thumbnail.png`, que é o nome do ficheiro dentro da pasta, e cada um tem uma
referência de código única (EV-0206).

### Os dois ficheiros que não são de nó nem de recurso

OBSERVADO. `SceneData.bin` tem 22 bytes nas dez pastas. Depois do cabeçalho comum vêm
um inteiro de 16 bits que vale 1 e três inteiros de 32 bits que são a largura, a
altura e o tamanho do mosaico: 717 por 599 com mosaico 256 em `Checkpoint (2)` a
`Checkpoint (8)`, e 710 por 599 com mosaico 256 nas outras três. São os mesmos valores
que o cabeçalho do `Canvas_N.bin` traz (EV-0207, EV-0172, EV-0174).

OBSERVADO. `EngineConfigId.bin` tem 88 bytes nas dez pastas e é idêntico em todas. Depois
do cabeçalho comum vem um inteiro de 32 bits que vale 38, que é o comprimento em
caracteres, e depois 38 caracteres em UTF-16, que são o identificador
`{A92A59C6-7278-46DD-99F2-1C7BF71E115B}` (EV-0207).

## A gravação, o checkpoint e o motor

### Cada gravação cria uma pasta nova

OBSERVADO. As dez gravações produziram dez pastas de nomes distintos, e nenhuma é
reescrita (EV-0199). Uma pasta de checkpoint mantém o conteúdo que tinha quando
foi criada, e o `Projects.json` aponta para ela pelo nome (EV-0163, EV-0164).

OBSERVADO. Uma gravação que não muda o conteúdo produz mesmo assim uma pasta nova,
byte a byte igual à anterior. `Checkpoint (2)` e `Checkpoint (3)` têm os mesmos 25
nomes de ficheiro, não têm um único ficheiro diferente por soma de verificação, e
somal 7 901 531 bytes cada uma. Isto confirma o `LEIA-ME.md` (EV-0198).

OBSERVADO. O que muda entre duas gravações de conteúdo igual é o nome da pasta, a
entrada do índice que aponta para ela, o `Id`, o `DateTime` e o `SourceId` da entrada
de pasta de trabalho. Dentro das pastas não muda nada (EV-0198).

OBSERVADO. O motor tem literais que descrevem substituir o checkpoint da sessão:
`ReplaceSessionCheckpointAsync file delete step.` e `Failed to lock newly created
checkpoint`, com duas ocorrências cada uma da segunda (EV-0156).

### O checkpoint não é histórico

OBSERVADO. A superfície pública da sessão tem exactamente onze membros, e são
`get_Id`, `get_Name`, `get_Timestamp`, `get_CaptureUri`, `get_Path`,
`get_NeedsToBeSaved`, `get_IsPreviouslySaved`, `HasCheckpoint`, `IsCheckpoint`,
`PromoteToSavedSession` e `TryLock` (EV-0200). Há uma propriedade que diz que a
sessão precisa de ser guardada, outra que diz que já foi guardada, dois predicados
sobre o checkpoint, uma promoção a sessão guardada e um bloqueio (EV-0200).

OBSERVADO. A superfície pública do gestor de ficheiros tem trinta e sete membros, e
os que tocam em projectos são `Save`, `SaveAs`, `Load`, `SaveProjectAsPaintFile`,
`SaveProjectAsCheckpoint`, `ExportAsync`, `Share`, `Print` e `Print3D`. Não existe
um único membro cujo nome contenha desfazer, voltar atrás, recuperar, restaurar,
histórico, versão ou replicação (EV-0201).

INFERIDO. O checkpoint serve para manter em disco a cópia da sessão que está a ser
trabalhada, e não para desfazer nem para recuperar uma versão anterior. Sustenta
EV-0201 e EV-0200: a superfície pública tem os dois predicados e a promoção, e nada
que leia um checkpoint anterior.

DESCONHECIDO. Se o motor tem rotinas privadas que devolvem a uma versão anterior a
partir de um checkpoint. O que se tentou: ler a lista completa dos membros das duas
interfaces e procurar nomes de desfazer ou de histórico. O que falta: as funções
privadas do motor, que não estão na superfície pública e que esta pergunta não
analisou.

### O que faz `IsPreviouslySaved`

OBSERVADO. `NeedsToBeSaved` e `IsPreviouslySaved` são as duas propriedades que
dizem se a sessão está a ser trabalhada ou se já está guardada, e há uma operação
que promove a sessão a sessão guardada (EV-0200).

INFERIDO. `IsPreviouslySaved` a verdadeiro significa que a sessão passou por
`PromoteToSavedSession`, e é por isso que vale verdadeiro nas onze entradas: um
checkpoint é a cópia de uma sessão que acabou de ser guardada, portanto nunca
apanha a sessão antes da promoção. Sustenta EV-0200 e EV-0165, e explica por que não
existe nenhuma entrada a falso.

DESCONHECIDO. Se o Paint 3D chega a escrever `IsPreviouslySaved` a falso, e em que
circunstância. O que se tentou: procurar o literal no motor e seguir a sua referência
até ao inicializador da chave, que não escreve estado. O que falta: o código que
série o registo e o valor que lá põe.

### `IsRecovered`

OBSERVADO. `IsRecovered` é uma propriedade pública de tipo `bool` na camada de vista
de modelo do Paint 3D, com getter na posição 18 do membro e setter (EV-0203).

OBSERVADO. No motor, `IsRecovered` é um literal lido uma única vez por um
inicializador estático que só chama `WindowsCreateStringReference` com o comprimento
11 e guarda o resultado numa global. A função não toca em estado de sessão (EV-0202,
EV-0203).

DESCONHECIDO. O que faria `IsRecovered` passar a verdadeiro, e o que o motor faz com
um checkpoint marcado como recuperado. O que se tentou: procurar `IsRecovered` e
`Recovered` em todos os literais do motor, procurar o literal nos dois `.winmd` que o
referenciam, e seguir a referência do literal, que só dá o inicializador da chave. O
que falta: a rotina que decide que uma sessão é recuperada. A hipótese mais óbvia,
uma sessão abandonada no encerramento anterior e reencontrada no arranque, não foi
provada.

### `SourceFilePath`

OBSERVADO. `SourceFilePath` é uma chave do mesmo registo serializado que as outras, e
no motor tem a mesma forma: um inicializador estático que só constrói a chave de
texto de 14 caracteres (EV-0202).

OBSERVADO. O ficheiro é o índice de projectos locais, e `SourceFilePath` é a string
vazia nas onze entradas (EV-0165).

INFERIDO. `SourceFilePath` é o caminho do ficheiro de onde o projecto foi importado,
e fica vazio em quem nasceu dentro do catálogo local. Sustenta EV-0165 e EV-0202: a
chave existe no registo e o motor constrói-a, e o valor medido é sempre a string
vazia.

DESCONHECIDO. Quando teria um caminho, e de onde viria. O que se tentou: procurar
qualquer entrada com `SourceFilePath` não vazio nos onze ficheiros de índice medidos.
O que falta: um projecto importado de um ficheiro `.paint` que já existisse, que o
conjunto de amostras não tem.

### `Version` a 0.21

OBSERVADO. `Version` é uma chave do mesmo registo serializado que `IsRecovered`,
`IsPreviouslySaved` e `SourceFilePath`. Os quatro literais estão num bloco contíguo,
por esta ordem, com 24 bytes entre o primeiro e o segundo e 216 entre o segundo e o
terceiro, e cada um tem uma referência de código única (EV-0202).

OBSERVADO. `0.21` não é a versão da aplicação. O `AppxManifest.xml` tem dez
atributos `Version` distintos e nenhum é `0.21`: são `10.0.16299.0`, `10.0.17763.1`,
`10.0.18362.0`, `10.0.18362.1`, `14.0.30035.0`, `16.0`, `16.0.34301.259`,
`19.29.30154.0`, `2.1810.18003.0` e `6.2405.19017.0` (EV-0204).

OBSERVADO. A constante `0.21` não existe no motor, nem como número de 32 bits nem
como número de 64 bits, e o texto `0.21` também não é um literal isolado. No
`resources.pri` do pacote o texto `0.21` ocorre 63 vezes e todas as ocorrências são
coordenadas de traçado de imagem vetorial (EV-0204).

INFERIDO. O `Version` do índice versiona o formato do registo de projecto, e não a
aplicação nem o pacote. Sustenta EV-0202, EV-0204 e EV-0162: a chave está no bloco
das chaves do registo de projecto, e `0.21` não é nenhuma das dez versões do pacote
nem uma constante do motor.

DESCONHECIDO. De onde vem o número `0.21`, já que não há constante correspondente no
motor. O que se tentou: procurar a constante de 32 e de 64 bits, procurar o texto, e
procurar nos ficheiros de texto e no `resources.pri` do pacote. O que falta: a
rotina que escreve o `Version` do registo, ou um valor lido de uma configuração.

### O índice não é o ficheiro de projecto

OBSERVADO. Não há um único ficheiro `.paint` na árvore de amostras, o que confirma
EV-0151 por um segundo caminho (EV-0205).

OBSERVADO. O `Projects.json` tem 3 298 bytes e é um ficheiro. As dez pastas de
checkpoint somam 90 697 906 bytes em 208 ficheiros. A pasta mais pequena é
`Checkpoint`, o projecto vazio, com 3 628 bytes em 12 ficheiros, e a maior é
`Checkpoint (5)`, com 31 866 793 bytes em 25 ficheiros. O índice é 0.0036 por cento do
total das pastas (EV-0205).

INFERIDO. O `Projects.json` é o índice de projecto, e o ficheiro de projecto é a pasta
que o `Path` aponta. Sustenta EV-0205 e EV-0163: o índice tem uma entrada por pasta, e
o conteúdo está na pasta.

### `Thumbnail.png`

OBSERVADO. Cada uma das dez pastas de checkpoint tem um `Thumbnail.png`, e é o
ficheiro a que o `URI` da entrada do índice aponta (EV-0206, EV-0163).

OBSERVADO. Os dez são PNG válidos com a assinatura `89 50 4e 47 0d 0a 1a 0a` e os
blocos pela ordem `IHDR`, `sRGB`, `gAMA`, `pHYs`, `IDAT` e `IEND`, com um único bloco
`IDAT`. Todos os dez têm 294 por 165, profundidade 8 e tipo de cor 6, que é RGBA com
alfa (EV-0206).

OBSERVADO. O tamanho é o único que muda, de 672 bytes no projecto vazio a 39 328 em
`07-sticker`, e os intermediários são 697, 786, 2255, 778, 1978, 3780 e 857
(EV-0206).

OBSERVADO. O motor tem dois literais para isto, `/Thumbnail.png`, que é o sufixo do
`URI`, e `Thumbnail.png`, que é o nome do ficheiro dentro da pasta, e cada um tem uma
referência de código única (EV-0206).

### Os dois ficheiros que não são de nó nem de recurso

OBSERVADO. `SceneData.bin` tem 22 bytes nas dez pastas. Depois do cabeçalho comum vêm
um inteiro de 16 bits que vale 1 e três inteiros de 32 bits que são a largura, a
altura e o tamanho do mosaico: 717 por 599 com mosaico 256 em `Checkpoint (2)` a
`Checkpoint (8)`, e 710 por 599 com mosaico 256 nas outras três. São os mesmos valores
que o cabeçalho do `Canvas_N.bin` traz (EV-0207, EV-0172, EV-0174).

OBSERVADO. `EngineConfigId.bin` tem 88 bytes nas dez pastas e é idêntico em todas. Depois
do cabeçalho comum vem um inteiro de 32 bits que vale 38, que é o comprimento em
caracteres, e depois 38 caracteres em UTF-16, que são o identificador
`{A92A59C6-7278-46DD-99F2-1C7BF71E115B}` (EV-0207).

## As cinco amostras por diferença contra a base

Cada amostra é comparada com a base que o `LEIA-ME.md` indica: `Checkpoint (2)`,
que é `02-cubo`, para `05-cubo-cor`, `06-dois-cubos` e `07-sticker`, e
`Checkpoint`, que é `01-vazio`, para `08-doodle` e `09-texto`. Todas as
comparações são byte a byte, sobre o ficheiro inteiro.

| Amostra | Ficheiros que aparecem | Que desaparecem | Que mudam | Iguais byte a byte | Soma da pasta |
| --- | --- | --- | --- | --- | --- |
| `05-cubo-cor` | 0 | 0 | 3 | 22 | 7 901 531 para 7 171 764 |
| `06-dois-cubos` | 13 | 0 | 1 | 24 | 7 901 531 para 16 409 104 |
| `07-sticker` | 0 | 0 | 4 | 21 | 7 901 531 para 8 126 518 |
| `08-doodle` | 13 | 0 | 1 | 11 | 3 628 para 3 333 296 |
| `09-texto` | 16 | 0 | 1 | 11 | 3 628 para 82 121 |

### `06-dois-cubos`

OBSERVADO. Aparecem 13 ficheiros, não desaparece nenhum e nenhum dos 24 ficheiros
que já existiam muda, porque todos os 24 são byte a byte iguais. O único que muda é o
`Thumbnail.png`, de 697 para 1978 bytes (EV-0210).

OBSERVADO. Os 13 que aparecem são os oito ficheiros de nó do identificador de baixo
53, mais cinco de recurso: `Resources_Mesh_18446744069414584373.bin` com 682 bytes,
`Resources_Heirarchies_2.bin` com 1 290 257, `Resources_SurfaceNormals_2.bin` com
5 011 158, `Resources_Surfaces_41.bin` com 1 415 481 e `Resources_Surfaces_42.bin`
com 788 113 (EV-0210).

INFERIDO. Inserir um segundo nó é adição pura, sem diferença em nenhum nó antigo.
Sustenta EV-0210: os 24 ficheiros comuns, que incluem os oito do nó de baixo 27 e os
cinco de recurso do mesmo nó, são byte a byte iguais.

### `08-doodle` e `09-texto`, a partir do projecto vazio

OBSERVADO. Nenhuma das duas amostras toca no mosaico, na configuração do motor nem no
tamanho da tela. Onze ficheiros ficam byte a byte iguais, os nove `Canvas_N.bin`, o
`EngineConfigId.bin` e o `SceneData.bin`, e o único que muda é o `Thumbnail.png` (EV-0213,
EV-0214).

OBSERVADO. `08-doodle` acrescenta 13 ficheiros: os oito do nó de baixo 29, com
`SurfaceAlignmentProvider` de 64 bytes, e cinco de recurso, com o
`Resources_Mesh_18446744069414584349.bin` de 10 162 bytes, o
`Resources_Heirarchies_1.bin` de 581 973, o `Resources_SurfaceNormals_1.bin` de
1 899 990, o `Resources_Surfaces_9.bin` de 536 005 e o `Resources_Surfaces_10.bin`
de 298 069. A soma passa de 3628 para 3 333 296 bytes (EV-0213).

OBSERVADO. `09-texto` acrescenta 16 ficheiros, e o texto ocupa dois nós com conjuntos
de ficheiros diferentes. São os sete do nó de baixo 33, com
`SurfaceAlignmentProvider` de 160 bytes, os quatro do nó de baixo 36, e cinco de
recurso, com o `Resources_Mesh_18446744069414584356.bin` de 3154 bytes, o
`Resources_Heirarchies_1.bin` de 18 641, o `Resources_SurfaceNormals_1.bin` de
40 742, o `Resources_Surfaces_11.bin` de 6793 e o `Resources_Surfaces_12.bin` de 8409
bytes. A soma passa de 3628 para 82 121 bytes (EV-0214).

OBSERVADO. Uma letra custa 78 493 bytes e um rabisco custa 3 329 668 bytes acima do
projecto vazio (EV-0216).

### Os dois últimos bytes do `Canvas3d`

OBSERVADO. O `Canvas3d` tem 105 bytes e os dois últimos, nos offsets 103 e 104, formam
um par com cinco combinações medidas em oito nós: `01 00` em `Checkpoint`, em
`Checkpoint (2)`, `Checkpoint (3)`, `Checkpoint (4)`, `Checkpoint (7)`, em ambos os
nós, e `Checkpoint (10)`; `00 00` em `Checkpoint (5)`; e `01 01` em `Checkpoint (6)`
e em `Checkpoint (8)` (EV-0215).

OBSERVADO. O byte 104 é zero em cinco nós e um em dois, e os dois casos de um são a
amostra da cor e a do sticker. O byte 103 é zero só no nó da amostra do estiramento
e um em todos os outros (EV-0215).

ADIADO. O que são os dois bytes. O que se tentou: listar as cinco combinações
medidas e ver o que as distingue, e o byte 104 liga-se a aplicar cor e a aplicar
sticker, e o byte 103 liga-se ao estiramento. O que falta: o formato do `Canvas3d`,
cuja região de 55 bytes não tem fronteiras de campo medidas, como está em EV-0187, e
por isso não se decide se o byte 104 é um lógico ou um índice de material. A medição
é credível e a interpretação fica para a fase 3.

## Critérios de aceitação

1. Ler `Projects/Projects.json` devolve um arranjo JSON de onze entradas neste conjunto de amostras, e o ficheiro é aceite sem BOM, sem CR e sem LF.
2. As onze entradas têm os mesmos dez campos, pela mesma ordem: `Id`, `SourceId`, `Name`, `URI`, `DateTime`, `Path`, `SourceFilePath`, `Version`, `IsRecovered`, `IsPreviouslySaved`. Nenhuma entrada tem um campo a mais ou a menos.
3. `Version` é lido como número, nunca como texto, e vale `0.21` nas onze entradas.
4. Os onze `Id` são GUID distintos, e `SourceId` só é não vazio na entrada de pasta de trabalho.
5. O `Path` das onze entradas resolve para um directório existente, e cada directório tem dentro um `Thumbnail.png`.
6. O `URI` de cada entrada é `ms-appdata:///local/` seguido do `Path` com barras normais, seguido de `/Thumbnail.png`.
7. O `DateTime` é lido como número, e converter o valor com a regra de 10 milhões de unidades por segundo desde 1601-01-01 dá uma data que coincide com a data de escrita da pasta dentro de dois segundos.
8. As entradas estão por `DateTime` estritamente decrescente na ordem do ficheiro.
9. Depois de gravar um projecto novo, o índice tem uma entrada a mais do que tinha, com `Path` de checkpoint novo, `Path` de pasta de trabalho actualizado e `IsPreviouslySaved` a verdadeiro.
10. A entrada de pasta de trabalho tem `SourceId` igual ao `Id` da entrada de checkpoint do mesmo projecto, e o mesmo `Name`.
11. O conteúdo da pasta de trabalho é igual ao conteúdo da pasta de checkpoint que o `SourceId` indica, medido por nome, tamanho e soma de verificação de cada ficheiro.
12. Gravar um projecto novo não muda o `Path` nem o `Id` de nenhuma entrada que já existia.
13. Um índice com `Version` a `0.21` escrito noutro valor é lido sem erro, e a diferença fica visível ao comparar com o valor esperado.
14. Um `Path` que não resolva para um directório existente não entra na lista de projectos, e a entrada não impede a leitura das restantes.
15. Ler qualquer `.bin` de uma pasta de projecto devolve 1 no primeiro inteiro de 32 bits e 11 no segundo, e um ficheiro de oito bytes é aceite como ficheiro válido sem carga útil.
16. Ler um `Canvas_N.bin` devolve seis inteiros de 32 bits nos 24 primeiros bytes, com 1 e 11 nos dois primeiros, e o tamanho do mosaico é 256.
17. O comprimento do PNG declarado no cabeçalho é igual ao tamanho do ficheiro menos 24, e os bytes depois do `IEND` são zero.
18. Os oito bytes no offset 24 são a assinatura do PNG, e os blocos pela ordem `IHDR`, `sRGB`, `gAMA`, `IDAT`, `IEND` têm todos a soma de verificação certa.
19. O `IDAT` descomprime para a altura vezes um mais a largura vezes quatro, e a profundidade é 8 com tipo de cor 6.
20. A tela é lida do terceiro e do quarto campo do cabeçalho, e o terceiro é maior do que o quarto nas dez amostras.
21. Com uma tela de 710 por 599 e mosaico 256, são lidos três mosaicos por linha e três linhas, e há nove ficheiros, de `Canvas_0.bin` a `Canvas_8.bin`.
22. As dimensões do PNG do mosaico de índice `n` são o menor de 256 com a largura menos a coluna vezes 256, e o menor de 256 com a altura menos a linha vezes 256, com a coluna e a linha tiradas da divisão do índice por três.
23. O mosaico de índice 8 de uma tela de 710 por 599 tem um PNG de 198 por 87, e o de índice 2 tem um PNG de 198 por 256.
24. Um `Canvas_N.bin` cujo campo do comprimento do PNG não bata com o tamanho do ficheiro é recusado com erro explícito, e o mesmo vale para um PNG com a soma de verificação de um bloco errada.
25. Ler um ficheiro `Nodes_*_NodePRS.bin` devolve 48 bytes, e depois dos 8 do cabeçalho vêm dez `float32` na ordem posição, quaternion, escala.
26. O identificador do nome do ficheiro, lido como `uint64`, tem os 32 bits de cima iguais a `0xFFFFFFFF` e os de baixo iguais a um inteiro pequeno, e o mesmo identificador de baixo é o que aparece nos `uint32` do `MeshInstance` do mesmo nó.
27. O `NodeParent` devolve 0 nos 8 primeiros bytes para um nó raiz, e o identificador de outro ficheiro da mesma pasta quando o nó tem pai.
28. O tamanho de cada ficheiro `Nodes_*` é um valor fixo por tipo, com a excepção do `SurfaceAlignmentProvider`, cujo tamanho é 8 mais 48 vezes o número de faces.
29. Uma cena com dois nós tem o dobro dos ficheiros de nó de uma cena com um, e o conteúdo dos ficheiros do primeiro nó é igual ao que tinha antes.
30. Um nó com a cor alterada tem o mesmo `NodePRS` e um `Canvas3d` que só difere no byte do offset 104.
31. Uma rotação de 50 graus em torno do eixo Y é gravada como quaternion com componente nula em x e em z, e a posição e a escala ficam byte a byte iguais.
32. Gravar um projecto duas vezes sem mexer no conteúdo produz duas pastas de nomes distintos com conteúdo byte a byte igual, e o índice passa a ter mais uma entrada.
33. Uma pasta de checkpoint nunca muda de nome nem de conteúdo depois de criada.
34. Lê-se a miniatura de uma entrada pelo `URI`, e o ficheiro é um PNG de 294 por 165 com alfa, dentro da pasta a que o `Path` aponta.
35. Ler `SceneData.bin` devolve a largura, a altura e o tamanho do mosaico, e os três valores são iguais aos do cabeçalho do `Canvas_0.bin` da mesma pasta.
36. Ler `EngineConfigId.bin` devolve um comprimento em caracteres seguido desse número de caracteres em UTF-16, que é um identificador no formato de chave única.
37. Inserir um nó novo acrescenta os ficheiros desse nó e os seus ficheiros de recurso, e não altera nenhum byte dos ficheiros do nó que já existia.
38. Um nó escrito em cima de um projecto vazio não altera o mosaico, nem o `EngineConfigId.bin`, nem o `SceneData.bin`.

## Contradições com o conjunto de amostras

| Afirmação no `LEIA-ME.md` | Medição | EV |
| --- | --- | --- |
| Cada gravação cria uma pasta `Checkpoint (N)` | A primeira cria `Checkpoint` sem sufixo e o sufixo `(1)` nunca existiu | EV-0164 |
| A pasta de trabalho chama-se `WorkingFolder` | Chama-se `WorkingFolder (2)` em três das dez cópias medidas | EV-0169 |
| `IsPreviouslySaved` é `true` em todas | Confirmado, nas onze entradas | EV-0165 |
| `02-cubo` tem `Path` igual a `Projects\Checkpoint (2)` | Confirmado | EV-0163 |
| `WorkingFolder` é a cópia de `09-texto` | Confirmado, pelo `Name`, pelo `SourceId` e pelo conteúdo | EV-0166 |
| A tela é 512 por 512 | Nunca é 512. É 710 por 599 em três amostras e 717 por 599 em sete | EV-0174 |
| O PNG de um mosaico tem 256 por 256 | É cortado ao resto da tela: 198 por 256, 256 por 87 ou 198 por 87 na última coluna e na última linha | EV-0175 |
| O número de mosaicos muda com o conteúdo | Não mudou em nenhuma das dez amostras, apesar do conteúdo ir de projecto vazio a texto 3D | EV-0176 |
| `03-cubo-movido` foi um movimento | Foi uma rotação de 50.327811 graus em torno do eixo Y, com a posição byte a byte igual | EV-0181, EV-0189 |
| `05-cubo-cor` mudou a transformação do nó | O `NodePRS` voltou ao valor da base e só o byte 104 do `Canvas3d` mudou | EV-0189 |
| `05-cubo-cor` altera `Resources_Surfaces_8.bin` | Confirmado. É o único dos cinco ficheiros de recurso que muda, e muda de 1 316 149 para 586 301 bytes | EV-0197 |
| `05-cubo-cor` só mexe no `Resources_Surfaces_8.bin` | Confirmado, e o `Canvas3d` muda num byte e a miniatura muda | EV-0208, EV-0209 |
| `06-dois-cubos` só acrescenta ficheiros | Confirmado. Nenhum dos 24 ficheiros antigos muda um byte | EV-0210 |

## O que fica em aberto

| Lacuna | O que se tentou | O que falta |
| --- | --- | --- |
| `Version` a falso e o que `Version` versiona | ler o valor nas onze entradas | a rotina que escreve o valor |
| `IsRecovered` a verdadeiro | ler o campo nas onze entradas | um encerramento anormal do alvo, que não é permitido aqui |
| `SourceFilePath` com um caminho | ler o campo nos onze ficheiros de índice | um projecto importado de um `.paint` exterior |
| O que a pasta de trabalho tem além do checkpoint | comparar conteúdo das duas pastas | um estado não guardado, que o conjunto não tem |
| A regra de nome da pasta de trabalho | ler o `Path` nas dez cópias | ver o nome ocupado no momento da escolha |
| Se há limite de entradas | contar as entradas nas dez cópias, de 2 a 11 | um número de projectos acima de onze |
| A escrita do índice | comparar o ficheiro vivo com as cópias | ver a rotina de escrita |
| O que significa o 11 do prefixo | ler os dois primeiros inteiros nos 243 ficheiros e comparar com a carga útil, de 0 a 4 654 030 bytes | a rotina que escreve o prefixo |
| Se o prefixo muda noutra versão | só há a versão 0.21 e a aplicação 6.2405.19017.0 nas amostras | uma amostra de outra versão |
| Como é escolhida a tela | ler a largura e a altura nas dez amostras | saber de onde vêm, porque 710 muda para 717 e volta a 710 |
| Grelha com mais de dezasseis colunas | contar os mosaicos nas dez amostras | uma amostra com outra resolução |
| O que significam os seis valores do `NodeBounds` | ler como seis `float32` e como três `uint64`, comparar com o `NodePRS` e com o `SurfaceAlignmentProvider` do mesmo nó | o sentido dos dois primeiros números |
| Os dois primeiros inteiros do `MeshInstance` | comparar os dez ficheiros | o que o índice de malha designa |
| O 3 e a matriz do `AxisAlignmentProvider` | ler como dez `float32` e como um inteiro mais nove | o que o motor precisa da matriz |
| As fronteiras dos 55 bytes do `Canvas3d` | ler como pares de `uint32` em três alinhamentos | a rotina de escrita do `Canvas3d` |
| Qual dos quatro grupos de cada face é a normal | comparar as 24 trincas do cubo com o `NodeBounds` | um nó com cantos não simétricos |
| Um `PhysicsComponent` com parâmetro | procurar física nas dez amostras | um projecto com física activa |
| Nó com mais de duas faces e mais de dois nós | comparar as dez pastas | um projecto maior |
| Os dois inteiros e as secções do `Mesh` | ler como inteiros e como vírgulas, procurar a secção de índices | a rotina que escreve o `Mesh` |
| Os sete inteiros e a carga do `Surfaces` | ler como `uint32`, procurar doze assinaturas de compressão, medir divisibilidade | a rotina que escreve o `Surfaces` |
| O elemento de 4 bytes do `SurfaceNormals` | ler como `int32` e como quatro `int8` | um ficheiro com poucos elementos |
| A estrutura da carga do `Heirarchies` | testar tamanho de elemento constante | a rotina que escreve o `Heirarchies` |
| A atribuição dos índices de `Surfaces` | ler os índices dos vinte ficheiros | a rotina que atribui índices |
| A relação exacta entre n e as dimensões | comparar n com o produto das duas dimensões | a contagem que o motor grava |
| Rotinas privadas que voltem a uma versão anterior | ler os membros das duas interfaces e procurar nomes de desfazer | as funções privadas do motor |
| Uma entrada com `IsPreviouslySaved` a falso | ler o campo nos onze ficheiros de índice | o valor que o serializador põe |
| `IsRecovered` a verdadeiro e o que o motor faz | seguir a referência do literal no motor | a rotina que decide que uma sessão é recuperada |
| `SourceFilePath` com um caminho | procurar valor não vazio nos onze ficheiros de índice | um projecto importado de um `.paint` exterior |
| A origem do número `0.21` | procurar a constante de 32 e de 64 bits, o texto, o `resources.pri` e o `AppxManifest.xml` | a rotina que escreve o `Version` do registo |
| O que é o byte 104 do `Canvas3d` | listar as cinco combinações medidas e ver o que as distingue | as fronteiras de campo do `Canvas3d`, que a fase 3 trata |
| O que entra no sticker dentro do `Surfaces` | comparar os dois ficheiros byte a byte e ver que o índice de recurso não muda | o formato do ficheiro de superfície e o DDS do sticker |
| A matriz do `transform` do 3MF | dividir os doze números em matriz e translação | uma cena com rotação |
| A translação e a escala de cada nó no FBX | três versões de leitor de nós e depois leitura por padrão de bytes | um leitor que percorra a árvore até `Lcl Translation` |
| O que domina os 16 KB do FBX | contar arranjos e listar literais | um leitor que atribua blocos a categorias |

