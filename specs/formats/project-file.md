# O ficheiro `.paint` do Paint 3D

Primeira das três perguntas da fase 2. Esta spec cobre apenas o ficheheiro
`.paint`: onde é gravado e lido, que extensão tem, e como se liga a `SaveChoice`,
`FileData` e `FileOperationsHelper`. O conteúdo do ficheiro e a cadeia de
`IStateSerializable` ficam para as duas perguntas seguintes.

## Duas coisas que se confundem

**Um projecto do Paint 3D não é um ficheiro `.paint`.** O que o motor grava
quando o utilizador escolhe Guardar é uma pasta de ficheiros `.bin` com um
índice `Projects.json` ao lado. Isso está medido em
`specs/formats/paint-project-estrutura.md`.

**O ficheiro `.paint` é outra coisa.** É um contentor que o motor também sabe
escrever, por `SaveProjectAsPaintFile`, e que o utilizador escolhe por
`2D/3D - Paint (*.paint)`. O layout desse contentor é `DESCONHECIDO`, porque não
existe nenhum `.paint` no pacote nem no conjunto de amostras, e o alvo não pode
ser executado para produzir um.

Esta spec é sobre o ficheiro. Onde aparece a palavra "projecto" a seguir, quer
dizer o ficheiro `.paint`, e não a pasta. Onde aparece "projecto importado de um
`.paint`", são as duas coisas em conjunto.

Por decisão do utilizador, em 2026-10-18, escrever projectos compatíveis com o
Paint 3D saiu de âmbito por YAGNI, e ler o ficheiro `.paint` também não entrou
na fase 3b, que é só leitura da pasta. Esta spec fica escrita e medida, sem
implementação prevista.

## Finalidade

O ficheiro `.paint` é um dos contentores que o Paint 3D sabe gravar, e o que lê
quando o utilizador abre um ficheiro com essa extensão. Distingue-se dos
ficheiros de exportação, que escrevem em formatos públicos e não preservam o
estado da aplicação, e também da pasta de projecto, que é o que o Guardar
produz por omissão.

## Extensão

OBSERVADO. A extensão é `.paint` (EV-0128). O literal `.paint` existe uma vez
no motor, e a 16 bytes dele existe o literal `2D/3D - Paint (*.paint)`.

OBSERVADO. Esse literal pertence a um bloco contíguo de dez literais com a forma
`Etiqueta (*.extensao)`, que são as etiquetas de formato que o motor mostra ao
utilizador (EV-0129). O bloco completo é:

| Etiqueta | Extensão |
| --- | --- |
| `3D - GLB (*.glb)` | `.glb` |
| `3D - FBX (*.fbx)` | `.fbx` |
| `3D - 3MF (*.3mf)` | `.3mf` |
| `3D - STL (*.stl)` | `.stl` |
| `2D - PNG (*.png)` | `.png` |
| `2D - Bitmap (*.bmp)` | `.bmp` |
| `2D - GIF (*.gif)` | `.gif` |
| `MP4 (*.mp4)` | `.mp4` |
| `GIF (*.gif)` | `.gif` |
| `2D/3D - Paint (*.paint)` | `.paint` |

INFERIDO. A lista vem da tabela de escolhas de gravação que o motor puebla, não
de um enumerado de extensões de ficheiro de projeto. Sustenta EV-0128 e EV-0138:
`SaveChoice` tem quatro propriedades, das quais `DisplayFriendlyName` e `Extensions`
são as que produzem estas etiquetas e estas listas. A atribuição literal a tabela
não foi provada por análise nativa; ver EV-0139, que regista que o literal da
etiqueta tem uma única referência de código, numa função que o provider não nomeia.

OBSERVADO. As extensões literais e as chaves de configuração que as controlam
estão no mesmo bloco do motor, com cada extensão imediatamente antes da sua chave
(EV-0130). Sete chaves `APP.FILEOPERATIONS.FORMAT.*` existem, para STL, PLY, OBJ,
GLTF de importação, FBX de importação, GLTF de exportação e FBX de exportação
(EV-0131). Nenhuma delas é do formato de projeto.

OBSERVADO. O motor não contém o literal `.p3d` (EV-0132). Isto refuta a hipótese
de que a extensão do ficheiro de projeto fosse `.p3d`.

