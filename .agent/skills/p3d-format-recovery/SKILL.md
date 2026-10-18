---
name: p3d-format-recovery
description: Recupera e especifica os formatos de ficheiro do Paint 3D (DDS dos stickers, glTF/GLB, OBJ, STL, PLY, 3MF, FBX, BXF e o formato de projeto) e escreve specs com layouts, exemplos e testes de ida e volta. Usar na fase 2.
compatibility: opencode
---

arquivada, só para o 3D; ver specs/arquivo/

# Recuperação de formatos

## Princípio

Os formatos públicos (glTF, GLB, OBJ, MTL, STL, PLY, 3MF, FBX, DDS) implementam-se a partir das suas especificações públicas e de bibliotecas existentes. A engenharia reversa só serve para o que é específico do Paint 3D: convenções de eixos e unidades, extensões usadas, mapeamento de materiais, nomes de nós, limites, e os formatos sem especificação pública.

## Ordem de trabalho

1. DDS dos stickers: já verificado. São DDS com `DXT5`, 512 por 512, sem mipmaps. Escreve `specs/formats/dds-sticker.md` com o cabeçalho de 128 bytes lido de um sticker real e confirma o que a aplicação exige ao carregar (campos validados, tamanho esperado).
2. glTF e GLB: procura no transcoder as extensões `KHR_*` escritas, a escala, o eixo para cima, o tratamento de texturas embebidas e de materiais PBR. Os esquemas JSON embebidos em `FreshPaint.Model.CX.dll` indicam a versão do esquema validada.
3. OBJ com MTL, STL e PLY: variante binária ou ASCII escrita, unidades, orientação, normais e cores por vértice.
4. 3MF: espaços de nomes e extensões usadas, relação com o formato de projeto.
5. FBX: o que se lê e o que se escreve. Pondera biblioteca existente antes de especificar qualquer coisa.
6. `BXF`: formato desconhecido. Descobre onde é lido e escrito e se faz parte do projeto, da cache ou de um intercâmbio. Se não houver resposta, fica `DESCONHECIDO` com a lista do que se tentou.
7. Formato de projeto nativo: procura `SaveChoice`, `FileData`, `ExportOptions` e `PaintStudio::Persistence`. Responde a três perguntas: qual a extensão, qual o contentor (`Cabinet.dll` e `XmlLite` são importados), e que dados do estado da aplicação ficam guardados.

## Formato de cada spec

`specs/formats/<nome>.md` com: finalidade, quando é lido e escrito, tabela de campos (offset, tamanho, tipo, significado, `EV`), invariantes, comportamento perante entrada inválida, exemplos em hexadecimal retirados de ficheiros do pacote, e critérios de aceitação.

## Critérios de aceitação mínimos

- Ler, escrever e ler de novo devolve geometria e materiais equivalentes dentro de uma tolerância indicada na spec.
- Ficheiros inválidos devolvem erro explícito, sem falha do processo.
- Cada campo da tabela tem pelo menos um teste.

## Validação externa

Se estiverem instalados, usa o Khronos glTF-Validator para glTF e GLB e o lib3mf para 3MF. Regista a versão usada.
