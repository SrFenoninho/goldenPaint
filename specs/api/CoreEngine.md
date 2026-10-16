# Superficie de API do CoreEngine

## O que e este documento

Este ficheiro descreve a fronteira publica entre a interface do Paint 3D e o
motor, tal como esta escrita nos metadados do assembly `CoreEngine.winmd`. O
assembly nao tem codigo: e so metadados. O ficheiro alvo tem 103424 bytes, MVID
`5f94c64a-b2a6-414e-be62-ff345e15eaf9`, versao de metadados `WindowsRuntime 1.4`,
e a leitura foi declarada completa, sem problemas de cobertura. [EV-0010]
Tudo o que aqui se afirma sobre nomes, assinaturas, ordem e contagens vem de la.
Tudo o que se afirma sobre finalidade vem marcado como inferido, e o que nao se
consegue observar fica escrito como desconhecido, com o que se tentou e o que
falta.

Nao ha pseudocode, nao ha enderecos e nao ha texto da Microsoft. Os nomes de
tipos e de membros aparecem porque sao a referencia de interface que o
`docs/clean-room.md` permite, e porque o `p3d-winrt-metadata` precisa da ordem
de declaracao para aplicar a regra de vtable mais tarde.

## Como ler

Cada tipo recebe uma de tres marcas:

- `nucleo`: descreve comportamento do motor. Precisa de existir na versao Linux,
  mesmo que a forma mude.
- `UI`: descreve apresentacao. Na versao Linux vira QML ou um controlador, e o
  motor nao deve depender dela.
- `fora de ambito`: excluido. Serve para a experiencia online, a protecao
  empresarial ou o diagnostico, e a versao Linux nao o implementa.

Cada afirmacao aponta para uma entrada do ledger de CoreEngine e esta marcada
como OBSERVADO, INFERIDO ou DESCONHECIDO. OBSERVADO e leitura direta dos
metadados. INFERIDO e uma deducao a partir de varias observacoes, e a entrada do
ledger diz quais. DESCONHECIDO e uma lacuna, e a entrada diz o que se tentou.

A distincao mais importante deste ficheiro: a maior parte do que se diria "UI"
do Paint 3D nao esta aqui. `CoreEngine` e o motor. A camada de apresentacao vive
nos outros assemblies, que tem os seus proprios documentos de especificacao. As
excepcoes marcadas `UI` aqui sao poucas e estao listadas com a razao.

## Conclusao principal sobre a arquitectura

OBSERVADO. Os 232 tipos dividem-se em 73 interfaces, 42 interfaces auxiliares,
76 classes finais, 40 delegados e o modulo. A grande maioria das interfaces
declara metodos de comportamento do motor: ferramentas de pintura, tela, cena,
ficheiros, texto, area de transferencia, desfazer, sessoes, camara e qualidade.
[EV-0012]

OBSERVADO. Apenas 34 dos 232 types usam contratos de plataforma para alem de
`Windows.Foundation`, e mesmo nesses casos a maioria usa `Windows.Storage` para
representar um ficheiro ou um fluxo de bytes. [EV-0027]

INFERIDO. Isto coloca a fronteira UI e motor praticamente toda do lado do motor:
a interface do Paint 3D fala com o motor atraves de interfaces, e o motor expoe
imagens do XAML em poucos pontos de passagem, que sao costuras e nao a camada de
apresentacao. As costuras sao `ICanvasService`, que recebe um painel de
desenho e argumentos de redimensionamento, `IColorPipetteTool`, que recebe uma
fonte de imagem, `IMaterialPreviewGenerator`, que devolve uma fonte de imagem, e
`IFileManager` e `IExport2DSession`, que produzem uma imagem de mapa de bits
gravavel. [EV-0027]

Consequencia para a fase 2: ao mapear metodos de interface para a implementacao
nativa, estas costuras sao os pontos onde a versao Linux precisa dos seus proprios
tipos, porque sao os unicos em que o motor manipula diretamente objetos de
apresentacao.

## Indices codificados: uma correcao necessaria

OBSERVADO. O esquema ECMA-335 define um indice codificado como
`(linha - 1) deslocado a esquerda pelos bits da tag, mais a tag`. Este ficheiro
usa `linha deslocada a esquerda pelos bits da tag`, mais a tag`, sem o menos um.
A confirmacao vem de quatro tabelas que nao dependem umas das outras. A tabela
de constantes fica com todas as linhas validas e ordenadas so sem o mais um. A
tabela de implementacoes de metodo fica sem indices fora de intervalo so sem o
mais um. A tabela de semanticas de metodo so sem o mais um o nome de cada
propriedade e de cada evento bate certo com o sufixo do accessor, em 347 e 226
casos, contra 1 e 2 com o mais um. E das 1355 referencias de tipo com token nas
assinaturas, duas caem fora do intervalo das tabelas que referenciam com o mais
um, nenhuma sem. [EV-0015]

OBSERVADO. A cadeia de tabelas do ficheiro foi conferida linha a linha contra a
saida do provider em 232 tipos, com nome, espaco de nomes, flags e posicao a
coincidir, sem divergencias. E a soma de todas as larguras fecha no fim do
stream de metadados. [EV-0013]

OBSERVADO. Efeito pratico: um operando lido como `class:93` aponta para a linha 23
da tabela de referencias externas, que e `IVectorView` com um parametro, e nao
para a linha 24. Uma leitura com o mais um da nomes errados de forma systematica
e silenciosa. [EV-0014]

INFERIDO. A mesma anomalia aplica-se a largura de linha da tabela de constantes,
que ocupa seis bytes e nao os cinco que a soma dos campos do esquema sugere.
Corrigir uma sem a outra invalida metade da leitura. [EV-0016]

## Regra de vtable e ordem de declaracao

OBSERVADO. Os 1327 metodos estao em ordem de declaracao e cada tipo declara um
intervalo contiguo de linhas. [EV-0026]

OBSERVADO. `ISelectableTool` ocupa um intervalo de seis linhas e declara, por esta
ordem, a subscricao do evento de selecao, a remocao do evento de selecao, a
subscricao do evento de deselecao, a remocao do evento de deselecao, a leitura
da propriedade de selecao e a escrita da mesma propriedade. Repare que os quatro
accessors de evento vem antes dos dois accessors de propriedade, mesmo que a
propriedade seja a unica com nome sem prefixo. [EV-0026]

OBSERVADO. `ITweakableToolParameter` declara, por esta ordem, a leitura do nome,
a leitura do minimo, a leitura do maximo, a leitura do valor e a escrita do
valor. [EV-0026]

INFERIDO. A posicao de cada accessor na tabela de interface segue a posicao onde
foi declarado, e nao o agrupamento por natureza. Isto vale para a regra de vtable
das fases seguintes: os seis pontos de interface herdados vem primeiro e os metodos
seguem pela lista de cada interface, que se le na secao de ordem de declaracao
deste ficheiro. [EV-0026]

## Tipos que atravessam a fronteira

Estes sete tipos sao os que a interface constroi e o motor consome. Todos eles
tem as propriedades e os metodos descritos abaixo, sem omissao. Nenhum deles
declara eventos. [EV-0025]


### CoreEngine.ExportOptions

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.__IExportOptionsPublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `get_ExportCanvas` | `bool` | leitura de propriedade, so leitura |
| `set_ExportCanvas` | `void` (bool) | escrita de propriedade |
| `get_ExportSelection` | `bool` | leitura de propriedade, so leitura |
| `set_ExportSelection` | `void` (bool) | escrita de propriedade |
| `get_GltfExportMetalRoughness` | `bool` | leitura de propriedade, so leitura |
| `set_GltfExportMetalRoughness` | `void` (bool) | escrita de propriedade |
| `get_UseTextureCompression` | `bool` | leitura de propriedade, so leitura |
| `set_UseTextureCompression` | `void` (bool) | escrita de propriedade |
| `get_MaxAllowedExportSizeBytes` | `uint64` | leitura de propriedade, so leitura |
| `set_MaxAllowedExportSizeBytes` | `void` (uint64) | escrita de propriedade |
| `get_MaxTextureSideSize` | `uint32` | leitura de propriedade, so leitura |
| `set_MaxTextureSideSize` | `void` (uint32) | escrita de propriedade |
| `get_ExportScaleModifier` | `float32` | leitura de propriedade, so leitura |
| `set_ExportScaleModifier` | `void` (float32) | escrita de propriedade |
| `get_PreserveTextureResolutionScale` | `float32` | leitura de propriedade, so leitura |
| `set_PreserveTextureResolutionScale` | `void` (float32) | escrita de propriedade |
| `get_EnablePerTriResolutionScale` | `bool` | leitura de propriedade, so leitura |
| `set_EnablePerTriResolutionScale` | `void` (bool) | escrita de propriedade |
| `.ctor` | `void` (CoreEngine.ExportOptions) | construtor |
| `.ctor` | `void` | construtor |

### CoreEngine.FileData

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.__IFileDataPublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `.ctor` | `void` (Windows.Storage.StorageFile) | construtor |
| `get_Name` | `string` | leitura de propriedade, so leitura |
| `get_Path` | `string` | leitura de propriedade, so leitura |
| `get_FileType` | `string` | leitura de propriedade, so leitura |

### CoreEngine.SaveChoice

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.__ISaveChoicePublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `.ctor` | `void` (string, string, Windows.Foundation.Collections.IVector`1<string>, CoreEngine.FileType) | construtor |
| `get_ExtensionName` | `string` | leitura de propriedade, so leitura |
| `set_ExtensionName` | `void` (string) | escrita de propriedade |
| `get_DisplayFriendlyName` | `string` | leitura de propriedade, so leitura |
| `set_DisplayFriendlyName` | `void` (string) | escrita de propriedade |
| `get_Extensions` | `Windows.Foundation.Collections.IVector`1<string>` | leitura de propriedade, so leitura |
| `set_Extensions` | `void` (Windows.Foundation.Collections.IVector`1<string>) | escrita de propriedade |
| `get_FileType` | `CoreEngine.FileType` | leitura de propriedade, so leitura |
| `set_FileType` | `void` (CoreEngine.FileType) | escrita de propriedade |

### CoreEngine.ExportSceneResult

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.__IExportSceneResultPublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `get_RequestedOptions` | `CoreEngine.ExportOptions` | leitura de propriedade, so leitura |
| `set_RequestedOptions` | `void` (CoreEngine.ExportOptions) | escrita de propriedade |
| `get_OutputData` | `Windows.Foundation.Collections.IVector`1<uint8>` | leitura de propriedade, so leitura |
| `set_OutputData` | `void` (Windows.Foundation.Collections.IVector`1<uint8>) | escrita de propriedade |
| `get_LineageData` | `Windows.Foundation.Collections.IVector`1<string>` | leitura de propriedade, so leitura |
| `set_LineageData` | `void` (Windows.Foundation.Collections.IVector`1<string>) | escrita de propriedade |
| `get_ExportedCanvas` | `bool` | leitura de propriedade, so leitura |
| `set_ExportedCanvas` | `void` (bool) | escrita de propriedade |
| `get_ExportFileType` | `CoreEngine.ExportTypes` | leitura de propriedade, so leitura |
| `set_ExportFileType` | `void` (CoreEngine.ExportTypes) | escrita de propriedade |
| `.ctor` | `void` | construtor |

### CoreEngine.StickerFactoryOutput

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.__IStickerFactoryOutputPublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `GetScreenPosition` | `Windows.Foundation.Point` | metodo |
| `GetTextureSize` | `Windows.Foundation.Size` | metodo |
| `GetFlippedHorizontal` | `bool` | metodo |
| `GetFlippedVertical` | `bool` | metodo |
| `GetRotation` | `float32` | metodo |

### CoreEngine.TextTextureData

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.__ITextTextureDataPublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `.ctor` | `void` (Windows.Foundation.Rect, Windows.Storage.Streams.IBuffer) | construtor |
| `get_TextureRect` | `Windows.Foundation.Rect` | leitura de propriedade, so leitura |
| `get_Texture` | `Windows.Storage.Streams.IBuffer` | leitura de propriedade, so leitura |

### CoreEngine.ClipboardBitmapData

Marca: `nucleo`. Forma: classe final que implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboardBitmapDataPublicNonVirtuals`. EV-0025, OBSERVADO.

| Membro | Tipo | Observacao |
| --- | --- | --- |
| `.ctor` | `void` (Windows.Storage.Streams.IRandomAccessStream, string, string) | construtor |
| `.ctor` | `void` (Windows.Storage.Streams.IRandomAccessStream, string) | construtor |
| `get_EnterpriseId` | `string` | leitura de propriedade, so leitura |
| `get_ActivityId` | `string` | leitura de propriedade, so leitura |
| `GetRandomAccessStream` | `Windows.Storage.Streams.IRandomAccessStream` | metodo |

## Metodos assincronos

OBSERVADO. Cinquenta e nove metodos devolvem um contrato assincrono do
`Windows.Foundation`. [EV-0019]

| Retorno | Quantidade | Significado do resultado |
| --- | --- | --- |
| `IAsyncAction` | 41 | nenhum resultado |
| `IAsyncOperation`1` com `bool` | 6 | um resultado booleano |
| `IAsyncOperation`1` com `ISession` | 2 | uma sessao |
| `IAsyncOperation`1` com `StartScreenData` | 2 | conteudo de ecra inicial |
| `IAsyncActionWithProgress`1` com `int32` | 4 | progresso em passos |
| `IAsyncOperation`1` com `WriteableBitmap` | 1 | uma imagem |
| `IAsyncOperation`1` com `int32` | 1 | um inteiro |
| `IAsyncOperationWithProgress`2` com `ExportSceneResult` e `int32` | 1 | resultado e progresso |

INFERIDO. `IAsyncAction` devolve `IAsyncActionResult`, que so distingue sucesso de
cancelamento e de erro. Quem chama tem de tratar a falha por `Completed`, e nao
por excecao. [EV-0019]

INFERIDO. `IAsyncOperation`1<T>` devolve `IAsyncOperation` comecado, que expoe
`GetResults`. No equivalente em C++ estes contratos sugerem um futuro com estado
partilhado, e `IAsyncAction` sugere uma promessa sem valor. Esta leitura serve
para escolher a forma, nao o comportamento: o que acontece dentro do trabalho
assincrono nao e observavel aqui. [EV-0019]

DESCONHECIDO. O que acontece dentro de cada um destes metodos, o que dispara e
o que falha. Os metadados so dão a assinatura. O que se tentou: procurar
literais e corpos de metodo no ficheiro; o assembly nao tem nenhum dos dois. O
que falta: analise nativa das implementacoes. [EV-0019]

### Lista completa dos metodos assincronos


| Tipo | Metodo | Retorno | Parametros |
| --- | --- | --- | --- |
| `CoreEngine.IFileManager` | `Save` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IFileManager` | `SaveAs` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IFileManager` | `ExportAsync` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IFileManager` | `CaptureSceneCurrentView` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IFileManager` | `SaveProjectAsPaintFile` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IFileManager` | `SaveProjectAsCheckpoint` | `Windows.Foundation.IAsyncAction` | string |
| `CoreEngine.IFileManager` | `CaptureSceneDefaultView` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IFileManager` | `Load` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile, bool, bool |
| `CoreEngine.IFileManager` | `Share` | `Windows.Foundation.IAsyncAction` | string, string |
| `CoreEngine.IFileManager` | `Print` | `Windows.Foundation.IAsyncAction` | string |
| `CoreEngine.IFileManager` | `Print3D` | `Windows.Foundation.IAsyncAction` | string, string |
| `CoreEngine.IFileManager` | `CreateNewAsync` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IFileManager` | `GetSavePreview` | `Windows.Foundation.IAsyncOperation`1<Windows.UI.Xaml.Media.Imaging.WriteableBitmap>` | string, bool, int32, int32 |
| `CoreEngine.IFileManager` | `GetPreviewSizeinBytesAsync` | `Windows.Foundation.IAsyncOperation`1<int32>` | Windows.UI.Xaml.Media.Imaging.WriteableBitmap, string |
| `CoreEngine.IFileManager` | `ExportFromWriteableBitmap` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile, Windows.UI.Xaml.Media.Imaging.WriteableBitmap |
| `CoreEngine.IEdpService` | `NewDocumentCreatedAsync` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IEdpService` | `SetProtectionLevelToPersonalAsync` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IEdpService` | `FileOpenedAsync` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile, bool, bool |
| `CoreEngine.IEdpService` | `FileCreatedAsync` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IEdpService` | `ApplyProtectionToFileAsync` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IEdpService` | `DataImportedFromInternalClipboardAsync` | `Windows.Foundation.IAsyncAction` | CoreEngine.IClipboardData |
| `CoreEngine.IEdpService` | `DataImportedAsync` | `Windows.Foundation.IAsyncAction` | Windows.ApplicationModel.DataTransfer.DataPackageView |
| `CoreEngine.IEdpService` | `RequestPersonalAccessForCurrentWorkAsync` | `Windows.Foundation.IAsyncOperation`1<bool>` |  |
| `CoreEngine.IEdpService` | `RequestAccessForFileAsync` | `Windows.Foundation.IAsyncOperation`1<bool>` | Windows.Storage.StorageFile, bool |
| `CoreEngine.IEdpService` | `CanDisplayFileInCurrentStateAsync` | `Windows.Foundation.IAsyncOperation`1<bool>` | Windows.Storage.StorageFile |
| `CoreEngine.DeferredExportChainDelegate` | `Invoke` | `Windows.Foundation.IAsyncOperation`1<bool>` |  |
| `CoreEngine.IClipboardService` | `PasteAsync` | `Windows.Foundation.IAsyncAction` | Windows.ApplicationModel.DataTransfer.DataPackageView |
| `CoreEngine.IClipboardService` | `Import` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IClipboardService` | `Import` | `Windows.Foundation.IAsyncAction` | Windows.ApplicationModel.DataTransfer.DataPackageView |
| `CoreEngine.IClipboardService` | `NeedsBusyWaitAndLock` | `Windows.Foundation.IAsyncOperation`1<bool>` | Windows.ApplicationModel.DataTransfer.DataPackageView |
| `CoreEngine.IClipboardService` | `Export3DContentToClipboardDataPackage` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IExport3dObjectTool` | `Export3dObject` | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` | Windows.Storage.StorageFile, CoreEngine.ExportOptions |
| `CoreEngine.IExport3dObjectTool` | `ExportScene` | `Windows.Foundation.IAsyncOperationWithProgress`2<CoreEngine.ExportSceneResult, int32>` | CoreEngine.ExportOptions, CoreEngine.ExportTypes |
| `CoreEngine.ISessionManager` | `CreateNewSession` | `Windows.Foundation.IAsyncOperation`1<CoreEngine.ISession>` |  |
| `CoreEngine.ISessionManager` | `CreateNewSessionFromFileAsync` | `Windows.Foundation.IAsyncOperation`1<CoreEngine.ISession>` | Windows.Storage.StorageFile |
| `CoreEngine.ISessionManager` | `GetExistingSessions` | `Windows.Foundation.IAsyncOperation`1<Windows.Foundation.Collections.IVectorView`1<CoreEngine.ISession>>` |  |
| `CoreEngine.ISessionManager` | `LoadSession` | `Windows.Foundation.IAsyncAction` | CoreEngine.ISessionMutexReleaseToken |
| `CoreEngine.ISessionManager` | `PurgePreviousSessions` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.ISessionManager` | `SaveAsCurrentSessionPaintFileFlow` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile, CommonUtils.SaveTriggerType |
| `CoreEngine.ISessionManager` | `SaveAsCurrentSession` | `Windows.Foundation.IAsyncAction` | string, CommonUtils.SaveTriggerType |
| `CoreEngine.ISessionManager` | `SaveCurrentSession` | `Windows.Foundation.IAsyncAction` | CommonUtils.SaveTriggerType |
| `CoreEngine.ISessionManager` | `DeleteSession` | `Windows.Foundation.IAsyncAction` | CoreEngine.ISessionMutexReleaseToken |
| `CoreEngine.ISessionManager` | `RenameSession` | `Windows.Foundation.IAsyncAction` | CoreEngine.ISessionMutexReleaseToken, string |
| `CoreEngine.ISessionManager` | `ResetSessionStateAsync` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IImport3dObjectTool` | `Import3dObject` | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` | Windows.Storage.StorageFile, bool |
| `CoreEngine.IImport3dObjectTool` | `Import3dObjectFromStream` | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` | Windows.Storage.Streams.IRandomAccessStream, string |
| `CoreEngine.IImport3dObjectTool` | `Download3dObjectFromManifestUri` | `Windows.Foundation.IAsyncAction` | Windows.Foundation.Uri, string, string, string |
| `CoreEngine.IImport3dObjectTool` | `Download3dObjectFromCreationUri` | `Windows.Foundation.IAsyncAction` | Windows.Foundation.Uri, string, string, string |
| `CoreEngine.IImport3dObjectTool` | `Import3dObjectFromManifest` | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` | Windows.Storage.StorageFolder |
| `CoreEngine.IManipulation2dTool` | `PasteBitmapAsync` | `Windows.Foundation.IAsyncAction` | CoreEngine.ClipboardBitmapData |
| `CoreEngine.ITextureStickerTool` | `LoadFromFile` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.ITextureStickerTool` | `SaveToFile` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IModelCore` | `PrepareForSuspendAsync` | `Windows.Foundation.IAsyncAction` | bool |
| `CoreEngine.IVideoExportService` | `ResetAsync` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IVideoExportService` | `SaveAsync` | `Windows.Foundation.IAsyncAction` | Windows.Storage.StorageFile |
| `CoreEngine.IVideoExportService` | `FinishRecordingAsync` | `Windows.Foundation.IAsyncAction` |  |
| `CoreEngine.IStartScreenServiceProvider` | `GetStartScreenDataAsync` | `Windows.Foundation.IAsyncOperation`1<CoreEngine.StartScreenData>` | string |
| `CoreEngine.StartScreenServiceProvider` | `GetStartScreenDataAsync` | `Windows.Foundation.IAsyncOperation`1<CoreEngine.StartScreenData>` | string |
| `CoreEngine.IExportVideoSession` | `ExportVideo` | `Windows.Foundation.IAsyncOperation`1<bool>` | Windows.Storage.StorageFile |

Total: 59.

## Propriedades

OBSERVADO. Ha 65 tipos com propriedades, num total de 260. Cada propriedade tem
um accessor de leitura e, quando e escrita, um accessor de escrita com nome
`put_` ou `set_` conforme o tipo. O nome da propriedade e o sufixo do accessor,
e as 573 ligacoes de semantica de metodo confirmam isso sem uma excepcao. [EV-0022]

OBSERVADO. Exemplos: `ISelectableTool` expoe `Selected`; `ITweakableToolParameter`
expoe `Value`, `Max`, `Min` e `Name`; `ITweakableTool` expoe `Parameters`. [EV-0022]

OBSERVADO. As propriedades dos tipos de fronteira estao todas descritas na secao
sobre os tipos que atravessam a fronteira. [EV-0025]

DESCONHECIDO. O valor inicial de cada propriedade e quem a escreve. Os
metadados so dão a declaracao. O que se tentou: procurar constantes de campo
associadas, que existem para as enumeracoes mas nao para estas propriedades. O
que falta: analise nativa. [EV-0022]

## Eventos

OBSERVADO. Ha 113 eventos distribuídos por 37 tipos. [EV-0023]

OBSERVADO. A coluna de tipo do evento diz qual e o tipo do delegado, e o
delegado diz que argumentos recebe. Por exemplo, `ISelectableTool.OnSelected` usa
`ToolSelectEvent`, que recebe um `ISelectableTool`; `ICanvasService` usa
variantes de `CommonUtils.SimpleEventHandler` com e sem argumento booleano, o
que corresponde a eventos que transportam ou nao um estado. [EV-0023]

DESCONHECIDO. Quem dispara cada evento e em que momento. Os metadados so dizem
que o evento existe e que tipo de delegate tem, nao que codigo o emite. Para
responder seria preciso ver as implementacoes nativas, o que depende de um motor
de analise que ainda nao esta instalado. O que se tentou: procurar atributos
personalizados e metadados de usuario no ficheiro; o ficheiro nao tem literais em
`#US` e nao tem corpos de metodo, portanto nao ha nada a extrair. O que falta:
analise nativa das clases que implementam estas interfaces. [EV-0023]

INFERIDO. Os eventos cujo delegado e `CommonUtils.SimpleEventHandler`, sem
argumento, marcam mudanca de estado que o ouvinte vai reler. Os que levam
`SimpleEventHandlerBool` levam o novo valor. Esta leitura vem do nome do
delegado e da assinatura, nao de comportamento observado. [EV-0023]

## Enumeracoes e delegados

OBSERVADO. Ha 44 enumeracoes, todas com campo de valor `int32` mais os membros
literais. A maior e `ActivityType`, com 53 membros. Seguem-se `ToolType` com 38,
`ShapeType` com 25, `PaintToolType` com 20, `Shape3dType` com 16 e
`BrushShape` com 14. [EV-0020]

DESCONHECIDO. O valor numerico de cada membro. A tabela de constantes existe no
ficheiro mas o provider nao a expoe, e a ordem de declaracao dos membros nao
garante os valores. O que se tentou: ler a tabela de constantes, que precisa do
mesmo alinhamento descrito mais acima. O que falta: um extrator de constantes que
aplique a convencao de indices ja determinada. [EV-0020]

INFERIDO. A numeracao comeca em zero e segue a ordem de declaracao, porque e o
que o compilador de metadados faz e porque nenhum membro tem valor explicito
neste assembly. Esta leitura serve para implementar as enumeracoes, nao para
descrever o formato em disco. [EV-0020]

OBSERVADO. Ha 40 delegados. Todos tem construtor de dois parametros, um `object`
e um `IntPtr`, que e a assinatura de um delegate gerenciado, e um metodo
`Invoke` com a assinatura real do evento. [EV-0021]


## Tipos de apresentacao

Estes tipos tem marca `UI`. Viram QML ou um controlador, e o motor nao deve depender deles.

| Tipo | Marca | Razao |
| --- | --- | --- |
| `CoreEngine.HelpContextChangedHandler` | `UI` | delegado do servico de ajuda |
| `CoreEngine.HelpId` | `UI` | identifica um contexto de ajuda, cujo conteudo e da Microsoft |
| `CoreEngine.IHelpService` | `UI` | o conteudo da ajuda sao recursos da Microsoft, que a versao Linux substitui |
| `CoreEngine.IMaterialPreviewGenerator` | `UI` | produz e atualiza fontes de imagem do XAML |

Os tipos do motor que recebem ou devolvem um objeto de XAML continuam marcados `nucleo`, porque o objeto e uma costura e nao a camada de apresentacao. Sao eles: `ICanvasService`, `IColorPipetteTool`, `IToolsService`, `IFileManager` e `IExport2DSession`. [EV-0027]

## Fora de ambito

Estes tipos ficam de fora da versao Linux. A razao vem dos limites do
projeto, que excluem a experiencia online, a protecao empresarial e o
diagnostico. As assinaturas estao em `work/raw/EV-0029.txt`.

| Tipo | Marca | Razao |
| --- | --- | --- |
| `CoreEngine.AppProtectionStatus` | `fora de ambito` | estado de protecao empresarial |
| `CoreEngine.AppProtectionStatusChangedHandler` | `fora de ambito` | delegado de protecao empresarial |
| `CoreEngine.IEdpService` | `fora de ambito` | servico de protecao de dados da empresa |
| `CoreEngine.IMemoryReporterService` | `fora de ambito` | diagnostico de memoria |
| `CoreEngine.LandingPageData` | `fora de ambito` | pagina de apresentacao remota |
| `CoreEngine.MemoryReporterService` | `fora de ambito` | diagnostico de memoria |
| `CoreEngine.SecondaryChallengeData` | `fora de ambito` | desafios do ecra inicial |
| `CoreEngine.StartScreenData` | `fora de ambito` | conteudo remoto do ecra inicial |
| `CoreEngine.StartScreenServiceProvider` | `fora de ambito` | fornece conteudo remoto do ecra inicial |
| `CoreEngine.StaticHeroData` | `fora de ambito` | conteudo remoto do ecra inicial |
| `CoreEngine.VideoHeroData` | `fora de ambito` | conteudo remoto do ecra inicial |

As interfaces auxiliares com prefixo `__I` destes tipos herdam a marca do tipo a que pertencem.

