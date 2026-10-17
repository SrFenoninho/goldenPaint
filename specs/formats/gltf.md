# glTF e GLB exportados pelo Paint 3D

Primeira spec de um formato público. Só escreve o que é específico do Paint 3D. Tudo o resto, a estrutura do container, os tipos de componente, os filtros de textura e o significado dos campos, vem da especificação pública do glTF 2.0 e de uma biblioteca, e não se repete aqui.

## Finalidade

O Paint 3D exporta em GLB, e a exportação é automática: a caixa de diálogo só oferece o nome e o tipo, sem opção de textura, de cena ou de unidades. Esta spec descreve o que sai de uma exportação, para o verificador ter o que comparar quando o código escrever o seu próprio GLB.

O que o Paint 3D decide está medido em dois ficheiros, `02-cubo.glb` e `06-dois-cubos.glb`, exportados da aplicação 6.2405.19017.0 em Windows 10. O que a especificação do glTF obriga está marcado como tal e não é opção.

## A variante binária

O contentor é o GLB da especificação, com um bloco JSON e um bloco BIN. Não há blocos extra, nem bloco de outro tipo, nem assinatura de ficheiro antes do cabeçalho.

| Elemento | Offset em `02-cubo.glb` | Valor |
| --- | --- | --- |
| assinatura | 0 | `67 6c 54 46`, que é `glTF` em ASCII |
| versão | 4 | 2, em `uint32` pouco endian |
| comprimento total | 8 | 3260, igual ao tamanho do ficheiro |
| bloco JSON, cabeçalho | 12 | comprimento 1928, tipo `4a 53 4f 4e` |
| bloco JSON, corpo | 20 | 1928 bytes de texto |
| bloco BIN, cabeçalho | 1948 | comprimento 1304, tipo `42 49 4e 00` |
| bloco BIN, corpo | 1956 | 1304 bytes |

OBSERVADO. As duas primeiras linhas de bytes do ficheiro são `67 6c 54 46 02 00 00 00 bc 0c 00 00`, e os cabeçalhos dos dois blocos são `88 07 00 00 4a 53 4f 4e` e `18 05 00 00 42 49 4e 00` (EV-0228).

OBSERVADO. O comprimento declarado no cabeçalho é igual ao tamanho real do ficheiro, e a soma dos blocos dá o comprimento todo, sem bytes a sobrar no fim (EV-0228, EV-0229).

OBSERVADO. Os dois blocos vêm sempre pela mesma ordem, JSON primeiro e BIN depois, e em `06-dois-cubos.glb` o JSON vai de 20 a 3012 com comprimento 2992 e o BIN de 3020 a 4972 com comprimento 1952 (EV-0229).

OBSERVADO. O alinhamento é o de 4 bytes da especificação, mas neste exportador nunca há padding a preencher: os dois comprimentos de bloco já são múltiplos de 4 nos dois ficheiros, pelo que o fim do JSON coincide com o início do cabeçalho do BIN (EV-0229).

OBSERVADO. Onde o padding é preciso, o JSON é preenchido com espaços `0x20` e não com zeros. Em `02-cubo.glb` o texto tem 1924 bytes e o bloco 1928, com quatro espaços no fim; em `06-dois-cubos.glb` o texto tem 2989 e o bloco 2992, com três espaços (EV-0229).

OBSERVADO. O comprimento do bloco BIN é igual a `buffers[0].byteLength`, e os `bufferViews` são contíguos, sem folga nem sobreposição. Os 4 últimos bytes do buffer não são cobertos por nenhum `bufferView` e valem zero, nos dois ficheiros (EV-0229).

INFERIDO. O escritor enche o buffer até múltiplo de 4 com zeros e escreve o tamanho já arredondado em `byteLength`, porque a cauda de 4 zeros existe e ninguém a referencia. Sustenta EV-0229.

### Ordem das chaves de topo

OBSERVADO. A ordem no ficheiro é `asset`, `accessors`, `bufferViews`, `buffers`, `images`, `materials`, `meshes`, `nodes`, `samplers`, `scenes`, `textures`, `scene`, `extensionsUsed`, a mesma nos dois ficheiros (EV-0228, EV-0229). É escolha do exportador: a especificação não impõe ordem.