DESCONHECIDO. A lista de extensões do bloco de EV-0130 não é completa. A entrada
do ledger regista três lacunas de bytes nesse bloco, com literais que o padrão
usado na leitura não enumera. O que se tentou: leitura de literais por padrão
regular com fronteira negativa sobre dezoito extensões conhecidas. O que falta:
paginar o bloco byte a byte e transcrever todos os literais, para saber se há
extensões de projeto e de exportação que ficaram de fora, e em que ordem.

## O contentor

DESCONHECIDO. Nenhuma leitura feita nesta pergunta prova que tipo de contentor é
o ficheiro `.paint`.

O que se provou, e o que não se prova a partir disso:

OBSERVADO. O motor tem a maquinaria de contentor OPC: o literal
`[Content_Types].xml` e um bloco de dezoito literais de diagnóstico de pacote,
URI e relação (EV-0133).

OBSERVADO. Três desses literais nomeiam o 3MF de forma explícita, e nenhum nomeia
o ficheiro de projeto: `3MF Loading - OPC could not be loaded`,
`No model stream in OPC Container` e `No 3MF Object in OPC Container` (EV-0134).

INFERIDO. A maquinaria OPC deste binário é a do formato 3MF. Sustenta EV-0133 e
EV-0134. Não é prova de que o ficheiro de projeto seja um pacote, e a `AppxManifest.xml`
e o `resources.pri` do pacote da aplicação não têm nada a ver com isto.

OBSERVADO. `Cabinet.dll` e `XmlLite.dll` existem no motor como literais de nome de
DLL (EV-0135). A sua relação com o ficheiro de projeto não foi estabelecida.

O que se tentou: procurar literais de contentor (`Content_Types`, `OPC`, `PK`,
`.msix`, `Cabinet`) e ler a tabela de extensões e de chaves de formato. O que
falta: um ficheiro `.paint` real para examinar os primeiros bytes, e as referências
de código de cada literal de contentor, para saber a que rotina pertencem.

## Os tipos que participam

A tabela seguinte fixa quem é quem, porque duas suposições da pergunta se revelam
erradas pelos metadados.

OBSERVADO. `CoreEngine.FileData` declara quatro membros e nada mais: o construtor a
partir de `Windows.Storage.StorageFile`, e os três acessores de leitura `get_Name`,
`get_Path` e `get_FileType`, os três de tipo `string` (EV-0138).

OBSERVADO. Duas coisas que a pergunta supunha e que são falsas: `get_Extensions`
pertence a `SaveChoice` e não a `FileData`, e `get_EnterpriseId` e `get_ActivityId`
não são declarados por nenhum dos dois tipos (EV-0138).

OBSERVADO. `get_FileType` existe nos dois tipos com tipos de retorno diferentes.
Em `FileData` devolve `string`; em `SaveChoice` devolve a enumeração
`CoreEngine.FileType` (EV-0138). São dois membros com o mesmo nome e contratos
diferentes, e a spec do motor tem de os distinguir sempre.