OBSERVADO. Tres destes tipos sao referenciados por contratos de ambito normal, portanto nao ficam isolados. `IModelCore` expoe duas propriedades cujo tipo esta fora de ambito: `EdpService`, que devolve `IEdpService`, e `MemoryReporterService`, que devolve `IMemoryReporterService`. E `ExportSessionFactory.CreateExportVideoSession` recebe `IEdpService` entre os seus oito parametros. `LandingPageData` e so referenciada por `StartScreenData`, que tambem esta fora de ambito. [EV-0029]

INFERIDO. Retirar estas pecas na versao Linux encolhe o contrato de `IModelCore` em duas propriedades e o de `ExportSessionFactory` em um parametro, e mais nada. Como sao acessos por propriedade e nao heranca, nenhuma outra interface fica obrigada a mudar. [EV-0029]

## Inventario por tipo

Uma tabela por tipo, com todos os membros na ordem de declaracao dos metadados. O estado e OBSERVADO para tudo o que e nome, assinatura ou ordem. A marca de ambito segue o criterio declarado acima.

### Namespace CoreEngine

#### CoreEngine.ImageSizeInterop

Marca `nucleo`. Forma: final, estrutura. 0 metodos, 2 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.ValueType`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `width` | campo | `uint32` |
| 2 | `height` | campo | `uint32` |

#### CoreEngine.IRenderTarget

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetDirtyRect` | metodo | `void` (Windows.Foundation.Rect) |
| 2 | `PrepareRenderTargetView` | metodo | `void` |
| 3 | `EndRenderTargetView` | metodo | `void` |
| 4 | `Clear` | metodo | `void` (float32, float32, float32, float32) |
| 5 | `GetLastFrameDuration` | metodo | `float32` |
| 6 | `GetSize` | metodo | `Windows.Foundation.Size` |

#### CoreEngine.ToolSelectEvent

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ISelectableTool) |

#### CoreEngine.ISelectableTool

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_OnSelected` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ToolSelectEvent) |
| 2 | `remove_OnSelected` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_OnDeselected` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ToolSelectEvent) |
| 4 | `remove_OnDeselected` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `get_Selected` | propriedade | `bool` |
| 6 | `set_Selected` | metodo | `void` (bool) |

#### CoreEngine.IPaintToolConfig

Marca `nucleo`. Forma: interface, abstrata. 17 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Initialize` | metodo | `void` |
| 2 | `SetBrushSize` | metodo | `void` (float32) |
| 3 | `GetBrushSize` | metodo | `float32` |
| 4 | `GetToolType` | metodo | `CoreEngine.PaintToolType` |
| 5 | `GetObjectType` | metodo | `CommonUtils.ObjectType` |
| 6 | `GetMinSize` | metodo | `float32` |
| 7 | `GetMaxSize` | metodo | `float32` |
| 8 | `GetSolidColor` | metodo | `Windows.UI.Color` |
| 9 | `LoadSolidColor` | metodo | `void` (Windows.UI.Color) |
| 10 | `ButtonTypeSupported` | metodo | `bool` (CommonUtils.PointerButtonType) |
| 11 | `GetSupportsOpacity` | metodo | `bool` |
| 12 | `GetOpacity` | metodo | `int32` |
| 13 | `SetOpacity` | metodo | `void` (int32) |
| 14 | `GetSupportsSpecularColor` | metodo | `bool` |
| 15 | `GetSpecularColor` | metodo | `Windows.UI.Color` |
| 16 | `LoadSpecularColor` | metodo | `void` (Windows.UI.Color) |
| 17 | `GetSupportsSizeAdjustment` | metodo | `bool` |

#### CoreEngine.IPaintToolCommands

Marca `nucleo`. Forma: interface, abstrata. 8 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `StartStroke` | metodo | `void` (CommonUtils.PointerData) |
| 2 | `DrawStroke` | metodo | `void` (CommonUtils.PointerData) |
| 3 | `EndStroke` | metodo | `void` (CommonUtils.PointerData) |
| 4 | `DrawLine` | metodo | `void` (CoreEngine.LineType, Windows.Foundation.Point, Windows.Foundation.Point) |
| 5 | `EndDrawLine` | metodo | `void` |
| 6 | `DrawShape` | metodo | `void` (CoreEngine.ShapeType, Windows.Foundation.Rect, float32) |
| 7 | `EndDrawShape` | metodo | `void` |
| 8 | `CancelDraw` | metodo | `void` |

#### CoreEngine.CursorHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (int32) |

#### CoreEngine.ISystemCursorTool

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetCursorHandler` | metodo | `void` (CoreEngine.CursorHandler) |

#### CoreEngine.IPaintTool

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`, `CoreEngine.IPaintToolConfig`, `CoreEngine.IPaintToolCommands`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `PostTicks` | metodo | `void` |

#### CoreEngine.ITweakableToolParameter

Marca `nucleo`. Forma: interface, abstrata. 5 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_Name` | propriedade | `string` |
| 2 | `get_Min` | propriedade | `float32` |
| 3 | `get_Max` | propriedade | `float32` |
| 4 | `get_Value` | propriedade | `float32` |
| 5 | `set_Value` | metodo | `void` (float32) |

#### CoreEngine.ITweakableTool

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_Parameters` | propriedade | `Windows.Foundation.Collections.IVectorView`1<CoreEngine.ITweakableToolParameter>` |

#### CoreEngine.__ISaveChoicePublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 8 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ExtensionName` | propriedade | `string` |
| 2 | `set_ExtensionName` | metodo | `void` (string) |
| 3 | `get_DisplayFriendlyName` | propriedade | `string` |
| 4 | `set_DisplayFriendlyName` | metodo | `void` (string) |
| 5 | `get_Extensions` | propriedade | `Windows.Foundation.Collections.IVector`1<string>` |
| 6 | `set_Extensions` | metodo | `void` (Windows.Foundation.Collections.IVector`1<string>) |
| 7 | `get_FileType` | propriedade | `CoreEngine.FileType` |
| 8 | `set_FileType` | metodo | `void` (CoreEngine.FileType) |

#### CoreEngine.__ISaveChoiceFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.SaveChoice` (string, string, Windows.Foundation.Collections.IVector`1<string>, CoreEngine.FileType) |

#### CoreEngine.SaveChoice

Marca `nucleo`. Forma: final. 9 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__ISaveChoicePublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (string, string, Windows.Foundation.Collections.IVector`1<string>, CoreEngine.FileType) |
| 2 | `get_ExtensionName` | propriedade | `string` |
| 3 | `set_ExtensionName` | metodo | `void` (string) |
| 4 | `get_DisplayFriendlyName` | propriedade | `string` |
| 5 | `set_DisplayFriendlyName` | metodo | `void` (string) |
| 6 | `get_Extensions` | propriedade | `Windows.Foundation.Collections.IVector`1<string>` |
| 7 | `set_Extensions` | metodo | `void` (Windows.Foundation.Collections.IVector`1<string>) |
| 8 | `get_FileType` | propriedade | `CoreEngine.FileType` |
| 9 | `set_FileType` | metodo | `void` (CoreEngine.FileType) |

#### CoreEngine.__IFileDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_Name` | propriedade | `string` |
| 2 | `get_Path` | propriedade | `string` |
| 3 | `get_FileType` | propriedade | `string` |

#### CoreEngine.__IFileDataFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.FileData` (Windows.Storage.StorageFile) |

#### CoreEngine.FileData

Marca `nucleo`. Forma: final. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IFileDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (Windows.Storage.StorageFile) |
| 2 | `get_Name` | propriedade | `string` |
| 3 | `get_Path` | propriedade | `string` |
| 4 | `get_FileType` | propriedade | `string` |

#### CoreEngine.ISupportedFileTypeChecker

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetFileType` | metodo | `CoreEngine.FileType` (string) |
| 2 | `PopulateFormatList` | metodo | `void` (CoreEngine.FileType, Windows.Foundation.Collections.IVector`1<string>, CoreEngine.FileOperationType) |
| 3 | `IsBlockedFileType` | metodo | `bool` (string, CoreEngine.FileOperationType) |
| 4 | `FileTypeSupportsTransparency` | metodo | `bool` (string) |

#### CoreEngine.IFileManager

Marca `nucleo`. Forma: interface, abstrata. 37 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_LoadedFileStateChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_LoadedFileStateChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `get_DefaultFileName` | propriedade | `string` |
| 4 | `get_CurrentFileName` | propriedade | `string` |
| 5 | `get_HasFile` | propriedade | `bool` |
| 6 | `get_CurrentFileData` | propriedade | `CoreEngine.FileData` |
| 7 | `get_CurrentFileNeedsToBeSaved` | propriedade | `bool` |
| 8 | `get_TypeChecker` | propriedade | `CoreEngine.ISupportedFileTypeChecker` |
| 9 | `get_CurrentSessionIsEmpty` | propriedade | `bool` |
| 10 | `Save` | metodo | `Windows.Foundation.IAsyncAction` |
| 11 | `SaveAs` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 12 | `ExportAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 13 | `CaptureSceneCurrentView` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 14 | `SaveProjectAsPaintFile` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 15 | `SaveProjectAsCheckpoint` | metodo | `Windows.Foundation.IAsyncAction` (string) |
| 16 | `CaptureSceneDefaultView` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 17 | `Load` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile, bool, bool) |
| 18 | `Share` | metodo | `Windows.Foundation.IAsyncAction` (string, string) |
| 19 | `Print` | metodo | `Windows.Foundation.IAsyncAction` (string) |
| 20 | `Print3D` | metodo | `Windows.Foundation.IAsyncAction` (string, string) |
| 21 | `CreateNewAsync` | metodo | `Windows.Foundation.IAsyncAction` |
| 22 | `GetSavePreview` | metodo | `Windows.Foundation.IAsyncOperation`1<Windows.UI.Xaml.Media.Imaging.WriteableBitmap>` (string, bool, int32, int32) |
| 23 | `GetPreviewSizeinBytesAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<int32>` (Windows.UI.Xaml.Media.Imaging.WriteableBitmap, string) |
| 24 | `ExportFromWriteableBitmap` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile, Windows.UI.Xaml.Media.Imaging.WriteableBitmap) |
| 25 | `IsFileTypeSupportedForSave` | metodo | `bool` (string) |
| 26 | `IsFileTypeSupportedForOpen` | metodo | `bool` (string) |
| 27 | `IsFileTypeSupportedForOpen2D` | metodo | `bool` (string) |
| 28 | `DoesFileSupportTransparency` | metodo | `bool` (string) |
| 29 | `CheckSceneAgainstCurrentFileType` | metodo | `bool` |
| 30 | `GetCurrentFileType` | metodo | `CoreEngine.FileType` |
| 31 | `SceneContains3dContent` | metodo | `bool` |
| 32 | `SceneContainsMinecraftContent` | metodo | `bool` |
| 33 | `PopulateSaveChoicesList` | metodo | `void` (CoreEngine.FileType, Windows.Foundation.Collections.IMap`2<string, Windows.Foundation.Collections.IVector`1<string>>, Windows.Foundation.Collections.IVector`1<CoreEngine.SaveChoice>) |
| 34 | `PopulateCompatible2DSaveChoicesList` | metodo | `void` (CoreEngine.FileType, Windows.Foundation.Collections.IMap`2<string, Windows.Foundation.Collections.IVector`1<string>>, Windows.Foundation.Collections.IVector`1<CoreEngine.SaveChoice>, bool) |
| 35 | `PopulateOpenFilterList` | metodo | `void` (CoreEngine.FileType, Windows.Foundation.Collections.IVector`1<string>) |
| 36 | `GetAvailableSaveChoices` | metodo | `Windows.Foundation.Collections.IVector`1<CoreEngine.SaveChoice>` (CoreEngine.FileType) |
| 37 | `GetSaveChoice` | metodo | `CoreEngine.SaveChoice` (string) |

#### CoreEngine.AppProtectionStatusChangedHandler

Marca `fora de ambito`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.AppProtectionStatus, CoreEngine.AppProtectionStatus) |

#### CoreEngine.IEdpService

Marca `fora de ambito`. Forma: interface, abstrata. 15 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_AppProtectionStatusChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.AppProtectionStatusChangedHandler) |
| 2 | `remove_AppProtectionStatusChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `NewDocumentCreatedAsync` | metodo | `Windows.Foundation.IAsyncAction` |
| 4 | `SetProtectionLevelToPersonalAsync` | metodo | `Windows.Foundation.IAsyncAction` |
| 5 | `FileOpenedAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile, bool, bool) |
| 6 | `FileCreatedAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 7 | `ApplyProtectionToFileAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 8 | `DataImportedFromInternalClipboardAsync` | metodo | `Windows.Foundation.IAsyncAction` (CoreEngine.IClipboardData) |
| 9 | `DataImportedAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.ApplicationModel.DataTransfer.DataPackageView) |
| 10 | `RequestPersonalAccessForCurrentWorkAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<bool>` |
| 11 | `RequestAccessForFileAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<bool>` (Windows.Storage.StorageFile, bool) |
| 12 | `CanDisplayFileInCurrentStateAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<bool>` (Windows.Storage.StorageFile) |
| 13 | `GetCurrentProtectionMode` | metodo | `CoreEngine.AppProtectionStatus` |
| 14 | `GetCurrentEnterpriseId` | metodo | `string` |
| 15 | `ThrowLastStateChangeEncounteredErrorAndReset` | metodo | `void` |

#### CoreEngine.IDocumentManager

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.MediumType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `VirginSurface` | campo | `CoreEngine.MediumType` |
| 3 | `OilMedium` | campo | `CoreEngine.MediumType` |
| 4 | `PencilMedium` | campo | `CoreEngine.MediumType` |
| 5 | `WatercolorsMedium` | campo | `CoreEngine.MediumType` |
| 6 | `MultiMedium` | campo | `CoreEngine.MediumType` |
| 7 | `Count` | campo | `CoreEngine.MediumType` |

#### CoreEngine.ArtworkVersion

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Unknown` | campo | `CoreEngine.ArtworkVersion` |
| 3 | `First` | campo | `CoreEngine.ArtworkVersion` |
| 4 | `LegacyFolder` | campo | `CoreEngine.ArtworkVersion` |
| 5 | `FPP` | campo | `CoreEngine.ArtworkVersion` |
| 6 | `FPPX` | campo | `CoreEngine.ArtworkVersion` |
| 7 | `Current` | campo | `CoreEngine.ArtworkVersion` |

#### CoreEngine.PhoneArtworkVersion

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Unknown` | campo | `CoreEngine.PhoneArtworkVersion` |
| 3 | `Rotated` | campo | `CoreEngine.PhoneArtworkVersion` |
| 4 | `Onedrive` | campo | `CoreEngine.PhoneArtworkVersion` |
| 5 | `DrawingSurface` | campo | `CoreEngine.PhoneArtworkVersion` |
| 6 | `UniversalApp` | campo | `CoreEngine.PhoneArtworkVersion` |
| 7 | `Current` | campo | `CoreEngine.PhoneArtworkVersion` |

#### CoreEngine.PencilHardness

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 13 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `PencilHardness4B` | campo | `CoreEngine.PencilHardness` |
| 3 | `PencilHardness3B` | campo | `CoreEngine.PencilHardness` |
| 4 | `PencilHardness2B` | campo | `CoreEngine.PencilHardness` |
| 5 | `PencilHardnessB` | campo | `CoreEngine.PencilHardness` |
| 6 | `PencilHardnessHB` | campo | `CoreEngine.PencilHardness` |
| 7 | `PencilHardnessF` | campo | `CoreEngine.PencilHardness` |
| 8 | `PencilHardnessH` | campo | `CoreEngine.PencilHardness` |
| 9 | `PencilHardness2H` | campo | `CoreEngine.PencilHardness` |
| 10 | `PencilHardness3H` | campo | `CoreEngine.PencilHardness` |
| 11 | `PencilHardness4H` | campo | `CoreEngine.PencilHardness` |
| 12 | `PencilHardnessMin` | campo | `CoreEngine.PencilHardness` |
| 13 | `PencilHardnessMax` | campo | `CoreEngine.PencilHardness` |

#### CoreEngine.BrushShape

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 15 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Round` | campo | `CoreEngine.BrushShape` |
| 3 | `Round2` | campo | `CoreEngine.BrushShape` |
| 4 | `Flat` | campo | `CoreEngine.BrushShape` |
| 5 | `Flat2` | campo | `CoreEngine.BrushShape` |
| 6 | `Fan` | campo | `CoreEngine.BrushShape` |
| 7 | `Filbert` | campo | `CoreEngine.BrushShape` |
| 8 | `Filbert2` | campo | `CoreEngine.BrushShape` |
| 9 | `Oddy` | campo | `CoreEngine.BrushShape` |
| 10 | `Bubbles` | campo | `CoreEngine.BrushShape` |
| 11 | `Rigger` | campo | `CoreEngine.BrushShape` |
| 12 | `Rigger2` | campo | `CoreEngine.BrushShape` |
| 13 | `RoundSoft` | campo | `CoreEngine.BrushShape` |
| 14 | `Wash` | campo | `CoreEngine.BrushShape` |
| 15 | `Wash2` | campo | `CoreEngine.BrushShape` |

#### CoreEngine.BrushModelMode

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Normal` | campo | `CoreEngine.BrushModelMode` |
| 3 | `Mesh` | campo | `CoreEngine.BrushModelMode` |

#### CoreEngine.PaintToolType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 21 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `OilBrush` | campo | `CoreEngine.PaintToolType` |
| 3 | `Pastel` | campo | `CoreEngine.PaintToolType` |
| 4 | `Smudger` | campo | `CoreEngine.PaintToolType` |
| 5 | `Eraser` | campo | `CoreEngine.PaintToolType` |
| 6 | `GraphitePencil` | campo | `CoreEngine.PaintToolType` |
| 7 | `GraphiteStick` | campo | `CoreEngine.PaintToolType` |
| 8 | `FeltPen` | campo | `CoreEngine.PaintToolType` |
| 9 | `Calligraphy` | campo | `CoreEngine.PaintToolType` |
| 10 | `EyeDropper` | campo | `CoreEngine.PaintToolType` |
| 11 | `PixelPen` | campo | `CoreEngine.PaintToolType` |
| 12 | `SprayCan` | campo | `CoreEngine.PaintToolType` |
| 13 | `Shape` | campo | `CoreEngine.PaintToolType` |
| 14 | `Fill` | campo | `CoreEngine.PaintToolType` |
| 15 | `SolidColor` | campo | `CoreEngine.PaintToolType` |
| 16 | `Watercolor` | campo | `CoreEngine.PaintToolType` |
| 17 | `Marker` | campo | `CoreEngine.PaintToolType` |
| 18 | `Simple3dBrush` | campo | `CoreEngine.PaintToolType` |
| 19 | `Sticker` | campo | `CoreEngine.PaintToolType` |
| 20 | `Crayon` | campo | `CoreEngine.PaintToolType` |
| 21 | `None` | campo | `CoreEngine.PaintToolType` |

#### CoreEngine.StreakProfile

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `WithoutStreak` | campo | `CoreEngine.StreakProfile` |
| 3 | `WithStreak` | campo | `CoreEngine.StreakProfile` |

#### CoreEngine.ImportFilter

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 4 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `None` | campo | `CoreEngine.ImportFilter` |
| 3 | `OilDaub` | campo | `CoreEngine.ImportFilter` |
| 4 | `OilDaubRealTime` | campo | `CoreEngine.ImportFilter` |

#### CoreEngine.FilterType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 6 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `EdgeDetection` | campo | `CoreEngine.FilterType` |
| 3 | `Sketch` | campo | `CoreEngine.FilterType` |
| 4 | `SketchQuickNDirty` | campo | `CoreEngine.FilterType` |
| 5 | `OilWithTexture` | campo | `CoreEngine.FilterType` |
| 6 | `WetOil` | campo | `CoreEngine.FilterType` |

#### CoreEngine.RotationDirection

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `None` | campo | `CoreEngine.RotationDirection` |
| 3 | `Left` | campo | `CoreEngine.RotationDirection` |
| 4 | `Right` | campo | `CoreEngine.RotationDirection` |
| 5 | `Flip` | campo | `CoreEngine.RotationDirection` |

#### CoreEngine.ExportImageFormat

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 6 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `ImageFormat_PNG` | campo | `CoreEngine.ExportImageFormat` |
| 3 | `ImageFormat_JPG` | campo | `CoreEngine.ExportImageFormat` |
| 4 | `ImageFormat_BMP` | campo | `CoreEngine.ExportImageFormat` |
| 5 | `ImageFormat_GIF` | campo | `CoreEngine.ExportImageFormat` |
| 6 | `ImageFormat_TIFF` | campo | `CoreEngine.ExportImageFormat` |

#### CoreEngine.ShapeType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 26 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Undefined` | campo | `CoreEngine.ShapeType` |
| 3 | `Rectangle` | campo | `CoreEngine.ShapeType` |
| 4 | `Circle` | campo | `CoreEngine.ShapeType` |
| 5 | `Diamond` | campo | `CoreEngine.ShapeType` |
| 6 | `Pentagon` | campo | `CoreEngine.ShapeType` |
| 7 | `Hexagon` | campo | `CoreEngine.ShapeType` |
| 8 | `Triangle` | campo | `CoreEngine.ShapeType` |
| 9 | `RightTriangle` | campo | `CoreEngine.ShapeType` |
| 10 | `Arrow` | campo | `CoreEngine.ShapeType` |
| 11 | `FourPointStar` | campo | `CoreEngine.ShapeType` |
| 12 | `FivePointStar` | campo | `CoreEngine.ShapeType` |
| 13 | `SixPointStar` | campo | `CoreEngine.ShapeType` |
| 14 | `Heart` | campo | `CoreEngine.ShapeType` |
| 15 | `Lightning` | campo | `CoreEngine.ShapeType` |
| 16 | `RoundRectangle` | campo | `CoreEngine.ShapeType` |
| 17 | `CheckMark` | campo | `CoreEngine.ShapeType` |
| 18 | `Capsule` | campo | `CoreEngine.ShapeType` |
| 19 | `PointedArrow` | campo | `CoreEngine.ShapeType` |
| 20 | `HalfArc` | campo | `CoreEngine.ShapeType` |
| 21 | `MultiPointStar` | campo | `CoreEngine.ShapeType` |
| 22 | `SpeechBubble` | campo | `CoreEngine.ShapeType` |
| 23 | `ThoughtBubble` | campo | `CoreEngine.ShapeType` |
| 24 | `Cross` | campo | `CoreEngine.ShapeType` |
| 25 | `Moon` | campo | `CoreEngine.ShapeType` |
| 26 | `Banner` | campo | `CoreEngine.ShapeType` |

#### CoreEngine.LineType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Undefined` | campo | `CoreEngine.LineType` |
| 3 | `Straight` | campo | `CoreEngine.LineType` |
| 4 | `Curve` | campo | `CoreEngine.LineType` |
| 5 | `Polygon` | campo | `CoreEngine.LineType` |

#### CoreEngine.StickerType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Undefined` | campo | `CoreEngine.StickerType` |
| 3 | `Preset` | campo | `CoreEngine.StickerType` |
| 4 | `Line` | campo | `CoreEngine.StickerType` |
| 5 | `Shape` | campo | `CoreEngine.StickerType` |
| 6 | `Texture` | campo | `CoreEngine.StickerType` |
| 7 | `Custom` | campo | `CoreEngine.StickerType` |

#### CoreEngine.Shape3dType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 17 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Cube` | campo | `CoreEngine.Shape3dType` |
| 3 | `Sphere` | campo | `CoreEngine.Shape3dType` |
| 4 | `Cylinder` | campo | `CoreEngine.Shape3dType` |
| 5 | `Capsule` | campo | `CoreEngine.Shape3dType` |
| 6 | `Torus` | campo | `CoreEngine.Shape3dType` |
| 7 | `Cone` | campo | `CoreEngine.Shape3dType` |
| 8 | `Pipe` | campo | `CoreEngine.Shape3dType` |
| 9 | `Hemisphere` | campo | `CoreEngine.Shape3dType` |
| 10 | `QuarterTorus` | campo | `CoreEngine.Shape3dType` |
| 11 | `Pyramid` | campo | `CoreEngine.Shape3dType` |
| 12 | `Woman` | campo | `CoreEngine.Shape3dType` |
| 13 | `Man` | campo | `CoreEngine.Shape3dType` |
| 14 | `Fish` | campo | `CoreEngine.Shape3dType` |
| 15 | `Dog` | campo | `CoreEngine.Shape3dType` |
| 16 | `Cat` | campo | `CoreEngine.Shape3dType` |
| 17 | `Shape3dCount` | campo | `CoreEngine.Shape3dType` |

#### CoreEngine.FileType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 6 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Image` | campo | `CoreEngine.FileType` |
| 3 | `Model3D` | campo | `CoreEngine.FileType` |
| 4 | `Paint` | campo | `CoreEngine.FileType` |
| 5 | `Video` | campo | `CoreEngine.FileType` |
| 6 | `Unsupported` | campo | `CoreEngine.FileType` |

#### CoreEngine.FileOperationType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Import` | campo | `CoreEngine.FileOperationType` |
| 3 | `Export` | campo | `CoreEngine.FileOperationType` |

#### CoreEngine.AppProtectionStatus

Marca `fora de ambito`. Forma: final, enumeracao. 0 metodos, 6 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Unknown` | campo | `CoreEngine.AppProtectionStatus` |
| 3 | `Personal` | campo | `CoreEngine.AppProtectionStatus` |
| 4 | `Enterprise` | campo | `CoreEngine.AppProtectionStatus` |
| 5 | `Revoked` | campo | `CoreEngine.AppProtectionStatus` |
| 6 | `Other` | campo | `CoreEngine.AppProtectionStatus` |

#### CoreEngine.IFillBucketToolConfig

Marca `nucleo`. Forma: interface, abstrata. 13 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetFillType` | metodo | `void` (CoreEngine.FillBucketType) |
| 2 | `GetFillType` | metodo | `CoreEngine.FillBucketType` |
| 3 | `SetTolerance` | metodo | `void` (float32) |
| 4 | `GetTolerance` | metodo | `float32` |
| 5 | `SetEdgeTolerance` | metodo | `void` (float32) |
| 6 | `GetEdgeTolerance` | metodo | `float32` |
| 7 | `SetAngleLimit` | metodo | `void` (uint32) |
| 8 | `GetAngleLimit` | metodo | `uint32` |
| 9 | `GetSolidColor` | metodo | `Windows.UI.Color` |
| 10 | `LoadSolidColor` | metodo | `void` (Windows.UI.Color) |
| 11 | `GetSupportsSpecularColor` | metodo | `bool` |
| 12 | `GetSpecularColor` | metodo | `Windows.UI.Color` |
| 13 | `LoadSpecularColor` | metodo | `void` (Windows.UI.Color) |

#### CoreEngine.IFillBucketTool

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`, `CoreEngine.IFillBucketToolConfig`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Interact` | metodo | `void` (Windows.Foundation.Point) |
| 2 | `CancelColorTimeoutWorkaround` | metodo | `void` |

#### CoreEngine.IClipboardData

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_EnterpriseId` | propriedade | `string` |
| 2 | `get_ActivityId` | propriedade | `string` |

#### CoreEngine.__IClipboardBitmapDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetRandomAccessStream` | metodo | `Windows.Storage.Streams.IRandomAccessStream` |

#### CoreEngine.__IClipboardBitmapDataFactory

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.ClipboardBitmapData` (Windows.Storage.Streams.IRandomAccessStream, string) |
| 2 | `CreateInstance` | metodo | `CoreEngine.ClipboardBitmapData` (Windows.Storage.Streams.IRandomAccessStream, string, string) |

#### CoreEngine.ClipboardBitmapData

Marca `nucleo`. Forma: final. 5 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboardBitmapDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (Windows.Storage.Streams.IRandomAccessStream, string, string) |
| 2 | `.ctor` | construtor | `void` (Windows.Storage.Streams.IRandomAccessStream, string) |
| 3 | `get_EnterpriseId` | propriedade | `string` |
| 4 | `get_ActivityId` | propriedade | `string` |
| 5 | `GetRandomAccessStream` | metodo | `Windows.Storage.Streams.IRandomAccessStream` |

#### CoreEngine.__IClipboardDocumentTextureDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ConvertToClipboardBitmapData` | metodo | `CoreEngine.ClipboardBitmapData` |

#### CoreEngine.ClipboardDocumentTextureData

Marca `nucleo`. Forma: final. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboardDocumentTextureDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ConvertToClipboardBitmapData` | metodo | `CoreEngine.ClipboardBitmapData` |
| 2 | `get_EnterpriseId` | propriedade | `string` |
| 3 | `get_ActivityId` | propriedade | `string` |

#### CoreEngine.__ITextTextureDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_TextureRect` | propriedade | `Windows.Foundation.Rect` |
| 2 | `get_Texture` | propriedade | `Windows.Storage.Streams.IBuffer` |