OBSERVADO. As treze chaves são as do formato sem campo de eixo nem de unidade, o que já está medido em EV-0218 e se confirma aqui.

## A extensão

OBSERVADO. A única extensão declarada é `KHR_materials_pbrSpecularGlossiness`, e `extensionsUsed` tem uma só entrada (EV-0230).

OBSERVADO. Não existe `extensionsRequired` em nenhum dos dois ficheiros, portanto nenhum leitor é obrigado a conhecer a extensão (EV-0230).

OBSERVADO. A extensão não vem em `extensions` de topo, e sim dentro de cada material. O bloco tem duas chaves e só duas, `diffuseTexture` e `specularGlossinessTexture`, ambas com um `index` para a textura. Não há `diffuseFactor`, nem `specularFactor`, nem `glossinessFactor` (EV-0234).

OBSERVADO. Não há nenhuma outra extensão, nem `KHR_texture_transform`, nem `KHR_materials_transmission`, nem `KHR_materials_emissive_strength`, em nenhum dos dois ficheiros (EV-0230).

### Sobre a `KHR_texture_basisu`

OBSERVADO. A `KHR_texture_basisu` não é usada. A sequência não aparece uma única vez nos dois `.glb`, e `ktx2`, `KTX` e `basis` também não (EV-0230).

OBSERVADO. Nos 17 binários do pacote há uma única string `KHR_` de qualquer tipo, que é `KHR_materials_pbrSpecularGlossiness`, e não existe nem `basisu` nem `basis_universal` (EV-0230).

INFERIDO. A razão é que o codificador de imagens que o exportador usa é o DirectXTex, não o Basis Universal, e o DirectXTex não tem KTX2 na lista de formatos medidos. Sustenta EV-0230 e EV-0231: no binário só há `DirectXTex*.cpp`, e o PNG embebido diz `Software` igual a `DirectXTex`.

DESCONHECIDO. Se o gltfSDK embutido teria Basis Universal ligado. O que se tentou: procurar `basisu` e `basis_universal` em `FreshPaint.Model.CX.dll`, onde o gltfSDK está compilado, e não há. O que falta: os símbolos do gltfSDK, que só aparecem depois de carregar a imagem no Ghidra, para ver se há código de KTX2 sem string.

### O FBX e o 3MF não são glTF

OBSERVADO. A caixa de exportação só oferece `.glb`, `.3mf` e `.fbx`, e nas amostras não há nenhum glTF escrito a partir de FBX, o que deixa a comparação pedida sem objeto (EV-0237).

OBSERVADO. O 3MF e o FBX não usam a extensão nem as texturas do glTF. O `displaycolor` do `.3mf` é `#4048CCFF` e o FBX não tem `Video`, `Texture`, `UV`, `LayerElementUV`, `Media` nem `Content:` (EV-0237).

## As texturas embebidas

OBSERVADO. Há quatro imagens em cada ficheiro, e em ambos os `.glb` são as mesmas quatro cores. As imagens não têm `uri`, têm `bufferView` e `mimeType` a `image/png`, e nada mais (EV-0231, EV-0236).

| `image` | textura que serve | `bufferView` em `02-cubo.glb` | bytes | cor |
| --- | --- | --- | --- | --- |
| 0 | `diffuseTexture` | 3 | 163 | `64 72 204 255`, que é `#4048CC` opaco |
| 1 | `specularGlossinessTexture` | 4 | 163 | `56 56 56 102`, que é `#383838` com alfa 102 |
| 2 | `baseColorTexture` | 5 | 163 | igual à da imagem 0, byte a byte |
| 3 | `metallicRoughnessTexture` | 6 | 163 | `0 153 0 255` |

OBSERVADO. Os quatro PNG têm 163 bytes, assinatura `89 50 4e 47 0d 0a 1a 0a`, sete blocos com CRC válido e 155 bytes de blocos. `IHDR` diz 8 por 8, profundidade 8, tipo de cor 6, compressão 0, filtro 0 e entrelaçamento 0. `sRGB` vale 0, `gAMA` vale 45455, `pHYs` vale 2834 por 2834 com unidade 1, e o `tEXt` é `Software` igual a `DirectXTex`. O `IDAT` começa por `53 63`, deflate de nível rápido (EV-0231).