OBSERVADO. `SaveChoice` tem quatro propriedades com leitura e escrita:
`ExtensionName` de `string`, `DisplayFriendlyName` de `string`, `Extensions` de
`Windows.Foundation.Collections.IVector`1<string>` e `FileType` de
`CoreEngine.FileType`. A fábrica de `SaveChoice` recebe quatro argumentos, nessa
ordem, e a fábrica de `FileData` recebe um só, o `StorageFile` (EV-0138).

OBSERVADO. `CoreEngine.FileType` tem cinco membros literais, por ordem `Image`,
`Model3D`, `Paint`, `Video` e `Unsupported` (EV-0137). O ficheiro de projeto
cai em `Paint`, que é o membro cujo nome coincide com a extensão (EV-0128 e
EV-0137). Os valores numéricos continuam DESCONHECIDOS por EV-0020 e EV-0137.

OBSERVADO. `FileOperationsHelper` não aparece como tipo em nenhum `.winmd` do
pacote. O que existe é a classe nativa `CoreEngine.SupportedFileTypeChecker`, com
o seu nome de runtime class WinRT e os seus descritores RTTI no mesmo motor
(EV-0136). A superfície gerida correspondente é `CoreEngine.ISupportedFileTypeChecker`.
Portanto o nome `FileOperationsHelper` fica DESCONHECIDO: ou é um nome interno do
gestor de operações de ficheiro que não sobreviveu ao `.winmd`, ou é um nome de
outra versão. O que se tentou: procurar o literal e os descritores RTTI por
`FileOperations` e por `SupportedFileType` no motor.

## Sequência de gravação e leitura

OBSERVADO. O ponto de entrada de escrita é `CoreEngine.IFileManager`, e é ele que
declara as operações (EV-0139). O motor expõe os pontos de escrita e leitura
nesta ordem de declaração:

| Membro | Argumentos | Papel |
| --- | --- | --- |
| `Save` | nenhum | grava no ficheiro corrente |
| `SaveAs` | `StorageFile` | grava noutro ficheiro |
| `SaveProjectAsPaintFile` | `StorageFile` | grava como ficheiro de projeto |
| `SaveProjectAsCheckpoint` | `string` | grava um checkpoint por nome |
| `ExportAsync` | `StorageFile` | exporta para um formato público |
| `Load` | `StorageFile`, `bool`, `bool` | lê um ficheiro |
| `Share` | `string`, `string` | partilha o ficheiro corrente |

OBSERVADO. `SaveProjectAsPaintFile` é o membro cujo nome liga a operação de
gravação à extensão observada em EV-0128. O motor que o implementa e a sequência
de chamadas dentro dele não foram lidos nesta pergunta.

OBSERVADO. A lista de escolhas que o utilizador vê é puebla pela mesma interface,
que declara `GetCurrentFileType` que devolve `CoreEngine.FileType`,
`PopulateSaveChoicesList` que recebe o tipo corrente, um mapa de extensões por
chave e um vector de `SaveChoice`, `PopulateCompatible2DSaveChoicesList` com os
mesmos três argumentos mais um `bool`, `PopulateOpenFilterList` que recebe o tipo e
um vector de `string`, `GetAvailableSaveChoices` que devolve o vector de
`SaveChoice`, e `GetSaveChoice` que recebe uma `string` e devolve uma `SaveChoice`
(EV-0139).

OBSERVADO. A validação do formato faz-se por `ISupportedFileTypeChecker`, que
declara `GetFileType(string)`, `PopulateFormatList(FileType, IVector`1<string>,
FileOperationType)`, `IsBlockedFileType(string, FileOperationType)` e
`FileTypeSupportsTransparency(string)` (EV-0139). É esta a superfície que decide
se uma extensão entra numa lista de Abrir, e `PopulateFormatList` recebe o tipo de
operação, o que separa abrir de gravar.

INFERIDO. O percurso de gravação é este, em prosa: o motor pergunta o tipo corrente
do ficheiro, pede ao verificador as extensões que valem para esse tipo e para a
operação de gravar, puebla a lista de escolhas de gravação com cada escolha a levar
a sua etiqueta e a sua lista de extensões, e grava por `Save`, `SaveAs` ou
`SaveProjectAsPaintFile` conforme o caso. Sustenta EV-0139 e EV-0138. É
INFERIDO e não OBSERVADO porque nenhum corpo de método existe no `.winmd` e a
análise nativa desta pergunta não desceu às rotinas de implementação.

OBSERVADO. O percurso de leitura tem um único ponto de entrada declarado, `Load`,
que recebe o `StorageFile` e dois `bool` cujo significado não está determinado
(EV-0139).

OBSERVADO. O motor mantém literais de checkpoint num bloco contíguo, com
`Checkpoint`, duas mensagens de falha de bloqueio de checkpoint e
`ReplaceSessionCheckpointAsync file delete step.` (EV-0139). `SaveProjectAsCheckpoint`
recebe uma `string` e não um `StorageFile`, ao contrário de `SaveProjectAsPaintFile`.
O que é um checkpoint e onde fica gravado é DESCONHECIDO.

OBSERVADO. O ficheiro corrente é exposto por `get_CurrentFileData`, que devolve um
`FileData`, e por `get_CurrentFileName`, `get_DefaultFileName`, `get_HasFile`,
`get_CurrentFileNeedsToBeSaved` e `get_CurrentSessionIsEmpty` (EV-0139).

## Critérios de aceitação

1. Abrir um ficheiro com extensão `.paint` é reconhecido como ficheiro de projeto e não como exportação.
2. Um ficheiro de projeto é aceite por `Load` e recusado por `IsFileTypeSupportedForOpen` quando não é `.paint`.
3. Uma escolha de gravação para ficheiro de projeto tem a etiqueta `2D/3D - Paint (*.paint)` e `FileType` igual a `Paint`.
4. A lista de extensões de uma escolha de gravação contém `.paint` como valor, sem ponto inicial em duplicação indevida.
5. Gravar cria um ficheiro com o nome corrente e a extensão `.paint` e devolve sucesso.
6. Gravar em ficheiro já existente substitui o conteúdo e devolve sucesso.
7. Gravar em caminho sem permissão devolve erro explícito, sem falha do processo.
8. Ler um ficheiro que não existe devolve erro explícito, sem falha do processo.
9. Ler um ficheiro com extensão `.paint` mas conteúdo inválido devolve erro explícito, sem falha do processo.
10. O tipo corrente do ficheiro depois de abrir um `.paint` é `Paint`, e não `Image`, `Model3D` ou `Video`.
11. Exportar para `.glb`, `.fbx`, `.3mf` ou `.stl` não passa pelo percurso de ficheiro de projeto e não escreve estado da aplicação.

## O que fica em aberto

| Lacuna | O que se tentou | O que falta |
| --- | --- | --- |
| Contentor do ficheiro `.paint` | literais de contentor, tabela de extensões e de chaves de formato | um ficheiro `.paint` real e as referências de código dos literais de contentor |
| Lista completa de extensões do bloco | padrão com fronteira negativa sobre dezoito extensões conhecidas | paginação byte a byte do bloco |
| Valores numéricos de `FileType` | metadados do `.winmd` | leitura da tabela `Constant` |
| Sequência real de gravação | assinaturas declaradas | descer às rotinas nativas de implementação |
| Significado dos dois `bool` de `Load` | assinatura declarada | análise nativa do ponto de entrada de leitura |
| Natureza e localize do checkpoint | literais de checkpoint | a rotina que escreve o checkpoint |
| Origem do nome `FileOperationsHelper` | literais e RTTI por `FileOperations` e `SupportedFileType` | confirmar se o nome existe noutra versão ou se é interno |

# As treze implementações de IStateSerializable

Segunda das três perguntas. Esta secção diz o que as treze fazem e para que servem.
O conteúdo da cadeia fica para a terceira pergunta.

## O contrato, lido nas treze

OBSERVADO. As treze implementações vivem todas em `PaintStudio.ViewElements`, e
cada uma declara uma única entrada de estado: `GetStateString`, que devolve texto
e não recebe parâmetros (EV-0141).

OBSERVADO. Nenhuma das treze declara mais nada de estado. Não há setter, não há
método de leitura, não há método de restauração (EV-0141).

OBSERVADO. Não existe em nenhum dos cinco *assemblies* do pacote um nome de membro
com a forma `SetStateString`, `RestoreState`, `LoadState`, `ApplyState`,
`ReadState`, `FromState`, `PopulateState`, `Serialize` ou `Deserialize`. Os únicos
nomes com `State` são `get_State`, `set_State`, `LoadedFileStateChanged`,
`StateTracker` e `get_StateTracker` (EV-0140).

OBSERVADO. Os `get_State` e `set_State` que existem pertencem a tipos que não têm
nada a ver com isto: a `CommonUtils.Text3dGlyphStateCX`, a
`PaintStudio.ViewElements.Controls.PointerTrackingState` e a
`PaintStudio.ViewModel.IMeViewModel`, esta última sobre a conta Microsoft
assinada, com `SignInOut`, `IsSignInEnabled` e `ProfileImageSource` (EV-0140).

DESCONHECIDO. Se existe um membro de escrita de estado com outro nome, e qual.
O que se tentou: varrer a tabela de nomes de membro dos cinco *assemblies* por dez
padrões de leitura de estado. O que falta: a lista completa de nomes de membro por
tipo já está lida, mas o mecanismo pode passar por um método que recebe a cadeia
como argumento de `object` ou por um canal fora do contrato.

## A direcção da cadeia

INFERIDO. A cadeia vai só para fora. Sustenta EV-0140 e EV-0141: o contrato tem um
método, devolve texto e não tem par. Uma interface assim não sabe aplicar o que
devolve, porque a classe que a implementa é a única que teria de o fazer, e esse
membro não está declarado.

INFERIDO. Logo, as treze implementações servem de leitura de estado, e o destino da
cadeia é um consumidor exterior à classe que a produz. Sustenta EV-0141 e
EV-0140.

## O motor não consome estas cadeias

OBSERVADO. `FreshPaint.Model.CX.dll` não contém nenhum literal
`ViewElements@PaintStudio` e nenhum literal `StateString` (EV-0142). O mesmo
binário contém RTTI de outros *namespaces* `PaintStudio`, o que mostra que o padrão
de busca funciona e não é o problema.

OBSERVADO. O motor tem uma infra-estrutura de desfazer própria, com serviço
próprio e acções tipadas: `CoreEngine.UndoService`, o contentor
`UndoableActions::UndoableActionStore`, os literais `UndoStore` e
`DocumentUndoableAction`, os doisAdaptadores de evento de histórico, e chaves de
configuração de perfil de desfazer em três níveis com limites de memória e de
memória de vídeo (EV-0143).

OBSERVADO. A interface gerida `CoreEngine.IUndoService` não recebe nem devolve texto
em nenhum dos seus quinze membros: tem `Undo`, `Redo`, `SetPositionInHistory`, quatro
propriedades de estado do histórico e quatro eventos, dos quais `PreUndo` e
`PostUndo` (EV-0144).

OBSERVADO. O motor acede a este serviço por `IModelCore.get_UndoService`. O outro
serviço com `State` no nome é `IAppStateTracker`, com `RequestState`,
`get_CurrentState` e um evento de mudança, e o seu estado é a enumeração
`CoreEngine.AppState`, não texto (EV-0145).

OBSERVADO. O motor tem ainda desfazer por ferramenta, com `HasCustomUndo`,
`HasCustomRedo`, `HandleCustomUndo`, `HandleCustomRedo` e `ResetRedoUndoStack` na
seleção inteligente, com as quatro primeiras na ferramenta de pincel volumétrico e
com `HandleCustomUndo` na manipulação 2D. Nenhum destes métodos recebe uma cadeia de
estado (EV-0147).

INFERIDO. O motor não recebe as cadeias de `IStateSerializable`. Sustenta EV-0142,
EV-0143, EV-0144 e EV-0147: para consumir a cadeia teria de a pedir pelo contrato,
e o motor não nomeia nem o *namespace* da camada de vista nem o contrato, e o seu
desfazer trabalha com acções tipadas cujo contrato não leva texto. Isto é uma
inferência forte, não uma observação: o despacho WinRT faz-se por posição na vtable
e pode não deixar literal de nome.

## A ponte de desfazer da camada de vista

OBSERVADO. `PaintStudio.ViewModel` define três interfaces de sobreposição de
desfazer: `IUndoOverrider`, com `CustomUndo` que devolve `bool` e
`HasCustomUndoStep`; `IRedoOverrider`, com `CustomRedo` que devolve `bool` e
`HasCustomRedoStep`; e `IUndoRedoOverrider`, que implementa as duas e acrescenta
`IsInCustomUndoRedoMode`. Nenhum membro recebe ou devolve texto (EV-0146).

INFERIDO. O desfazer da aplicação passa por três camadas: o motor com acções
tipadas, a sobreposição por ferramenta com `CustomUndo` e `CustomRedo`, e a camada
de vista. Sustenta EV-0143, EV-0144, EV-0146 e EV-0147. Nenhuma delas é o contrato
`IStateSerializable`.

OBSERVADO. `PaintStudio.ViewModel.dll` e `PaintStudio.View.exe` não contêm
literais `GetStateString`, `SetStateString` nem `IStateSerializable`, e o
*ViewModel* não contém literais do *namespace* da camada de vista (EV-0150). A
limitação é a mesma de EV-0142: o despacho é por vtable e não deixa literal.

## O formato da cadeia

DESCONHECIDO. Não se sabe o que vai dentro da cadeia, nem se tem cabeçalho,
assinatura ou versionamento.

O que se tentou, em `PaintStudio.ViewElements.dll`: procurar literais com forma de
par chave e valor, e procurar literais com os nomes deGrandezas que os
*interactors* manipulam. Nenhum apareceu (EV-0149).

A limitação é que esta leitura só vê literais de 8 bits, e a mesma biblioteca
mostrou literais de 16 bits no corpo das funções (EV-0149). Uma cadeia em UTF-16,
ou com separadores fora do alfabeto latino, não apareceria.

### Pista refutada

OBSERVADO. Em `PaintStudio.ViewElements.dll` existem os literais `Undo` e `UndoRedo`,
cada um com uma referência de código, e parece a pista óbvia para um formato de
desfazer. Não é. A função que referencia `UndoRedo` tem 449 bytes, devolve uma cadeia
do Windows construída com `WindowsCreateStringReference`, e passa a essa API os
literais de 16 bits `Scroll`, `Zoom`, `UndoRedo`, `Volume` e `NextPreviousTrack`, com
um ramo por omissão para `Windows.UI.Input.RadialControllerSystemMenuItemKind`,
indexados por um inteiro (EV-0148). É um mapa de item de menu radial do Windows.

## Quem chama `GetStateString`

DESCONHECIDO. Não foi possível identificar o chamador.

O que se tentou: procurar os literais `GetStateString`, `SetStateString` e
`IStateSerializable` nos três binários nativos, o que só encontra o descritor RTTI
`.?AUIStateSerializable@ViewElements@PaintStudio@@` e nenhuma referência de código
a ele; depois resolver os procedimentos candidatos e confirmar que as duas únicas
referências a literais de desfazer são do menu radial (EV-0148, EV-0150).

O que falta: o chamador tem de ser encontrado pela posição na vtable. Para isso é
preciso saber o índice da entrada `GetStateString` na vtable proyectada de cada uma
das treze classes, o que a regra de vtable permite mas exige ler sete descritores de
tipo e as suas vtables no `PaintStudio.ViewElements.dll`. Depois de localizar o
índice, o consumidor é a função que carrega esse campo e passa o resultado adiante.

## Veredito por implementação

A tabela dá o que está provado e o que não. A coluna do veredito é `INFERIDO` em
todas as linhas, e escreve de que EVs depende, porque nenhuma das treze foi seguida
até ao seu consumidor.

| Implementação | O que está provado | Veredito | De que EVs depende |
| --- | --- | --- | --- |
| `AutomatedTestTelemetryControl` | `GetStateString` sem par, sem `IClosable` (EV-0141) | INFERIDO: fora de âmbito, é um controlo de telemetria de teste | EV-0141 |
| `CanvasResizeInteractor` | `GetStateString` sem par, com `IClosable` (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `CropManipulatorInteractor` | `GetStateString` sem par (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `FreeRotationInteractor` | `GetStateString` sem par, com `IClosable` (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `ImageResizeInteractor` | `GetStateString` sem par, com `IClosable` (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `KeyMappings` | `GetStateString` sem par (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `LineManipulatorInteractor` | `GetStateString` sem par (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `ManipulatorInteractor` | `GetStateString` sem par, com `IClosable` (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `RenderTextBox` | `GetStateString` sem par (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `Sidebar` | `GetStateString` sem par (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `TextInteractor` | `GetStateString` sem par, com `IClosable` (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `ZoomControl` | `GetStateString` sem par (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |
| `SmartSelectInteractor` | `GetStateString` sem par, com `IClosable` (EV-0141) | INFERIDO: leitor de estado, destino desconhecido | EV-0141, EV-0140 |

OBSERVADO. Nenhuma das treze pode ser do motor: o motor não nomeia o contrato nem a
sua camada, e o seu desfazer trabalha com acções tipadas (EV-0142, EV-0143, EV-0144).
OBSERVADO. Nenhuma das treze tem par de desfazer declarado: o motor declara
sobrescritos de desfazer que não levam texto, e o *ViewModel* também não (EV-0147,
EV-0146).

DESCONHECIDO. Nenhuma das treze pode ser marcada como de projeto, de desfazer ou de
ambos, porque o destino da cadeia não foi identificado. O que se tentou está escrito
na secção de quem chama. O que falta é a posição na vtable e a função que a consome.

## Critérios de aceitação

12. Nenhum membro novo chamado `SetStateString`, `RestoreState`, `LoadState`, `ApplyState` ou `Serialize` na superfície gerida, se o destino da cadeia não os impuser.
13. O serviço de desfazer da versão Linux não depende de `IStateSerializable`: implementa acções tipadas como o motor.
14. Um `interactor` expõe o seu estado como texto por leitura e não declara nenhum membro que o escreva.
15. Se a cadeia passar a ter estrutura, a primeira tarefa da terceira pergunta é transcrever um ficheiro real e descrever a estrutura; os critérios desta secção não a dão como assente.

## O que fica em aberto, segunda pergunta

| Lacuna | O que se tentou | O que falta |
| --- | --- | --- |
| Quem chama `GetStateString` | literais nos três binários e abertura dos procedimentos candidatos | a posição da entrada na vtable das treze classes, e a função que a consome |
| Quem consome a cadeia | o mesmo | o mesmo |
| Formato da cadeia | literais de par chave e valor e nomes de grandezas | literais de 16 bits, ou um ficheiro `.paint` real |
| Para que serve | leitura do contrato e da infra-estrutura de desfazer | seguir uma implementação até ao seu consumidor |
| Se existe membro de escrita com outro nome | dez padrões sobre a tabela de nomes dos cinco *assemblies* | confirmar que a lista de nomes está completa para os tipos que implementam o contrato |

# Layout, versão e o que se grava

Terceira das três perguntas. Esta secção diz o que foi medido do ficheiro `.paint`
e o que ficou por medir. O resultado é `DESCONHECIDO` para o layout, e a lista do
que se tentou está escrita.

Não se importou layout de `.p3d` conhecido. A extensão `.p3d` não existe no alvo
(EV-0132), e nada do que se segue abaixo a usa como referência.

## Por que não há bytes para medir

OBSERVADO. Não existe nenhum ficheiro `.paint` no pacote nem nos materiais de
referência fornecidos à mão, que contêm exactamente oito ficheiros de sticker
(EV-0151).

OBSERVADO. E o alvo não pode ser executado. Portanto o único caminho para o layout
é a análise estática da rotina de escrita, e essa rotina não foi localizada
(EV-0158).

## O que a leitura valida, e por que ordem

OBSERVADO. O motor tem um leitor de documento que valida três coisas e nomeia cada
falha exactamente: `Cannot read the magic number`,
`File-reported file length does not match actual file length` e
`The document is invalid due to bad JSON formatting`. Os três literais estão num
bloco contíguo (EV-0152).

OBSERVADO. A ordem de validação é essa: primeiro o número mágico, depois o
comprimento declarado contra o comprimento real, depois o formato JSON (EV-0152).

OBSERVADO. A leitura do número mágico percorre uma lista de registos de 32 bytes e
aceita o ficheiro no primeiro registo que casa. Se nenhum casar, a recusa é a da
mensagem do número mágico (EV-0152).

DESCONHECIDO. O valor do número mágico. O que se tentou: seguir a rotina de
comparação e a lista que ela percorre. O que falta: o construtor que preenche a
lista de registos com os valoresliterais, que não foi seguido até ao código.

OBSERVADO. As três mensagens são de leitura e não têm contrapartida de escrita. Não
existe no motor nenhuma mensagem de escrita que fale de número mágico ou de
comprimento declarado (EV-0153).

INFERIDO. O motor lê um documento com cabeçalho e corpo JSON, e não escreve
documentos dessa mesma forma. Sustenta EV-0152 e EV-0153. Isto é uma inferência e
não um facto: pode haver uma rotina de escrita cujas mensagens não usam as mesmas
palavras.

## A recusa por versão

OBSERVADO. O motor tem uma tabela de código para texto, com oito valores e um ramo
por omissão que não produz texto. Os valores e os textos são 1 `Unknown error`,
2 `Insufficient memory`, 3 `Invalid parameter`, 4 `Index out of range`,
5 `Invalid password`, 6 `Unsupported file version`, 7 `Invalid file` e
8 `Malformed scene` (EV-0154).

OBSERVADO. O código 6 é o que o texto diz ser versão não suportada. A tabela é
chamada de mais de cem pontos de código, com pelo menos 28 funções distintas, o que a
situa na camada de cena e não na camada de ficheiro de projeto (EV-0154).

DESCONHECIDO. O código de erro que `Load` devolve ao utilizador quando recusa por
versão. O que se mediu foi o valor de um argumento inteiro e o texto que lhe
corresponde. O `HRESULT` devolvido ao chamador não é legível na função da tabela, e
a ponte entre a tabela e `Load` não foi seguida. O que falta: ler o ponto onde a
tabela é consultada pelo caminho de leitura de ficheiro, e ler o valor devolvido
nesse ponto.

INFERIDO. `Load` recusa por três razões distinguíveis, e o texto distingue-as:
assinatura ou número mágico errado, esquema ou conteúdo malformado, e versão não
suportada. Sustenta EV-0152 e EV-0154. A ordem entre as três não foi observada para
o caminho de `Load`, porque a ordem medida em EV-0152 é a do leitor de documento, e
não se provou que `Load` passe por ele.

## O checkpoint

OBSERVADO. `SaveProjectAsCheckpoint` recebe uma `string` e não um `StorageFile`, ao
contrário de `SaveProjectAsPaintFile`, e o motor mantém literais próprios de
checkpoint, entre eles duas falhas de bloqueio e uma mensagem de eliminação de
ficheiro dentro de `ReplaceSessionCheckpointAsync` (EV-0156).

OBSERVADO. O caminho de checkpoint copia ficheiros de dentro de um pacote OPC, com
uma mensagem que tem um parâmetro de caminho. A função que a emite tem 3987 bytes,
28 chamadas distintas e um único literal, que é essa própria mensagem (EV-0156).

DESCONHECIDO. Se o checkpoint grava o mesmo formato que o ficheiro de projeto, ou
outro. O que se mediu: o checkpoint passa por um pacote OPC, o que a secção do
contentor já via como maquinaria do 3MF (EV-0134). O que falta: a rotina que escreve
o checkpoint, para saber o que lá é posto e em que contentor.

## O que não se encontrou

OBSERVADO. O literal `.bxfm` é a única extensão fora do conjunto já registado, e é
acrescentado a um nome de ficheiro. Não há relação provada entre `.bxfm` e `.paint`
(EV-0155).

OBSERVADO. Não há modelo JSON embutido para um documento de projeto. A leitura por
literais que contenham aspas duplas seguidas de uma palavra só devolve dois
esquemas JSON do glTF (EV-0157). INFERIDO. Qualquer documento JSON de projeto é
construído por uma biblioteca que monta as cadeias em tempo de execução. Sustenta
EV-0157.

## Critérios de aceitação

16. Nenhum critério de bytes nesta secção. O layout não foi medido e nenhum valor de cabeçalho pode ser afirmado.
17. Quando o layout for medido, os primeiros testes a escrever são: ler o cabeçalho de um ficheiro `.paint` real, recusar com erro explícito um ficheiro com o número mágico alterado, e recusar com erro explícito um ficheiro com o comprimento declarado alterado.

## O que fica em aberto, terceira pergunta

| Lacuna | O que se tentou | O que falta |
| --- | --- | --- |
| Valor do número mágico | seguir a rotina de comparação e a lista de registos de 32 bytes | o construtor que preenche a lista |
| Versão e onde está | tabela de códigos de recusa | o procedimento que compara a versão lida com a esperada |
| Ordem dos campos | ordem das validações do leitor | a rotina de escrita |
| Código devolvido por `Load` | tabela de código para texto | a ponte entre a tabela e `Load`, e o valor devolvido |
| Rotina de escrita de `SaveProjectAsPaintFile` | literais de escrita e de projeto no motor | a vtable de `CoreEngine.FileManager` no binário nativo, o índice da entrada e a função que escreve |
| Formato do checkpoint | literais de checkpoint e a cópia a partir de pacote OPC | a rotina que escreve o checkpoint |
| Bytes | procura de ficheiro `.paint` no pacote e nos materiais de referência | um ficheiro real, que não existe e que o alvo não pode produzir aqui |