#### CoreEngine.__ITextTextureDataFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.TextTextureData` (Windows.Foundation.Rect, Windows.Storage.Streams.IBuffer) |

#### CoreEngine.TextTextureData

Marca `nucleo`. Forma: final. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__ITextTextureDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (Windows.Foundation.Rect, Windows.Storage.Streams.IBuffer) |
| 2 | `get_TextureRect` | propriedade | `Windows.Foundation.Rect` |
| 3 | `get_Texture` | propriedade | `Windows.Storage.Streams.IBuffer` |

#### CoreEngine.GlyphsUpdatedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ITextOperation) |

#### CoreEngine.UnsupportedFontChangedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ITextOperation, string) |

#### CoreEngine.ITextOperation

Marca `nucleo`. Forma: interface, abstrata. 37 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ToggleGrid` | metodo | `void` (bool) |
| 2 | `ApplyRollRotation` | metodo | `void` (float32) |
| 3 | `BeginTranslation` | metodo | `void` |
| 4 | `TranslateXY` | metodo | `void` (float32, float32, bool) |
| 5 | `EndTranslation` | metodo | `void` |
| 6 | `BeginScale` | metodo | `void` (CommonUtils.AnchorType) |
| 7 | `ScaleCumulative` | metodo | `void` (float32, float32, bool) |
| 8 | `EndScale` | metodo | `void` |
| 9 | `SetupTextboxByScreenPoint` | metodo | `void` (float32, float32, bool) |
| 10 | `SetDimensionAndMoveTextBoxCenter` | metodo | `void` (float32, float32) |
| 11 | `get_Dimension` | propriedade | `Windows.Foundation.Size` |
| 12 | `set_Dimension` | metodo | `void` (Windows.Foundation.Size) |
| 13 | `get_CanvasSpaceUnzoomedDimension` | propriedade | `Windows.Foundation.Size` |
| 14 | `get_ProjectionMatrix` | propriedade | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 15 | `get_TextureData` | propriedade | `CoreEngine.TextTextureData` |
| 16 | `set_TextureData` | metodo | `void` (CoreEngine.TextTextureData) |
| 17 | `get_TextureRotation` | propriedade | `float32` |
| 18 | `set_TextureRotation` | metodo | `void` (float32) |
| 19 | `add_TextAreaChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 20 | `remove_TextAreaChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 21 | `get_Text3dGlyphStates` | propriedade | `CommonUtils.Text3dGlyphStateCollectionCX` |
| 22 | `set_Text3dGlyphStates` | metodo | `void` (CommonUtils.Text3dGlyphStateCollectionCX) |
| 23 | `add_GlyphStatesChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 24 | `remove_GlyphStatesChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 25 | `add_GlyphsUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.GlyphsUpdatedEventHandler) |
| 26 | `remove_GlyphsUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 27 | `add_GlyphGenerationCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.GlyphsUpdatedEventHandler) |
| 28 | `remove_GlyphGenerationCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 29 | `add_UnsupportedFontChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.UnsupportedFontChangedEventHandler) |
| 30 | `remove_UnsupportedFontChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 31 | `add_ProjectionMatrixChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 32 | `remove_ProjectionMatrixChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 33 | `add_DimensionChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 34 | `remove_DimensionChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 35 | `HasGlyphGenerationPending` | metodo | `bool` |
| 36 | `GetSceneNodeId` | metodo | `uint64` |
| 37 | `ContainsVisibleCharacters` | metodo | `bool` |

#### CoreEngine.ITextOperationBatch

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `AddOperation` | metodo | `void` (CoreEngine.ITextOperation) |
| 2 | `Complete` | metodo | `void` |
| 3 | `Cancel` | metodo | `void` |
| 4 | `get_SelectOnComplete` | propriedade | `bool` |
| 5 | `set_SelectOnComplete` | metodo | `void` (bool) |
| 6 | `get_Operations` | propriedade | `Windows.Foundation.Collections.IVectorView`1<CoreEngine.ITextOperation>` |

#### CoreEngine.ITextTool

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateTextOperation` | metodo | `CoreEngine.ITextOperation` |
| 2 | `CommitText` | metodo | `void` (CoreEngine.ITextOperation) |
| 3 | `CancelText` | metodo | `void` (CoreEngine.ITextOperation) |
| 4 | `GetCanvasScreenSpace` | metodo | `Windows.Foundation.Rect` |
| 5 | `GetCanvasPosition` | metodo | `Windows.Foundation.Point` |
| 6 | `SetSelectionFromEditObject` | metodo | `void` |

#### CoreEngine.ISelectionService

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_SelectionChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_SelectionChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `ContainsSelectionCapability` | metodo | `bool` (CommonUtils.SelectionCapability) |
| 4 | `get_SelectionEmpty` | propriedade | `bool` |

#### CoreEngine.ICanvasNotifyUpdate

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `NotifyUpdatePreview` | metodo | `void` |
| 2 | `NotifyCommitPreview` | metodo | `void` |

#### CoreEngine.ICanvasService

Marca `nucleo`. Forma: interface, abstrata. 36 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ICanvasNotifyUpdate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_IsCanvasVisible` | propriedade | `bool` |
| 2 | `set_IsCanvasVisible` | metodo | `void` (bool) |
| 3 | `get_IsCanvasTransparent` | propriedade | `bool` |
| 4 | `set_IsCanvasTransparent` | metodo | `void` (bool) |
| 5 | `get_UseNativeResolutionRendering` | propriedade | `bool` |
| 6 | `set_UseNativeResolutionRendering` | metodo | `void` (bool) |
| 7 | `get_RenderingEnabled` | propriedade | `bool` |
| 8 | `set_RenderingEnabled` | metodo | `void` (bool) |
| 9 | `get_CanvasSize` | propriedade | `Windows.Foundation.Size` |
| 10 | `SetUpRenderTargets` | metodo | `void` (Windows.UI.Xaml.Controls.SwapChainPanel) |
| 11 | `InitializeRenderTargets` | metodo | `void` (CoreEngine.IRenderTarget, bool) |
| 12 | `RenderSurface` | metodo | `void` |
| 13 | `OnSwapChainSizeChanged` | metodo | `void` (object, Windows.UI.Xaml.SizeChangedEventArgs) |
| 14 | `add_OnSurfaceRendered` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 15 | `remove_OnSurfaceRendered` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 16 | `add_NewDocumentLoaded` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 17 | `remove_NewDocumentLoaded` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 18 | `add_CanvasVisibilityChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 19 | `remove_CanvasVisibilityChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 20 | `add_CanvasTransparencyChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 21 | `remove_CanvasTransparencyChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 22 | `UpdatePanTranslation` | metodo | `void` (Windows.Foundation.Point, float32) |
| 23 | `UpdateHorizontalScroll` | metodo | `void` (float64) |
| 24 | `UpdateVerticalScroll` | metodo | `void` (float64) |
| 25 | `GetViewPositionRatio` | metodo | `Windows.Foundation.Point` |
| 26 | `GetCanvasSize` | metodo | `Windows.Foundation.Size` |
| 27 | `GetHorizontalViewPercentage` | metodo | `float64` |
| 28 | `GetVerticalViewPercentage` | metodo | `float64` |
| 29 | `GetZoomScale` | metodo | `float32` |
| 30 | `GetLogicalDisplayScale` | metodo | `float32` |
| 31 | `SnapViewToWholeDocument` | metodo | `void` (bool) |
| 32 | `SnapViewToCanvasRect` | metodo | `void` (Windows.Foundation.Rect, bool) |
| 33 | `ViewReady` | metodo | `void` |
| 34 | `GetIsViewReady` | metodo | `bool` |
| 35 | `SetEngineJSONConfig` | metodo | `void` (string) |
| 36 | `ForceRedraw` | metodo | `void` |

#### CoreEngine.__IAnimationServicePublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.AnimationService

Marca `nucleo`. Forma: final. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IAnimationServicePublicNonVirtuals`.

#### CoreEngine.CoreEngineInitializationOptions

Marca `nucleo`. Forma: final, estrutura. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.ValueType`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `UseHardwareRenderer` | campo | `bool` |
| 2 | `Windowless` | campo | `bool` |
| 3 | `UseCanvas3DTelemetry` | campo | `bool` |

#### CoreEngine.UndoRedoHistorySizeChangedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (int32) |

#### CoreEngine.UndoRedoHistoryPositionChangedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (int32) |

#### CoreEngine.IUndoService

Marca `nucleo`. Forma: interface, abstrata. 15 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Undo` | metodo | `void` |
| 2 | `Redo` | metodo | `void` |
| 3 | `SetPositionInHistory` | metodo | `void` (int32) |
| 4 | `get_IsUndoAvailable` | propriedade | `bool` |
| 5 | `get_IsRedoAvailable` | propriedade | `bool` |
| 6 | `get_HistorySize` | propriedade | `int32` |
| 7 | `get_HistoryPosition` | propriedade | `int32` |
| 8 | `add_UndoRedoHistorySizeChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.UndoRedoHistorySizeChangedEventHandler) |
| 9 | `remove_UndoRedoHistorySizeChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 10 | `add_UndoRedoHistoryPositionChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.UndoRedoHistoryPositionChangedEventHandler) |
| 11 | `remove_UndoRedoHistoryPositionChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 12 | `add_PreUndo` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 13 | `remove_PreUndo` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 14 | `add_PostUndo` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 15 | `remove_PostUndo` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.IInputQueueClient

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `QueueEvent` | metodo | `void` (CommonUtils.PointerData) |

#### CoreEngine.IInputPreviewStateSetter

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetHoverState` | metodo | `void` (CommonUtils.PointerData) |

#### CoreEngine.IAppStateLock

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ChangeState` | metodo | `void` (CoreEngine.AppState) |

#### CoreEngine.IAppStateTracker

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `RequestState` | metodo | `CoreEngine.IAppStateLock` (CoreEngine.AppState, string) |
| 2 | `get_CurrentState` | propriedade | `CoreEngine.AppState` |
| 3 | `add_AppStateChangedEventHandler` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_AppStateChangedEventHandler` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.__IAppStateTrackerProtectedVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.AppStateTracker

Marca `nucleo`. Forma: final. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `Windows.Foundation.IClosable`, `CoreEngine.IAppStateTracker`, `CoreEngine.__IAppStateTrackerProtectedVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` |
| 2 | `RequestState` | metodo | `CoreEngine.IAppStateLock` (CoreEngine.AppState, string) |
| 3 | `get_CurrentState` | propriedade | `CoreEngine.AppState` |
| 4 | `add_AppStateChangedEventHandler` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 5 | `remove_AppStateChangedEventHandler` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 6 | `Close` | metodo | `void` |

#### CoreEngine.ToolType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 39 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `None` | campo | `CoreEngine.ToolType` |
| 3 | `OilRoundBrush` | campo | `CoreEngine.ToolType` |
| 4 | `OilRiggerBrush` | campo | `CoreEngine.ToolType` |
| 5 | `OilBrightBrush` | campo | `CoreEngine.ToolType` |
| 6 | `OilFanBrush` | campo | `CoreEngine.ToolType` |
| 7 | `OilFilbertBrush` | campo | `CoreEngine.ToolType` |
| 8 | `WaterColorRoundBrush` | campo | `CoreEngine.ToolType` |
| 9 | `WaterColorRiggerBrush` | campo | `CoreEngine.ToolType` |
| 10 | `WaterColorBrightBrush` | campo | `CoreEngine.ToolType` |
| 11 | `WaterColorFanBrush` | campo | `CoreEngine.ToolType` |
| 12 | `WaterColorWashBrush` | campo | `CoreEngine.ToolType` |
| 13 | `WaterColorNewBrush` | campo | `CoreEngine.ToolType` |
| 14 | `Pencil4H` | campo | `CoreEngine.ToolType` |
| 15 | `Pencil2H` | campo | `CoreEngine.ToolType` |
| 16 | `PencilHB` | campo | `CoreEngine.ToolType` |
| 17 | `Pencil2B` | campo | `CoreEngine.ToolType` |
| 18 | `Pencil4B` | campo | `CoreEngine.ToolType` |
| 19 | `Pen` | campo | `CoreEngine.ToolType` |
| 20 | `FlatOilRound` | campo | `CoreEngine.ToolType` |
| 21 | `FlatOilRoundOne` | campo | `CoreEngine.ToolType` |
| 22 | `FlatOilRoundTwo` | campo | `CoreEngine.ToolType` |
| 23 | `FlatOilRoundThree` | campo | `CoreEngine.ToolType` |
| 24 | `FlatOilSquare` | campo | `CoreEngine.ToolType` |
| 25 | `FlatOilSquareOne` | campo | `CoreEngine.ToolType` |
| 26 | `FlatOilSquareTwo` | campo | `CoreEngine.ToolType` |
| 27 | `FlatOilSquareThree` | campo | `CoreEngine.ToolType` |
| 28 | `EyeDropper` | campo | `CoreEngine.ToolType` |
| 29 | `Eraser` | campo | `CoreEngine.ToolType` |
| 30 | `Smudger` | campo | `CoreEngine.ToolType` |
| 31 | `PixelPencil` | campo | `CoreEngine.ToolType` |
| 32 | `SprayCan` | campo | `CoreEngine.ToolType` |
| 33 | `Shape` | campo | `CoreEngine.ToolType` |
| 34 | `Fill` | campo | `CoreEngine.ToolType` |
| 35 | `BoxSelect` | campo | `CoreEngine.ToolType` |
| 36 | `FreeformSelect` | campo | `CoreEngine.ToolType` |
| 37 | `SolidColor` | campo | `CoreEngine.ToolType` |
| 38 | `Text` | campo | `CoreEngine.ToolType` |
| 39 | `Calligraphy` | campo | `CoreEngine.ToolType` |

#### CoreEngine.FillBucketType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `kColorFill` | campo | `CoreEngine.FillBucketType` |
| 3 | `kFloodFill` | campo | `CoreEngine.FillBucketType` |
| 4 | `kEdgeFill` | campo | `CoreEngine.FillBucketType` |
| 5 | `kDirectionFill` | campo | `CoreEngine.FillBucketType` |

#### CoreEngine.SceneAnimationType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `kTurntable` | campo | `CoreEngine.SceneAnimationType` |
| 3 | `kSwing` | campo | `CoreEngine.SceneAnimationType` |
| 4 | `kJumpAndTurn` | campo | `CoreEngine.SceneAnimationType` |
| 5 | `kWobble` | campo | `CoreEngine.SceneAnimationType` |
| 6 | `kEmerge` | campo | `CoreEngine.SceneAnimationType` |
| 7 | `kHover` | campo | `CoreEngine.SceneAnimationType` |

#### CoreEngine.AppState

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 8 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Idle` | campo | `CoreEngine.AppState` |
| 3 | `Blocking_ModalPopup` | campo | `CoreEngine.AppState` |
| 4 | `Blocking_ToolEngaged` | campo | `CoreEngine.AppState` |
| 5 | `Blocking_BackgroundProcess` | campo | `CoreEngine.AppState` |
| 6 | `Blocking_Publishing` | campo | `CoreEngine.AppState` |
| 7 | `Blocking_LightDismiss` | campo | `CoreEngine.AppState` |
| 8 | `Blocking_OutputCentre` | campo | `CoreEngine.AppState` |

#### CoreEngine.IShapeTool

Marca `nucleo`. Forma: interface, abstrata. 21 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ShapeType` | propriedade | `CoreEngine.ShapeType` |
| 2 | `set_ShapeType` | metodo | `void` (CoreEngine.ShapeType) |
| 3 | `get_ShapeRect` | propriedade | `Windows.Foundation.Rect` |
| 4 | `set_ShapeRect` | metodo | `void` (Windows.Foundation.Rect) |
| 5 | `get_ShapeRotation` | propriedade | `float32` |
| 6 | `set_ShapeRotation` | metodo | `void` (float32) |
| 7 | `get_OutlineType` | propriedade | `CoreEngine.ToolType` |
| 8 | `set_OutlineType` | metodo | `void` (CoreEngine.ToolType) |
| 9 | `get_OutlineColor` | propriedade | `Windows.UI.Color` |
| 10 | `set_OutlineColor` | metodo | `void` (Windows.UI.Color) |
| 11 | `get_OutlineWidth` | propriedade | `float32` |
| 12 | `set_OutlineWidth` | metodo | `void` (float32) |
| 13 | `get_OutlineOpacity` | propriedade | `int32` |
| 14 | `set_OutlineOpacity` | metodo | `void` (int32) |
| 15 | `get_FillType` | propriedade | `CoreEngine.ToolType` |
| 16 | `set_FillType` | metodo | `void` (CoreEngine.ToolType) |
| 17 | `get_FillColor` | propriedade | `Windows.UI.Color` |
| 18 | `set_FillColor` | metodo | `void` (Windows.UI.Color) |
| 19 | `Commit` | metodo | `void` |
| 20 | `Cancel` | metodo | `void` |
| 21 | `Peel` | metodo | `void` |

#### CoreEngine.ProjectionMatrixChangedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` |

#### CoreEngine.ClockFillUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (float32) |

#### CoreEngine.VisualScalarUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (float32) |

#### CoreEngine.IFreeHandShapeTool

Marca `nucleo`. Forma: interface, abstrata. 22 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_PlaneSpacePoints` | propriedade | `Windows.Foundation.Collections.IObservableVector`1<Windows.Foundation.Point>` |
| 2 | `get_ProjectionMatrix` | propriedade | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 3 | `CreateExtrudedShape` | metodo | `void` (Windows.UI.Color, Windows.UI.Color) |
| 4 | `Cancel` | metodo | `void` |
| 5 | `ResetDoodle` | metodo | `void` |
| 6 | `SetPointLimit` | metodo | `void` (uint32) |
| 7 | `add_ExtrusionStarted` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 8 | `remove_ExtrusionStarted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_ExtrusionCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 10 | `remove_ExtrusionCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `add_LineDrawCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 12 | `remove_LineDrawCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `add_ProjectionMatrixChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ProjectionMatrixChangedHandler) |
| 14 | `remove_ProjectionMatrixChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 15 | `add_ClockFillUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ClockFillUpdatedHandler) |
| 16 | `remove_ClockFillUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 17 | `add_VisualScalarChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.VisualScalarUpdatedHandler) |
| 18 | `remove_VisualScalarChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 19 | `CancelExtrusion` | metodo | `void` |
| 20 | `PointerPressed` | metodo | `void` (Windows.Foundation.Point) |
| 21 | `PointerMoved` | metodo | `void` (Windows.Foundation.Point, bool) |
| 22 | `PointerReleased` | metodo | `void` |

#### CoreEngine.IAlignmentService

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_AxisSnapAngleDegrees` | propriedade | `float32` |
| 2 | `get_AxisProximityThresholdWorldSpaceUnits` | propriedade | `float32` |
| 3 | `get_SurfaceSnapAngleDegrees` | propriedade | `float32` |
| 4 | `get_SurfaceProximityThresholdScreenSpaceUnits` | propriedade | `float32` |
| 5 | `get_FloorSnapAngleDegrees` | propriedade | `float32` |
| 6 | `get_FloorProximityThresholdScreenSpaceUnits` | propriedade | `float32` |

#### CoreEngine.__IClipboardStringDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetString` | metodo | `string` |
| 2 | `GetStringFormat` | metodo | `CoreEngine.StringFormat` |

#### CoreEngine.__IClipboardStringDataFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.ClipboardStringData` (string, CoreEngine.StringFormat, string) |

#### CoreEngine.ClipboardStringData

Marca `nucleo`. Forma: final. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboardStringDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (string, CoreEngine.StringFormat, string) |
| 2 | `.ctor` | construtor | `void` |
| 3 | `get_EnterpriseId` | propriedade | `string` |
| 4 | `get_ActivityId` | propriedade | `string` |
| 5 | `GetString` | metodo | `string` |
| 6 | `GetStringFormat` | metodo | `CoreEngine.StringFormat` |

#### CoreEngine.__IClipboard3dStorageFileDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetModelFile` | metodo | `Windows.Storage.StorageFile` |

#### CoreEngine.__IClipboard3dStorageFileDataFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.Clipboard3dStorageFileData` (Windows.Storage.StorageFile, string) |

#### CoreEngine.Clipboard3dStorageFileData

Marca `nucleo`. Forma: final. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboard3dStorageFileDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (Windows.Storage.StorageFile, string) |
| 2 | `get_EnterpriseId` | propriedade | `string` |
| 3 | `get_ActivityId` | propriedade | `string` |
| 4 | `GetModelFile` | metodo | `Windows.Storage.StorageFile` |

#### CoreEngine.__IClipboard3dGLTFBinaryDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetRandomAccessStream` | metodo | `Windows.Storage.Streams.IRandomAccessStream` |

#### CoreEngine.__IClipboard3dGLTFBinaryDataFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.Clipboard3dGLTFBinaryData` (Windows.Storage.Streams.IRandomAccessStream, string) |

#### CoreEngine.Clipboard3dGLTFBinaryData

Marca `nucleo`. Forma: final. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboard3dGLTFBinaryDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (Windows.Storage.Streams.IRandomAccessStream, string) |
| 2 | `get_EnterpriseId` | propriedade | `string` |
| 3 | `get_ActivityId` | propriedade | `string` |
| 4 | `GetRandomAccessStream` | metodo | `Windows.Storage.Streams.IRandomAccessStream` |

#### CoreEngine.__IClipboardSceneNodeDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.ClipboardSceneNodeData

Marca `nucleo`. Forma: final. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IClipboardData`, `CoreEngine.__IClipboardSceneNodeDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_EnterpriseId` | propriedade | `string` |
| 2 | `get_ActivityId` | propriedade | `string` |

#### CoreEngine.DeferredExportChainDelegate

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `Windows.Foundation.IAsyncOperation`1<bool>` |

#### CoreEngine.PastingEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.PasteDataType) |

#### CoreEngine.PastedBitmapEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ClipboardBitmapData) |

#### CoreEngine.PastedStringEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ClipboardStringData) |

#### CoreEngine.PastedModelFileEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.Clipboard3dStorageFileData) |

#### CoreEngine.PastedModelGTLFBinaryEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.Clipboard3dGLTFBinaryData) |

#### CoreEngine.PastedDocumentTextureEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ClipboardDocumentTextureData) |

#### CoreEngine.PastedSceneNodeEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ClipboardSceneNodeData) |

#### CoreEngine.DeferredOutboundPasteHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.DeferredExportChainDelegate) |

#### CoreEngine.DeferredPasteBusyHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` |

#### CoreEngine.CutCopyEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `CoreEngine.IClipboardData` (bool) |

#### CoreEngine.IClipboardService

Marca `nucleo`. Forma: interface, abstrata. 39 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `PasteAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.ApplicationModel.DataTransfer.DataPackageView) |
| 2 | `Import` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 3 | `Import` | metodo | `Windows.Foundation.IAsyncAction` (Windows.ApplicationModel.DataTransfer.DataPackageView) |
| 4 | `NeedsBusyWaitAndLock` | metodo | `Windows.Foundation.IAsyncOperation`1<bool>` (Windows.ApplicationModel.DataTransfer.DataPackageView) |
| 5 | `Export3DContentToClipboardDataPackage` | metodo | `Windows.Foundation.IAsyncAction` |
| 6 | `PopReadyPackage` | metodo | `Windows.ApplicationModel.DataTransfer.DataPackage` |
| 7 | `Copy` | metodo | `Windows.ApplicationModel.DataTransfer.DataPackage` |
| 8 | `Cut` | metodo | `Windows.ApplicationModel.DataTransfer.DataPackage` |
| 9 | `add_OnSceneNodeCopied` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 10 | `remove_OnSceneNodeCopied` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `add_Pasting` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastingEventHandler) |
| 12 | `remove_Pasting` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `add_OnBitmapPasted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastedBitmapEventHandler) |
| 14 | `remove_OnBitmapPasted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 15 | `add_OnStringPasted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastedStringEventHandler) |
| 16 | `remove_OnStringPasted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 17 | `add_OnModelFilePasted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastedModelFileEventHandler) |
| 18 | `remove_OnModelFilePasted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 19 | `add_OnModelGLTFBinaryPasted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastedModelGTLFBinaryEventHandler) |
| 20 | `remove_OnModelGLTFBinaryPasted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 21 | `add_OnDocumentTexturePasted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastedDocumentTextureEventHandler) |
| 22 | `remove_OnDocumentTexturePasted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 23 | `add_OnSceneNodePasted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PastedSceneNodeEventHandler) |
| 24 | `remove_OnSceneNodePasted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 25 | `add_OnDeferredOutboundPaste` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.DeferredOutboundPasteHandler) |
| 26 | `remove_OnDeferredOutboundPaste` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 27 | `add_OnDeferredPasteBusy` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.DeferredPasteBusyHandler) |
| 28 | `remove_OnDeferredPasteBusy` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 29 | `add_OnClipboardDataChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 30 | `remove_OnClipboardDataChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 31 | `RegisterCutCopyCallback` | metodo | `void` (CoreEngine.CutCopyEventHandler) |
| 32 | `UnregisterCopyCutCallback` | metodo | `void` |
| 33 | `RegisterForSystemClipboardChangedEvents` | metodo | `void` |
| 34 | `UnregisterForSystemClipboardChangedEvents` | metodo | `void` |
| 35 | `HasRegisteredForCopyPasteCallback` | metodo | `bool` |
| 36 | `HoldsInApp3DContent` | metodo | `bool` |
| 37 | `ShouldFlush` | metodo | `bool` |
| 38 | `HoldsInAppClipboard` | metodo | `bool` |
| 39 | `RecheckClipboardChangedStatus` | metodo | `void` |

#### CoreEngine.StringFormat

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 4 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `plain` | campo | `CoreEngine.StringFormat` |
| 3 | `rtf` | campo | `CoreEngine.StringFormat` |
| 4 | `html` | campo | `CoreEngine.StringFormat` |

#### CoreEngine.PasteDataType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Bitmap` | campo | `CoreEngine.PasteDataType` |
| 3 | `String` | campo | `CoreEngine.PasteDataType` |
| 4 | `Model` | campo | `CoreEngine.PasteDataType` |
| 5 | `SceneNode` | campo | `CoreEngine.PasteDataType` |

#### CoreEngine.PaintSceneBxfSizeChangedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (uint64) |

#### CoreEngine.SceneContains3DEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (bool) |

#### CoreEngine.ISceneInfoService

Marca `nucleo`. Forma: interface, abstrata. 8 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_OnPaintSceneBxfSizeChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PaintSceneBxfSizeChangedEventHandler) |
| 2 | `remove_OnPaintSceneBxfSizeChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `GetPaintSceneBxfSize` | metodo | `uint64` |
| 4 | `PaintSceneBxfFits` | metodo | `CoreEngine.PaintSceneBxfFitInfo` (uint64) |
| 5 | `GetSceneEstimate` | metodo | `void` |
| 6 | `add_SceneContains3DChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.SceneContains3DEventHandler) |
| 7 | `remove_SceneContains3DChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 8 | `GetSceneContains3D` | metodo | `bool` |

#### CoreEngine.__IExportOptionsPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 18 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ExportCanvas` | propriedade | `bool` |
| 2 | `set_ExportCanvas` | metodo | `void` (bool) |
| 3 | `get_ExportSelection` | propriedade | `bool` |
| 4 | `set_ExportSelection` | metodo | `void` (bool) |
| 5 | `get_GltfExportMetalRoughness` | propriedade | `bool` |
| 6 | `set_GltfExportMetalRoughness` | metodo | `void` (bool) |
| 7 | `get_UseTextureCompression` | propriedade | `bool` |
| 8 | `set_UseTextureCompression` | metodo | `void` (bool) |
| 9 | `get_MaxAllowedExportSizeBytes` | propriedade | `uint64` |
| 10 | `set_MaxAllowedExportSizeBytes` | metodo | `void` (uint64) |
| 11 | `get_MaxTextureSideSize` | propriedade | `uint32` |
| 12 | `set_MaxTextureSideSize` | metodo | `void` (uint32) |
| 13 | `get_ExportScaleModifier` | propriedade | `float32` |
| 14 | `set_ExportScaleModifier` | metodo | `void` (float32) |
| 15 | `get_PreserveTextureResolutionScale` | propriedade | `float32` |
| 16 | `set_PreserveTextureResolutionScale` | metodo | `void` (float32) |
| 17 | `get_EnablePerTriResolutionScale` | propriedade | `bool` |
| 18 | `set_EnablePerTriResolutionScale` | metodo | `void` (bool) |

