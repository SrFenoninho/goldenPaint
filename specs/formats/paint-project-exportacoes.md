# Projectos do Paint 3D, exportações de modelo 3D

> Isto não é estrutura de projecto nem recurso. É a medição do que o Paint 3D escreve quando exporta, e serve de referência às specs dos formatos públicos, que são da fase 2 ponto 4d e ainda não foram escritas.

Divide-se de `paint-project.md`, que foi spec única até 2026-10-17. As três partes são `paint-project-estrutura.md`, `paint-project-recursos.md` e `paint-project-exportacoes.md`. As EVs são as mesmas e não mudaram de número, e a numeração dos critérios recomeça em cada parte.

## Finalidade

O Paint 3D exporta em três formatos e a caixa de exportação não oferece opções: só o nome e o tipo. O que sai é medido aqui em seis ficheiros, das amostras `02-cubo` e `06-dois-cubos`.

O que interessa ao verificador é o que é típico do Paint 3D e não o que a especificação pública de cada formato diz, porque é o primeiro que a implementação tem de reproduzir.

## As exportações de modelo 3D

O Paint 3D exporta modelos 3D em três formatos, e o conjunto de amostras traz seis
ficheiros de referência: `02-cubo.glb`, `02-cubo.3mf` e `02-cubo.fbx`, e os mesmos
três de `06-dois-cubos`. Esta secção mede o que está nos ficheiros, para o
verificador saber o que testar quando chegar a fase dos formatos públicos.

A caixa de exportação só ofrece nome e tipo, e as conversões são automáticas. Não
há opção de textura, nem de cena, nem de unidades, e nenhum dos seis ficheiros tem
campo de opção.

### O que há em cada ficheiro

| Ficheiro | Bytes | Contentor |
| --- | --- | --- |
| `02-cubo.glb` | 3260 | glTF binário, versão 2, um bloco JSON e um bloco `BIN` |
| `06-dois-cubos.glb` | 4972 | o mesmo |
| `02-cubo.3mf` | 1282 | ZIP deflate com três entradas |
| `06-dois-cubos.3mf` | 1386 | o mesmo |
| `02-cubo.fbx` | 16128 | FBX binário, versão 7400 |
| `06-dois-cubos.fbx` | 20432 | o mesmo |

OBSERVADO. Os dois `.fbx` são da variante binária,pelos 21 primeiros bytes
`Kaydara FBX Binary  `. Não há nenhum `.fbx` em ASCII (EV-0217).

### O eixo para cima

OBSERVADO. O ficheiro glTF **não declara eixo para cima**. As suas treze chaves de
topo são `accessors`, `asset`, `bufferViews`, `buffers`, `extensionsUsed`, `images`,
`materials`, `meshes`, `nodes`, `samplers`, `scene`, `scenes` e `textures`, e nenhuma
delas é um eixo ou uma orientação (EV-0218).

OBSERVADO. O FBX declara os eixos, e `UpAxis` vale **1**, não 2, nos dois ficheiros.
`UpAxisSign` vale 1, `FrontAxis` vale 2, `FrontAxisSign` vale 1, `CoordAxis` vale 0,
`CoordAxisSign` vale 1, `OriginalUpAxis` vale -1 e `OriginalUpAxisSign` vale 1
(EV-0223).

INFERIDO. O FBX sai com o eixo Y para cima, e não com o Z como é o costume do
formato. Sustenta EV-0223: `UpAxis` vale 1.

OBSERVADO. O 3MF também não declara eixo para cima. O elemento `model` tem `unit`,
`xml:lang` e dois espaços de nomes, e mais nada sobre orientação (EV-0221).

OBSERVADO. Nos três formatos a coordenada Y é a que tem o valor 190.3516 e a
coordenada X é a que tem o valor 238.6832, o que é a mesma repartição de eixos nos
três, e nos três o valor de Y é o menor (EV-0219, EV-0222, EV-0224).

OBSERVADO. O 3MF troca o Y e o Z na translação. A translação do glTF é 0.0146309,
0.0288197 e 0.2000137, e a do 3MF é 0.0146309, -0.200014 e 0.0288197, que é a
translação do glTF com o Y e o Z trocados e o Z com o sinal trocado (EV-0222).

ADIADO. Como se lê a matriz de nove números do `transform` do 3MF. O que se tentou:
dividir os doze números em nove de matriz e três de translação, o que dá uma
matriz cuja terceira linha é nula e portanto singular, e a leitura alternativa, em
que a translação vem primeiro, que também não fecha. O que falta: uma cena com
rotação, para se ver qual dos doze números é a rotação.

### As unidades

OBSERVADO. O 3MF declara `unit="millimeter"`, e é a única declaração de unidade
nos seis ficheiros (EV-0221).

OBSERVADO. O glTF não declara unidade. Não há chave de unidade nem de metro nem de
centímetro no JSON (EV-0218).

OBSERVADO. O FBX declara `UnitScaleFactor` a 1.0 e `OriginalUnitScaleFactor` a 1.0, e
`AxisLen` a 10.0 (EV-0223).