OBSERVADO. Cada imagem tem uma só cor nos seus 64 pixéis, e a imagem 0 e a imagem 2 são o mesmo ficheiro, com o mesmo sha256 (EV-0232).

OBSERVADO. Nenhuma primitiva traz coordenadas de textura. Em `02-cubo.glb` o único bloco `attributes` é `{"POSITION": 1, "NORMAL": 2}`, e em `06-dois-cubos.glb` são `{"POSITION": 2, "NORMAL": 4}` e `{"POSITION": 3, "NORMAL": 5}`. Não há `TEXCOORD_0` em nenhum dos dois ficheiros (EV-0232).

INFERIDO. Como não há coordenadas de textura, a cor que um leitor mostra no glTF vem da textura amostrada com coordenadas ausentes, e não de um fator. Sustenta EV-0232 e EV-0234: o bloco `pbrMetallicRoughness` não tem `baseColorFactor` nem `metallicFactor` nem `roughnessFactor`.

INFERIDO. A textura metálica e rugosa de cor `0 153 0 255` diz, pela convenção de canais do glTF, rugosidade 153/255 = 0.6 e metálico 0. Sustenta EV-0232; a atribuição dos canais vem da especificação pública e não é escolha do Paint 3D.

DESCONHECIDO. Porque é que a textura é de 8 por 8 se o sticker é de 512 por 512. O que se tentou: comparar as dimensões, e 512 a dividir por 8 dá 64, que são seis níveis de uma cadeia de mipmaps; ver que a cor de cada imagem é única, o que não distingue um resize de um tamanho fixo; ver que o PNG não guarda a dimensão de origem, porque `pHYs` e `sRGB` são iguais nas quatro imagens; e ver que o binário tem `DirectXTexResize.cpp` e `DirectXTexMipmaps.cpp`, sem argumento observável que diga qual é chamada. O que falta: a exportação da amostra `07-sticker`, para se ver se uma textura com detalhe continua a 8 por 8, e o mesmo sticker com e sem mipmaps, para distinguir um resize fixo do último nível da cadeia. Está desenvolvido em EV-0232.

## Os nomes

OBSERVADO. Todos os nomes que o Paint 3D escreve são identificadores numéricos com um prefixo, e nenhum é genérico de biblioteca.

| Tipo | `02-cubo.glb` | `06-dois-cubos.glb` |
| --- | --- | --- |
| nós | `root`, e o nó com malha sem nome | `root`, e os dois nós com malha sem nome |
| malhas | `mesh_id27` | `mesh_id27` e `mesh_id53` |
| materiais | `67` | `69` e `71` |
| texturas | `texture169`, `texture170`, `67_bc`, `67_mr` | `texture176`, `texture177`, `69_bc`, `69_mr` |
| imagens | sem nome | sem nome |
| samplers | sem nome | sem nome |
| cenas | sem nome | sem nome |

OBSERVADO. A cadeia `Cube` não aparece nenhuma vez em nenhum dos dois ficheiros, e o mesmo vale para `Cylinder`, `Plane`, `Scene` e `Sampler`. `Mesh` com maiúscula também não aparece, e as ocorrências de `mesh` estão todas dentro de `mesh_id` (EV-0233). Isto confirma o que EV-0224 mediu para o FBX e para o 3MF.

INFERIDO. Os nomes saem do identificador interno do objecto: `mesh_id27` é o `mesh_id` seguido do inteiro, `texture169` é `texture` seguido do inteiro, `67_bc` é o identificador do material com o sufixo da base de cor, e `67_mr` o mesmo com o sufixo metálico e rugoso. Sustenta EV-0233 e EV-0234, e EV-0220 já mediu que o inteiro 27 e o 53 são os de baixo dos identificadores do projecto.

OBSERVADO. O único nome que não é um identificador é `root`, no nó que é pai de todos os outros, e a cena aponta para ele (EV-0233).

## Os materiais

OBSERVADO. `02-cubo.glb` tem um material e `06-dois-cubos.glb` tem dois. Todos têm as mesmas cinco chaves de topo, pela mesma ordem, e o mesmo conteúdo (EV-0234).