#### CoreEngine.__IExportOptionsFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | `CoreEngine.ExportOptions` (CoreEngine.ExportOptions) |

#### CoreEngine.ExportOptions

Marca `nucleo`. Forma: final. 20 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IExportOptionsPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ExportCanvas` | propriedade | `bool` |
| 2 | `set_ExportCanvas` | metodo | `void` (bool) |
| 3 | `get_ExportSelection` | propriedade | `bool` |
| 4 | `set_ExportSelection` | metodo | `void` (bool) |
| 5 | `get_GltfExportMetalRoughness` | propriedade | `bool` |
| 6 | `set_GltfExportMetalRoughness` | metodo | `void` (bool) |
| 7 | `get_UseTextureCompression` | propriedade | `bool` |
| 8 | `set_UseTextureCompression` | metodo | `void` (bool) |
| 9 | `get_MaxAllowedExportSizeBytes` | propriedade | `uint64` |
| 10 | `set_MaxAllowedExportSizeBytes` | metodo | `void` (uint64) |
| 11 | `get_MaxTextureSideSize` | propriedade | `uint32` |
| 12 | `set_MaxTextureSideSize` | metodo | `void` (uint32) |
| 13 | `get_ExportScaleModifier` | propriedade | `float32` |
| 14 | `set_ExportScaleModifier` | metodo | `void` (float32) |
| 15 | `get_PreserveTextureResolutionScale` | propriedade | `float32` |
| 16 | `set_PreserveTextureResolutionScale` | metodo | `void` (float32) |
| 17 | `get_EnablePerTriResolutionScale` | propriedade | `bool` |
| 18 | `set_EnablePerTriResolutionScale` | metodo | `void` (bool) |
| 19 | `.ctor` | construtor | `void` (CoreEngine.ExportOptions) |
| 20 | `.ctor` | construtor | `void` |

#### CoreEngine.__IExportSceneResultPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 10 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_RequestedOptions` | propriedade | `CoreEngine.ExportOptions` |
| 2 | `set_RequestedOptions` | metodo | `void` (CoreEngine.ExportOptions) |
| 3 | `get_OutputData` | propriedade | `Windows.Foundation.Collections.IVector`1<uint8>` |
| 4 | `set_OutputData` | metodo | `void` (Windows.Foundation.Collections.IVector`1<uint8>) |
| 5 | `get_LineageData` | propriedade | `Windows.Foundation.Collections.IVector`1<string>` |
| 6 | `set_LineageData` | metodo | `void` (Windows.Foundation.Collections.IVector`1<string>) |
| 7 | `get_ExportedCanvas` | propriedade | `bool` |
| 8 | `set_ExportedCanvas` | metodo | `void` (bool) |
| 9 | `get_ExportFileType` | propriedade | `CoreEngine.ExportTypes` |
| 10 | `set_ExportFileType` | metodo | `void` (CoreEngine.ExportTypes) |

#### CoreEngine.ExportSceneResult

Marca `nucleo`. Forma: final. 11 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IExportSceneResultPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_RequestedOptions` | propriedade | `CoreEngine.ExportOptions` |
| 2 | `set_RequestedOptions` | metodo | `void` (CoreEngine.ExportOptions) |
| 3 | `get_OutputData` | propriedade | `Windows.Foundation.Collections.IVector`1<uint8>` |
| 4 | `set_OutputData` | metodo | `void` (Windows.Foundation.Collections.IVector`1<uint8>) |
| 5 | `get_LineageData` | propriedade | `Windows.Foundation.Collections.IVector`1<string>` |
| 6 | `set_LineageData` | metodo | `void` (Windows.Foundation.Collections.IVector`1<string>) |
| 7 | `get_ExportedCanvas` | propriedade | `bool` |
| 8 | `set_ExportedCanvas` | metodo | `void` (bool) |
| 9 | `get_ExportFileType` | propriedade | `CoreEngine.ExportTypes` |
| 10 | `set_ExportFileType` | metodo | `void` (CoreEngine.ExportTypes) |
| 11 | `.ctor` | construtor | `void` |

#### CoreEngine.IExport3dObjectTool

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Export3dObject` | metodo | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` (Windows.Storage.StorageFile, CoreEngine.ExportOptions) |
| 2 | `ExportScene` | metodo | `Windows.Foundation.IAsyncOperationWithProgress`2<CoreEngine.ExportSceneResult, int32>` (CoreEngine.ExportOptions, CoreEngine.ExportTypes) |
| 3 | `SceneContainsMinecraftContent` | metodo | `bool` (CoreEngine.ExportOptions) |
| 4 | `SceneRequiresLosslessExport` | metodo | `bool` (CoreEngine.ExportOptions) |

#### CoreEngine.ISessionMutexReleaseToken

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_Session` | propriedade | `CoreEngine.ISession` |

#### CoreEngine.ISession

Marca `nucleo`. Forma: interface, abstrata. 11 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_Id` | propriedade | `string` |
| 2 | `get_Name` | propriedade | `string` |
| 3 | `get_Timestamp` | propriedade | `Windows.Foundation.DateTime` |
| 4 | `get_CaptureUri` | propriedade | `Windows.Foundation.Uri` |
| 5 | `get_Path` | propriedade | `string` |
| 6 | `get_NeedsToBeSaved` | propriedade | `bool` |
| 7 | `get_IsPreviouslySaved` | propriedade | `bool` |
| 8 | `HasCheckpoint` | metodo | `bool` |
| 9 | `IsCheckpoint` | metodo | `bool` |
| 10 | `PromoteToSavedSession` | metodo | `void` |
| 11 | `TryLock` | metodo | `CoreEngine.ISessionMutexReleaseToken` |

#### CoreEngine.SessionChanged

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ISession) |

#### CoreEngine.ISessionManager

Marca `nucleo`. Forma: interface, abstrata. 34 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_OnNewSessionCreated` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_OnNewSessionCreated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_OnSessionRemoved` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.SessionChanged) |
| 4 | `remove_OnSessionRemoved` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_OnSessionsUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_OnSessionsUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_OnSessionLoaded` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.SessionChanged) |
| 8 | `remove_OnSessionLoaded` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_OnSessionMarkedDirty` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 10 | `remove_OnSessionMarkedDirty` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `add_OnCanvasResizedOnLoad` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 12 | `remove_OnCanvasResizedOnLoad` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `CreateNewSession` | metodo | `Windows.Foundation.IAsyncOperation`1<CoreEngine.ISession>` |
| 14 | `CreateNewSessionFromFileAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<CoreEngine.ISession>` (Windows.Storage.StorageFile) |
| 15 | `GetExistingSessions` | metodo | `Windows.Foundation.IAsyncOperation`1<Windows.Foundation.Collections.IVectorView`1<CoreEngine.ISession>>` |
| 16 | `LoadSession` | metodo | `Windows.Foundation.IAsyncAction` (CoreEngine.ISessionMutexReleaseToken) |
| 17 | `PurgePreviousSessions` | metodo | `Windows.Foundation.IAsyncAction` |
| 18 | `SaveAsCurrentSessionPaintFileFlow` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile, CommonUtils.SaveTriggerType) |
| 19 | `SaveAsCurrentSession` | metodo | `Windows.Foundation.IAsyncAction` (string, CommonUtils.SaveTriggerType) |
| 20 | `SaveCurrentSession` | metodo | `Windows.Foundation.IAsyncAction` (CommonUtils.SaveTriggerType) |
| 21 | `DeleteSession` | metodo | `Windows.Foundation.IAsyncAction` (CoreEngine.ISessionMutexReleaseToken) |
| 22 | `RenameSession` | metodo | `Windows.Foundation.IAsyncAction` (CoreEngine.ISessionMutexReleaseToken, string) |
| 23 | `ResetCurrentCheckpoint` | metodo | `void` |
| 24 | `RegisterToSceneEvents` | metodo | `void` |
| 25 | `get_CurrentSession` | propriedade | `CoreEngine.ISession` |
| 26 | `get_CurrentSessionLock` | propriedade | `CoreEngine.ISessionMutexReleaseToken` |
| 27 | `get_CurrentSessionNeedsToBeSaved` | propriedade | `bool` |
| 28 | `set_CurrentSessionNeedsToBeSaved` | metodo | `void` (bool) |
| 29 | `get_CurrentSessionIsEmpty` | propriedade | `bool` |
| 30 | `get_SessionsListExternalUpdateID` | propriedade | `int32` |
| 31 | `get_DefaultSessionName` | propriedade | `string` |
| 32 | `ResetSessionStateAsync` | metodo | `Windows.Foundation.IAsyncAction` |
| 33 | `SetProjectFile` | metodo | `void` (Windows.Storage.StorageFile) |
| 34 | `GetProjectFile` | metodo | `Windows.Storage.StorageFile` |

#### CoreEngine.PaintSceneBxfFitInfo

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 4 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `PaintSceneBxfFits` | campo | `CoreEngine.PaintSceneBxfFitInfo` |
| 3 | `PaintSceneBxfLossyFits` | campo | `CoreEngine.PaintSceneBxfFitInfo` |
| 4 | `PaintSceneBxfOverSizeLimit` | campo | `CoreEngine.PaintSceneBxfFitInfo` |

#### CoreEngine.ExportTypes

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `FBX` | campo | `CoreEngine.ExportTypes` |
| 3 | `TMF` | campo | `CoreEngine.ExportTypes` |
| 4 | `GLB` | campo | `CoreEngine.ExportTypes` |
| 5 | `STL` | campo | `CoreEngine.ExportTypes` |

#### CoreEngine.ICropTool

Marca `nucleo`. Forma: interface, abstrata. 17 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Crop` | metodo | `void` |
| 2 | `Crop` | metodo | `void` (Windows.Foundation.Rect, float32) |
| 3 | `Crop` | metodo | `void` (Windows.Foundation.Rect) |
| 4 | `ResetState` | metodo | `void` |
| 5 | `SetSelectedAreaInScreenSpace` | metodo | `bool` (Windows.Foundation.Rect, bool, float32, bool) |
| 6 | `SetSelectedAreaInCanvasSpace` | metodo | `bool` (Windows.Foundation.Rect, bool, float32, bool) |
| 7 | `Commit` | metodo | `void` |
| 8 | `Cancel` | metodo | `void` |
| 9 | `GetSelectedAreaInCanvasSpace` | metodo | `Windows.Foundation.Rect` |
| 10 | `GetSelectedAreaInScreenSpace` | metodo | `Windows.Foundation.Rect` |
| 11 | `GetWholeCanvasAreaInScreenSpace` | metodo | `Windows.Foundation.Rect` |
| 12 | `GetWholeCanvasArea` | metodo | `Windows.Foundation.Rect` |
| 13 | `add_CropCanceled` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 14 | `remove_CropCanceled` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 15 | `add_SelectedAreaChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 16 | `remove_SelectedAreaChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 17 | `get_IsCropping` | propriedade | `bool` |

#### CoreEngine.HelpContextChangedHandler

Marca `UI`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (Windows.Foundation.Uri, CoreEngine.HelpId) |

#### CoreEngine.IHelpService

Marca `UI`. Forma: interface, abstrata. 7 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_CurrentHelpContext` | propriedade | `CoreEngine.HelpId` |
| 2 | `ShowHelpContext` | metodo | `void` (CoreEngine.HelpId) |
| 3 | `ClearContext` | metodo | `void` |
| 4 | `HasSeenContext` | metodo | `bool` (CoreEngine.HelpId) |
| 5 | `ResetHistory` | metodo | `void` |
| 6 | `add_HelpContextChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.HelpContextChangedHandler) |
| 7 | `remove_HelpContextChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.SmartSelectStickerDelegate

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.StickerFactoryOutput) |

#### CoreEngine.IToolsService

Marca `nucleo`. Forma: interface, abstrata. 38 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreatePaintTool` | metodo | `CoreEngine.IPaintTool` (CoreEngine.ToolType, float64, Windows.UI.Xaml.Media.SolidColorBrush) |
| 2 | `CreateFillTool` | metodo | `CoreEngine.IFillBucketTool` |
| 3 | `CreateTextTool` | metodo | `CoreEngine.ITextTool` |
| 4 | `CreateFreeHandShapeTool` | metodo | `CoreEngine.IFreeHandShapeTool` (bool, bool, bool) |
| 5 | `CreateFreeRotateTool` | metodo | `CoreEngine.IFreeRotateTool` |
| 6 | `CreateShape3dTool` | metodo | `CoreEngine.IShape3dTool` |
| 7 | `CreateImport3dObjectTool` | metodo | `CoreEngine.IImport3dObjectTool` |
| 8 | `CreateExport3dObjectTool` | metodo | `CoreEngine.IExport3dObjectTool` |
| 9 | `CreateMarkerPen3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 10 | `CreateGraphitePencil3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 11 | `CreateGraphiteStick3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 12 | `CreateFeltPen3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 13 | `CreateCrayon3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 14 | `CreateOilBrush3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 15 | `CreateSprayCan3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 16 | `CreateCalligraphy3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 17 | `CreateEraser3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 18 | `CreatePixelPencil3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 19 | `CreateLineStickerTool` | metodo | `CoreEngine.IStickerTool` |
| 20 | `CreateShapeStickerTool` | metodo | `CoreEngine.IStickerTool` |
| 21 | `CreateTextureStickerTool` | metodo | `CoreEngine.IStickerTool` |
| 22 | `CreateWaterColor3dTool` | metodo | `CoreEngine.IPaint3dTool` |
| 23 | `CreateColorPipetteTool` | metodo | `CoreEngine.IColorPipetteTool` |
| 24 | `Create3DSmartSelectTool` | metodo | `CoreEngine.IBaseSmartSelectTool` |
| 25 | `Create2DSmartSelectTool` | metodo | `CoreEngine.IBaseSmartSelectTool` |
| 26 | `CreateStickerSmartSelectTool` | metodo | `CoreEngine.IBaseSmartSelectTool` (CoreEngine.SmartSelectStickerDelegate, CoreEngine.SmartSelectStickerDelegate) |
| 27 | `CreateCropTool` | metodo | `CoreEngine.ICropTool` |
| 28 | `CreateSelectionTool` | metodo | `CoreEngine.ISelectionTool` |
| 29 | `CreateManipulation3dTool` | metodo | `CoreEngine.IManipulation3dTool` |
| 30 | `CreateManipulation2dTool` | metodo | `CoreEngine.IManipulation2dTool` |
| 31 | `CreateManipulationCanvasTool` | metodo | `CoreEngine.IManipulationCanvasTool` |
| 32 | `CreateSmartSelectInvoker` | metodo | `CoreEngine.ISmartSelectInvoker` (CoreEngine.IStickerTool, CoreEngine.IStickerTool, CoreEngine.IStickerTool) |
| 33 | `CreateVolumeBrushTool` | metodo | `CoreEngine.IVolumeBrushTool` |
| 34 | `Tick` | metodo | `void` |
| 35 | `get_InputQueue` | propriedade | `CoreEngine.IInputQueueClient` |
| 36 | `get_InputPreview` | propriedade | `CoreEngine.IInputPreviewStateSetter` |
| 37 | `get_SelectedTool` | propriedade | `CoreEngine.ISelectableTool` |
| 38 | `SetEraserTool` | metodo | `void` (CoreEngine.IPaintTool) |

#### CoreEngine.IPaint3dTool

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`, `CoreEngine.IPaintToolConfig`, `CoreEngine.IPaintToolCommands`, `CoreEngine.IPaintTool`.

#### CoreEngine.IMaterialPreviewGenerator

Marca `UI`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GenerateMaterialPreview` | metodo | `Windows.UI.Xaml.Media.Imaging.SurfaceImageSource` (Windows.UI.Color, Windows.UI.Color, bool, bool) |
| 2 | `RegisterAutoUpdatedPreview` | metodo | `Windows.UI.Xaml.Media.Imaging.SurfaceImageSource` (Windows.UI.Color, Windows.UI.Color, bool) |
| 3 | `UpdatePreview` | metodo | `void` (Windows.UI.Xaml.Media.Imaging.SurfaceImageSource, Windows.UI.Color, Windows.UI.Color, bool) |
| 4 | `UnregisterAutoUpdate` | metodo | `void` (Windows.UI.Xaml.Media.Imaging.SurfaceImageSource) |
| 5 | `RefreshAllPreviews` | metodo | `void` |
| 6 | `Tick` | metodo | `void` |

#### CoreEngine.IColorPipetteTool

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SampleColorAtLocation` | metodo | `Windows.UI.Color` (float32, float32, Windows.UI.Xaml.Media.ImageSource&) |
| 2 | `GetLastSampledDiffuseColor` | metodo | `Windows.UI.Color` |
| 3 | `GetLastSampledSpecularColor` | metodo | `Windows.UI.Color` |
| 4 | `GetLastSampledObjectType` | metodo | `CommonUtils.ObjectType` |

#### CoreEngine.IFreeRotateTool

Marca `nucleo`. Forma: interface, abstrata. 25 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_SelectedObjectChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_SelectedObjectChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_RotationStateChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 4 | `remove_RotationStateChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_FreeRotationValueChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_FreeRotationValueChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_EditInFreeviewChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 8 | `remove_EditInFreeviewChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_FreeRotationAnchorStartingPositionChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 10 | `remove_FreeRotationAnchorStartingPositionChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `StartFreeRotation` | metodo | `void` (Windows.Foundation.Point, bool) |
| 12 | `StartFreeRotation` | metodo | `void` (Windows.Foundation.Point) |
| 13 | `UpdateFreeRotation` | metodo | `void` (Windows.Foundation.Point, bool, bool) |
| 14 | `UpdateFreeRotation` | metodo | `void` (Windows.Foundation.Point) |
| 15 | `HasRotationTarget` | metodo | `bool` |
| 16 | `FinishFreeRotation` | metodo | `void` |
| 17 | `CancelFreeRotation` | metodo | `void` |
| 18 | `IsRotationInProgress` | metodo | `bool` |
| 19 | `ResetToInitialTransform` | metodo | `void` |
| 20 | `ClearObjectRotationSnapshots` | metodo | `void` |
| 21 | `StartStroke` | metodo | `void` (CommonUtils.PointerData) |
| 22 | `DrawStroke` | metodo | `void` (CommonUtils.PointerData) |
| 23 | `EndStroke` | metodo | `void` |
| 24 | `GetFreeRotationAnchorStartingPosition` | metodo | `Windows.Foundation.Point` |
| 25 | `get_IsEditInFreeview` | propriedade | `bool` |

#### CoreEngine.IBaseSmartSelectTool

Marca `nucleo`. Forma: interface, abstrata. 29 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateSmartSelectionPreview` | metodo | `bool` |
| 2 | `ResetSmartSelection` | metodo | `void` |
| 3 | `CancelSmartSelection` | metodo | `void` (bool, CoreEngine.IAppStateLock) |
| 4 | `CommitSmartSelection` | metodo | `void` (bool, bool, CoreEngine.IAppStateLock) |
| 5 | `ExitSmartSelectImmediately` | metodo | `void` |
| 6 | `GetAreaInScreenSpace` | metodo | `Windows.Foundation.Rect` |
| 7 | `SetScreenSpaceArea` | metodo | `void` (Windows.Foundation.Rect) |
| 8 | `GetViewportArea` | metodo | `Windows.Foundation.Rect` |
| 9 | `AboutToDeactivate` | metodo | `void` |
| 10 | `AddToSmartSelectionArea` | metodo | `bool` (Windows.Foundation.Collections.IVectorView`1<Windows.Foundation.Point>) |
| 11 | `RemoveFromSmartSelectionArea` | metodo | `bool` (Windows.Foundation.Collections.IVectorView`1<Windows.Foundation.Point>) |
| 12 | `ClearSelection` | metodo | `void` |
| 13 | `SetUpSmartSelectTool` | metodo | `void` (CoreEngine.IAppStateLock) |
| 14 | `HasCustomUndo` | metodo | `bool` |
| 15 | `HasCustomRedo` | metodo | `bool` |
| 16 | `HandleCustomUndo` | metodo | `bool` |
| 17 | `HandleCustomRedo` | metodo | `bool` |
| 18 | `ResetRedoUndoStack` | metodo | `void` |
| 19 | `get_SelectedRect` | propriedade | `Windows.Foundation.Rect` |
| 20 | `get_IsSelectionRasterised` | propriedade | `bool` |
| 21 | `get_IsSelected` | propriedade | `bool` |
| 22 | `set_IsSelected` | metodo | `void` (bool) |
| 23 | `get_IsSelectionRefinementRequired` | propriedade | `bool` |
| 24 | `add_BeginSmartSelectionAnimationCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 25 | `remove_BeginSmartSelectionAnimationCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 26 | `add_SmartSelectionIsActiveChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 27 | `remove_SmartSelectionIsActiveChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 28 | `add_SmartSelectionCommitted` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 29 | `remove_SmartSelectionCommitted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.ModelLoadedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (bool) |

#### CoreEngine.IImport3dObjectTool

Marca `nucleo`. Forma: interface, abstrata. 7 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_OnModelLoaded` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ModelLoadedEventHandler) |
| 2 | `remove_OnModelLoaded` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `Import3dObject` | metodo | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` (Windows.Storage.StorageFile, bool) |
| 4 | `Import3dObjectFromStream` | metodo | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` (Windows.Storage.Streams.IRandomAccessStream, string) |
| 5 | `Download3dObjectFromManifestUri` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Foundation.Uri, string, string, string) |
| 6 | `Download3dObjectFromCreationUri` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Foundation.Uri, string, string, string) |
| 7 | `Import3dObjectFromManifest` | metodo | `Windows.Foundation.IAsyncActionWithProgress`1<int32>` (Windows.Storage.StorageFolder) |

#### CoreEngine.IStickerTool

Marca `nucleo`. Forma: interface, abstrata. 39 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_StickerCanDepositChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_StickerCanDepositChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_StickerRectUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_StickerRectUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_StickerCut` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_StickerCut` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `get_HorizontalFlipped` | propriedade | `bool` |
| 8 | `set_HorizontalFlipped` | metodo | `void` (bool) |
| 9 | `get_VerticalFlipped` | propriedade | `bool` |
| 10 | `set_VerticalFlipped` | metodo | `void` (bool) |
| 11 | `get_XRotationRadians` | propriedade | `float32` |
| 12 | `set_XRotationRadians` | metodo | `void` (float32) |
| 13 | `get_YRotationRadians` | propriedade | `float32` |
| 14 | `set_YRotationRadians` | metodo | `void` (float32) |
| 15 | `get_ZRotationRadians` | propriedade | `float32` |
| 16 | `set_ZRotationRadians` | metodo | `void` (float32) |
| 17 | `get_Opacity` | propriedade | `int32` |
| 18 | `set_Opacity` | metodo | `void` (int32) |
| 19 | `get_CanSmartSelect` | propriedade | `bool` |
| 20 | `get_StickerRect` | propriedade | `Windows.Foundation.Rect` |
| 21 | `set_StickerRect` | metodo | `void` (Windows.Foundation.Rect) |
| 22 | `set_PointerPosition` | metodo | `void` (Windows.Foundation.Point) |
| 23 | `SetMetallic` | metodo | `void` (float32) |
| 24 | `SetSmoothness` | metodo | `void` (float32) |
| 25 | `ResetToDefault` | metodo | `void` (bool) |
| 26 | `SetDefaultSize` | metodo | `void` |
| 27 | `ResetSize` | metodo | `void` (bool) |
| 28 | `SetPositionAndSize` | metodo | `void` (Windows.Foundation.Point, Windows.Foundation.Size) |
| 29 | `get_CanApplyStickerToPreviewPosition` | propriedade | `bool` |
| 30 | `ApplyStickerToPreviewPosition` | metodo | `bool` (CommonUtils.SimpleEventHandler, bool, bool) |
| 31 | `RefreshPreview` | metodo | `void` |
| 32 | `ClearPreview` | metodo | `void` |
| 33 | `Clear` | metodo | `void` |
| 34 | `Peel` | metodo | `void` |
| 35 | `IncreaseSize` | metodo | `bool` |
| 36 | `DecreaseSize` | metodo | `bool` |
| 37 | `SmartSelect` | metodo | `void` |
| 38 | `GetCanvasSpaceStickerRect` | metodo | `Windows.Foundation.Rect` |
| 39 | `get_AppStateTracker` | propriedade | `CoreEngine.IAppStateTracker` |

#### CoreEngine.ILineStickerTool

Marca `nucleo`. Forma: interface, abstrata. 15 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetNumberOfControlPoints` | metodo | `void` (uint32) |
| 2 | `DrawNewLine` | metodo | `void` (Windows.Foundation.Rect, bool, bool) |
| 3 | `UpdateStickerRect` | metodo | `void` |
| 4 | `get_ScreenControlPoints` | propriedade | `Windows.Foundation.Collections.IObservableVector`1<Windows.Foundation.Point>` |
| 5 | `get_LineType` | propriedade | `CoreEngine.ToolType` |
| 6 | `set_LineType` | metodo | `void` (CoreEngine.ToolType) |
| 7 | `get_LineColor` | propriedade | `Windows.UI.Color` |
| 8 | `set_LineColor` | metodo | `void` (Windows.UI.Color) |
| 9 | `get_LineWidth` | propriedade | `float32` |
| 10 | `set_LineWidth` | metodo | `void` (float32) |
| 11 | `get_LineOpacity` | propriedade | `int32` |
| 12 | `set_LineOpacity` | metodo | `void` (int32) |
| 13 | `get_LockTo45Degrees` | propriedade | `bool` |
| 14 | `set_LockTo45Degrees` | metodo | `void` (bool) |
| 15 | `get_LineBoundsPadding` | propriedade | `float32` |

#### CoreEngine.IManipulationTool

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_OnSelectionChanging` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_OnSelectionChanging` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `get_CanSmartSelect` | propriedade | `bool` |
| 4 | `SmartSelect` | metodo | `void` |

#### CoreEngine.IStickerFactory

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `MakeSticker` | metodo | `CoreEngine.StickerFactoryOutput` |

#### CoreEngine.IManipulation2dTool

Marca `nucleo`. Forma: interface, abstrata. 39 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`, `CoreEngine.IManipulationTool`, `CoreEngine.IStickerFactory`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_PasteFailed` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_PasteFailed` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_PastedImageResized` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_PastedImageResized` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_ManipulationAreaChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_ManipulationAreaChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `get_IsSelectionRasterisedOnCanvas` | propriedade | `bool` |
| 8 | `get_VerticalFlipped` | propriedade | `bool` |
| 9 | `set_VerticalFlipped` | metodo | `void` (bool) |
| 10 | `get_HorizontalFlipped` | propriedade | `bool` |
| 11 | `set_HorizontalFlipped` | metodo | `void` (bool) |
| 12 | `get_CanCrop` | propriedade | `bool` |
| 13 | `Peel` | metodo | `void` |
| 14 | `Reinitialize` | metodo | `void` |
| 15 | `GetXRotation` | metodo | `float32` |
| 16 | `GetYRotation` | metodo | `float32` |
| 17 | `GetZRotation` | metodo | `float32` |
| 18 | `RotateX` | metodo | `void` (float32, bool) |
| 19 | `RotateY` | metodo | `void` (float32, bool) |
| 20 | `RotateZ` | metodo | `void` (float32, bool) |
| 21 | `Rotate` | metodo | `void` (float32, float32, float32) |
| 22 | `SetArea` | metodo | `void` (Windows.Foundation.Rect) |
| 23 | `Commit` | metodo | `void` |
| 24 | `Cancel` | metodo | `void` |
| 25 | `Delete` | metodo | `void` |
| 26 | `HandleCustomUndo` | metodo | `void` |
| 27 | `GetScreenSpaceArea` | metodo | `Windows.Foundation.Rect` |
| 28 | `GetCanvasArea` | metodo | `Windows.Foundation.Size` |
| 29 | `CutCopy` | metodo | `CoreEngine.IClipboardData` (bool) |
| 30 | `PasteBitmapAsync` | metodo | `Windows.Foundation.IAsyncAction` (CoreEngine.ClipboardBitmapData) |
| 31 | `PasteDocumentObject` | metodo | `void` (CoreEngine.ClipboardDocumentTextureData, bool) |
| 32 | `PasteDocumentObjectAndResizeCanvas` | metodo | `void` (CoreEngine.ClipboardDocumentTextureData, bool, Windows.Foundation.Size) |
| 33 | `TryCropSelection` | metodo | `bool` |
| 34 | `IsValidSelectionOnCanvas` | metodo | `bool` |
| 35 | `ConvertAreaIntoCanvasSpace` | metodo | `Windows.Foundation.Rect` (Windows.Foundation.Rect) |
| 36 | `ConvertAreaIntoScreenSpace` | metodo | `Windows.Foundation.Rect` (Windows.Foundation.Rect) |
| 37 | `IncreaseSize` | metodo | `bool` |
| 38 | `DecreaseSize` | metodo | `bool` |
| 39 | `HasSelection` | metodo | `bool` |

#### CoreEngine.RotationPixelDeltasUpdatedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (float32, float32) |

#### CoreEngine.FilteringChangedEventHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (Windows.Foundation.IReference`1<bool>) |