OBSERVADO. Os três formatos levam as mesmas coordenadas de vértice, em unidades do
motor e sem aplicar escala: 238.68316650390625 em X e 190.3516082763672 em Y e em Z
(EV-0225).

OBSERVADO. O factor de milésimo aparece no glTF, na propriedade `scale` do nó, e no
3MF, na matriz do atributo `transform` do `item` (EV-0219, EV-0222).

INFERIDO. A conversão para o mundo real é de milésimo de unidade de motor para
unidade de mundo, e o valor no mundo é 0.2387 na coordenada maior, o que em metros
dá 23.9 centímetros. Sustenta EV-0225 e EV-0219.

OBSERVADO. O 3MF declara milímetro e leva o mesmo factor 0.001 do glTF. Lida à
letra, a declaração dá um cubo com 0.2387 milímetros na aresta maior (EV-0221,
EV-0225).

DESCONHECIDO. A face ao mundo real que o Paint 3D assume. O que se tentou: comparar
a dimensão exportada com o facto de a aplicação não ter campos numéricos em
milímetros, o que o `LEIA-ME.md` regista. O que falta: uma exportação com um
objecto de dimensão física conhecida, para servir de referência.

### A escala

| Formato | Onde está a escala | Valor medido |
| --- | --- | --- |
| glTF | `scale` do nó da malha | 0.0010000000474974513 nos três eixos |
| 3MF | matriz do `transform` do `item` | 0.001 em duas posições e -0.001 numa |
| FBX | `UnitScaleFactor` | 1.0 |

OBSERVADO. A translação do glTF é o valor de posição do `NodePRS` multiplicado por
0.001, e nenhum nó tem rotação nem quaternion (EV-0219).

OBSERVADO. As dimensões do cubo batem entre os três formatos depois de converter,
porque as coordenadas dos vértices são as mesmas e o factor é o mesmo em dois deles
(EV-0225).

DESCONHECIDO. Onde está a escala no FBX. O único valor de unidade medido é
`UnitScaleFactor`, que é 1.0, e a transformação de cada nó não foi lida, como está
em EV-0224.

### Os nomes de nós

| Formato | Nomes medidos |
| --- | --- |
| glTF | malhas `mesh_id27` e `mesh_id53`, um nó `root`, e os nós de malha sem nome |
| 3MF | `object` com `id="2"` e `id="3"`, e `basematerials id="1"` |
| FBX | malhas `mesh_id27` e `mesh_id53`, e a cadeia `root` |

OBSERVADO. O identificador do nó sai exportado, e sai só a parte de baixo, com o
formato `mesh_id` seguido do inteiro. É 27 e 53, que são os inteiros de baixo dos
identificadores 18446744069414584347 e 18446744069414584373 de EV-0179 (EV-0220,
EV-0224).

OBSERVADO. O nome não é genérico: `Cube` não aparece em nenhum dos seis ficheiros
(EV-0224).

OBSERVADO. No glTF o nó que tem malha não tem nome, e o único nó com nome é `root`,
que é o pai (EV-0220).

OBSERVADO. No 3MF não há nome nenhum, só identificadores numéricos: `object` com
`id="2"` e `id="3"`, e `item` com `objectid` (EV-0221).

### Os materiais

OBSERVADO. O glTF de um cubo tem um material, com nome `67`, e o de dois cubos tem
dois, com nomes `69` e `71`. Cada um tem `doubleSided` a verdadeiro, `extras` com
`MSFT_sRGBFactors` a falso, `pbrMetallicRoughness` com `baseColorTexture` e
`metallicRoughnessTexture`, e a extensão `KHR_materials_pbrSpecularGlossiness` com
`diffuseTexture` e `specularGlossinessTexture` (EV-0220).

OBSERVADO. O glTF não leva cor de base nem factor metálico nem factor de rugosidade:
os quatro materiais só apontam para texturas. As quatro texturas são de 8 por 8 com
profundidade 8, tipo de cor 6 e 163 bytes cada, e duas delas são repetidas duas
vezes (EV-0220).

OBSERVADO. O 3MF tem um único `<base name="Material" displaycolor="#4048CCFF" />`, que
é uma cor base fixa, e não há `basetextures`, nem `basematerials` com textura, nem
`colorgroup` (EV-0221).

OBSERVADO. O FBX tem `ShadingModel` igual a `Phong`, `DiffuseColor` com 0.8 nos três
canais, `TransparencyFactor` a 0.0 e `EmissiveColor` a zero (EV-0224).

OBSERVADO. Nenhum dos seis ficheiros tem imagem dentro. O glTF tem quatro PNG de 8
por 8, o 3MF não tem textura nenhuma, e o FBX não tem nó `Video` nem `Texture`
(EV-0220, EV-0221, EV-0224).

OBSERVADO. A amostra `05-cubo-cor` não tem exportação, pelo que não há o que medir
nem do sticker nem da cor nestas exportações (EV-0226).

### As extensões e o que cada formato escreve