| Chave | Valor |
| --- | --- |
| `pbrMetallicRoughness` | só `baseColorTexture` e `metallicRoughnessTexture`, ambos com `index` |
| `name` | o identificador do material, `67`, `69` ou `71` |
| `doubleSided` | verdadeiro nos três |
| `extensions` | `KHR_materials_pbrSpecularGlossiness` com `diffuseTexture` e `specularGlossinessTexture` |
| `extras` | `{"MSFT_sRGBFactors": false}` |

OBSERVADO. Não há cor de base, nem fator metálico, nem fator de rugosidade, nem fator difuso, nem fator especular, nem fator de brilho, em nenhum dos três materiais (EV-0234).

OBSERVADO. Um cubo novo do Paint 3D sai com a cor de base `#4048CC`, que é a cor da textura `baseColorTexture` e do `diffuseTexture`. É a única cor de superfície das quatro texturas, e o `displaycolor` do 3MF é o mesmo valor em `#4048CCFF` (EV-0232, EV-0237).

OBSERVADO. Entre o material do `02-cubo` e o do `06-dois-cubos` não há diferença de estrutura, e o do `06` que é `69` e `71` repetem o bloco do `67` com outro nome. A diferença é que no `06-dois-cubos.glb` os dois materiais apontam para as mesmas texturas 2 e 3, e o segundo cubo não tem texturas próprias (EV-0234).

OBSERVADO. O sampler é um só para as quatro texturas, e só tem `minFilter` a 9985, que é `0x2701`, o filtro linear com mipmaps. Não há `magFilter`, nem `wrapS`, nem `wrapT`, nem `addressMode` (EV-0236).

## Os limites

OBSERVADO. O que se mede com as duas amostras:

| Medida | `02-cubo.glb` | `06-dois-cubos.glb` |
| --- | --- | --- |
| nós | 2 | 3 |
| malhas | 1 | 2 |
| acessores | 3 | 6 |
| `bufferViews` | 7 | 10 |
| materiais | 1 | 2 |
| texturas | 4 | 4 |
| imagens | 4 | 4 |
| samplers | 1 | 1 |
| cenas | 1 | 1 |
| `buffers[0].byteLength` | 1304 | 1952 |
| tamanho do ficheiro | 3260 | 4972 |

OBSERVADO. O maior ficheiro dos seis exports é o `06-dois-cubos.glb`, com 4972 bytes, e o maior buffer é o mesmo ficheiro, com 1952 bytes (EV-0235).

OBSERVADO. Entre o `02` e o `06` cresce um nó, uma malha, um material, três acessores e três `bufferViews` por cada cubo acrescentado, e as quatro texturas não crescem, porque o segundo cubo reusa as do primeiro (EV-0235, EV-0234).

DESCONHECIDO. O que o `.glb` faz quando a cena é grande. O que se tentou: contar tudo o que há nos dois ficheiros e comparar com o maior dos seis, e não há amostra maior. O que falta: exportar as amostras `08-doodle`, `09-texto` e `07-sticker`, e uma cena de Many objetos, para se ver se o exportador divide o BIN, se escreve ficheiros externos, se recusa a exportação, ou se Warning, e a partir de que contagem.

## O que o Paint 3D decide

OBSERVADO. O `asset.version` a `2.0` e a assinatura `glTF` com versão 2 são da especificação, e o comprimento total igual ao tamanho do ficheiro e o alinhamento de 4 bytes também (EV-0228, EV-0229).

Escolha do exportador, com a medição que a sustenta:

| Escolha | Medido |
| --- | --- |
| `generator` com o nome e a versão da biblioteca | `Microsoft GLTF Exporter 2.4.2.20` (EV-0239) |
| ordem das treze chaves de topo | `asset` em primeiro, `extensionsUsed` em último (EV-0228) |
| JSON enchido com espaços e não com zeros | quatro e três espaços (EV-0229) |
| `bytes` a zero no fim do buffer, dentro do `byteLength` | 4 bytes em cada ficheiro (EV-0229) |
| uma única extensão, e só dentro do material | `KHR_materials_pbrSpecularGlossiness` (EV-0230, EV-0234) |
| quatro texturas por material, sem factors | ver a secção dos materiais (EV-0234) |
| `extras` com `MSFT_sRGBFactors` a falso | nos três materiais (EV-0234) |
| PNG de 8 por 8 escrito pelo DirectXTex, com `sRGB`, `gAMA`, `pHYs` e `Software` | ver a secção das texturas (EV-0231) |
| identificadores numéricos nos nomes, e `root` como pai | ver a secção dos nomes (EV-0233) |
| `doubleSided` a verdadeiro | nos três materiais (EV-0234) |
| `minFilter` e nada mais no sampler | `0x2701` (EV-0236) |