#### CoreEngine.IManipulation3dTool

Marca `nucleo`. Forma: interface, abstrata. 64 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`, `CoreEngine.IManipulationTool`, `CoreEngine.IStickerFactory`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_OnManipulationTargetUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_OnManipulationTargetUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_ManipulatorTransformChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_ManipulatorTransformChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_ManipulatorDimensionsChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_ManipulatorDimensionsChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_RotationPixelDeltasUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.RotationPixelDeltasUpdatedEventHandler) |
| 8 | `remove_RotationPixelDeltasUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_HideManipulatorChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 10 | `remove_HideManipulatorChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `add_FilteringAvailabilityChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 12 | `remove_FilteringAvailabilityChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `add_FilteringChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.FilteringChangedEventHandler) |
| 14 | `remove_FilteringChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 15 | `HasSelection` | metodo | `bool` |
| 16 | `GetSelectionBounds` | metodo | `Windows.Foundation.Rect` |
| 17 | `GetSelectionDimensions` | metodo | `Windows.Foundation.Size` |
| 18 | `GetManipulatorTransform` | metodo | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 19 | `GetPitchPlaneTransform` | metodo | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 20 | `GetYawPlaneTransform` | metodo | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 21 | `GetRollPlaneTransform` | metodo | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 22 | `TestPointBehindManipulator` | metodo | `bool` (Windows.Foundation.Point) |
| 23 | `UseDelayBeforeSelectionHighlightFade` | metodo | `void` (bool) |
| 24 | `GetRotationRingSize` | metodo | `float32` |
| 25 | `TranslateXY` | metodo | `void` (float32, float32, bool, bool) |
| 26 | `TranslateZ` | metodo | `void` (float32, bool) |
| 27 | `Scale` | metodo | `bool` (float32) |
| 28 | `Scale` | metodo | `void` (float32, float32, bool) |
| 29 | `Flip` | metodo | `void` (CommonUtils.FlipAxis) |
| 30 | `ApplyRollRotationRadians` | metodo | `void` (float32, bool) |
| 31 | `ApplyPitchRotationRadians` | metodo | `void` (float32, bool, bool) |
| 32 | `ApplyYawRotationRadians` | metodo | `void` (float32, bool, bool) |
| 33 | `GetPitchRotationRadsDelta` | metodo | `float32` |
| 34 | `GetYawRotationRadsDelta` | metodo | `float32` |
| 35 | `GetRollRotationRadsDelta` | metodo | `float32` |
| 36 | `GetRollRotationRadians` | metodo | `float32` |
| 37 | `GetPitchRotationRadians` | metodo | `float32` |
| 38 | `GetYawRotationRadians` | metodo | `float32` |
| 39 | `GetYawSize` | metodo | `float32` |
| 40 | `GetPitchSize` | metodo | `float32` |
| 41 | `GetRollSize` | metodo | `float32` |
| 42 | `BeginRotation` | metodo | `void` |
| 43 | `EndRotation` | metodo | `void` (bool) |
| 44 | `EndRotation` | metodo | `void` |
| 45 | `BeginTranslation` | metodo | `void` |
| 46 | `EndTranslation` | metodo | `void` |
| 47 | `BeginScale` | metodo | `void` (CommonUtils.AnchorType) |
| 48 | `EndScale` | metodo | `void` |
| 49 | `SetObjectFilteringMode` | metodo | `void` (Windows.Foundation.IReference`1<bool>) |
| 50 | `Delete` | metodo | `void` |
| 51 | `Commit` | metodo | `void` |
| 52 | `Cancel` | metodo | `void` |
| 53 | `ResetToolState` | metodo | `void` |
| 54 | `SelectedNodeSupportsNonUniformScale` | metodo | `bool` |
| 55 | `PerformCutCopy` | metodo | `CoreEngine.IClipboardData` (bool) |
| 56 | `PastedSceneNodeHandler` | metodo | `void` (CoreEngine.ClipboardSceneNodeData) |
| 57 | `GroupSelection` | metodo | `void` |
| 58 | `UngroupSelection` | metodo | `void` |
| 59 | `SelectionCanBeGrouped` | metodo | `bool` |
| 60 | `SelectionCanBeUngrouped` | metodo | `bool` |
| 61 | `Reinitialize` | metodo | `void` |
| 62 | `FillCurrentSelection` | metodo | `void` (Windows.UI.Color, Windows.UI.Color) |
| 63 | `get_HideManipulator` | propriedade | `bool` |
| 64 | `GetCurrentManipulationPlane` | metodo | `CoreEngine.PlaneType` |

#### CoreEngine.CanvasResizeFailedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (Windows.Foundation.Size, Windows.Foundation.Size) |

#### CoreEngine.IManipulationCanvasTool

Marca `nucleo`. Forma: interface, abstrata. 18 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`, `CoreEngine.IManipulationTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_CanvasUpdatedOutOfBand` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_CanvasUpdatedOutOfBand` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_CanvasResizeFailed` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.CanvasResizeFailedHandler) |
| 4 | `remove_CanvasResizeFailed` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `get_IsCanvasVisible` | propriedade | `bool` |
| 6 | `set_IsCanvasVisible` | metodo | `void` (bool) |
| 7 | `get_IsCanvasTransparent` | propriedade | `bool` |
| 8 | `set_IsCanvasTransparent` | metodo | `void` (bool) |
| 9 | `get_CanvasSize` | propriedade | `Windows.Foundation.Size` |
| 10 | `ResizeCanvas` | metodo | `void` (Windows.Foundation.Size, CommonUtils.AnchorType, bool, bool) |
| 11 | `ResizeImage` | metodo | `void` (Windows.Foundation.Size, bool, bool) |
| 12 | `PreviewResizeImage` | metodo | `void` (Windows.Foundation.Size, bool) |
| 13 | `CancelPreviewResizeImage` | metodo | `void` |
| 14 | `CommitPreviewResizeImage` | metodo | `void` |
| 15 | `RotateCanvas90Degrees` | metodo | `void` (bool) |
| 16 | `FlipCanvas` | metodo | `void` (CommonUtils.FlipType) |
| 17 | `GetDocumentSizeForScreenRect` | metodo | `Windows.Foundation.Size` (Windows.Foundation.Rect) |
| 18 | `GetScreenRectForCurrentCanvas` | metodo | `Windows.Foundation.Rect` |

#### CoreEngine.ISelectionHandler

Marca `nucleo`. Forma: interface, abstrata. 5 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Select` | metodo | `bool` (Windows.Foundation.Rect, bool) |
| 2 | `Select` | metodo | `bool` (Windows.Foundation.Point, bool) |
| 3 | `SelectAll` | metodo | `bool` |
| 4 | `HasCompletedSelection` | metodo | `bool` |
| 5 | `SelectionCapability` | metodo | `CommonUtils.SelectionCapability` |

#### CoreEngine.ISelectionTool

Marca `nucleo`. Forma: interface, abstrata. 8 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Select` | metodo | `void` (Windows.Foundation.Rect, bool) |
| 2 | `Select` | metodo | `void` (Windows.Foundation.Point, bool) |
| 3 | `NotifySelecting` | metodo | `void` |
| 4 | `SelectAll` | metodo | `void` |
| 5 | `SelectCanvas` | metodo | `void` |
| 6 | `ResetToolState` | metodo | `void` |
| 7 | `AppendSelectionHandler` | metodo | `void` (CoreEngine.ISelectionHandler) |
| 8 | `GetCanvasRectFromScreenRect` | metodo | `Windows.Foundation.Rect` (Windows.Foundation.Rect) |

#### CoreEngine.IShape3dTool

Marca `nucleo`. Forma: interface, abstrata. 9 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Draw3dShapePreview` | metodo | `void` (CoreEngine.Shape3dType, Windows.Foundation.Rect, Windows.UI.Color, Windows.UI.Color) |
| 2 | `Clear3dShapePreview` | metodo | `void` |
| 3 | `Finialize3dShapePreview` | metodo | `void` (CoreEngine.Shape3dType, Windows.Foundation.Rect, Windows.UI.Color, Windows.UI.Color, CommonUtils.SimpleEventHandler) |
| 4 | `Draw3dShape` | metodo | `void` (CoreEngine.Shape3dType, Windows.Foundation.Rect, Windows.UI.Color, Windows.UI.Color, bool, bool) |
| 5 | `Draw3dShape` | metodo | `void` (CoreEngine.Shape3dType, Windows.Foundation.Rect, Windows.UI.Color, Windows.UI.Color, bool) |
| 6 | `DrawDefault3dShape` | metodo | `void` (CoreEngine.Shape3dType, Windows.UI.Color, Windows.UI.Color, Windows.Foundation.Point) |
| 7 | `DrawDefault3dShape` | metodo | `void` (CoreEngine.Shape3dType, Windows.UI.Color, Windows.UI.Color) |
| 8 | `DrawDefaultWithAnimation` | metodo | `void` (CoreEngine.Shape3dType, Windows.UI.Color, Windows.UI.Color, Windows.Foundation.Point, CommonUtils.SimpleEventHandler) |
| 9 | `SetCurrentTargetAnchor` | metodo | `void` (CommonUtils.AnchorType) |

#### CoreEngine.IShapeStickerTool

Marca `nucleo`. Forma: interface, abstrata. 14 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ShapeType` | propriedade | `CoreEngine.ShapeType` |
| 2 | `set_ShapeType` | metodo | `void` (CoreEngine.ShapeType) |
| 3 | `get_OutlineType` | propriedade | `CoreEngine.ToolType` |
| 4 | `set_OutlineType` | metodo | `void` (CoreEngine.ToolType) |
| 5 | `get_OutlineColor` | propriedade | `Windows.UI.Color` |
| 6 | `set_OutlineColor` | metodo | `void` (Windows.UI.Color) |
| 7 | `get_OutlineWidth` | propriedade | `float32` |
| 8 | `set_OutlineWidth` | metodo | `void` (float32) |
| 9 | `get_OutlineOpacity` | propriedade | `int32` |
| 10 | `set_OutlineOpacity` | metodo | `void` (int32) |
| 11 | `get_FillType` | propriedade | `CoreEngine.ToolType` |
| 12 | `set_FillType` | metodo | `void` (CoreEngine.ToolType) |
| 13 | `get_FillColor` | propriedade | `Windows.UI.Color` |
| 14 | `set_FillColor` | metodo | `void` (Windows.UI.Color) |

#### CoreEngine.ISmartSelectInvoker

Marca `nucleo`. Forma: interface, abstrata. 7 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `StartSmartSelect` | metodo | `void` |
| 2 | `add_OnSmartSelectActiveChanged` | evento | `Windows.Foundation.EventRegistrationToken` (Windows.Foundation.EventHandler`1<bool>) |
| 3 | `remove_OnSmartSelectActiveChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 4 | `add_OnSmartSelectEnabledChanged` | evento | `Windows.Foundation.EventRegistrationToken` (Windows.Foundation.EventHandler`1<bool>) |
| 5 | `remove_OnSmartSelectEnabledChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 6 | `get_IsActive` | propriedade | `bool` |
| 7 | `get_Enabled` | propriedade | `bool` |

#### CoreEngine.ITextureStickerTool

Marca `nucleo`. Forma: interface, abstrata. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `LoadFromFile` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 2 | `SaveToFile` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 3 | `CreateFromFactory` | metodo | `void` (CoreEngine.StickerFactoryOutput) |

#### CoreEngine.PointProjectionMatrixChangedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (uint32) |

#### CoreEngine.IPathEditorWrapper

Marca `nucleo`. Forma: interface, abstrata. 14 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_PointProjectionMatrixChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PointProjectionMatrixChangedHandler) |
| 2 | `remove_PointProjectionMatrixChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_AllProjectionMatricesChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_AllProjectionMatricesChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_PathChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_PathChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_PointsSelectedChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 8 | `remove_PointsSelectedChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `ChangePointSelection` | metodo | `void` (uint32, bool) |
| 10 | `MoveSelectedPoints` | metodo | `void` (uint32, Windows.Foundation.Point) |
| 11 | `CompleteManipulation` | metodo | `void` (uint32, bool) |
| 12 | `GetPathPointProjectionMatrix` | metodo | `Windows.UI.Xaml.Media.Media3D.Matrix3D` (uint32) |
| 13 | `IsPathPointSelected` | metodo | `bool` (uint32) |
| 14 | `PathPointsCount` | metodo | `uint64` |

#### CoreEngine.IVolumeBrushTool

Marca `nucleo`. Forma: interface, abstrata. 34 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.ISelectableTool`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_EditModeChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_EditModeChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_CanCompleteEditChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_CanCompleteEditChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_BaseOfBoundsScreenSpaceChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_BaseOfBoundsScreenSpaceChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_CompletionPercentageChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ClockFillUpdatedHandler) |
| 8 | `remove_CompletionPercentageChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_EditableStrokeProjectionMatricesChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 10 | `remove_EditableStrokeProjectionMatricesChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `add_EditableStrokesInvalidated` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 12 | `remove_EditableStrokesInvalidated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `get_CurrentEditMode` | propriedade | `CoreEngine.VolumeBrushEditMode` |
| 14 | `get_FreehandComponent` | propriedade | `CoreEngine.IFreehandPathCreator` |
| 15 | `get_EditComponent` | propriedade | `CoreEngine.IPathEditorWrapper` |
| 16 | `get_Thickness` | propriedade | `float32` |
| 17 | `set_Thickness` | metodo | `void` (float32) |
| 18 | `get_BaseOfBoundsScreenSpace` | propriedade | `Windows.Foundation.Point` |
| 19 | `get_CompletionPercentage` | propriedade | `float32` |
| 20 | `get_CanCompleteEdit` | propriedade | `bool` |
| 21 | `get_Type` | propriedade | `CoreEngine.VolumeBrushType` |
| 22 | `set_Type` | metodo | `void` (CoreEngine.VolumeBrushType) |
| 23 | `get_Taper` | propriedade | `CoreEngine.TaperType` |
| 24 | `set_Taper` | metodo | `void` (CoreEngine.TaperType) |
| 25 | `CompleteEdit` | metodo | `void` |
| 26 | `CancelEdit` | metodo | `void` |
| 27 | `SetColor` | metodo | `void` (Windows.UI.Color, Windows.UI.Color) |
| 28 | `GetEditableStrokeCount` | metodo | `uint32` |
| 29 | `GetEditableStrokeProjectionMatrix` | metodo | `Windows.UI.Xaml.Media.Media3D.Matrix3D` (uint32) |
| 30 | `SelectEditableStroke` | metodo | `void` (uint32) |
| 31 | `HasCustomUndo` | metodo | `bool` |
| 32 | `HasCustomRedo` | metodo | `bool` |
| 33 | `HandleCustomUndo` | metodo | `bool` |
| 34 | `HandleCustomRedo` | metodo | `bool` |

#### CoreEngine.IFreehandPathCreator

Marca `nucleo`. Forma: interface, abstrata. 11 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_ProjectionMatrixChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ProjectionMatrixChangedHandler) |
| 2 | `remove_ProjectionMatrixChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_VisualScalarChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.VisualScalarUpdatedHandler) |
| 4 | `remove_VisualScalarChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_PathCreatorReset` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 6 | `remove_PathCreatorReset` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `get_ProjectionMatrix` | propriedade | `Windows.UI.Xaml.Media.Media3D.Matrix3D` |
| 8 | `get_VisualScalar` | propriedade | `float32` |
| 9 | `PointerPressed` | metodo | `void` (Windows.Foundation.Point) |
| 10 | `PointerMoved` | metodo | `void` (Windows.Foundation.Point, bool) |
| 11 | `PointerReleased` | metodo | `void` |

#### CoreEngine.HelpId

Marca `UI`. Forma: final, enumeracao. 0 metodos, 9 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `None` | campo | `CoreEngine.HelpId` |
| 3 | `FlatFreehand3D` | campo | `CoreEngine.HelpId` |
| 4 | `RoundedFreehand3D` | campo | `CoreEngine.HelpId` |
| 5 | `Sticker` | campo | `CoreEngine.HelpId` |
| 6 | `Unipulator` | campo | `CoreEngine.HelpId` |
| 7 | `SmartSelect` | campo | `CoreEngine.HelpId` |
| 8 | `DialRotation` | campo | `CoreEngine.HelpId` |
| 9 | `DialSticker` | campo | `CoreEngine.HelpId` |

#### CoreEngine.PlaneType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `None` | campo | `CoreEngine.PlaneType` |
| 3 | `X` | campo | `CoreEngine.PlaneType` |
| 4 | `Y` | campo | `CoreEngine.PlaneType` |
| 5 | `Z` | campo | `CoreEngine.PlaneType` |

#### CoreEngine.VolumeBrushEditMode

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 4 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Inactive` | campo | `CoreEngine.VolumeBrushEditMode` |
| 3 | `FreehandDrawing` | campo | `CoreEngine.VolumeBrushEditMode` |
| 4 | `PathEditing` | campo | `CoreEngine.VolumeBrushEditMode` |

#### CoreEngine.VolumeBrushType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Capsule` | campo | `CoreEngine.VolumeBrushType` |
| 3 | `Cylinder` | campo | `CoreEngine.VolumeBrushType` |
| 4 | `Triangle` | campo | `CoreEngine.VolumeBrushType` |
| 5 | `Diamond` | campo | `CoreEngine.VolumeBrushType` |
| 6 | `Hexagon` | campo | `CoreEngine.VolumeBrushType` |
| 7 | `Star` | campo | `CoreEngine.VolumeBrushType` |

#### CoreEngine.TaperType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 6 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Uniform` | campo | `CoreEngine.TaperType` |
| 3 | `BigToSmall` | campo | `CoreEngine.TaperType` |
| 4 | `SmallToBig` | campo | `CoreEngine.TaperType` |
| 5 | `SmallToBigToSmall` | campo | `CoreEngine.TaperType` |
| 6 | `BigToSmallToBig` | campo | `CoreEngine.TaperType` |

#### CoreEngine.IModelCore

Marca `nucleo`. Forma: interface, abstrata. 30 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Initialise` | metodo | `void` (CommonUtils.Localisation.ILocalisationManager, Configuration.IManager, Configuration.IManager, CommonUtils.IDialogHelper) |
| 2 | `PostLaunchInitialise` | metodo | `void` |
| 3 | `FrameTick` | metodo | `void` |
| 4 | `Update` | metodo | `void` |
| 5 | `Render` | metodo | `void` |
| 6 | `OnResume` | metodo | `void` |
| 7 | `PrepareForSuspendAsync` | metodo | `Windows.Foundation.IAsyncAction` (bool) |
| 8 | `FlushRenderingConfiguration` | metodo | `void` (bool) |
| 9 | `UpdateCloudConfigValues` | metodo | `void` |
| 10 | `get_CanvasService` | propriedade | `CoreEngine.ICanvasService` |
| 11 | `get_CameraService` | propriedade | `CoreEngine.Camera.ICameraService` |
| 12 | `get_ToolsService` | propriedade | `CoreEngine.IToolsService` |
| 13 | `get_FileManager` | propriedade | `CoreEngine.IFileManager` |
| 14 | `get_SessionManager` | propriedade | `CoreEngine.ISessionManager` |
| 15 | `get_SelectionService` | propriedade | `CoreEngine.ISelectionService` |
| 16 | `get_ClipboardService` | propriedade | `CoreEngine.IClipboardService` |
| 17 | `get_UndoService` | propriedade | `CoreEngine.IUndoService` |
| 18 | `get_AlignmentService` | propriedade | `CoreEngine.IAlignmentService` |
| 19 | `get_SceneEnvService` | propriedade | `CoreEngine.ISceneEnvService` |
| 20 | `get_MaterialPreviewGenerator` | propriedade | `CoreEngine.IMaterialPreviewGenerator` |
| 21 | `get_MemoryReporterService` | propriedade | `CoreEngine.IMemoryReporterService` |
| 22 | `get_StateTracker` | propriedade | `CoreEngine.IAppStateTracker` |
| 23 | `get_SceneInfoService` | propriedade | `CoreEngine.ISceneInfoService` |
| 24 | `get_HelpService` | propriedade | `CoreEngine.IHelpService` |
| 25 | `get_VideoExportService` | propriedade | `CoreEngine.IVideoExportService` |
| 26 | `get_EdpService` | propriedade | `CoreEngine.IEdpService` |
| 27 | `get_QualitySettingsService` | propriedade | `CoreEngine.Quality.IQualitySettingsService` |
| 28 | `get_ActivityService` | propriedade | `CoreEngine.IActivityService` |
| 29 | `get_DocumentManager` | propriedade | `CoreEngine.IDocumentManager` |
| 30 | `get_AnimationService` | propriedade | `CoreEngine.AnimationService` |

#### CoreEngine.__IModelCoreFactoryPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.__IModelCoreFactoryStatics

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateModelCore` | metodo | `CoreEngine.IModelCore` |

#### CoreEngine.ModelCoreFactory

Marca `nucleo`. Forma: final. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IModelCoreFactoryPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateModelCore` | metodo | `CoreEngine.IModelCore` |
| 2 | `.ctor` | construtor | `void` |

#### CoreEngine.ActivityStateChangedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ActivityState) |

#### CoreEngine.IActivityService

Marca `nucleo`. Forma: interface, abstrata. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `RequestActivity` | metodo | `void` (CoreEngine.ActivityType) |
| 2 | `PopActivity` | metodo | `void` |
| 3 | `add_ActivityStateChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ActivityStateChangedHandler) |
| 4 | `remove_ActivityStateChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.EngineConfigIdUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (string) |

#### CoreEngine.ISceneEnvService

Marca `nucleo`. Forma: interface, abstrata. 12 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_EngineConfigIdUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.EngineConfigIdUpdatedHandler) |
| 2 | `remove_EngineConfigIdUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `get_EngineConfigJsonStr` | propriedade | `string` |
| 4 | `set_EngineConfigJsonStr` | metodo | `void` (string) |
| 5 | `SetEngineConfigById` | metodo | `void` (string, bool) |
| 6 | `SetDefaultConfigId` | metodo | `void` (string) |
| 7 | `ResetCameraForCurrentView` | metodo | `void` |
| 8 | `GetCurrentEngineConfigurationString` | metodo | `string` |
| 9 | `GetEngineConfigString` | metodo | `string` (string) |
| 10 | `ResetEngineConfigToDefault` | metodo | `void` |
| 11 | `EnterNormalizedMode` | metodo | `void` (bool) |
| 12 | `ExitNormalizedMode` | metodo | `void` |

#### CoreEngine.IMemoryReporterService

Marca `fora de ambito`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetCurrentMemoryUsage` | metodo | `uint64` |
| 2 | `GetTotalAvailableMemory` | metodo | `uint64` |

#### CoreEngine.__IMemoryReporterServicePublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.MemoryReporterService

Marca `fora de ambito`. Forma: final. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IMemoryReporterService`, `CoreEngine.__IMemoryReporterServicePublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetCurrentMemoryUsage` | metodo | `uint64` |
| 2 | `GetTotalAvailableMemory` | metodo | `uint64` |
| 3 | `.ctor` | construtor | `void` |

#### CoreEngine.VideoExportEnabledChangedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (bool) |

#### CoreEngine.IVideoExportService

Marca `nucleo`. Forma: interface, abstrata. 11 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `PostLaunchInitialization` | metodo | `void` |
| 2 | `StartRecording` | metodo | `void` |
| 3 | `CaptureSnapshot` | metodo | `void` |
| 4 | `ResetAsync` | metodo | `Windows.Foundation.IAsyncAction` |
| 5 | `SaveAsync` | metodo | `Windows.Foundation.IAsyncAction` (Windows.Storage.StorageFile) |
| 6 | `FinishRecordingAsync` | metodo | `Windows.Foundation.IAsyncAction` |
| 7 | `get_Enabled` | propriedade | `bool` |
| 8 | `get_IsRecording` | propriedade | `bool` |
| 9 | `get_CanSave` | propriedade | `bool` |
| 10 | `add_EnabledChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.VideoExportEnabledChangedHandler) |
| 11 | `remove_EnabledChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.ActivityType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 54 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `None` | campo | `CoreEngine.ActivityType` |
| 3 | `FreeRotate` | campo | `CoreEngine.ActivityType` |
| 4 | `FillClick` | campo | `CoreEngine.ActivityType` |
| 5 | `Selection` | campo | `CoreEngine.ActivityType` |
| 6 | `Manipulation` | campo | `CoreEngine.ActivityType` |
| 7 | `Import3dObject` | campo | `CoreEngine.ActivityType` |
| 8 | `DrawingToolSolidColor` | campo | `CoreEngine.ActivityType` |
| 9 | `DrawingToolNoFill` | campo | `CoreEngine.ActivityType` |
| 10 | `DrawingToolNoOutline` | campo | `CoreEngine.ActivityType` |
| 11 | `LineSticker` | campo | `CoreEngine.ActivityType` |
| 12 | `ShapeSticker` | campo | `CoreEngine.ActivityType` |
| 13 | `StickerToolPreset` | campo | `CoreEngine.ActivityType` |
| 14 | `StickerToolTexture` | campo | `CoreEngine.ActivityType` |
| 15 | `StickerToolCustom` | campo | `CoreEngine.ActivityType` |
| 16 | `TextTool2d` | campo | `CoreEngine.ActivityType` |
| 17 | `TextTool3d` | campo | `CoreEngine.ActivityType` |
| 18 | `Scene` | campo | `CoreEngine.ActivityType` |
| 19 | `Canvas` | campo | `CoreEngine.ActivityType` |
| 20 | `ColorPipette` | campo | `CoreEngine.ActivityType` |
| 21 | `ManipulationCrop` | campo | `CoreEngine.ActivityType` |
| 22 | `BrushToolMarker3d` | campo | `CoreEngine.ActivityType` |
| 23 | `BrushToolGraphitePencil3d` | campo | `CoreEngine.ActivityType` |
| 24 | `BrushToolCrayon3d` | campo | `CoreEngine.ActivityType` |
| 25 | `BrushToolOilBrush3d` | campo | `CoreEngine.ActivityType` |
| 26 | `BrushToolSprayCan3d` | campo | `CoreEngine.ActivityType` |
| 27 | `BrushToolEraser3d` | campo | `CoreEngine.ActivityType` |
| 28 | `BrushToolPixelPencil3d` | campo | `CoreEngine.ActivityType` |
| 29 | `BrushToolWatercolor` | campo | `CoreEngine.ActivityType` |
| 30 | `BrushToolCalligraphy3d` | campo | `CoreEngine.ActivityType` |
| 31 | `Shape3dCube` | campo | `CoreEngine.ActivityType` |
| 32 | `Shape3dSphere` | campo | `CoreEngine.ActivityType` |
| 33 | `Shape3dCylinder` | campo | `CoreEngine.ActivityType` |
| 34 | `Shape3dCapsule` | campo | `CoreEngine.ActivityType` |
| 35 | `Shape3dTorus` | campo | `CoreEngine.ActivityType` |
| 36 | `Shape3dCone` | campo | `CoreEngine.ActivityType` |
| 37 | `Shape3dPipe` | campo | `CoreEngine.ActivityType` |
| 38 | `Shape3dHemisphere` | campo | `CoreEngine.ActivityType` |
| 39 | `Shape3dQuarterTorus` | campo | `CoreEngine.ActivityType` |
| 40 | `Shape3dPyramid` | campo | `CoreEngine.ActivityType` |
| 41 | `Shape3dQuad` | campo | `CoreEngine.ActivityType` |
| 42 | `Shape3dWoman` | campo | `CoreEngine.ActivityType` |
| 43 | `Shape3dMan` | campo | `CoreEngine.ActivityType` |
| 44 | `Shape3dFish` | campo | `CoreEngine.ActivityType` |
| 45 | `Shape3dDog` | campo | `CoreEngine.ActivityType` |
| 46 | `Shape3dCat` | campo | `CoreEngine.ActivityType` |
| 47 | `Freehand3dShapeToolFlat` | campo | `CoreEngine.ActivityType` |
| 48 | `Freehand3dShapeToolRound` | campo | `CoreEngine.ActivityType` |
| 49 | `VolumeBrush` | campo | `CoreEngine.ActivityType` |
| 50 | `Community` | campo | `CoreEngine.ActivityType` |
| 51 | `Publish` | campo | `CoreEngine.ActivityType` |
| 52 | `EditCamera` | campo | `CoreEngine.ActivityType` |
| 53 | `FreeviewCamera` | campo | `CoreEngine.ActivityType` |
| 54 | `NumActivities` | campo | `CoreEngine.ActivityType` |