OBSERVADO. O glTF declara uma só extensão, `KHR_materials_pbrSpecularGlossiness`, e é
a única entrada de `extensionsUsed`. Não há `KHR_materials_unlit`, nem
`KHR_texture_basisu`, nem `EXT_meshopt_compression`, nem outra (EV-0218).

OBSERVADO. O `sampler` do glTF tem um só campo, `minFilter` com o valor 9985, e não
declara `magFilter`, nem `wrapS`, nem `wrapT` (EV-0218).

OBSERVADO. O glTF declara o produtor em `asset.generator`, que é
`Microsoft GLTF Exporter 2.4.2.20` (EV-0218).

OBSERVADO. O 3MF escreve cores e relações: um `basematerials` com um `base`, e um
`_rels/.rels` com uma relação para `/3D/3dmodel.model`. Não escreve texturas, e o
`[Content_Types].xml` declara a extensão `texture` sem haver nenhum ficheiro com essa
extensão (EV-0221).

OBSERVADO. O FBX não tem JSON nem texto. É binário, e os arranjos de `Vertices` e de
`PolygonVertexIndex` têm codificação zero, ou seja, não estão comprimidos (EV-0217,
EV-0224).

OBSERVADO. O FBX escreve metadados de criação: `Creator` é
`FBX SDK/FBX Plugins version 2020.3.2 build=de68e4aab`, `Title` é
`Exported .fbx from Lift`, `Keywords` é `Microsoft Community Paint`, `Revision` é
`rev. 1.00` e `Subject` é `fbx` (EV-0224).

### O tamanho e o que domina

OBSERVADO. O `glb` de um cubo tem 3260 bytes, dos quais 1928 são o bloco JSON e 1304
são o bloco `BIN`. Dentro do bloco `BIN`, 72 bytes são os índices, 288 as posições,
288 as normais e 652 as quatro imagens de 163 bytes (EV-0227).

OBSERVADO. O `3mf` de um cubo tem 1282 bytes, dos quais 523 são o `3dmodel.model`,
237 o `[Content_Types].xml` e 180 o `.rels` (EV-0227).

OBSERVADO. O `fbx` de um cubo tem 16 128 bytes, e é o maior dos três para o mesmo
conteúdo, apesar de ter menos bytes de vértices e de índices do que os outros dois
(EV-0227).

OBSERVADO. Com dois cubos, os três crescem: o `glb` de 3260 para 4972, o `3mf` de 1282
para 1386 e o `fbx` de 16 128 para 20 432 (EV-0227).

DESCONHECIDO. O que domina os 16 128 bytes do FBX. O que se tentou: contar os
arranjos de vértices e de índices, que somam 720 bytes, e listar os literais do
ficheiro, e ver que não há `Video`, nem `Texture`, nem arranjo comprimido. O que
falta: um leitor de nós que atribua cada bloco ao seu tipo de objecto, para somar os
blocos por categoria.

## Critérios de aceitação

1. Ler um `.glb` deste Paint 3D devolve `asset.generator` igual a `Microsoft GLTF Exporter 2.4.2.20` e um `extensionsUsed` com um só elemento, `KHR_materials_pbrSpecularGlossiness`.
2. O `.glb` não declara eixo para cima nem unidade, e o `.3mf` também não; o `.fbx` declara `UpAxis` a 1 e `UnitScaleFactor` a 1.0.
3. O `.3mf` declara `unit="millimeter"` e escreve um `_rels/.rels` com uma relação para `/3D/3dmodel.model`.
4. As coordenadas de vértice dos três formatos são as mesmas, 238.68316650390625 em X e 190.3516082763672 em Y e em Z, e o factor 0.001 aparece na `scale` do nó do glTF e na matriz do `transform` do 3MF.
5. O identificador do nó sai exportado pela forma `mesh_id` seguida do inteiro de baixo, e a cadeia `Cube` não aparece em nenhum dos seis ficheiros.
6. O `.glb` não tem cor de base, nem factor metálico, nem factor de rugosidade no material, e o `.3mf` tem uma cor base fixa `#4048CCFF`.
7. O `.fbx` não tem nó `Video` nem `Texture`, e os seus arranjos de vértices e de índices têm codificação zero.
8. Um `.fbx` exportado pelo Paint 3D é lido como variante binária e tem a versão 7400 nos primeiros 27 bytes.

## Contradições com o conjunto de amostras

## O que fica em aberto

| Lacuna | O que se tentou | O que falta |
| --- | --- | --- |
| A matriz do `transform` do 3MF | dividir os doze números em matriz e translação | uma cena com rotação |
| A translação e a escala de cada nó no FBX | três versões de leitor de nós e depois leitura por padrão de bytes | um leitor que percorra a árvore até `Lcl Translation` |
| O que domina os 16 KB do FBX | contar arranjos e listar literais | um leitor que atribua blocos a categorias |
| A face ao mundo real que o Paint 3D assume | comparar a dimensão exportada com a ausência de campos numéricos | um objecto de dimensão física conhecida |
| O que exporta a cor e o sticker | procurar exportação da `05-cubo-cor` | uma exportação da amostra `05-cubo-cor` |