OBSERVADO. O `generator` sai de literais do próprio `FreshPaint.Model.CX.dll`, que é o binário que exporta: há lá o literal `Microsoft GLTF Exporter` e o literal `2.4.2.20`, e o binário também tem os nomes de ficheiro de origem do gltfSDK e do DirectXTex (EV-0239).

INFERIDO. O exportador é o gltfSDK compilado dentro de `FreshPaint.Model.CX.dll`, e não uma biblioteca exterior: as escolhas acima são coerentes com um gltfSDK ligado estaticamente. Sustenta EV-0239 e EV-0230. Esta leitura é média, porque vem de literais e de nomes de ficheiro de origem e não de símbolos.

## Critérios de aceitação

1. Um GLB escrito pelo código Linux com os mesmos dados que a amostra `02-cubo.glb` tem a mesma sequência de bytes: assinatura, versão 2, comprimento igual ao tamanho do ficheiro, bloco JSON com comprimento múltiplo de 4 e texto terminado em `}` seguido de espaços, e bloco BIN com o mesmo comprimento de `buffers[0].byteLength` e com os `bufferViews` contíguos a partir do byte zero (EV-0228, EV-0229).
2. O JSON escrito tem as treze chaves de topo e pela mesma ordem, e nenhuma chave de eixo, de unidade ou de transformação (EV-0228, EV-0233).
3. `extensionsUsed` tem uma só entrada, `KHR_materials_pbrSpecularGlossiness`, não há `extensionsRequired`, e cada material traz a extensão com `diffuseTexture` e `specularGlossinessTexture` e nada mais (EV-0230, EV-0234).
4. Nenhum material escrito tem `baseColorFactor`, `metallicFactor`, `roughnessFactor`, `diffuseFactor`, `specularFactor` nem `glossinessFactor` (EV-0234).
5. As quatro imagens escritas são PNG de 8 por 8, tipo de cor 6, com uma só cor cada, e as cores de base e difusa são `64 72 204 255`, a especular é `56 56 56 102` e a metálica e rugosa é `0 153 0 255`. Nenhuma imagem tem `uri` (EV-0231, EV-0232, EV-0236).
6. Nenhuma primitiva escrita tem `TEXCOORD_0` (EV-0232).
7. Os nomes escritos seguem o padrão medido: `mesh_id` mais o inteiro do identificador nas malhas, `texture` mais o inteiro nas texturas, o identificador do material mais `_bc` e `_mr` nos sufixos, o inteiro sozinho no nome do material, e `root` no nó pai. Nenhum nome escrito contém `Cube` (EV-0233).
8. O material de um cubo novo sai com `doubleSided` a verdadeiro e `extras` a `{"MSFT_sRGBFactors": false}`, e com a cor de base `#4048CC` (EV-0232, EV-0234, EV-0237).
9. Os acessores de posição saem com `min` e `max`, os de normais saem sem eles, e os índices saem em `UNSIGNED_SHORT` (EV-0238).
10. O sampler escrito tem só `minFilter` a 9985 (EV-0236).
11. Um leitor de referência que valida os ficheiros produzidos não acusa erro, e um leitor que conheça a extensão mostra a cor `#4048CC` no cubo. Depende da validação externa Khronos, que ainda não foi corrida.

## Validação externa

ADIADO. O Khronos glTF-Validator não está instalado neste ambiente, e nenhum dos dois `.glb` foi validado por ele. O que se fez foi confirmar à mão a assinatura, os dois blocos, os comprimentos, os `bufferViews`, o CRC de cada bloco PNG e a descodificação dos pixéis, o que dá o mesmo que o validador para estes ficheiros, menos a validação do esquema. O que falta: correr o validador nas amostras e na saída do código, e registar a versão usada.