#### CoreEngine.__IStickerFactoryOutputPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 5 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetScreenPosition` | metodo | `Windows.Foundation.Point` |
| 2 | `GetTextureSize` | metodo | `Windows.Foundation.Size` |
| 3 | `GetFlippedHorizontal` | metodo | `bool` |
| 4 | `GetFlippedVertical` | metodo | `bool` |
| 5 | `GetRotation` | metodo | `float32` |

#### CoreEngine.StickerFactoryOutput

Marca `nucleo`. Forma: final. 5 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IStickerFactoryOutputPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetScreenPosition` | metodo | `Windows.Foundation.Point` |
| 2 | `GetTextureSize` | metodo | `Windows.Foundation.Size` |
| 3 | `GetFlippedHorizontal` | metodo | `bool` |
| 4 | `GetFlippedVertical` | metodo | `bool` |
| 5 | `GetRotation` | metodo | `float32` |

#### CoreEngine.__IVideoHeroDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_Title` | propriedade | `string` |
| 2 | `get_Src` | propriedade | `string` |
| 3 | `get_PosterImage` | propriedade | `string` |
| 4 | `get_ClosedCaptions` | propriedade | `string` |
| 5 | `get_CaptionsLanguage` | propriedade | `string` |
| 6 | `get_CcEnabledByDefault` | propriedade | `bool` |

#### CoreEngine.__IVideoHeroDataStatics

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.VideoHeroData` (string) |

#### CoreEngine.VideoHeroData

Marca `fora de ambito`. Forma: final. 7 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IVideoHeroDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.VideoHeroData` (string) |
| 2 | `get_Title` | propriedade | `string` |
| 3 | `get_Src` | propriedade | `string` |
| 4 | `get_PosterImage` | propriedade | `string` |
| 5 | `get_ClosedCaptions` | propriedade | `string` |
| 6 | `get_CaptionsLanguage` | propriedade | `string` |
| 7 | `get_CcEnabledByDefault` | propriedade | `bool` |

#### CoreEngine.__IStaticHeroDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 6 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ChallengeId` | propriedade | `string` |
| 2 | `get_Title` | propriedade | `string` |
| 3 | `get_Subtitle` | propriedade | `string` |
| 4 | `get_Description` | propriedade | `string` |
| 5 | `get_ButtonText` | propriedade | `string` |
| 6 | `get_Image` | propriedade | `string` |

#### CoreEngine.__IStaticHeroDataStatics

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.StaticHeroData` (string) |

#### CoreEngine.StaticHeroData

Marca `fora de ambito`. Forma: final. 7 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IStaticHeroDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.StaticHeroData` (string) |
| 2 | `get_ChallengeId` | propriedade | `string` |
| 3 | `get_Title` | propriedade | `string` |
| 4 | `get_Subtitle` | propriedade | `string` |
| 5 | `get_Description` | propriedade | `string` |
| 6 | `get_ButtonText` | propriedade | `string` |
| 7 | `get_Image` | propriedade | `string` |

#### CoreEngine.__ISecondaryChallengeDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_ChallengeId` | propriedade | `string` |
| 2 | `get_Title` | propriedade | `string` |
| 3 | `get_Image` | propriedade | `string` |

#### CoreEngine.__ISecondaryChallengeDataStatics

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.SecondaryChallengeData` (string) |

#### CoreEngine.SecondaryChallengeData

Marca `fora de ambito`. Forma: final. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__ISecondaryChallengeDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.SecondaryChallengeData` (string) |
| 2 | `get_ChallengeId` | propriedade | `string` |
| 3 | `get_Title` | propriedade | `string` |
| 4 | `get_Image` | propriedade | `string` |

#### CoreEngine.__ILandingPageDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_VideoHeros` | propriedade | `Windows.Foundation.Collections.IVector`1<CoreEngine.VideoHeroData>` |
| 2 | `get_StaticHeros` | propriedade | `Windows.Foundation.Collections.IVector`1<CoreEngine.StaticHeroData>` |
| 3 | `get_SecondaryChallenges` | propriedade | `Windows.Foundation.Collections.IVector`1<CoreEngine.SecondaryChallengeData>` |

#### CoreEngine.__ILandingPageDataStatics

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.LandingPageData` (string) |

#### CoreEngine.LandingPageData

Marca `fora de ambito`. Forma: final. 4 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__ILandingPageDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.LandingPageData` (string) |
| 2 | `get_VideoHeros` | propriedade | `Windows.Foundation.Collections.IVector`1<CoreEngine.VideoHeroData>` |
| 3 | `get_StaticHeros` | propriedade | `Windows.Foundation.Collections.IVector`1<CoreEngine.StaticHeroData>` |
| 4 | `get_SecondaryChallenges` | propriedade | `Windows.Foundation.Collections.IVector`1<CoreEngine.SecondaryChallengeData>` |

#### CoreEngine.__IStartScreenDataPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `get_LandingPage` | propriedade | `CoreEngine.LandingPageData` |
| 2 | `get_ContentSetID` | propriedade | `string` |
| 3 | `get_IsEmpty` | propriedade | `bool` |

#### CoreEngine.__IStartScreenDataStatics

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `Parse` | metodo | `CoreEngine.StartScreenData` (string) |

#### CoreEngine.StartScreenData

Marca `fora de ambito`. Forma: final. 5 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IStartScreenDataPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` |
| 2 | `Parse` | metodo | `CoreEngine.StartScreenData` (string) |
| 3 | `get_LandingPage` | propriedade | `CoreEngine.LandingPageData` |
| 4 | `get_ContentSetID` | propriedade | `string` |
| 5 | `get_IsEmpty` | propriedade | `bool` |

#### CoreEngine.IStartScreenServiceProvider

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetStartScreenDataAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<CoreEngine.StartScreenData>` (string) |

#### CoreEngine.__IStartScreenServiceProviderPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.StartScreenServiceProvider

Marca `fora de ambito`. Forma: final. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.IStartScreenServiceProvider`, `CoreEngine.__IStartScreenServiceProviderPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetStartScreenDataAsync` | metodo | `Windows.Foundation.IAsyncOperation`1<CoreEngine.StartScreenData>` (string) |
| 2 | `.ctor` | construtor | `void` |

#### CoreEngine.AnchorType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 10 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Left` | campo | `CoreEngine.AnchorType` |
| 3 | `Top` | campo | `CoreEngine.AnchorType` |
| 4 | `Right` | campo | `CoreEngine.AnchorType` |
| 5 | `Bottom` | campo | `CoreEngine.AnchorType` |
| 6 | `Center` | campo | `CoreEngine.AnchorType` |
| 7 | `TopLeft` | campo | `CoreEngine.AnchorType` |
| 8 | `TopRight` | campo | `CoreEngine.AnchorType` |
| 9 | `BottomLeft` | campo | `CoreEngine.AnchorType` |
| 10 | `BottomRight` | campo | `CoreEngine.AnchorType` |

#### CoreEngine.ExportVideoFrameRate

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 12 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Fps10` | campo | `CoreEngine.ExportVideoFrameRate` |
| 3 | `First` | campo | `CoreEngine.ExportVideoFrameRate` |
| 4 | `Fps15` | campo | `CoreEngine.ExportVideoFrameRate` |
| 5 | `Fps20` | campo | `CoreEngine.ExportVideoFrameRate` |
| 6 | `Fps24NTSC` | campo | `CoreEngine.ExportVideoFrameRate` |
| 7 | `Fps24` | campo | `CoreEngine.ExportVideoFrameRate` |
| 8 | `Fps25` | campo | `CoreEngine.ExportVideoFrameRate` |
| 9 | `Fps30NTSC` | campo | `CoreEngine.ExportVideoFrameRate` |
| 10 | `Fps30` | campo | `CoreEngine.ExportVideoFrameRate` |
| 11 | `Fps60` | campo | `CoreEngine.ExportVideoFrameRate` |
| 12 | `Last` | campo | `CoreEngine.ExportVideoFrameRate` |

#### CoreEngine.PropertyUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ExportPropertyChangeType) |

#### CoreEngine.DimensionsUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ExportDimensionsChangeType, bool) |

#### CoreEngine.OutOfRangeHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.ExportDimensionsChangeType, CoreEngine.ExportDimensionType, int32, int32) |

#### CoreEngine.SavePreviewCameraAnimationCompletedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (bool) |

#### CoreEngine.IExport2DSession

Marca `nucleo`. Forma: interface, abstrata. 51 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_SavePreviewGenerationCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 2 | `remove_SavePreviewGenerationCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_SavePreviewCameraAnimationBeginning` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 4 | `remove_SavePreviewCameraAnimationBeginning` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_SavePreviewCameraAnimationCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.SavePreviewCameraAnimationCompletedHandler) |
| 6 | `remove_SavePreviewCameraAnimationCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_PropertyUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.PropertyUpdatedHandler) |
| 8 | `remove_PropertyUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_DimensionsUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.DimensionsUpdatedHandler) |
| 10 | `remove_DimensionsUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `add_OutOfRange` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.OutOfRangeHandler) |
| 12 | `remove_OutOfRange` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `GetImageWidth` | metodo | `float32` |
| 14 | `GetImageHeight` | metodo | `float32` |
| 15 | `GetInitialZoomScale` | metodo | `float32` |
| 16 | `GetFrameWidth` | metodo | `int32` |
| 17 | `GetFrameHeight` | metodo | `int32` |
| 18 | `GetScaledFrameWidth` | metodo | `int32` |
| 19 | `GetScaledFrameHeight` | metodo | `int32` |
| 20 | `GetImageSizeKB` | metodo | `int32` |
| 21 | `GetIs3DViewOn` | metodo | `bool` |
| 22 | `GetIsCanvasTransparent` | metodo | `bool` |
| 23 | `GetIsSessionDirty` | metodo | `bool` |
| 24 | `GetIs3DViewEnabled` | metodo | `bool` |
| 25 | `GetScalingFactor` | metodo | `float32` |
| 26 | `GetViewportSize` | metodo | `Windows.Foundation.Size` |
| 27 | `GetImageSource` | metodo | `Windows.UI.Xaml.Media.Imaging.WriteableBitmap` |
| 28 | `GetFileExtension` | metodo | `string` |
| 29 | `SetScaledDimensions` | metodo | `void` (int32, int32, bool) |
| 30 | `SetScalingFactor` | metodo | `void` (float32) |
| 31 | `SetImageHeight` | metodo | `void` (float32, bool, bool) |
| 32 | `SetImageWidth` | metodo | `void` (float32, bool, bool) |
| 33 | `SetScaledFrameHeight` | metodo | `void` (int32, bool, bool) |
| 34 | `SetScaledFrameWidth` | metodo | `void` (int32, bool, bool) |
| 35 | `SetIs3DViewOn` | metodo | `void` (bool, bool) |
| 36 | `SetIsCanvasTransparent` | metodo | `void` (bool) |
| 37 | `SetFileExtension` | metodo | `void` (string) |
| 38 | `SetHasSeenAdjustAngleAndFraming` | metodo | `void` (bool) |
| 39 | `SetIs3DViewEnabled` | metodo | `void` (bool) |
| 40 | `SetSceneInfoTelemetry` | metodo | `void` |
| 41 | `SetUpAdjustAngleAndFramingSettings` | metodo | `void` |
| 42 | `CancelImagePreview` | metodo | `void` |
| 43 | `RefreshPreview` | metodo | `void` |
| 44 | `ResetCamera` | metodo | `void` |
| 45 | `UpdateForSavePreview` | metodo | `void` (bool) |
| 46 | `SetupCameraForSavePreview` | metodo | `void` |
| 47 | `SetupCameraForInitialVideoPreview` | metodo | `void` |
| 48 | `ResetCameraForVideoPreview` | metodo | `void` |
| 49 | `ResetImageSizeToCanvasSize` | metodo | `void` |
| 50 | `Convert_PremultipliedBGRA_To_StraightRGBA` | metodo | `Windows.UI.Xaml.Media.Imaging.WriteableBitmap` (Windows.UI.Xaml.Media.Imaging.WriteableBitmap, bool) |
| 51 | `Convert_StraightRGBA_To_PremultipliedBGRA` | metodo | `Windows.UI.Xaml.Media.Imaging.WriteableBitmap` (Windows.UI.Xaml.Media.Imaging.WriteableBitmap, bool) |

#### CoreEngine.ExportVideoPropertyUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.VideoExportPropertyChangeType) |

#### CoreEngine.ExportVideoProgressUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (float64) |

#### CoreEngine.VideoOutOfRangeHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.VideoExportPropertyChangeType, CoreEngine.VideoExportDimensionType, int32, int32) |

#### CoreEngine.IExportVideoSession

Marca `nucleo`. Forma: interface, abstrata. 31 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_PropertyUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ExportVideoPropertyUpdatedHandler) |
| 2 | `remove_PropertyUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_ProgressUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.ExportVideoProgressUpdatedHandler) |
| 4 | `remove_ProgressUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_OutOfRange` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.VideoOutOfRangeHandler) |
| 6 | `remove_OutOfRange` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `GetVideoWidth` | metodo | `uint32` |
| 8 | `GetVideoHeight` | metodo | `uint32` |
| 9 | `GetVideoExportFormat` | metodo | `CoreEngine.VideoExport.VideoExportFormat` |
| 10 | `GetFps` | metodo | `CoreEngine.ExportVideoFrameRate` |
| 11 | `GetQuality` | metodo | `uint32` |
| 12 | `GetMp4NumberLoops` | metodo | `uint32` |
| 13 | `GetTotalDurationSeconds` | metodo | `float32` |
| 14 | `GetAnimationType` | metodo | `CoreEngine.SceneAnimationType` |
| 15 | `GetSpeed` | metodo | `float32` |
| 16 | `GetMinSpeed` | metodo | `float32` |
| 17 | `SetDimensions` | metodo | `void` (uint32, uint32) |
| 18 | `SetVideoHeight` | metodo | `void` (uint32, bool, bool) |
| 19 | `SetVideoWidth` | metodo | `void` (uint32, bool, bool) |
| 20 | `SetVideoExportFormat` | metodo | `void` (CoreEngine.VideoExport.VideoExportFormat, bool) |
| 21 | `SetFps` | metodo | `void` (CoreEngine.ExportVideoFrameRate) |
| 22 | `SetSpeedMultiplier` | metodo | `void` (float32) |
| 23 | `SetQuality` | metodo | `void` (uint32) |
| 24 | `SetMp4NumberLoops` | metodo | `void` (uint32) |
| 25 | `ResetOptions` | metodo | `void` |
| 26 | `FireProgressUpdated` | metodo | `void` |
| 27 | `IsFpsOptionsSupportedByExportFormat` | metodo | `bool` (CoreEngine.ExportVideoFrameRate, CoreEngine.VideoExport.VideoExportFormat) |
| 28 | `ExportVideo` | metodo | `Windows.Foundation.IAsyncOperation`1<bool>` (Windows.Storage.StorageFile) |
| 29 | `Play` | metodo | `void` (CoreEngine.SceneAnimationType) |
| 30 | `Stop` | metodo | `void` |
| 31 | `CancelExport` | metodo | `void` |

#### CoreEngine.__IExportSessionFactoryPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.__IExportSessionFactoryStatics

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateExport2DSession` | metodo | `CoreEngine.IExport2DSession` (CoreEngine.Quality.IQualitySettingsService, CoreEngine.IFileManager, CoreEngine.ICanvasService, CoreEngine.Camera.ICameraService, string, Windows.Foundation.Size, string, float32, bool, bool) |
| 2 | `CreateExportVideoSession` | metodo | `CoreEngine.IExportVideoSession` (CoreEngine.Camera.ICameraService, CoreEngine.ICanvasService, CoreEngine.IEdpService, CoreEngine.IFileManager, CoreEngine.Quality.IQualitySettingsService, Configuration.IManager, CoreEngine.IDocumentManager, CoreEngine.AnimationService) |

#### CoreEngine.ExportSessionFactory

Marca `nucleo`. Forma: final. 3 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IExportSessionFactoryPublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `CreateExport2DSession` | metodo | `CoreEngine.IExport2DSession` (CoreEngine.Quality.IQualitySettingsService, CoreEngine.IFileManager, CoreEngine.ICanvasService, CoreEngine.Camera.ICameraService, string, Windows.Foundation.Size, string, float32, bool, bool) |
| 2 | `CreateExportVideoSession` | metodo | `CoreEngine.IExportVideoSession` (CoreEngine.Camera.ICameraService, CoreEngine.ICanvasService, CoreEngine.IEdpService, CoreEngine.IFileManager, CoreEngine.Quality.IQualitySettingsService, Configuration.IManager, CoreEngine.IDocumentManager, CoreEngine.AnimationService) |
| 3 | `.ctor` | construtor | `void` |

#### CoreEngine.ExportDimensionsChangeType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Dimensions` | campo | `CoreEngine.ExportDimensionsChangeType` |
| 3 | `FrameDimensions` | campo | `CoreEngine.ExportDimensionsChangeType` |

#### CoreEngine.ExportDimensionType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Width` | campo | `CoreEngine.ExportDimensionType` |
| 3 | `Height` | campo | `CoreEngine.ExportDimensionType` |

#### CoreEngine.ExportPropertyChangeType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `ImageSource` | campo | `CoreEngine.ExportPropertyChangeType` |
| 3 | `FileSize` | campo | `CoreEngine.ExportPropertyChangeType` |
| 4 | `Transparency` | campo | `CoreEngine.ExportPropertyChangeType` |
| 5 | `FileExtension` | campo | `CoreEngine.ExportPropertyChangeType` |

#### CoreEngine.VideoExportPropertyChangeType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 8 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Dimensions` | campo | `CoreEngine.VideoExportPropertyChangeType` |
| 3 | `FrameRate` | campo | `CoreEngine.VideoExportPropertyChangeType` |
| 4 | `OutputFormat` | campo | `CoreEngine.VideoExportPropertyChangeType` |
| 5 | `OutputQuality` | campo | `CoreEngine.VideoExportPropertyChangeType` |
| 6 | `NumberLoops` | campo | `CoreEngine.VideoExportPropertyChangeType` |
| 7 | `Duration` | campo | `CoreEngine.VideoExportPropertyChangeType` |
| 8 | `MinSpeed` | campo | `CoreEngine.VideoExportPropertyChangeType` |

#### CoreEngine.VideoExportDimensionType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `Width` | campo | `CoreEngine.VideoExportDimensionType` |
| 3 | `Height` | campo | `CoreEngine.VideoExportDimensionType` |

#### CoreEngine.__IActivityStatePublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ActivityStackSize` | metodo | `uint64` |
| 2 | `GetActivityStackAt` | metodo | `CoreEngine.ActivityType` (uint64) |

#### CoreEngine.ActivityState

Marca `nucleo`. Forma: final. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.__IActivityStatePublicNonVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ActivityStackSize` | metodo | `uint64` |
| 2 | `GetActivityStackAt` | metodo | `CoreEngine.ActivityType` (uint64) |

### Namespace CoreEngine.Camera

#### CoreEngine.Camera.CameraViewUpdatedHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.Camera.ICameraView) |

#### CoreEngine.Camera.ICameraView

Marca `nucleo`. Forma: interface, abstrata. 13 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_CameraViewUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.Camera.CameraViewUpdatedHandler) |
| 2 | `remove_CameraViewUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `get_Id` | propriedade | `string` |
| 4 | `get_ViewType` | propriedade | `CoreEngine.Camera.CameraViewType` |
| 5 | `ResetView` | metodo | `void` |
| 6 | `get_ZoomPercentage` | propriedade | `float32` |
| 7 | `get_ViewPosition` | propriedade | `Windows.Foundation.Point` |
| 8 | `set_ViewPosition` | metodo | `void` (Windows.Foundation.Point) |
| 9 | `get_ViewSpanPercentages` | propriedade | `Windows.Foundation.Point` |
| 10 | `ZoomOnPoint` | metodo | `void` (float32, Windows.Foundation.Point, bool) |
| 11 | `Pan` | metodo | `void` (Windows.Foundation.Point) |
| 12 | `Orbit` | metodo | `void` (Windows.Foundation.Point) |
| 13 | `SetEditInFreeview` | metodo | `void` (bool) |

#### CoreEngine.Camera.CameraTransitionHandler

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` (CoreEngine.Camera.ICameraView, CoreEngine.Camera.ICameraView) |

#### CoreEngine.Camera.ICameraService

Marca `nucleo`. Forma: interface, abstrata. 20 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_CameraSettingsChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.Camera.CameraViewUpdatedHandler) |
| 2 | `remove_CameraSettingsChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `add_CurrentCameraViewChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.Camera.CameraViewUpdatedHandler) |
| 4 | `remove_CurrentCameraViewChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 5 | `add_CameraViewTransitionStarted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.Camera.CameraTransitionHandler) |
| 6 | `remove_CameraViewTransitionStarted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 7 | `add_CameraViewTransitionCompleted` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.Camera.CameraTransitionHandler) |
| 8 | `remove_CameraViewTransitionCompleted` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 9 | `add_IsEditInFreeviewChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandlerBool) |
| 10 | `remove_IsEditInFreeviewChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 11 | `get_CameraViews` | propriedade | `Windows.Foundation.Collections.IVectorView`1<CoreEngine.Camera.ICameraView>` |
| 12 | `get_CurrentCameraView` | propriedade | `CoreEngine.Camera.ICameraView` |
| 13 | `SwitchCurrentCameraView` | metodo | `void` (CoreEngine.Camera.CameraViewType, bool) |
| 14 | `SwitchCurrentCameraView` | metodo | `void` (CoreEngine.Camera.CameraViewType) |
| 15 | `SwitchCurrentCameraView` | metodo | `void` (CoreEngine.Camera.ICameraView, bool) |
| 16 | `SwitchCurrentCameraView` | metodo | `void` (CoreEngine.Camera.ICameraView) |
| 17 | `GetViewSize` | metodo | `Windows.Foundation.Size` |
| 18 | `GetViewScale` | metodo | `float32` |
| 19 | `SetEditInFreeview` | metodo | `void` (bool) |
| 20 | `IsEditInFreeview` | metodo | `bool` |

#### CoreEngine.Camera.CameraViewType

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 7 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `View2D` | campo | `CoreEngine.Camera.CameraViewType` |
| 3 | `View3D` | campo | `CoreEngine.Camera.CameraViewType` |
| 4 | `ViewZDepth` | campo | `CoreEngine.Camera.CameraViewType` |
| 5 | `ViewOrbit` | campo | `CoreEngine.Camera.CameraViewType` |
| 6 | `ViewCommunity` | campo | `CoreEngine.Camera.CameraViewType` |
| 7 | `ViewOutputCentre` | campo | `CoreEngine.Camera.CameraViewType` |

#### CoreEngine.Camera.__IOrbitViewPublicNonVirtuals

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `IsCameraLocked` | metodo | `bool` |

#### CoreEngine.Camera.__IOrbitViewProtectedVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.Camera.OrbitView

Marca `nucleo`. Forma: final. 14 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `CoreEngine.Camera.ICameraView`, `CoreEngine.Camera.__IOrbitViewPublicNonVirtuals`, `CoreEngine.Camera.__IOrbitViewProtectedVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `add_CameraViewUpdated` | evento | `Windows.Foundation.EventRegistrationToken` (CoreEngine.Camera.CameraViewUpdatedHandler) |
| 2 | `remove_CameraViewUpdated` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 3 | `get_Id` | propriedade | `string` |
| 4 | `get_ViewType` | propriedade | `CoreEngine.Camera.CameraViewType` |
| 5 | `ResetView` | metodo | `void` |
| 6 | `get_ZoomPercentage` | propriedade | `float32` |
| 7 | `get_ViewPosition` | propriedade | `Windows.Foundation.Point` |
| 8 | `set_ViewPosition` | metodo | `void` (Windows.Foundation.Point) |
| 9 | `get_ViewSpanPercentages` | propriedade | `Windows.Foundation.Point` |
| 10 | `ZoomOnPoint` | metodo | `void` (float32, Windows.Foundation.Point, bool) |
| 11 | `Pan` | metodo | `void` (Windows.Foundation.Point) |
| 12 | `Orbit` | metodo | `void` (Windows.Foundation.Point) |
| 13 | `SetEditInFreeview` | metodo | `void` (bool) |
| 14 | `IsCameraLocked` | metodo | `bool` |

#### CoreEngine.Camera.OutputCentreAnimationCallbackDelegate

Marca `nucleo`. Forma: final, delegado. 2 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.MulticastDelegate`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `.ctor` | construtor | `void` (object, IntPtr) |
| 2 | `Invoke` | metodo | `void` |

#### CoreEngine.Camera.IOutputCentreView

Marca `nucleo`. Forma: interface, abstrata. 10 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

Implementa `CoreEngine.Camera.ICameraView`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `ResetViewWithAnimation` | metodo | `void` (float32, bool) |
| 2 | `SetFrameSize` | metodo | `void` (uint32, uint32, bool, CoreEngine.Camera.OutputCentreAnimationCallbackDelegate) |
| 3 | `AnimateFrameSizeAndZoomScale` | metodo | `void` (uint32, uint32, float32, CoreEngine.Camera.OutputCentreAnimationCallbackDelegate) |
| 4 | `SetAspectRatio` | metodo | `void` (float32) |
| 5 | `PushCurrentSettings` | metodo | `void` |
| 6 | `PopAndRevertCurrentSettings` | metodo | `void` |
| 7 | `PopAndInheritCurrentSettings` | metodo | `void` |
| 8 | `ResetStack` | metodo | `void` |
| 9 | `ShakeCamera` | metodo | `void` |
| 10 | `FlushAnimation` | metodo | `void` |

### Namespace CoreEngine.Quality

#### CoreEngine.Quality.IQualityProvider

Marca `nucleo`. Forma: interface, abstrata. 1 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `GetQualityLevel` | metodo | `CoreEngine.Quality.QualityLevel` |

#### CoreEngine.Quality.IQualitySettingsService

Marca `nucleo`. Forma: interface, abstrata. 14 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetQualityLevel` | metodo | `void` (CoreEngine.Quality.QualityLevel) |
| 2 | `GetQualityLevel` | metodo | `CoreEngine.Quality.QualityLevel` |
| 3 | `GetRecommendedQualityLevel` | metodo | `CoreEngine.Quality.QualityLevel` |
| 4 | `GetImageMaxPixels` | metodo | `uint64` |
| 5 | `GetImageMaxExtentWidth` | metodo | `uint32` |
| 6 | `GetImageMaxExtentHeight` | metodo | `uint32` |
| 7 | `GetImageMaxExtentForOpen` | metodo | `uint32` |
| 8 | `SetSmooth3DFiltering` | metodo | `void` (CoreEngine.Quality.SmoothingLevel) |
| 9 | `GetSmooth3DFiltering` | metodo | `CoreEngine.Quality.SmoothingLevel` |
| 10 | `Tick` | metodo | `void` |
| 11 | `add_QualityLevelChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 12 | `remove_QualityLevelChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `add_SmoothingLevelChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 14 | `remove_SmoothingLevelChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |

#### CoreEngine.Quality.QualityLevel

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 5 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `NotSet` | campo | `CoreEngine.Quality.QualityLevel` |
| 3 | `Low` | campo | `CoreEngine.Quality.QualityLevel` |
| 4 | `Medium` | campo | `CoreEngine.Quality.QualityLevel` |
| 5 | `High` | campo | `CoreEngine.Quality.QualityLevel` |

#### CoreEngine.Quality.SmoothingLevel

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 4 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `NotSet` | campo | `CoreEngine.Quality.SmoothingLevel` |
| 3 | `Enabled` | campo | `CoreEngine.Quality.SmoothingLevel` |
| 4 | `Disabled` | campo | `CoreEngine.Quality.SmoothingLevel` |

#### CoreEngine.Quality.__IQualitySettingsServiceProtectedVirtuals

Marca `nucleo`. Forma: interface, abstrata. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

#### CoreEngine.Quality.QualitySettingsService

Marca `nucleo`. Forma: final. 16 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Object`.

Implementa `Windows.Foundation.IClosable`, `CoreEngine.Quality.IQualitySettingsService`, `CoreEngine.Quality.__IQualitySettingsServiceProtectedVirtuals`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `SetQualityLevel` | metodo | `void` (CoreEngine.Quality.QualityLevel) |
| 2 | `GetQualityLevel` | metodo | `CoreEngine.Quality.QualityLevel` |
| 3 | `GetRecommendedQualityLevel` | metodo | `CoreEngine.Quality.QualityLevel` |
| 4 | `GetImageMaxPixels` | metodo | `uint64` |
| 5 | `GetImageMaxExtentWidth` | metodo | `uint32` |
| 6 | `GetImageMaxExtentHeight` | metodo | `uint32` |
| 7 | `GetImageMaxExtentForOpen` | metodo | `uint32` |
| 8 | `SetSmooth3DFiltering` | metodo | `void` (CoreEngine.Quality.SmoothingLevel) |
| 9 | `GetSmooth3DFiltering` | metodo | `CoreEngine.Quality.SmoothingLevel` |
| 10 | `Tick` | metodo | `void` |
| 11 | `add_QualityLevelChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 12 | `remove_QualityLevelChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 13 | `add_SmoothingLevelChanged` | evento | `Windows.Foundation.EventRegistrationToken` (CommonUtils.SimpleEventHandler) |
| 14 | `remove_SmoothingLevelChanged` | evento | `void` (Windows.Foundation.EventRegistrationToken) |
| 15 | `.ctor` | construtor | `void` |
| 16 | `Close` | metodo | `void` |

### Namespace CoreEngine.VideoExport

#### CoreEngine.VideoExport.VideoExportFormat

Marca `nucleo`. Forma: final, enumeracao. 0 metodos, 3 campos. EV-0012, EV-0026, OBSERVADO.

Estende `System.Enum`.

| # | Membro | Natureza | Assinatura |
| --- | --- | --- | --- |
| 1 | `value__` | campo | `int32` |
| 2 | `MP4` | campo | `CoreEngine.VideoExport.VideoExportFormat` |
| 3 | `GIF` | campo | `CoreEngine.VideoExport.VideoExportFormat` |

### Namespace (sem namespace)

#### <Module>

Marca `nucleo`. Forma: classe. 0 metodos, 0 campos. EV-0012, EV-0026, OBSERVADO.

Estende `Configuration.IManager`.

### Eventos por tipo

| Tipo | Evento | Delegado | Dispara |
| --- | --- | --- | --- |
| `CoreEngine.ISelectableTool` | `OnDeselected` | `CoreEngine.ToolSelectEvent` | DESCONHECIDO |
| `CoreEngine.ISelectableTool` | `OnSelected` | `CoreEngine.ToolSelectEvent` | DESCONHECIDO |
| `CoreEngine.IFileManager` | `LoadedFileStateChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IEdpService` | `AppProtectionStatusChanged` | `CoreEngine.AppProtectionStatusChangedHandler` | DESCONHECIDO |
| `CoreEngine.Quality.IQualitySettingsService` | `SmoothingLevelChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.Quality.IQualitySettingsService` | `QualityLevelChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `DimensionChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `ProjectionMatrixChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `UnsupportedFontChanged` | `CoreEngine.UnsupportedFontChangedEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `GlyphGenerationCompleted` | `CoreEngine.GlyphsUpdatedEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `GlyphsUpdated` | `CoreEngine.GlyphsUpdatedEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `GlyphStatesChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ITextOperation` | `TextAreaChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ISelectionService` | `SelectionChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ICanvasService` | `CanvasTransparencyChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.ICanvasService` | `CanvasVisibilityChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.ICanvasService` | `NewDocumentLoaded` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ICanvasService` | `OnSurfaceRendered` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.Camera.ICameraView` | `CameraViewUpdated` | `CoreEngine.Camera.CameraViewUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.Camera.ICameraService` | `IsEditInFreeviewChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.Camera.ICameraService` | `CameraViewTransitionCompleted` | `CoreEngine.Camera.CameraTransitionHandler` | DESCONHECIDO |
| `CoreEngine.Camera.ICameraService` | `CameraViewTransitionStarted` | `CoreEngine.Camera.CameraTransitionHandler` | DESCONHECIDO |
| `CoreEngine.Camera.ICameraService` | `CurrentCameraViewChanged` | `CoreEngine.Camera.CameraViewUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.Camera.ICameraService` | `CameraSettingsChanged` | `CoreEngine.Camera.CameraViewUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IUndoService` | `PostUndo` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IUndoService` | `PreUndo` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IUndoService` | `UndoRedoHistoryPositionChanged` | `CoreEngine.UndoRedoHistoryPositionChangedEventHandler` | DESCONHECIDO |
| `CoreEngine.IUndoService` | `UndoRedoHistorySizeChanged` | `CoreEngine.UndoRedoHistorySizeChangedEventHandler` | DESCONHECIDO |
| `CoreEngine.IAppStateTracker` | `AppStateChangedEventHandler` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.AppStateTracker` | `AppStateChangedEventHandler` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreeHandShapeTool` | `VisualScalarChanged` | `CoreEngine.VisualScalarUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IFreeHandShapeTool` | `ClockFillUpdated` | `CoreEngine.ClockFillUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IFreeHandShapeTool` | `ProjectionMatrixChanged` | `CoreEngine.ProjectionMatrixChangedHandler` | DESCONHECIDO |
| `CoreEngine.IFreeHandShapeTool` | `LineDrawCompleted` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreeHandShapeTool` | `ExtrusionCompleted` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreeHandShapeTool` | `ExtrusionStarted` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnClipboardDataChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnDeferredPasteBusy` | `CoreEngine.DeferredPasteBusyHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnDeferredOutboundPaste` | `CoreEngine.DeferredOutboundPasteHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnSceneNodePasted` | `CoreEngine.PastedSceneNodeEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnDocumentTexturePasted` | `CoreEngine.PastedDocumentTextureEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnModelGLTFBinaryPasted` | `CoreEngine.PastedModelGTLFBinaryEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnModelFilePasted` | `CoreEngine.PastedModelFileEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnStringPasted` | `CoreEngine.PastedStringEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnBitmapPasted` | `CoreEngine.PastedBitmapEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `Pasting` | `CoreEngine.PastingEventHandler` | DESCONHECIDO |
| `CoreEngine.IClipboardService` | `OnSceneNodeCopied` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.ISceneInfoService` | `SceneContains3DChanged` | `CoreEngine.SceneContains3DEventHandler` | DESCONHECIDO |
| `CoreEngine.ISceneInfoService` | `OnPaintSceneBxfSizeChanged` | `CoreEngine.PaintSceneBxfSizeChangedEventHandler` | DESCONHECIDO |
| `CoreEngine.ISessionManager` | `OnCanvasResizedOnLoad` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ISessionManager` | `OnSessionMarkedDirty` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ISessionManager` | `OnSessionLoaded` | `CoreEngine.SessionChanged` | DESCONHECIDO |
| `CoreEngine.ISessionManager` | `OnSessionsUpdated` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ISessionManager` | `OnSessionRemoved` | `CoreEngine.SessionChanged` | DESCONHECIDO |
| `CoreEngine.ISessionManager` | `OnNewSessionCreated` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ICropTool` | `SelectedAreaChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ICropTool` | `CropCanceled` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IHelpService` | `HelpContextChanged` | `CoreEngine.HelpContextChangedHandler` | DESCONHECIDO |
| `CoreEngine.IFreeRotateTool` | `FreeRotationAnchorStartingPositionChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreeRotateTool` | `EditInFreeviewChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.IFreeRotateTool` | `FreeRotationValueChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreeRotateTool` | `RotationStateChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.IFreeRotateTool` | `SelectedObjectChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IBaseSmartSelectTool` | `SmartSelectionCommitted` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IBaseSmartSelectTool` | `SmartSelectionIsActiveChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.IBaseSmartSelectTool` | `BeginSmartSelectionAnimationCompleted` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IImport3dObjectTool` | `OnModelLoaded` | `CoreEngine.ModelLoadedEventHandler` | DESCONHECIDO |
| `CoreEngine.IStickerTool` | `StickerCut` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IStickerTool` | `StickerRectUpdated` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IStickerTool` | `StickerCanDepositChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulationTool` | `OnSelectionChanging` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation2dTool` | `ManipulationAreaChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation2dTool` | `PastedImageResized` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation2dTool` | `PasteFailed` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `FilteringChanged` | `CoreEngine.FilteringChangedEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `FilteringAvailabilityChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `HideManipulatorChanged` | `CommonUtils.SimpleEventHandlerBool` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `RotationPixelDeltasUpdated` | `CoreEngine.RotationPixelDeltasUpdatedEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `ManipulatorDimensionsChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `ManipulatorTransformChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulation3dTool` | `OnManipulationTargetUpdated` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IManipulationCanvasTool` | `CanvasResizeFailed` | `CoreEngine.CanvasResizeFailedHandler` | DESCONHECIDO |
| `CoreEngine.IManipulationCanvasTool` | `CanvasUpdatedOutOfBand` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.ISmartSelectInvoker` | `OnSmartSelectEnabledChanged` | `None` | DESCONHECIDO |
| `CoreEngine.ISmartSelectInvoker` | `OnSmartSelectActiveChanged` | `None` | DESCONHECIDO |
| `CoreEngine.IPathEditorWrapper` | `PointsSelectedChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IPathEditorWrapper` | `PathChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IPathEditorWrapper` | `AllProjectionMatricesChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IPathEditorWrapper` | `PointProjectionMatrixChanged` | `CoreEngine.PointProjectionMatrixChangedHandler` | DESCONHECIDO |
| `CoreEngine.IVolumeBrushTool` | `EditableStrokesInvalidated` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IVolumeBrushTool` | `EditableStrokeProjectionMatricesChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IVolumeBrushTool` | `CompletionPercentageChanged` | `CoreEngine.ClockFillUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IVolumeBrushTool` | `BaseOfBoundsScreenSpaceChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IVolumeBrushTool` | `CanCompleteEditChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IVolumeBrushTool` | `EditModeChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreehandPathCreator` | `PathCreatorReset` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IFreehandPathCreator` | `VisualScalarChanged` | `CoreEngine.VisualScalarUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IFreehandPathCreator` | `ProjectionMatrixChanged` | `CoreEngine.ProjectionMatrixChangedHandler` | DESCONHECIDO |
| `CoreEngine.IActivityService` | `ActivityStateChanged` | `CoreEngine.ActivityStateChangedHandler` | DESCONHECIDO |
| `CoreEngine.Camera.OrbitView` | `CameraViewUpdated` | `CoreEngine.Camera.CameraViewUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.ISceneEnvService` | `EngineConfigIdUpdated` | `CoreEngine.EngineConfigIdUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.Quality.QualitySettingsService` | `SmoothingLevelChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.Quality.QualitySettingsService` | `QualityLevelChanged` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IVideoExportService` | `EnabledChanged` | `CoreEngine.VideoExportEnabledChangedHandler` | DESCONHECIDO |
| `CoreEngine.IExport2DSession` | `OutOfRange` | `CoreEngine.OutOfRangeHandler` | DESCONHECIDO |
| `CoreEngine.IExport2DSession` | `DimensionsUpdated` | `CoreEngine.DimensionsUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IExport2DSession` | `PropertyUpdated` | `CoreEngine.PropertyUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IExport2DSession` | `SavePreviewCameraAnimationCompleted` | `CoreEngine.SavePreviewCameraAnimationCompletedHandler` | DESCONHECIDO |
| `CoreEngine.IExport2DSession` | `SavePreviewCameraAnimationBeginning` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IExport2DSession` | `SavePreviewGenerationCompleted` | `CommonUtils.SimpleEventHandler` | DESCONHECIDO |
| `CoreEngine.IExportVideoSession` | `OutOfRange` | `CoreEngine.VideoOutOfRangeHandler` | DESCONHECIDO |
| `CoreEngine.IExportVideoSession` | `ProgressUpdated` | `CoreEngine.ExportVideoProgressUpdatedHandler` | DESCONHECIDO |
| `CoreEngine.IExportVideoSession` | `PropertyUpdated` | `CoreEngine.ExportVideoPropertyUpdatedHandler` | DESCONHECIDO |

## Ordem de declaracao dos metodos por interface

Lista de que a regra de vtable precisa. Os seis pontos de interface herdados vem antes; os metodos seguem pela ordem abaixo. Propriedades geram leitura e escrita, eventos geram subscricao e remocao, cada uma na posicao em que foi declarada.

- `CoreEngine.IRenderTarget`: `SetDirtyRect`, `PrepareRenderTargetView`, `EndRenderTargetView`, `Clear`, `GetLastFrameDuration`, `GetSize`
- `CoreEngine.ISelectableTool`: `add_OnSelected`, `remove_OnSelected`, `add_OnDeselected`, `remove_OnDeselected`, `get_Selected`, `set_Selected`
- `CoreEngine.IPaintToolConfig`: `Initialize`, `SetBrushSize`, `GetBrushSize`, `GetToolType`, `GetObjectType`, `GetMinSize`, `GetMaxSize`, `GetSolidColor`, `LoadSolidColor`, `ButtonTypeSupported`, `GetSupportsOpacity`, `GetOpacity`, `SetOpacity`, `GetSupportsSpecularColor`, `GetSpecularColor`, `LoadSpecularColor`, `GetSupportsSizeAdjustment`
- `CoreEngine.IPaintToolCommands`: `StartStroke`, `DrawStroke`, `EndStroke`, `DrawLine`, `EndDrawLine`, `DrawShape`, `EndDrawShape`, `CancelDraw`
- `CoreEngine.ISystemCursorTool`: `SetCursorHandler`
- `CoreEngine.IPaintTool`: `PostTicks`
- `CoreEngine.ITweakableToolParameter`: `get_Name`, `get_Min`, `get_Max`, `get_Value`, `set_Value`
- `CoreEngine.ITweakableTool`: `get_Parameters`
- `CoreEngine.__ISaveChoicePublicNonVirtuals`: `get_ExtensionName`, `set_ExtensionName`, `get_DisplayFriendlyName`, `set_DisplayFriendlyName`, `get_Extensions`, `set_Extensions`, `get_FileType`, `set_FileType`
- `CoreEngine.__ISaveChoiceFactory`: `CreateInstance`
- `CoreEngine.__IFileDataPublicNonVirtuals`: `get_Name`, `get_Path`, `get_FileType`
- `CoreEngine.__IFileDataFactory`: `CreateInstance`
- `CoreEngine.ISupportedFileTypeChecker`: `GetFileType`, `PopulateFormatList`, `IsBlockedFileType`, `FileTypeSupportsTransparency`
- `CoreEngine.IFileManager`: `add_LoadedFileStateChanged`, `remove_LoadedFileStateChanged`, `get_DefaultFileName`, `get_CurrentFileName`, `get_HasFile`, `get_CurrentFileData`, `get_CurrentFileNeedsToBeSaved`, `get_TypeChecker`, `get_CurrentSessionIsEmpty`, `Save`, `SaveAs`, `ExportAsync`, `CaptureSceneCurrentView`, `SaveProjectAsPaintFile`, `SaveProjectAsCheckpoint`, `CaptureSceneDefaultView`, `Load`, `Share`, `Print`, `Print3D`, `CreateNewAsync`, `GetSavePreview`, `GetPreviewSizeinBytesAsync`, `ExportFromWriteableBitmap`, `IsFileTypeSupportedForSave`, `IsFileTypeSupportedForOpen`, `IsFileTypeSupportedForOpen2D`, `DoesFileSupportTransparency`, `CheckSceneAgainstCurrentFileType`, `GetCurrentFileType`, `SceneContains3dContent`, `SceneContainsMinecraftContent`, `PopulateSaveChoicesList`, `PopulateCompatible2DSaveChoicesList`, `PopulateOpenFilterList`, `GetAvailableSaveChoices`, `GetSaveChoice`
- `CoreEngine.IEdpService`: `add_AppProtectionStatusChanged`, `remove_AppProtectionStatusChanged`, `NewDocumentCreatedAsync`, `SetProtectionLevelToPersonalAsync`, `FileOpenedAsync`, `FileCreatedAsync`, `ApplyProtectionToFileAsync`, `DataImportedFromInternalClipboardAsync`, `DataImportedAsync`, `RequestPersonalAccessForCurrentWorkAsync`, `RequestAccessForFileAsync`, `CanDisplayFileInCurrentStateAsync`, `GetCurrentProtectionMode`, `GetCurrentEnterpriseId`, `ThrowLastStateChangeEncounteredErrorAndReset`
- `CoreEngine.Quality.IQualityProvider`: `GetQualityLevel`
- `CoreEngine.Quality.IQualitySettingsService`: `SetQualityLevel`, `GetQualityLevel`, `GetRecommendedQualityLevel`, `GetImageMaxPixels`, `GetImageMaxExtentWidth`, `GetImageMaxExtentHeight`, `GetImageMaxExtentForOpen`, `SetSmooth3DFiltering`, `GetSmooth3DFiltering`, `Tick`, `add_QualityLevelChanged`, `remove_QualityLevelChanged`, `add_SmoothingLevelChanged`, `remove_SmoothingLevelChanged`
- `CoreEngine.IFillBucketToolConfig`: `SetFillType`, `GetFillType`, `SetTolerance`, `GetTolerance`, `SetEdgeTolerance`, `GetEdgeTolerance`, `SetAngleLimit`, `GetAngleLimit`, `GetSolidColor`, `LoadSolidColor`, `GetSupportsSpecularColor`, `GetSpecularColor`, `LoadSpecularColor`
- `CoreEngine.IFillBucketTool`: `Interact`, `CancelColorTimeoutWorkaround`
- `CoreEngine.IClipboardData`: `get_EnterpriseId`, `get_ActivityId`
- `CoreEngine.__IClipboardBitmapDataPublicNonVirtuals`: `GetRandomAccessStream`
- `CoreEngine.__IClipboardBitmapDataFactory`: `CreateInstance`, `CreateInstance`
- `CoreEngine.__IClipboardDocumentTextureDataPublicNonVirtuals`: `ConvertToClipboardBitmapData`
- `CoreEngine.__ITextTextureDataPublicNonVirtuals`: `get_TextureRect`, `get_Texture`
- `CoreEngine.__ITextTextureDataFactory`: `CreateInstance`
- `CoreEngine.ITextOperation`: `ToggleGrid`, `ApplyRollRotation`, `BeginTranslation`, `TranslateXY`, `EndTranslation`, `BeginScale`, `ScaleCumulative`, `EndScale`, `SetupTextboxByScreenPoint`, `SetDimensionAndMoveTextBoxCenter`, `get_Dimension`, `set_Dimension`, `get_CanvasSpaceUnzoomedDimension`, `get_ProjectionMatrix`, `get_TextureData`, `set_TextureData`, `get_TextureRotation`, `set_TextureRotation`, `add_TextAreaChanged`, `remove_TextAreaChanged`, `get_Text3dGlyphStates`, `set_Text3dGlyphStates`, `add_GlyphStatesChanged`, `remove_GlyphStatesChanged`, `add_GlyphsUpdated`, `remove_GlyphsUpdated`, `add_GlyphGenerationCompleted`, `remove_GlyphGenerationCompleted`, `add_UnsupportedFontChanged`, `remove_UnsupportedFontChanged`, `add_ProjectionMatrixChanged`, `remove_ProjectionMatrixChanged`, `add_DimensionChanged`, `remove_DimensionChanged`, `HasGlyphGenerationPending`, `GetSceneNodeId`, `ContainsVisibleCharacters`
- `CoreEngine.ITextOperationBatch`: `AddOperation`, `Complete`, `Cancel`, `get_SelectOnComplete`, `set_SelectOnComplete`, `get_Operations`
- `CoreEngine.ITextTool`: `CreateTextOperation`, `CommitText`, `CancelText`, `GetCanvasScreenSpace`, `GetCanvasPosition`, `SetSelectionFromEditObject`
- `CoreEngine.ISelectionService`: `add_SelectionChanged`, `remove_SelectionChanged`, `ContainsSelectionCapability`, `get_SelectionEmpty`
- `CoreEngine.ICanvasNotifyUpdate`: `NotifyUpdatePreview`, `NotifyCommitPreview`
- `CoreEngine.ICanvasService`: `get_IsCanvasVisible`, `set_IsCanvasVisible`, `get_IsCanvasTransparent`, `set_IsCanvasTransparent`, `get_UseNativeResolutionRendering`, `set_UseNativeResolutionRendering`, `get_RenderingEnabled`, `set_RenderingEnabled`, `get_CanvasSize`, `SetUpRenderTargets`, `InitializeRenderTargets`, `RenderSurface`, `OnSwapChainSizeChanged`, `add_OnSurfaceRendered`, `remove_OnSurfaceRendered`, `add_NewDocumentLoaded`, `remove_NewDocumentLoaded`, `add_CanvasVisibilityChanged`, `remove_CanvasVisibilityChanged`, `add_CanvasTransparencyChanged`, `remove_CanvasTransparencyChanged`, `UpdatePanTranslation`, `UpdateHorizontalScroll`, `UpdateVerticalScroll`, `GetViewPositionRatio`, `GetCanvasSize`, `GetHorizontalViewPercentage`, `GetVerticalViewPercentage`, `GetZoomScale`, `GetLogicalDisplayScale`, `SnapViewToWholeDocument`, `SnapViewToCanvasRect`, `ViewReady`, `GetIsViewReady`, `SetEngineJSONConfig`, `ForceRedraw`
- `CoreEngine.Camera.ICameraView`: `add_CameraViewUpdated`, `remove_CameraViewUpdated`, `get_Id`, `get_ViewType`, `ResetView`, `get_ZoomPercentage`, `get_ViewPosition`, `set_ViewPosition`, `get_ViewSpanPercentages`, `ZoomOnPoint`, `Pan`, `Orbit`, `SetEditInFreeview`
- `CoreEngine.Camera.ICameraService`: `add_CameraSettingsChanged`, `remove_CameraSettingsChanged`, `add_CurrentCameraViewChanged`, `remove_CurrentCameraViewChanged`, `add_CameraViewTransitionStarted`, `remove_CameraViewTransitionStarted`, `add_CameraViewTransitionCompleted`, `remove_CameraViewTransitionCompleted`, `add_IsEditInFreeviewChanged`, `remove_IsEditInFreeviewChanged`, `get_CameraViews`, `get_CurrentCameraView`, `SwitchCurrentCameraView`, `SwitchCurrentCameraView`, `SwitchCurrentCameraView`, `SwitchCurrentCameraView`, `GetViewSize`, `GetViewScale`, `SetEditInFreeview`, `IsEditInFreeview`
- `CoreEngine.IUndoService`: `Undo`, `Redo`, `SetPositionInHistory`, `get_IsUndoAvailable`, `get_IsRedoAvailable`, `get_HistorySize`, `get_HistoryPosition`, `add_UndoRedoHistorySizeChanged`, `remove_UndoRedoHistorySizeChanged`, `add_UndoRedoHistoryPositionChanged`, `remove_UndoRedoHistoryPositionChanged`, `add_PreUndo`, `remove_PreUndo`, `add_PostUndo`, `remove_PostUndo`
- `CoreEngine.IInputQueueClient`: `QueueEvent`
- `CoreEngine.IInputPreviewStateSetter`: `SetHoverState`
- `CoreEngine.IAppStateLock`: `ChangeState`
- `CoreEngine.IAppStateTracker`: `RequestState`, `get_CurrentState`, `add_AppStateChangedEventHandler`, `remove_AppStateChangedEventHandler`
- `CoreEngine.IShapeTool`: `get_ShapeType`, `set_ShapeType`, `get_ShapeRect`, `set_ShapeRect`, `get_ShapeRotation`, `set_ShapeRotation`, `get_OutlineType`, `set_OutlineType`, `get_OutlineColor`, `set_OutlineColor`, `get_OutlineWidth`, `set_OutlineWidth`, `get_OutlineOpacity`, `set_OutlineOpacity`, `get_FillType`, `set_FillType`, `get_FillColor`, `set_FillColor`, `Commit`, `Cancel`, `Peel`
- `CoreEngine.IFreeHandShapeTool`: `get_PlaneSpacePoints`, `get_ProjectionMatrix`, `CreateExtrudedShape`, `Cancel`, `ResetDoodle`, `SetPointLimit`, `add_ExtrusionStarted`, `remove_ExtrusionStarted`, `add_ExtrusionCompleted`, `remove_ExtrusionCompleted`, `add_LineDrawCompleted`, `remove_LineDrawCompleted`, `add_ProjectionMatrixChanged`, `remove_ProjectionMatrixChanged`, `add_ClockFillUpdated`, `remove_ClockFillUpdated`, `add_VisualScalarChanged`, `remove_VisualScalarChanged`, `CancelExtrusion`, `PointerPressed`, `PointerMoved`, `PointerReleased`
- `CoreEngine.IAlignmentService`: `get_AxisSnapAngleDegrees`, `get_AxisProximityThresholdWorldSpaceUnits`, `get_SurfaceSnapAngleDegrees`, `get_SurfaceProximityThresholdScreenSpaceUnits`, `get_FloorSnapAngleDegrees`, `get_FloorProximityThresholdScreenSpaceUnits`
- `CoreEngine.__IClipboardStringDataPublicNonVirtuals`: `GetString`, `GetStringFormat`
- `CoreEngine.__IClipboardStringDataFactory`: `CreateInstance`
- `CoreEngine.__IClipboard3dStorageFileDataPublicNonVirtuals`: `GetModelFile`
- `CoreEngine.__IClipboard3dStorageFileDataFactory`: `CreateInstance`
- `CoreEngine.__IClipboard3dGLTFBinaryDataPublicNonVirtuals`: `GetRandomAccessStream`
- `CoreEngine.__IClipboard3dGLTFBinaryDataFactory`: `CreateInstance`
- `CoreEngine.IClipboardService`: `PasteAsync`, `Import`, `Import`, `NeedsBusyWaitAndLock`, `Export3DContentToClipboardDataPackage`, `PopReadyPackage`, `Copy`, `Cut`, `add_OnSceneNodeCopied`, `remove_OnSceneNodeCopied`, `add_Pasting`, `remove_Pasting`, `add_OnBitmapPasted`, `remove_OnBitmapPasted`, `add_OnStringPasted`, `remove_OnStringPasted`, `add_OnModelFilePasted`, `remove_OnModelFilePasted`, `add_OnModelGLTFBinaryPasted`, `remove_OnModelGLTFBinaryPasted`, `add_OnDocumentTexturePasted`, `remove_OnDocumentTexturePasted`, `add_OnSceneNodePasted`, `remove_OnSceneNodePasted`, `add_OnDeferredOutboundPaste`, `remove_OnDeferredOutboundPaste`, `add_OnDeferredPasteBusy`, `remove_OnDeferredPasteBusy`, `add_OnClipboardDataChanged`, `remove_OnClipboardDataChanged`, `RegisterCutCopyCallback`, `UnregisterCopyCutCallback`, `RegisterForSystemClipboardChangedEvents`, `UnregisterForSystemClipboardChangedEvents`, `HasRegisteredForCopyPasteCallback`, `HoldsInApp3DContent`, `ShouldFlush`, `HoldsInAppClipboard`, `RecheckClipboardChangedStatus`
- `CoreEngine.ISceneInfoService`: `add_OnPaintSceneBxfSizeChanged`, `remove_OnPaintSceneBxfSizeChanged`, `GetPaintSceneBxfSize`, `PaintSceneBxfFits`, `GetSceneEstimate`, `add_SceneContains3DChanged`, `remove_SceneContains3DChanged`, `GetSceneContains3D`
- `CoreEngine.__IExportOptionsPublicNonVirtuals`: `get_ExportCanvas`, `set_ExportCanvas`, `get_ExportSelection`, `set_ExportSelection`, `get_GltfExportMetalRoughness`, `set_GltfExportMetalRoughness`, `get_UseTextureCompression`, `set_UseTextureCompression`, `get_MaxAllowedExportSizeBytes`, `set_MaxAllowedExportSizeBytes`, `get_MaxTextureSideSize`, `set_MaxTextureSideSize`, `get_ExportScaleModifier`, `set_ExportScaleModifier`, `get_PreserveTextureResolutionScale`, `set_PreserveTextureResolutionScale`, `get_EnablePerTriResolutionScale`, `set_EnablePerTriResolutionScale`
- `CoreEngine.__IExportOptionsFactory`: `CreateInstance`
- `CoreEngine.__IExportSceneResultPublicNonVirtuals`: `get_RequestedOptions`, `set_RequestedOptions`, `get_OutputData`, `set_OutputData`, `get_LineageData`, `set_LineageData`, `get_ExportedCanvas`, `set_ExportedCanvas`, `get_ExportFileType`, `set_ExportFileType`
- `CoreEngine.IExport3dObjectTool`: `Export3dObject`, `ExportScene`, `SceneContainsMinecraftContent`, `SceneRequiresLosslessExport`
- `CoreEngine.ISessionMutexReleaseToken`: `get_Session`
- `CoreEngine.ISession`: `get_Id`, `get_Name`, `get_Timestamp`, `get_CaptureUri`, `get_Path`, `get_NeedsToBeSaved`, `get_IsPreviouslySaved`, `HasCheckpoint`, `IsCheckpoint`, `PromoteToSavedSession`, `TryLock`
- `CoreEngine.ISessionManager`: `add_OnNewSessionCreated`, `remove_OnNewSessionCreated`, `add_OnSessionRemoved`, `remove_OnSessionRemoved`, `add_OnSessionsUpdated`, `remove_OnSessionsUpdated`, `add_OnSessionLoaded`, `remove_OnSessionLoaded`, `add_OnSessionMarkedDirty`, `remove_OnSessionMarkedDirty`, `add_OnCanvasResizedOnLoad`, `remove_OnCanvasResizedOnLoad`, `CreateNewSession`, `CreateNewSessionFromFileAsync`, `GetExistingSessions`, `LoadSession`, `PurgePreviousSessions`, `SaveAsCurrentSessionPaintFileFlow`, `SaveAsCurrentSession`, `SaveCurrentSession`, `DeleteSession`, `RenameSession`, `ResetCurrentCheckpoint`, `RegisterToSceneEvents`, `get_CurrentSession`, `get_CurrentSessionLock`, `get_CurrentSessionNeedsToBeSaved`, `set_CurrentSessionNeedsToBeSaved`, `get_CurrentSessionIsEmpty`, `get_SessionsListExternalUpdateID`, `get_DefaultSessionName`, `ResetSessionStateAsync`, `SetProjectFile`, `GetProjectFile`
- `CoreEngine.ICropTool`: `Crop`, `Crop`, `Crop`, `ResetState`, `SetSelectedAreaInScreenSpace`, `SetSelectedAreaInCanvasSpace`, `Commit`, `Cancel`, `GetSelectedAreaInCanvasSpace`, `GetSelectedAreaInScreenSpace`, `GetWholeCanvasAreaInScreenSpace`, `GetWholeCanvasArea`, `add_CropCanceled`, `remove_CropCanceled`, `add_SelectedAreaChanged`, `remove_SelectedAreaChanged`, `get_IsCropping`
- `CoreEngine.IHelpService`: `get_CurrentHelpContext`, `ShowHelpContext`, `ClearContext`, `HasSeenContext`, `ResetHistory`, `add_HelpContextChanged`, `remove_HelpContextChanged`
- `CoreEngine.IToolsService`: `CreatePaintTool`, `CreateFillTool`, `CreateTextTool`, `CreateFreeHandShapeTool`, `CreateFreeRotateTool`, `CreateShape3dTool`, `CreateImport3dObjectTool`, `CreateExport3dObjectTool`, `CreateMarkerPen3dTool`, `CreateGraphitePencil3dTool`, `CreateGraphiteStick3dTool`, `CreateFeltPen3dTool`, `CreateCrayon3dTool`, `CreateOilBrush3dTool`, `CreateSprayCan3dTool`, `CreateCalligraphy3dTool`, `CreateEraser3dTool`, `CreatePixelPencil3dTool`, `CreateLineStickerTool`, `CreateShapeStickerTool`, `CreateTextureStickerTool`, `CreateWaterColor3dTool`, `CreateColorPipetteTool`, `Create3DSmartSelectTool`, `Create2DSmartSelectTool`, `CreateStickerSmartSelectTool`, `CreateCropTool`, `CreateSelectionTool`, `CreateManipulation3dTool`, `CreateManipulation2dTool`, `CreateManipulationCanvasTool`, `CreateSmartSelectInvoker`, `CreateVolumeBrushTool`, `Tick`, `get_InputQueue`, `get_InputPreview`, `get_SelectedTool`, `SetEraserTool`
- `CoreEngine.IMaterialPreviewGenerator`: `GenerateMaterialPreview`, `RegisterAutoUpdatedPreview`, `UpdatePreview`, `UnregisterAutoUpdate`, `RefreshAllPreviews`, `Tick`
- `CoreEngine.IColorPipetteTool`: `SampleColorAtLocation`, `GetLastSampledDiffuseColor`, `GetLastSampledSpecularColor`, `GetLastSampledObjectType`
- `CoreEngine.IFreeRotateTool`: `add_SelectedObjectChanged`, `remove_SelectedObjectChanged`, `add_RotationStateChanged`, `remove_RotationStateChanged`, `add_FreeRotationValueChanged`, `remove_FreeRotationValueChanged`, `add_EditInFreeviewChanged`, `remove_EditInFreeviewChanged`, `add_FreeRotationAnchorStartingPositionChanged`, `remove_FreeRotationAnchorStartingPositionChanged`, `StartFreeRotation`, `StartFreeRotation`, `UpdateFreeRotation`, `UpdateFreeRotation`, `HasRotationTarget`, `FinishFreeRotation`, `CancelFreeRotation`, `IsRotationInProgress`, `ResetToInitialTransform`, `ClearObjectRotationSnapshots`, `StartStroke`, `DrawStroke`, `EndStroke`, `GetFreeRotationAnchorStartingPosition`, `get_IsEditInFreeview`
- `CoreEngine.IBaseSmartSelectTool`: `CreateSmartSelectionPreview`, `ResetSmartSelection`, `CancelSmartSelection`, `CommitSmartSelection`, `ExitSmartSelectImmediately`, `GetAreaInScreenSpace`, `SetScreenSpaceArea`, `GetViewportArea`, `AboutToDeactivate`, `AddToSmartSelectionArea`, `RemoveFromSmartSelectionArea`, `ClearSelection`, `SetUpSmartSelectTool`, `HasCustomUndo`, `HasCustomRedo`, `HandleCustomUndo`, `HandleCustomRedo`, `ResetRedoUndoStack`, `get_SelectedRect`, `get_IsSelectionRasterised`, `get_IsSelected`, `set_IsSelected`, `get_IsSelectionRefinementRequired`, `add_BeginSmartSelectionAnimationCompleted`, `remove_BeginSmartSelectionAnimationCompleted`, `add_SmartSelectionIsActiveChanged`, `remove_SmartSelectionIsActiveChanged`, `add_SmartSelectionCommitted`, `remove_SmartSelectionCommitted`
- `CoreEngine.IImport3dObjectTool`: `add_OnModelLoaded`, `remove_OnModelLoaded`, `Import3dObject`, `Import3dObjectFromStream`, `Download3dObjectFromManifestUri`, `Download3dObjectFromCreationUri`, `Import3dObjectFromManifest`
- `CoreEngine.IStickerTool`: `add_StickerCanDepositChanged`, `remove_StickerCanDepositChanged`, `add_StickerRectUpdated`, `remove_StickerRectUpdated`, `add_StickerCut`, `remove_StickerCut`, `get_HorizontalFlipped`, `set_HorizontalFlipped`, `get_VerticalFlipped`, `set_VerticalFlipped`, `get_XRotationRadians`, `set_XRotationRadians`, `get_YRotationRadians`, `set_YRotationRadians`, `get_ZRotationRadians`, `set_ZRotationRadians`, `get_Opacity`, `set_Opacity`, `get_CanSmartSelect`, `get_StickerRect`, `set_StickerRect`, `set_PointerPosition`, `SetMetallic`, `SetSmoothness`, `ResetToDefault`, `SetDefaultSize`, `ResetSize`, `SetPositionAndSize`, `get_CanApplyStickerToPreviewPosition`, `ApplyStickerToPreviewPosition`, `RefreshPreview`, `ClearPreview`, `Clear`, `Peel`, `IncreaseSize`, `DecreaseSize`, `SmartSelect`, `GetCanvasSpaceStickerRect`, `get_AppStateTracker`
- `CoreEngine.ILineStickerTool`: `SetNumberOfControlPoints`, `DrawNewLine`, `UpdateStickerRect`, `get_ScreenControlPoints`, `get_LineType`, `set_LineType`, `get_LineColor`, `set_LineColor`, `get_LineWidth`, `set_LineWidth`, `get_LineOpacity`, `set_LineOpacity`, `get_LockTo45Degrees`, `set_LockTo45Degrees`, `get_LineBoundsPadding`
- `CoreEngine.IManipulationTool`: `add_OnSelectionChanging`, `remove_OnSelectionChanging`, `get_CanSmartSelect`, `SmartSelect`
- `CoreEngine.IStickerFactory`: `MakeSticker`
- `CoreEngine.IManipulation2dTool`: `add_PasteFailed`, `remove_PasteFailed`, `add_PastedImageResized`, `remove_PastedImageResized`, `add_ManipulationAreaChanged`, `remove_ManipulationAreaChanged`, `get_IsSelectionRasterisedOnCanvas`, `get_VerticalFlipped`, `set_VerticalFlipped`, `get_HorizontalFlipped`, `set_HorizontalFlipped`, `get_CanCrop`, `Peel`, `Reinitialize`, `GetXRotation`, `GetYRotation`, `GetZRotation`, `RotateX`, `RotateY`, `RotateZ`, `Rotate`, `SetArea`, `Commit`, `Cancel`, `Delete`, `HandleCustomUndo`, `GetScreenSpaceArea`, `GetCanvasArea`, `CutCopy`, `PasteBitmapAsync`, `PasteDocumentObject`, `PasteDocumentObjectAndResizeCanvas`, `TryCropSelection`, `IsValidSelectionOnCanvas`, `ConvertAreaIntoCanvasSpace`, `ConvertAreaIntoScreenSpace`, `IncreaseSize`, `DecreaseSize`, `HasSelection`
- `CoreEngine.IManipulation3dTool`: `add_OnManipulationTargetUpdated`, `remove_OnManipulationTargetUpdated`, `add_ManipulatorTransformChanged`, `remove_ManipulatorTransformChanged`, `add_ManipulatorDimensionsChanged`, `remove_ManipulatorDimensionsChanged`, `add_RotationPixelDeltasUpdated`, `remove_RotationPixelDeltasUpdated`, `add_HideManipulatorChanged`, `remove_HideManipulatorChanged`, `add_FilteringAvailabilityChanged`, `remove_FilteringAvailabilityChanged`, `add_FilteringChanged`, `remove_FilteringChanged`, `HasSelection`, `GetSelectionBounds`, `GetSelectionDimensions`, `GetManipulatorTransform`, `GetPitchPlaneTransform`, `GetYawPlaneTransform`, `GetRollPlaneTransform`, `TestPointBehindManipulator`, `UseDelayBeforeSelectionHighlightFade`, `GetRotationRingSize`, `TranslateXY`, `TranslateZ`, `Scale`, `Scale`, `Flip`, `ApplyRollRotationRadians`, `ApplyPitchRotationRadians`, `ApplyYawRotationRadians`, `GetPitchRotationRadsDelta`, `GetYawRotationRadsDelta`, `GetRollRotationRadsDelta`, `GetRollRotationRadians`, `GetPitchRotationRadians`, `GetYawRotationRadians`, `GetYawSize`, `GetPitchSize`, `GetRollSize`, `BeginRotation`, `EndRotation`, `EndRotation`, `BeginTranslation`, `EndTranslation`, `BeginScale`, `EndScale`, `SetObjectFilteringMode`, `Delete`, `Commit`, `Cancel`, `ResetToolState`, `SelectedNodeSupportsNonUniformScale`, `PerformCutCopy`, `PastedSceneNodeHandler`, `GroupSelection`, `UngroupSelection`, `SelectionCanBeGrouped`, `SelectionCanBeUngrouped`, `Reinitialize`, `FillCurrentSelection`, `get_HideManipulator`, `GetCurrentManipulationPlane`
- `CoreEngine.IManipulationCanvasTool`: `add_CanvasUpdatedOutOfBand`, `remove_CanvasUpdatedOutOfBand`, `add_CanvasResizeFailed`, `remove_CanvasResizeFailed`, `get_IsCanvasVisible`, `set_IsCanvasVisible`, `get_IsCanvasTransparent`, `set_IsCanvasTransparent`, `get_CanvasSize`, `ResizeCanvas`, `ResizeImage`, `PreviewResizeImage`, `CancelPreviewResizeImage`, `CommitPreviewResizeImage`, `RotateCanvas90Degrees`, `FlipCanvas`, `GetDocumentSizeForScreenRect`, `GetScreenRectForCurrentCanvas`
- `CoreEngine.ISelectionHandler`: `Select`, `Select`, `SelectAll`, `HasCompletedSelection`, `SelectionCapability`
- `CoreEngine.ISelectionTool`: `Select`, `Select`, `NotifySelecting`, `SelectAll`, `SelectCanvas`, `ResetToolState`, `AppendSelectionHandler`, `GetCanvasRectFromScreenRect`
- `CoreEngine.IShape3dTool`: `Draw3dShapePreview`, `Clear3dShapePreview`, `Finialize3dShapePreview`, `Draw3dShape`, `Draw3dShape`, `DrawDefault3dShape`, `DrawDefault3dShape`, `DrawDefaultWithAnimation`, `SetCurrentTargetAnchor`
- `CoreEngine.IShapeStickerTool`: `get_ShapeType`, `set_ShapeType`, `get_OutlineType`, `set_OutlineType`, `get_OutlineColor`, `set_OutlineColor`, `get_OutlineWidth`, `set_OutlineWidth`, `get_OutlineOpacity`, `set_OutlineOpacity`, `get_FillType`, `set_FillType`, `get_FillColor`, `set_FillColor`
- `CoreEngine.ISmartSelectInvoker`: `StartSmartSelect`, `add_OnSmartSelectActiveChanged`, `remove_OnSmartSelectActiveChanged`, `add_OnSmartSelectEnabledChanged`, `remove_OnSmartSelectEnabledChanged`, `get_IsActive`, `get_Enabled`
- `CoreEngine.ITextureStickerTool`: `LoadFromFile`, `SaveToFile`, `CreateFromFactory`
- `CoreEngine.IPathEditorWrapper`: `add_PointProjectionMatrixChanged`, `remove_PointProjectionMatrixChanged`, `add_AllProjectionMatricesChanged`, `remove_AllProjectionMatricesChanged`, `add_PathChanged`, `remove_PathChanged`, `add_PointsSelectedChanged`, `remove_PointsSelectedChanged`, `ChangePointSelection`, `MoveSelectedPoints`, `CompleteManipulation`, `GetPathPointProjectionMatrix`, `IsPathPointSelected`, `PathPointsCount`
- `CoreEngine.IVolumeBrushTool`: `add_EditModeChanged`, `remove_EditModeChanged`, `add_CanCompleteEditChanged`, `remove_CanCompleteEditChanged`, `add_BaseOfBoundsScreenSpaceChanged`, `remove_BaseOfBoundsScreenSpaceChanged`, `add_CompletionPercentageChanged`, `remove_CompletionPercentageChanged`, `add_EditableStrokeProjectionMatricesChanged`, `remove_EditableStrokeProjectionMatricesChanged`, `add_EditableStrokesInvalidated`, `remove_EditableStrokesInvalidated`, `get_CurrentEditMode`, `get_FreehandComponent`, `get_EditComponent`, `get_Thickness`, `set_Thickness`, `get_BaseOfBoundsScreenSpace`, `get_CompletionPercentage`, `get_CanCompleteEdit`, `get_Type`, `set_Type`, `get_Taper`, `set_Taper`, `CompleteEdit`, `CancelEdit`, `SetColor`, `GetEditableStrokeCount`, `GetEditableStrokeProjectionMatrix`, `SelectEditableStroke`, `HasCustomUndo`, `HasCustomRedo`, `HandleCustomUndo`, `HandleCustomRedo`
- `CoreEngine.IFreehandPathCreator`: `add_ProjectionMatrixChanged`, `remove_ProjectionMatrixChanged`, `add_VisualScalarChanged`, `remove_VisualScalarChanged`, `add_PathCreatorReset`, `remove_PathCreatorReset`, `get_ProjectionMatrix`, `get_VisualScalar`, `PointerPressed`, `PointerMoved`, `PointerReleased`
- `CoreEngine.IModelCore`: `Initialise`, `PostLaunchInitialise`, `FrameTick`, `Update`, `Render`, `OnResume`, `PrepareForSuspendAsync`, `FlushRenderingConfiguration`, `UpdateCloudConfigValues`, `get_CanvasService`, `get_CameraService`, `get_ToolsService`, `get_FileManager`, `get_SessionManager`, `get_SelectionService`, `get_ClipboardService`, `get_UndoService`, `get_AlignmentService`, `get_SceneEnvService`, `get_MaterialPreviewGenerator`, `get_MemoryReporterService`, `get_StateTracker`, `get_SceneInfoService`, `get_HelpService`, `get_VideoExportService`, `get_EdpService`, `get_QualitySettingsService`, `get_ActivityService`, `get_DocumentManager`, `get_AnimationService`
- `CoreEngine.__IModelCoreFactoryStatics`: `CreateModelCore`
- `CoreEngine.IActivityService`: `RequestActivity`, `PopActivity`, `add_ActivityStateChanged`, `remove_ActivityStateChanged`
- `CoreEngine.Camera.__IOrbitViewPublicNonVirtuals`: `IsCameraLocked`
- `CoreEngine.Camera.IOutputCentreView`: `ResetViewWithAnimation`, `SetFrameSize`, `AnimateFrameSizeAndZoomScale`, `SetAspectRatio`, `PushCurrentSettings`, `PopAndRevertCurrentSettings`, `PopAndInheritCurrentSettings`, `ResetStack`, `ShakeCamera`, `FlushAnimation`
- `CoreEngine.ISceneEnvService`: `add_EngineConfigIdUpdated`, `remove_EngineConfigIdUpdated`, `get_EngineConfigJsonStr`, `set_EngineConfigJsonStr`, `SetEngineConfigById`, `SetDefaultConfigId`, `ResetCameraForCurrentView`, `GetCurrentEngineConfigurationString`, `GetEngineConfigString`, `ResetEngineConfigToDefault`, `EnterNormalizedMode`, `ExitNormalizedMode`
- `CoreEngine.IMemoryReporterService`: `GetCurrentMemoryUsage`, `GetTotalAvailableMemory`
- `CoreEngine.IVideoExportService`: `PostLaunchInitialization`, `StartRecording`, `CaptureSnapshot`, `ResetAsync`, `SaveAsync`, `FinishRecordingAsync`, `get_Enabled`, `get_IsRecording`, `get_CanSave`, `add_EnabledChanged`, `remove_EnabledChanged`
- `CoreEngine.__IStickerFactoryOutputPublicNonVirtuals`: `GetScreenPosition`, `GetTextureSize`, `GetFlippedHorizontal`, `GetFlippedVertical`, `GetRotation`
- `CoreEngine.__IVideoHeroDataPublicNonVirtuals`: `get_Title`, `get_Src`, `get_PosterImage`, `get_ClosedCaptions`, `get_CaptionsLanguage`, `get_CcEnabledByDefault`
- `CoreEngine.__IVideoHeroDataStatics`: `Parse`
- `CoreEngine.__IStaticHeroDataPublicNonVirtuals`: `get_ChallengeId`, `get_Title`, `get_Subtitle`, `get_Description`, `get_ButtonText`, `get_Image`
- `CoreEngine.__IStaticHeroDataStatics`: `Parse`
- `CoreEngine.__ISecondaryChallengeDataPublicNonVirtuals`: `get_ChallengeId`, `get_Title`, `get_Image`
- `CoreEngine.__ISecondaryChallengeDataStatics`: `Parse`
- `CoreEngine.__ILandingPageDataPublicNonVirtuals`: `get_VideoHeros`, `get_StaticHeros`, `get_SecondaryChallenges`
- `CoreEngine.__ILandingPageDataStatics`: `Parse`
- `CoreEngine.__IStartScreenDataPublicNonVirtuals`: `get_LandingPage`, `get_ContentSetID`, `get_IsEmpty`
- `CoreEngine.__IStartScreenDataStatics`: `Parse`
- `CoreEngine.IStartScreenServiceProvider`: `GetStartScreenDataAsync`
- `CoreEngine.IExport2DSession`: `add_SavePreviewGenerationCompleted`, `remove_SavePreviewGenerationCompleted`, `add_SavePreviewCameraAnimationBeginning`, `remove_SavePreviewCameraAnimationBeginning`, `add_SavePreviewCameraAnimationCompleted`, `remove_SavePreviewCameraAnimationCompleted`, `add_PropertyUpdated`, `remove_PropertyUpdated`, `add_DimensionsUpdated`, `remove_DimensionsUpdated`, `add_OutOfRange`, `remove_OutOfRange`, `GetImageWidth`, `GetImageHeight`, `GetInitialZoomScale`, `GetFrameWidth`, `GetFrameHeight`, `GetScaledFrameWidth`, `GetScaledFrameHeight`, `GetImageSizeKB`, `GetIs3DViewOn`, `GetIsCanvasTransparent`, `GetIsSessionDirty`, `GetIs3DViewEnabled`, `GetScalingFactor`, `GetViewportSize`, `GetImageSource`, `GetFileExtension`, `SetScaledDimensions`, `SetScalingFactor`, `SetImageHeight`, `SetImageWidth`, `SetScaledFrameHeight`, `SetScaledFrameWidth`, `SetIs3DViewOn`, `SetIsCanvasTransparent`, `SetFileExtension`, `SetHasSeenAdjustAngleAndFraming`, `SetIs3DViewEnabled`, `SetSceneInfoTelemetry`, `SetUpAdjustAngleAndFramingSettings`, `CancelImagePreview`, `RefreshPreview`, `ResetCamera`, `UpdateForSavePreview`, `SetupCameraForSavePreview`, `SetupCameraForInitialVideoPreview`, `ResetCameraForVideoPreview`, `ResetImageSizeToCanvasSize`, `Convert_PremultipliedBGRA_To_StraightRGBA`, `Convert_StraightRGBA_To_PremultipliedBGRA`
- `CoreEngine.IExportVideoSession`: `add_PropertyUpdated`, `remove_PropertyUpdated`, `add_ProgressUpdated`, `remove_ProgressUpdated`, `add_OutOfRange`, `remove_OutOfRange`, `GetVideoWidth`, `GetVideoHeight`, `GetVideoExportFormat`, `GetFps`, `GetQuality`, `GetMp4NumberLoops`, `GetTotalDurationSeconds`, `GetAnimationType`, `GetSpeed`, `GetMinSpeed`, `SetDimensions`, `SetVideoHeight`, `SetVideoWidth`, `SetVideoExportFormat`, `SetFps`, `SetSpeedMultiplier`, `SetQuality`, `SetMp4NumberLoops`, `ResetOptions`, `FireProgressUpdated`, `IsFpsOptionsSupportedByExportFormat`, `ExportVideo`, `Play`, `Stop`, `CancelExport`
- `CoreEngine.__IExportSessionFactoryStatics`: `CreateExport2DSession`, `CreateExportVideoSession`
- `CoreEngine.__IActivityStatePublicNonVirtuals`: `ActivityStackSize`, `GetActivityStackAt`

## Criterios de aceitacao

Sao testaveis contra `analysis/api/CoreEngine.inventory.json`, que e a saida dos
scripts desta fase, ou contra um leitor de metadados equivalente.

1. O ficheiro declara 232 tipos, 1327 metodos e 397 campos, e as contagens por
   namespace sao 214 em `CoreEngine`, 10 em `CoreEngine.Camera`, 6 em
   `CoreEngine.Quality`, 1 em `CoreEngine.VideoExport` e 1 modulo. [EV-0011] [EV-0012]

2. Todas as 1355 referencias de tipo com token das assinaturas resolvem para um
   nome, sem restos. [EV-0018]

3. Todas as 573 linhas de semantica de metodo tem o nome do alvo igual ao
   sufixo do accessor. [EV-0024]

4. Aplicando a convencao de indices codificados `linha = codigo deslocado`,
   nenhuma das 348 linhas da tabela de constantes fica fora do intervalo da
   tabela que a coluna indica, e a coluna mantem-se ordenada. [EV-0015]

5. As 70 linhas de `InterfaceImpl` conferem com a cadeia por tipo. As classes de
   tempo de runtime implementam uma interface auxiliar `__I<T>PublicNonVirtuals` e,
   quando tem fabrica, tambem `__I<T>Factory`. `ClipboardBitmapData` implementa
   `IClipboardData` e `__IClipboardBitmapDataPublicNonVirtuals`. As unicas
   interfaces implementadas externas ao conjunto sao
   `Windows.Foundation.Collections.IObservableVector`1`, implementada por
   `AppStateTracker` e por `Quality.QualitySettingsService`. [EV-0017]

6. Os 59 metodos assincronos devolvem exatamente um destes contratos:
   `IAsyncAction`, `IAsyncActionWithProgress`1<int32>`, `IAsyncOperation`1<bool>`,
   `IAsyncOperation`1<ISession>`, `IAsyncOperation`1<StartScreenData>`,
   `IAsyncOperation`1<WriteableBitmap>`, `IAsyncOperation`1<int32>` ou
   `IAsyncOperationWithProgress`2<ExportSceneResult, int32>`. [EV-0019]

7. Os sete tipos de fronteira `ExportOptions`, `FileData`, `SaveChoice`,
   `ExportSceneResult`, `StickerFactoryOutput`, `TextTextureData` e
   `ClipboardBitmapData` nao declara eventos, e `ExportOptions` tem 9 propriedades
   com leitura e escrita, `SaveChoice` tem 4 e `ExportSceneResult` tem 5. [EV-0025]

8. Para `ISelectableTool`, a ordem dos seis membros e subscricao de selecao,
   remocao de selecao, subscricao de deselecao, remocao de deselecao, leitura de
   selecao e escrita de selecao. Para `ITweakableToolParameter`, a ordem e
   leitura de nome, leitura de minimo, leitura de maximo, leitura de valor e
   escrita de valor. [EV-0026]

9. Os 44 tipos que herdam de `System.Enum` declaram um campo de valor `int32` e
   pelo menos dois membros literais. [EV-0020]

10. Os 40 tipos que herdam de `System.MulticastDelegate` declaram um construtor
    de dois parametros e um metodo `Invoke`. [EV-0021]

11. `IModelCore` expoe duas propriedades cujo tipo esta marcado `fora de ambito`,
    `EdpService` e `MemoryReporterService`, e `ExportSessionFactory` recebe
    `IEdpService` como parametro de `CreateExportVideoSession`. Retirar estas
    pecas na versao Linux encolhe o contrato de `IModelCore` em duas propriedades
    e o de `ExportSessionFactory` em um parametro. [EV-0029]

12. As 118 referencias de contrato da plataforma na tabela de referencias de
    assembly nao sao interpretadas como uso. Um verificador que percorra a tabela
    de chamadas cruzadas tem de encontrar zero arestas, porque o assembly nao
    tem codigo. [EV-0028]

## Perguntas que ficam em aberto

- Que codigo emite cada um dos 113 eventos, e em que momento. Falta analise
  nativa das implementacoes. [EV-0023]
- Qual e o valor numerico de cada membro das 44 enumeracoes. Falta um extrator
  da tabela de constantes que use a convencao ja determinada. [EV-0020]
- Qual e a finalidade de `IEdpService`, dos tipos de ecra inicial e do servico
  de diagnostico, e se enviam dados para fora. Falta analise nativa. [EV-0029]
- Que usam os 34 tipos que dependem de contratos de plataforma para alem de
  `Windows.Foundation`, para alem do simples armazenamento de ficheiros. Falta
  ver quem implementa as interfaces nativas. [EV-0027]
- Se algum dos 118 contratos de plataforma da tabela de referencias e realmente
  usado. Falta implementacao nativa para contar chamadas. [EV-0028]
- Como `Windows.Storage.StorageFile` e `IRandomAccessStream` se traduzem num
  sistema de ficheiros Linux, e qual e a alternativa para a area de transferencia
  quando o contentor nao e um ficheiro. Decisao de arquitectura, nao de leitura
  de metadados. [EV-0014]
