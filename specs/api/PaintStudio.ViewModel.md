# PaintStudio.ViewModel: superfície de API WinRT

Este ficheiro descreve a fronteira que o Windows vê do conjunto de view models do Paint 3D,
tal como está escrita nos metadados do pacote `PaintStudio.ViewModel.winmd` (versão 6.2405.19017.0, x64).
Não é descrição de comportamento: um `.winmd` não tem corpo de método, só contratos. Tudo o que
se segue vem de leitura de metadados, sem executar o alvo.

## Fontes

| Item | Valor |
| --- | --- |
| Ficheiro | `PaintStudio.ViewModel.winmd` |
| sha256 | `744099560881029f9badc6a41f3df5a1dd2b43ab528bcf9b46d7ab0505146338` |
| MVID | `ec12a87b-cfcd-460f-aea3-67d6809aaca8` |
| Ferramenta | `rea inspect-managed-members`, provider `rea-dotnet-static` (EV-0030) |
| Inventário completo por tipo | `analysis/api/PaintStudio.ViewModel.md` (EV-0031 a EV-0049) |

Os tokens que aparecem nos cabeçalhos de tipo são identificadores de linha das tabelas de
metadados, não endereços de memória. São coordenadas locais ao build e só valem com o sha256 e o
MVID acima (EV-0030).

Cada afirmação deste ficheiro aponta para uma entrada `EV-nnnn` de `analysis/ledger-viewmodel.md`
e está marcada como `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`. `OBSERVADO` é leitura direta dos
metadados. `INFERIDO` é dedução a partir do nome e da forma do tipo. `DESCONHECIDO` é uma lacuna
real: quando aparece, a secção explica o que se tentou e o que falta.

## Como ler o âmbito de cada tipo

Cada família de tipos recebe uma de três marcas:

- `núcleo`: precisa de existir na versão Linux. A regra é mecânica: a família usa um tipo de
  `CoreEngine` numa assinatura (EV-0043), ou pertence a uma das famílias listadas na secção
  «Famílias de núcleo por decisão de âmbito», que trabalham o documento, a cena ou o ficheiro mas
  não passam um serviço do motor como parâmetro (INFERIDO).
- `UI`: vira um controlador ou um item de QML. São blocos de interface, menus, diálogos,
  cores de interface, atalhos e anúncios de leitor de ecrã.
- `fora de âmbito`: community online, início de sessão, telemetria e experimentação (EV-0045,
  EV-0046, EV-0047). Não se implementa e não se copia.

Contagens: 280 tipos em `núcleo`, 308 em `UI` e 39 fora de âmbito, num total de 627 tipos.
A tabela `TypeDef` tem 628 linhas, das quais uma é `<Module>` e não é tipo. As 14 linhas de
`TypeSpec` são parametrizações genéricas e também não são tipos (EV-0031).

## Famílias de núcleo por decisão de âmbito

Estas famílias não têm `CoreEngine` em nenhuma assinatura (EV-0043) mas foram marcadas `núcleo`
por decisão de âmbito, porque manipulam o documento, a cena ou o ficheiro. A marca é `INFERIDO`.

| Família | Motivo |
| --- | --- |
| `AnimationOption` | animação do canvas |
| `AppViewModel` | comandos globais e fim de sessão |
| `AspectRatioOption` | proporções do canvas |
| `BoxManipulateTool` | manipulação de caixa |
| `CameraViewModel` | câmara da cena |
| `CanvasOptionBlock` | opções do canvas |
| `CanvasSizeModeViewModel` | estado do tamanho do canvas |
| `CastViewModel` | disponibilidade de vista |
| `ColorPaletteViewModel` | paleta do documento |
| `ColorViewModel` | cor do documento |
| `CreateBoxSelectionTool` | seleção rectangular |
| `CropToolViewModel` | ferramenta de recorte |
| `FileWithThumbnail` | ficheiro com miniatura |
| `FreeHandShapeTool` | desenha formas à mão |
| `FreeRotateViewModel` | rotação da cena |
| `LineManipulateTool` | manipulação de linha |
| `LineStickerToolViewModel` | stickers em linha |
| `Manipulation2dViewModel` | manipulação no plano |
| `Manipulation3dViewModel` | manipulação em 3D |
| `ManipulationCanvasViewModel` | manipulação sobre o canvas |
| `ManipulationViewModel` | contrato de manipulação |
| `MaterialViewModel` | materiais da cena |
| `OpenViewModel` | abertura de ficheiro |
| `OutputCentre3DViewModel` | pré-visualização 3D |
| `OutputCentreFileViewModel` | pré-visualização de ficheiro |
| `OutputCentrePreviewViewModel` | pré-visualização antes de gravar |
| `PointClickTool` | ferramenta de clique com ponto |
| `PresetStickerToolViewModel` | stickers de preset |
| `QualitySettingsViewModel` | qualidade da cena |
| `SaveCategoryViewModel` | ecrã de gravação |
| `SaveChoice` | formato de gravação |
| `ScalableManipulationTool` | manipulação com escala |
| `Shape3dToolViewModel` | cria formas 3D |
| `ShapeStickerToolGroup` | trabalha o documento, a cena ou o ficheiro |
| `ShapeStickerToolViewModel` | stickers com forma |
| `Simple3dBrushViewModel` | pinta na cena |
| `SmartSelectToolViewModel` | seleção inteligente |
| `StickerLineOption` | linha de sticker |
| `StickerOption` | opções de sticker |
| `StickerPresetOption` | preset de sticker |
| `StickerShapeOption` | forma de sticker |
| `StickerToolGroup` | grupo de stickers |
| `TextFormat` | formato do texto |
| `TextPackage` | conteúdo de texto a aplicar |
| `TextTool` | escreve texto |
| `ThumbnailViewModel` | miniatura de ficheiro |
| `Tool` | contrato de ferramenta ativa |
| `ToolBase` | base de todas as ferramentas |
| `ToolGroup` | agrupamento de ferramentas |
| `ToolViewModelInjector` | cria a instância de uma ferramenta |
| `ToolsViewModel` | barra de ferramentas e ferramenta ativa |
| `UnitsHelper` | unidades de ficheiro |
| `VideoViewModel` | vídeo importado |
| `ViewModelToolNavigator` | troca de ferramenta com contexto |

## Namespaces e natureza dos tipos

Os tipos vivem em cinco namespaces (EV-0032). A tabela dá a contagem por namespace e por
natureza, onde natureza vem da classe base e dos bits de flags (EV-0033).

| Namespace | Núcleo | UI | Fora de âmbito | Total |
| --- | --- | --- | --- | --- |
| `PaintStudio.ViewModel` | 275 | 232 | 35 | 542 |
| `PaintStudio.ViewModel.Commands` | 0 | 41 | 0 | 41 |
| `PaintStudio.ViewModel.Helpers` | 5 | 29 | 0 | 34 |
| `PaintStudio.ViewModel.Mediators` | 0 | 6 | 0 | 6 |
| `PaintStudio.ViewModel.Experimentation` | 0 | 0 | 4 | 4 |

As 628 linhas de `TypeDef` dão 410 interfaces, 165 classes, 35 delegados e 17 enumerações
(EV-0033). As 17 enumerações têm 246 membros com constante, lidos da tabela `Constant`
(EV-0048). Os 35 delegados têm, cada um, um método `Invoke` e um construtor que recebe o
ponto e o ponteiro nativo da função (EV-0049).

## Assinaturas e herança

As assinaturas chegam do REA com os tipos de referência e de valor substituídos por um índice
codificado, por exemplo `class:129`. A resolução é feita contra as tabelas `TypeDef`, `TypeRef` e
`TypeSpec` do próprio ficheiro e foi conferida contra uma leitura independente dos mesmos
metadados: 4158 de 4158 assinaturas de método, 263 de 263 tipos de campo, 628 de 628 nomes e
flags de tipo e 628 de 628 classes base coincidem (EV-0035, EV-0036).

A cadeia de classes base é curta e serve para três coisas: `System.Enum` marca as enumerações,
`System.MulticastDelegate` marca os 35 delegados e `Windows.UI.Xaml.DependencyObject` é a raiz
das classes de runtime. Tudo o resto é herança dentro do próprio assembly (EV-0036).

## Convenções observadas neste assembly

Estes factos valem para os tipos todos e evitam repetir a mesma nota em cada tabela.

1. Cada classe de runtime vem com interfaces internas de runtime com prefixo `__`. Uma
   `__IX<Nome>PublicNonVirtuals` lista o que é público e não virtual, uma
   `__IX<Nome>ProtectedVirtuals` lista o que é protegido e virtual, e uma `__IX<Nome>Factory`
   tem um método `CreateInstance` que é o construtor. São 327 interfaces internas para 83
   interfaces e 165 classes. Esta correspondência foi conferida tipo a tipo (EV-0034, EV-0037).
6. Cada propriedade tem exatamente um `get_` e, quando é de escrita, um `set_`. As 2056
   propriedades têm 2056 acessores de leitura e 591 de escrita (EV-0038). Cada evento tem um
   `add_` e um `remove_`, e os 208 eventos têm 208 acessores de cada (EV-0039).
2. Propriedades e eventos ocupam posições na vtable pela ordem em que foram declarados, com
   os acessores `get_` e `set_` (propriedade) e `add_` e `remove_` (evento) contíguos e na posição
   da declaração. A regra da skill de metadados WinRT está confirmada aqui: em 101 de 101 interfaces
   com três ou mais propriedades, os getters por `row_offset` são exatamente o inverso da ordem
   da tabela `Property` (EV-0041).
3. A tabela `MethodSemantics` liga cada acessor ao seu membro. A coluna `Association` deste
   ficheiro é um índice de um bit: zero é evento, um é propriedade. Isto diverge do esquema de
   dois bits da ECMA-335 e foi confirmado por nomes em 3063 de 3063 acessores (EV-0040).
4. Assíncrono significa devolver `IAsyncAction`, `IAsyncActionWithProgress<T>`, `IAsyncOperation<T>`
   ou `IAsyncOperationWithProgress<T1,T2>`. Há 49 métodos assim (EV-0042).
5. Tipos de `Windows.*` são referências de plataforma. Aparecem em quase todas as assinaturas e
   não pertencem ao Paint 3D. Não se implementam nem se copiam (EV-0044).
6. Tudo o que está nas tabelas é `OBSERVADO`: o nome do tipo, o nome do membro, o tipo de
   retorno, os tipos de parâmetro e a coluna «Ordem» vêm literalmente dos metadados deste
   ficheiro (EV-0031, EV-0035, EV-0041). Só a finalidade é `INFERIDO` quando o nome a indica
   ou `DESCONHECIDO` quando o nome não chega.

## Namespace `PaintStudio.ViewModel`

### Família `AnimationOption` (núcleo)

Opções de animação do canvas.

#### `PaintStudio.ViewModel.__IAnimationOptionPublicNonVirtuals`

interface, núcleo. Token `0x02000032`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |

#### `PaintStudio.ViewModel.__IAnimationOptionFactory`

interface, núcleo. Token `0x02000033`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `string`) : `PaintStudio.ViewModel.AnimationOption` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.AnimationOption`

classe, núcleo. Token `0x02000034`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IAnimationOptionPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `string`) | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 6 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 7 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `AppViewModel` (núcleo)

Modelo da aplicação: comandos globais, abertura e gravação, fim de sessão e estado da janela. Não fala com o motor diretamente: usa `FileOperationsHelper` e as ferramentas.

#### `PaintStudio.ViewModel.IAppViewModel`

interface, núcleo. Token `0x0200003e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnIsDirtyStateChanged` | adder | add_OnIsDirtyStateChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnIsDirtyStateChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnIsDirtyStateChanged` | remover | remove_OnIsDirtyStateChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnIsDirtyStateChanged`; quem o dispara é DESCONHECIDO |
| 3 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 4 | `set_IsBlocked` | setter | set_IsBlocked(`bool`) | acessor da propriedade `IsBlocked` |
| 5 | `get_IsBlocked` | getter | get_IsBlocked() : `bool` | acessor da propriedade `IsBlocked` |
| 6 | `set_IsInCompactMode` | setter | set_IsInCompactMode(`bool`) | acessor da propriedade `IsInCompactMode` |
| 7 | `get_IsInCompactMode` | getter | get_IsInCompactMode() : `bool` | acessor da propriedade `IsInCompactMode` |
| 8 | `get_ShouldShowTitleBar` | getter | get_ShouldShowTitleBar() : `bool` | acessor da propriedade `ShouldShowTitleBar` |
| 9 | `set_ShowStartScreenUserPreference` | setter | set_ShowStartScreenUserPreference(`bool`) | acessor da propriedade `ShowStartScreenUserPreference` |
| 10 | `get_ShowStartScreenUserPreference` | getter | get_ShowStartScreenUserPreference() : `bool` | acessor da propriedade `ShowStartScreenUserPreference` |
| 11 | `set_IsTopBarExtended` | setter | set_IsTopBarExtended(`bool`) | acessor da propriedade `IsTopBarExtended` |
| 12 | `get_IsTopBarExtended` | getter | get_IsTopBarExtended() : `bool` | acessor da propriedade `IsTopBarExtended` |
| 13 | `get_IsDemoModeActive` | getter | get_IsDemoModeActive() : `bool` | acessor da propriedade `IsDemoModeActive` |
| 14 | `get_StartTopBarLabelHideAnimation` | getter | get_StartTopBarLabelHideAnimation() : `bool` | acessor da propriedade `StartTopBarLabelHideAnimation` |
| 15 | `get_DumpCodeCoverage` | getter | get_DumpCodeCoverage() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DumpCodeCoverage` |
| 16 | `get_ToggleCompactModeCommand` | getter | get_ToggleCompactModeCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ToggleCompactModeCommand` |
| 17 | `get_ShowStartScreenOnFirstBoot` | getter | get_ShowStartScreenOnFirstBoot() : `bool` | acessor da propriedade `ShowStartScreenOnFirstBoot` |
| 18 | `get_IsPreviewProgramVisible` | getter | get_IsPreviewProgramVisible() : `bool` | acessor da propriedade `IsPreviewProgramVisible` |
| 19 | `get_PreviewProgramButtonText` | getter | get_PreviewProgramButtonText() : `string` | acessor da propriedade `PreviewProgramButtonText` |
| 20 | `get_InvokePreviewProgramCommand` | getter | get_InvokePreviewProgramCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `InvokePreviewProgramCommand` |
| 21 | `get_ApplicationTitle` | getter | get_ApplicationTitle() : `string` | acessor da propriedade `ApplicationTitle` |
| 22 | `CheckCanAppQuitAsync` | metodo | CheckCanAppQuitAsync() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 23 | `PostLaunchInitialization` | metodo | PostLaunchInitialization() | INFERIDO pelo nome: operação de poste |
| 24 | `SetBootedToCanvas` | metodo | SetBootedToCanvas() | finalidade DESCONHECIDO |
| 25 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.__IAppViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200003f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ExpandButtonName` | getter | get_ExpandButtonName() : `string` | acessor da propriedade `ExpandButtonName` |

#### `PaintStudio.ViewModel.__IAppViewModelProtectedVirtuals`

interface, núcleo. Token `0x02000040`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.AppViewModel`

classe, núcleo. Token `0x02000041`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IAppViewModel`, `PaintStudio.ViewModel.__IAppViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IAppViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnIsDirtyStateChanged` | adder | add_OnIsDirtyStateChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnIsDirtyStateChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnIsDirtyStateChanged` | remover | remove_OnIsDirtyStateChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnIsDirtyStateChanged`; quem o dispara é DESCONHECIDO |
| 3 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 4 | `set_IsBlocked` | setter | set_IsBlocked(`bool`) | acessor da propriedade `IsBlocked` |
| 5 | `get_IsBlocked` | getter | get_IsBlocked() : `bool` | acessor da propriedade `IsBlocked` |
| 6 | `set_IsInCompactMode` | setter | set_IsInCompactMode(`bool`) | acessor da propriedade `IsInCompactMode` |
| 7 | `get_IsInCompactMode` | getter | get_IsInCompactMode() : `bool` | acessor da propriedade `IsInCompactMode` |
| 8 | `get_ShouldShowTitleBar` | getter | get_ShouldShowTitleBar() : `bool` | acessor da propriedade `ShouldShowTitleBar` |
| 9 | `set_ShowStartScreenUserPreference` | setter | set_ShowStartScreenUserPreference(`bool`) | acessor da propriedade `ShowStartScreenUserPreference` |
| 10 | `get_ShowStartScreenUserPreference` | getter | get_ShowStartScreenUserPreference() : `bool` | acessor da propriedade `ShowStartScreenUserPreference` |
| 11 | `set_IsTopBarExtended` | setter | set_IsTopBarExtended(`bool`) | acessor da propriedade `IsTopBarExtended` |
| 12 | `get_IsTopBarExtended` | getter | get_IsTopBarExtended() : `bool` | acessor da propriedade `IsTopBarExtended` |
| 13 | `get_IsDemoModeActive` | getter | get_IsDemoModeActive() : `bool` | acessor da propriedade `IsDemoModeActive` |
| 14 | `get_StartTopBarLabelHideAnimation` | getter | get_StartTopBarLabelHideAnimation() : `bool` | acessor da propriedade `StartTopBarLabelHideAnimation` |
| 15 | `get_DumpCodeCoverage` | getter | get_DumpCodeCoverage() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DumpCodeCoverage` |
| 16 | `get_ToggleCompactModeCommand` | getter | get_ToggleCompactModeCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ToggleCompactModeCommand` |
| 17 | `get_ShowStartScreenOnFirstBoot` | getter | get_ShowStartScreenOnFirstBoot() : `bool` | acessor da propriedade `ShowStartScreenOnFirstBoot` |
| 18 | `get_IsPreviewProgramVisible` | getter | get_IsPreviewProgramVisible() : `bool` | acessor da propriedade `IsPreviewProgramVisible` |
| 19 | `get_PreviewProgramButtonText` | getter | get_PreviewProgramButtonText() : `string` | acessor da propriedade `PreviewProgramButtonText` |
| 20 | `get_InvokePreviewProgramCommand` | getter | get_InvokePreviewProgramCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `InvokePreviewProgramCommand` |
| 21 | `get_ApplicationTitle` | getter | get_ApplicationTitle() : `string` | acessor da propriedade `ApplicationTitle` |
| 22 | `CheckCanAppQuitAsync` | metodo | CheckCanAppQuitAsync() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 23 | `PostLaunchInitialization` | metodo | PostLaunchInitialization() | INFERIDO pelo nome: operação de poste |
| 24 | `SetBootedToCanvas` | metodo | SetBootedToCanvas() | finalidade DESCONHECIDO |
| 25 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 26 | `get_ExpandButtonName` | getter | get_ExpandButtonName() : `string` | acessor da propriedade `ExpandButtonName` |

### Família `AspectRatioOption` (núcleo)

Relações de aspecto disponíveis para o canvas.

#### `PaintStudio.ViewModel.__IAspectRatioOptionPublicNonVirtuals`

interface, núcleo. Token `0x0200005b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 3 | `get_TelemetryId` | getter | get_TelemetryId() : `string` | acessor da propriedade `TelemetryId` |
| 4 | `get_Ratio` | getter | get_Ratio() : `r4` | acessor da propriedade `Ratio` |

#### `PaintStudio.ViewModel.__IAspectRatioOptionFactory`

interface, núcleo. Token `0x0200005c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `r4`, `string`, `string`, `string`) : `PaintStudio.ViewModel.AspectRatioOption` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.AspectRatioOption`

classe, núcleo. Token `0x0200005d`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IAspectRatioOptionPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `r4`, `string`, `string`, `string`) | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 4 | `get_TelemetryId` | getter | get_TelemetryId() : `string` | acessor da propriedade `TelemetryId` |
| 5 | `get_Ratio` | getter | get_Ratio() : `r4` | acessor da propriedade `Ratio` |
| 6 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 7 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 8 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `BoxManipulateTool` (núcleo)

Capacidade de ferramenta que manipula uma caixa de seleção.

#### `PaintStudio.ViewModel.IBoxManipulateTool`

interface, núcleo. Token `0x02000108`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.ICreateBoxSelectionTool`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 2 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 3 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 4 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 5 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 6 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 7 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 8 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 9 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 10 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 11 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 12 | `get_LightDismissCommand` | getter | get_LightDismissCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismissCommand` |

### Família `CameraViewModel` (núcleo)

Câmara da cena: vista atual, vistas fixas e transição entre elas.

#### `PaintStudio.ViewModel.ICameraViewModel`

interface, núcleo. Token `0x02000044`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnVisibleAreaChanged` | adder | add_OnVisibleAreaChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnVisibleAreaChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnVisibleAreaChanged` | remover | remove_OnVisibleAreaChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnVisibleAreaChanged`; quem o dispara é DESCONHECIDO |
| 3 | `add_IsInFixedViewModeChanged` | adder | add_IsInFixedViewModeChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsInFixedViewModeChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_IsInFixedViewModeChanged` | remover | remove_IsInFixedViewModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsInFixedViewModeChanged`; quem o dispara é DESCONHECIDO |
| 5 | `ResetScrollBars` | metodo | ResetScrollBars() | INFERIDO pelo nome: operação de reposição |
| 6 | `TriggerViewUpdate` | metodo | TriggerViewUpdate() | finalidade DESCONHECIDO |
| 7 | `SwitchToFixedViewAsync` | metodo | SwitchToFixedViewAsync() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 8 | `get_ModeToggleVisible` | getter | get_ModeToggleVisible() : `bool` | acessor da propriedade `ModeToggleVisible` |
| 9 | `set_ModeToggleVisible` | setter | set_ModeToggleVisible(`bool`) | acessor da propriedade `ModeToggleVisible` |
| 10 | `get_IsInFixedViewMode` | getter | get_IsInFixedViewMode() : `bool` | acessor da propriedade `IsInFixedViewMode` |
| 11 | `set_IsInFixedViewMode` | setter | set_IsInFixedViewMode(`bool`) | acessor da propriedade `IsInFixedViewMode` |
| 12 | `get_IsFixedViewPerspective` | getter | get_IsFixedViewPerspective() : `bool` | acessor da propriedade `IsFixedViewPerspective` |
| 13 | `set_IsFixedViewPerspective` | setter | set_IsFixedViewPerspective(`bool`) | acessor da propriedade `IsFixedViewPerspective` |
| 14 | `get_CanToggleViewMode` | getter | get_CanToggleViewMode() : `bool` | acessor da propriedade `CanToggleViewMode` |
| 15 | `get_ZoomFocusPoint` | getter | get_ZoomFocusPoint() : `Windows.Foundation.Point` | acessor da propriedade `ZoomFocusPoint` |
| 16 | `set_ZoomFocusPoint` | setter | set_ZoomFocusPoint(`Windows.Foundation.Point`) | acessor da propriedade `ZoomFocusPoint` |
| 17 | `get_ZoomPercentage` | getter | get_ZoomPercentage() : `PaintStudio.ViewModel.BoundFloatBlock` | acessor da propriedade `ZoomPercentage` |
| 18 | `get_HorizontalScrollPosition` | getter | get_HorizontalScrollPosition() : `r4` | acessor da propriedade `HorizontalScrollPosition` |
| 19 | `set_HorizontalScrollPosition` | setter | set_HorizontalScrollPosition(`r4`) | acessor da propriedade `HorizontalScrollPosition` |
| 20 | `get_HorizontalScrollSize` | getter | get_HorizontalScrollSize() : `r4` | acessor da propriedade `HorizontalScrollSize` |
| 21 | `get_VerticalScrollPosition` | getter | get_VerticalScrollPosition() : `r4` | acessor da propriedade `VerticalScrollPosition` |
| 22 | `set_VerticalScrollPosition` | setter | set_VerticalScrollPosition(`r4`) | acessor da propriedade `VerticalScrollPosition` |
| 23 | `get_VerticalScrollSize` | getter | get_VerticalScrollSize() : `r4` | acessor da propriedade `VerticalScrollSize` |
| 24 | `get_EnablePrimaryClick` | getter | get_EnablePrimaryClick() : `bool` | acessor da propriedade `EnablePrimaryClick` |
| 25 | `set_EnablePrimaryClick` | setter | set_EnablePrimaryClick(`bool`) | acessor da propriedade `EnablePrimaryClick` |
| 26 | `get_ZoomSteps` | getter | get_ZoomSteps() : `Windows.Foundation.Collections.IVector`1<r4>` | acessor da propriedade `ZoomSteps` |
| 27 | `get_Capture` | getter | get_Capture() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Capture` |
| 28 | `get_ShowViewControls` | getter | get_ShowViewControls() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ShowViewControls` |
| 29 | `get_ShowViewControlsRightClick` | getter | get_ShowViewControlsRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ShowViewControlsRightClick` |
| 30 | `get_StepZoomIn` | getter | get_StepZoomIn() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepZoomIn` |
| 31 | `get_StepZoomOut` | getter | get_StepZoomOut() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepZoomOut` |
| 32 | `get_ResetZoom` | getter | get_ResetZoom() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetZoom` |
| 33 | `get_ResetZoomRightClick` | getter | get_ResetZoomRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetZoomRightClick` |
| 34 | `get_StepPanLeft` | getter | get_StepPanLeft() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanLeft` |
| 35 | `get_StepPanRight` | getter | get_StepPanRight() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanRight` |
| 36 | `get_StepPanUp` | getter | get_StepPanUp() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanUp` |
| 37 | `get_StepPanDown` | getter | get_StepPanDown() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanDown` |
| 38 | `get_StepOrbitLeft` | getter | get_StepOrbitLeft() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitLeft` |
| 39 | `get_StepOrbitRight` | getter | get_StepOrbitRight() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitRight` |
| 40 | `get_StepOrbitUp` | getter | get_StepOrbitUp() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitUp` |
| 41 | `get_StepOrbitDown` | getter | get_StepOrbitDown() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitDown` |
| 42 | `get_PanByDelta` | getter | get_PanByDelta() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PanByDelta` |
| 43 | `get_OrbitByDelta` | getter | get_OrbitByDelta() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OrbitByDelta` |
| 44 | `get_TogglePerspective` | getter | get_TogglePerspective() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `TogglePerspective` |
| 45 | `get_SwitchViews` | getter | get_SwitchViews() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SwitchViews` |
| 46 | `get_InteractionMappingsVM` | getter | get_InteractionMappingsVM() : `PaintStudio.ViewModel.InteractionMappingsViewModel` | acessor da propriedade `InteractionMappingsVM` |
| 47 | `get_HideScrollbars` | getter | get_HideScrollbars() : `bool` | acessor da propriedade `HideScrollbars` |
| 48 | `get_IsOutputCentreActive` | getter | get_IsOutputCentreActive() : `bool` | acessor da propriedade `IsOutputCentreActive` |
| 49 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 50 | `AddOutputCentreMappings` | metodo | AddOutputCentreMappings(`Windows.Foundation.Collections.IObservableVector`1<class:340>`) | INFERIDO pelo nome: operação de adição |

#### `PaintStudio.ViewModel.__ICameraViewModelProtectedVirtuals`

interface, núcleo. Token `0x0200006f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.CameraViewModel`

classe, núcleo. Token `0x02000070`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICameraViewModel`, `PaintStudio.ViewModel.__ICameraViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnVisibleAreaChanged` | adder | add_OnVisibleAreaChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnVisibleAreaChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnVisibleAreaChanged` | remover | remove_OnVisibleAreaChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnVisibleAreaChanged`; quem o dispara é DESCONHECIDO |
| 3 | `add_IsInFixedViewModeChanged` | adder | add_IsInFixedViewModeChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsInFixedViewModeChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_IsInFixedViewModeChanged` | remover | remove_IsInFixedViewModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsInFixedViewModeChanged`; quem o dispara é DESCONHECIDO |
| 5 | `get_ModeToggleVisible` | getter | get_ModeToggleVisible() : `bool` | acessor da propriedade `ModeToggleVisible` |
| 6 | `set_ModeToggleVisible` | setter | set_ModeToggleVisible(`bool`) | acessor da propriedade `ModeToggleVisible` |
| 7 | `get_IsInFixedViewMode` | getter | get_IsInFixedViewMode() : `bool` | acessor da propriedade `IsInFixedViewMode` |
| 8 | `set_IsInFixedViewMode` | setter | set_IsInFixedViewMode(`bool`) | acessor da propriedade `IsInFixedViewMode` |
| 9 | `get_IsFixedViewPerspective` | getter | get_IsFixedViewPerspective() : `bool` | acessor da propriedade `IsFixedViewPerspective` |
| 10 | `set_IsFixedViewPerspective` | setter | set_IsFixedViewPerspective(`bool`) | acessor da propriedade `IsFixedViewPerspective` |
| 11 | `get_CanToggleViewMode` | getter | get_CanToggleViewMode() : `bool` | acessor da propriedade `CanToggleViewMode` |
| 12 | `ResetScrollBars` | metodo | ResetScrollBars() | INFERIDO pelo nome: operação de reposição |
| 13 | `get_ZoomFocusPoint` | getter | get_ZoomFocusPoint() : `Windows.Foundation.Point` | acessor da propriedade `ZoomFocusPoint` |
| 14 | `set_ZoomFocusPoint` | setter | set_ZoomFocusPoint(`Windows.Foundation.Point`) | acessor da propriedade `ZoomFocusPoint` |
| 15 | `get_ZoomPercentage` | getter | get_ZoomPercentage() : `PaintStudio.ViewModel.BoundFloatBlock` | acessor da propriedade `ZoomPercentage` |
| 16 | `get_HorizontalScrollPosition` | getter | get_HorizontalScrollPosition() : `r4` | acessor da propriedade `HorizontalScrollPosition` |
| 17 | `set_HorizontalScrollPosition` | setter | set_HorizontalScrollPosition(`r4`) | acessor da propriedade `HorizontalScrollPosition` |
| 18 | `get_HorizontalScrollSize` | getter | get_HorizontalScrollSize() : `r4` | acessor da propriedade `HorizontalScrollSize` |
| 19 | `get_VerticalScrollPosition` | getter | get_VerticalScrollPosition() : `r4` | acessor da propriedade `VerticalScrollPosition` |
| 20 | `set_VerticalScrollPosition` | setter | set_VerticalScrollPosition(`r4`) | acessor da propriedade `VerticalScrollPosition` |
| 21 | `get_VerticalScrollSize` | getter | get_VerticalScrollSize() : `r4` | acessor da propriedade `VerticalScrollSize` |
| 22 | `get_EnablePrimaryClick` | getter | get_EnablePrimaryClick() : `bool` | acessor da propriedade `EnablePrimaryClick` |
| 23 | `set_EnablePrimaryClick` | setter | set_EnablePrimaryClick(`bool`) | acessor da propriedade `EnablePrimaryClick` |
| 24 | `get_ZoomSteps` | getter | get_ZoomSteps() : `Windows.Foundation.Collections.IVector`1<r4>` | acessor da propriedade `ZoomSteps` |
| 25 | `get_Capture` | getter | get_Capture() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Capture` |
| 26 | `get_ShowViewControls` | getter | get_ShowViewControls() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ShowViewControls` |
| 27 | `get_ShowViewControlsRightClick` | getter | get_ShowViewControlsRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ShowViewControlsRightClick` |
| 28 | `get_StepZoomIn` | getter | get_StepZoomIn() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepZoomIn` |
| 29 | `get_StepZoomOut` | getter | get_StepZoomOut() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepZoomOut` |
| 30 | `get_ResetZoom` | getter | get_ResetZoom() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetZoom` |
| 31 | `get_ResetZoomRightClick` | getter | get_ResetZoomRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetZoomRightClick` |
| 32 | `get_StepPanLeft` | getter | get_StepPanLeft() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanLeft` |
| 33 | `get_StepPanRight` | getter | get_StepPanRight() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanRight` |
| 34 | `get_StepPanUp` | getter | get_StepPanUp() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanUp` |
| 35 | `get_StepPanDown` | getter | get_StepPanDown() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepPanDown` |
| 36 | `get_StepOrbitLeft` | getter | get_StepOrbitLeft() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitLeft` |
| 37 | `get_StepOrbitRight` | getter | get_StepOrbitRight() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitRight` |
| 38 | `get_StepOrbitUp` | getter | get_StepOrbitUp() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitUp` |
| 39 | `get_StepOrbitDown` | getter | get_StepOrbitDown() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StepOrbitDown` |
| 40 | `get_PanByDelta` | getter | get_PanByDelta() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PanByDelta` |
| 41 | `get_OrbitByDelta` | getter | get_OrbitByDelta() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OrbitByDelta` |
| 42 | `get_TogglePerspective` | getter | get_TogglePerspective() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `TogglePerspective` |
| 43 | `get_SwitchViews` | getter | get_SwitchViews() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SwitchViews` |
| 44 | `get_InteractionMappingsVM` | getter | get_InteractionMappingsVM() : `PaintStudio.ViewModel.InteractionMappingsViewModel` | acessor da propriedade `InteractionMappingsVM` |
| 45 | `get_IsOutputCentreActive` | getter | get_IsOutputCentreActive() : `bool` | acessor da propriedade `IsOutputCentreActive` |
| 46 | `get_HideScrollbars` | getter | get_HideScrollbars() : `bool` | acessor da propriedade `HideScrollbars` |
| 47 | `TriggerViewUpdate` | metodo | TriggerViewUpdate() | finalidade DESCONHECIDO |
| 48 | `SwitchToFixedViewAsync` | metodo | SwitchToFixedViewAsync() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 49 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 50 | `AddOutputCentreMappings` | metodo | AddOutputCentreMappings(`Windows.Foundation.Collections.IObservableVector`1<class:340>`) | INFERIDO pelo nome: operação de adição |
| 51 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `CanvasOptionBlock` (núcleo)

Bloco de opções do canvas: modo de dimensionamento, relação de aspecto e animação, com os comandos que os alteram.

#### `PaintStudio.ViewModel.__ICanvasOptionBlockPublicNonVirtuals`

interface, núcleo. Token `0x02000083`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `UpdateSize` | metodo | UpdateSize(`Windows.Foundation.Size`, `bool`) | INFERIDO pelo nome: operação de atualização |
| 2 | `AppendUnits` | metodo | AppendUnits(`string`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | finalidade DESCONHECIDO |
| 3 | `get_Width` | getter | get_Width() : `r4` | acessor da propriedade `Width` |
| 4 | `set_Width` | setter | set_Width(`r4`) | acessor da propriedade `Width` |
| 5 | `get_Height` | getter | get_Height() : `r4` | acessor da propriedade `Height` |
| 6 | `set_Height` | setter | set_Height(`r4`) | acessor da propriedade `Height` |
| 7 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 8 | `set_MaintainAspectRatioByDefault` | setter | set_MaintainAspectRatioByDefault(`bool`) | acessor da propriedade `MaintainAspectRatioByDefault` |
| 9 | `get_IsLockAspectRatioVisible` | getter | get_IsLockAspectRatioVisible() : `bool` | acessor da propriedade `IsLockAspectRatioVisible` |
| 10 | `set_IsLockAspectRatioVisible` | setter | set_IsLockAspectRatioVisible(`bool`) | acessor da propriedade `IsLockAspectRatioVisible` |
| 11 | `get_CanChangeLockAspectRatio` | getter | get_CanChangeLockAspectRatio() : `bool` | acessor da propriedade `CanChangeLockAspectRatio` |
| 12 | `set_CanChangeLockAspectRatio` | setter | set_CanChangeLockAspectRatio(`bool`) | acessor da propriedade `CanChangeLockAspectRatio` |
| 13 | `get_IsTransparencyEnabled` | getter | get_IsTransparencyEnabled() : `bool` | acessor da propriedade `IsTransparencyEnabled` |
| 14 | `set_IsTransparencyEnabled` | setter | set_IsTransparencyEnabled(`bool`) | acessor da propriedade `IsTransparencyEnabled` |
| 15 | `get_SelectedSizeMode` | getter | get_SelectedSizeMode() : `i4` | acessor da propriedade `SelectedSizeMode` |
| 16 | `set_SelectedSizeMode` | setter | set_SelectedSizeMode(`i4`) | acessor da propriedade `SelectedSizeMode` |
| 17 | `get_InImageMode` | getter | get_InImageMode() : `bool` | acessor da propriedade `InImageMode` |
| 18 | `set_InImageMode` | setter | set_InImageMode(`bool`) | acessor da propriedade `InImageMode` |
| 19 | `get_IsCanvasVisible` | getter | get_IsCanvasVisible() : `bool` | acessor da propriedade `IsCanvasVisible` |
| 20 | `set_IsCanvasVisible` | setter | set_IsCanvasVisible(`bool`) | acessor da propriedade `IsCanvasVisible` |
| 21 | `get_IsCanvasTransparent` | getter | get_IsCanvasTransparent() : `bool` | acessor da propriedade `IsCanvasTransparent` |
| 22 | `set_IsCanvasTransparent` | setter | set_IsCanvasTransparent(`bool`) | acessor da propriedade `IsCanvasTransparent` |
| 23 | `get_UpdateDimensionsCommand` | getter | get_UpdateDimensionsCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `UpdateDimensionsCommand` |
| 24 | `get_SizeModeItems` | getter | get_SizeModeItems() : `Windows.Foundation.Collections.IVector`1<class:540>` | acessor da propriedade `SizeModeItems` |
| 25 | `get_ValidationRegex` | getter | get_ValidationRegex() : `string` | acessor da propriedade `ValidationRegex` |
| 26 | `get_UnitsText` | getter | get_UnitsText() : `string` | acessor da propriedade `UnitsText` |
| 27 | `get_ValidationPatternText` | getter | get_ValidationPatternText() : `string` | acessor da propriedade `ValidationPatternText` |
| 28 | `get_WidthNarratedTitle` | getter | get_WidthNarratedTitle() : `string` | acessor da propriedade `WidthNarratedTitle` |
| 29 | `get_HeightNarratedTitle` | getter | get_HeightNarratedTitle() : `string` | acessor da propriedade `HeightNarratedTitle` |
| 30 | `add_HeightChanged` | adder | add_HeightChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HeightChanged`; quem o dispara é DESCONHECIDO |
| 31 | `remove_HeightChanged` | remover | remove_HeightChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HeightChanged`; quem o dispara é DESCONHECIDO |
| 32 | `add_WidthChanged` | adder | add_WidthChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `WidthChanged`; quem o dispara é DESCONHECIDO |
| 33 | `remove_WidthChanged` | remover | remove_WidthChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `WidthChanged`; quem o dispara é DESCONHECIDO |
| 34 | `add_MaintainAspectRatioChanged` | adder | add_MaintainAspectRatioChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MaintainAspectRatioChanged`; quem o dispara é DESCONHECIDO |
| 35 | `remove_MaintainAspectRatioChanged` | remover | remove_MaintainAspectRatioChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MaintainAspectRatioChanged`; quem o dispara é DESCONHECIDO |
| 36 | `add_InImageModeChanged` | adder | add_InImageModeChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InImageModeChanged`; quem o dispara é DESCONHECIDO |
| 37 | `remove_InImageModeChanged` | remover | remove_InImageModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InImageModeChanged`; quem o dispara é DESCONHECIDO |
| 38 | `add_IsCanvasVisibleChanged` | adder | add_IsCanvasVisibleChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsCanvasVisibleChanged`; quem o dispara é DESCONHECIDO |
| 39 | `remove_IsCanvasVisibleChanged` | remover | remove_IsCanvasVisibleChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsCanvasVisibleChanged`; quem o dispara é DESCONHECIDO |
| 40 | `add_IsCanvasTransparentChanged` | adder | add_IsCanvasTransparentChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsCanvasTransparentChanged`; quem o dispara é DESCONHECIDO |
| 41 | `remove_IsCanvasTransparentChanged` | remover | remove_IsCanvasTransparentChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsCanvasTransparentChanged`; quem o dispara é DESCONHECIDO |
| 42 | `add_SizeModeChanged` | adder | add_SizeModeChanged(`Windows.Foundation.EventHandler`1<valuetype:552>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SizeModeChanged`; quem o dispara é DESCONHECIDO |
| 43 | `remove_SizeModeChanged` | remover | remove_SizeModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SizeModeChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__ICanvasOptionBlockProtectedNonVirtuals`

interface, núcleo. Token `0x02000084`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ICanvasOptionBlockFactory`

interface, núcleo. Token `0x02000085`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `r4`, `r4`, `PaintStudio.ViewModel.SizeMode`, `bool`, `bool`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.CanvasOptionBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `r4`, `r4`, `PaintStudio.ViewModel.SizeMode`, `bool`, `bool`, `bool`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.CanvasOptionBlock` | finalidade DESCONHECIDO |
| 3 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `r4`, `r4`, `PaintStudio.ViewModel.SizeMode`, `bool`, `bool`, `bool`, `bool`, `bool`, `string`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.CanvasOptionBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.CanvasOptionBlock`

classe, núcleo. Token `0x02000086`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ICanvasOptionBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__ICanvasOptionBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `r4`, `r4`, `PaintStudio.ViewModel.SizeMode`, `bool`, `bool`, `bool`, `bool`, `bool`, `string`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `r4`, `r4`, `PaintStudio.ViewModel.SizeMode`, `bool`, `bool`, `bool`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 3 | `.ctor` | metodo | .ctor(`string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `r4`, `r4`, `PaintStudio.ViewModel.SizeMode`, `bool`, `bool`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 4 | `UpdateSize` | metodo | UpdateSize(`Windows.Foundation.Size`, `bool`) | INFERIDO pelo nome: operação de atualização |
| 5 | `AppendUnits` | metodo | AppendUnits(`string`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | finalidade DESCONHECIDO |
| 6 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 7 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 8 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 9 | `get_Width` | getter | get_Width() : `r4` | acessor da propriedade `Width` |
| 10 | `set_Width` | setter | set_Width(`r4`) | acessor da propriedade `Width` |
| 11 | `get_Height` | getter | get_Height() : `r4` | acessor da propriedade `Height` |
| 12 | `set_Height` | setter | set_Height(`r4`) | acessor da propriedade `Height` |
| 13 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 14 | `set_MaintainAspectRatioByDefault` | setter | set_MaintainAspectRatioByDefault(`bool`) | acessor da propriedade `MaintainAspectRatioByDefault` |
| 15 | `get_IsLockAspectRatioVisible` | getter | get_IsLockAspectRatioVisible() : `bool` | acessor da propriedade `IsLockAspectRatioVisible` |
| 16 | `set_IsLockAspectRatioVisible` | setter | set_IsLockAspectRatioVisible(`bool`) | acessor da propriedade `IsLockAspectRatioVisible` |
| 17 | `get_CanChangeLockAspectRatio` | getter | get_CanChangeLockAspectRatio() : `bool` | acessor da propriedade `CanChangeLockAspectRatio` |
| 18 | `set_CanChangeLockAspectRatio` | setter | set_CanChangeLockAspectRatio(`bool`) | acessor da propriedade `CanChangeLockAspectRatio` |
| 19 | `get_IsTransparencyEnabled` | getter | get_IsTransparencyEnabled() : `bool` | acessor da propriedade `IsTransparencyEnabled` |
| 20 | `set_IsTransparencyEnabled` | setter | set_IsTransparencyEnabled(`bool`) | acessor da propriedade `IsTransparencyEnabled` |
| 21 | `get_SelectedSizeMode` | getter | get_SelectedSizeMode() : `i4` | acessor da propriedade `SelectedSizeMode` |
| 22 | `set_SelectedSizeMode` | setter | set_SelectedSizeMode(`i4`) | acessor da propriedade `SelectedSizeMode` |
| 23 | `get_InImageMode` | getter | get_InImageMode() : `bool` | acessor da propriedade `InImageMode` |
| 24 | `set_InImageMode` | setter | set_InImageMode(`bool`) | acessor da propriedade `InImageMode` |
| 25 | `get_IsCanvasVisible` | getter | get_IsCanvasVisible() : `bool` | acessor da propriedade `IsCanvasVisible` |
| 26 | `set_IsCanvasVisible` | setter | set_IsCanvasVisible(`bool`) | acessor da propriedade `IsCanvasVisible` |
| 27 | `get_IsCanvasTransparent` | getter | get_IsCanvasTransparent() : `bool` | acessor da propriedade `IsCanvasTransparent` |
| 28 | `set_IsCanvasTransparent` | setter | set_IsCanvasTransparent(`bool`) | acessor da propriedade `IsCanvasTransparent` |
| 29 | `get_UpdateDimensionsCommand` | getter | get_UpdateDimensionsCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `UpdateDimensionsCommand` |
| 30 | `get_SizeModeItems` | getter | get_SizeModeItems() : `Windows.Foundation.Collections.IVector`1<class:540>` | acessor da propriedade `SizeModeItems` |
| 31 | `get_ValidationRegex` | getter | get_ValidationRegex() : `string` | acessor da propriedade `ValidationRegex` |
| 32 | `get_UnitsText` | getter | get_UnitsText() : `string` | acessor da propriedade `UnitsText` |
| 33 | `get_ValidationPatternText` | getter | get_ValidationPatternText() : `string` | acessor da propriedade `ValidationPatternText` |
| 34 | `get_WidthNarratedTitle` | getter | get_WidthNarratedTitle() : `string` | acessor da propriedade `WidthNarratedTitle` |
| 35 | `get_HeightNarratedTitle` | getter | get_HeightNarratedTitle() : `string` | acessor da propriedade `HeightNarratedTitle` |
| 36 | `add_HeightChanged` | adder | add_HeightChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HeightChanged`; quem o dispara é DESCONHECIDO |
| 37 | `remove_HeightChanged` | remover | remove_HeightChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HeightChanged`; quem o dispara é DESCONHECIDO |
| 38 | `add_WidthChanged` | adder | add_WidthChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `WidthChanged`; quem o dispara é DESCONHECIDO |
| 39 | `remove_WidthChanged` | remover | remove_WidthChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `WidthChanged`; quem o dispara é DESCONHECIDO |
| 40 | `add_MaintainAspectRatioChanged` | adder | add_MaintainAspectRatioChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MaintainAspectRatioChanged`; quem o dispara é DESCONHECIDO |
| 41 | `remove_MaintainAspectRatioChanged` | remover | remove_MaintainAspectRatioChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MaintainAspectRatioChanged`; quem o dispara é DESCONHECIDO |
| 42 | `add_InImageModeChanged` | adder | add_InImageModeChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InImageModeChanged`; quem o dispara é DESCONHECIDO |
| 43 | `remove_InImageModeChanged` | remover | remove_InImageModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InImageModeChanged`; quem o dispara é DESCONHECIDO |
| 44 | `add_IsCanvasVisibleChanged` | adder | add_IsCanvasVisibleChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsCanvasVisibleChanged`; quem o dispara é DESCONHECIDO |
| 45 | `remove_IsCanvasVisibleChanged` | remover | remove_IsCanvasVisibleChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsCanvasVisibleChanged`; quem o dispara é DESCONHECIDO |
| 46 | `add_IsCanvasTransparentChanged` | adder | add_IsCanvasTransparentChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsCanvasTransparentChanged`; quem o dispara é DESCONHECIDO |
| 47 | `remove_IsCanvasTransparentChanged` | remover | remove_IsCanvasTransparentChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsCanvasTransparentChanged`; quem o dispara é DESCONHECIDO |
| 48 | `add_SizeModeChanged` | adder | add_SizeModeChanged(`Windows.Foundation.EventHandler`1<valuetype:552>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SizeModeChanged`; quem o dispara é DESCONHECIDO |
| 49 | `remove_SizeModeChanged` | remover | remove_SizeModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SizeModeChanged`; quem o dispara é DESCONHECIDO |

### Família `CanvasSizeModeViewModel` (núcleo)

Estado do dimensionamento do canvas e histórico dos tamanhos, com a lista de tamanhos disponíveis.

#### `PaintStudio.ViewModel.ICanvasSizeModeViewModel`

interface, núcleo. Token `0x02000087`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SizeModeName` | getter | get_SizeModeName() : `string` | acessor da propriedade `SizeModeName` |

#### `PaintStudio.ViewModel.__ICanvasSizeModeViewModelFactory`

interface, núcleo. Token `0x02000088`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.CanvasSizeModeViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.CanvasSizeModeViewModel`

classe, núcleo. Token `0x02000089`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IStringable`, `PaintStudio.ViewModel.ICanvasSizeModeViewModel`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `ToString` | metodo | ToString() : `string` | finalidade DESCONHECIDO |
| 3 | `get_SizeModeName` | getter | get_SizeModeName() : `string` | acessor da propriedade `SizeModeName` |

### Família `CanvasToolViewModel` (núcleo)

Base das ferramentas que mexem no canvas. Chama `CoreEngine.IHelpService`.

#### `PaintStudio.ViewModel.ICanvasToolViewModel`

interface, núcleo. Token `0x0200008b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ManipulationComponent` | getter | get_ManipulationComponent() : `PaintStudio.ViewModel.IManipulationViewModel` | acessor da propriedade `ManipulationComponent` |

#### `PaintStudio.ViewModel.__ICanvasToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000091`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ICanvasToolViewModelFactory`

interface, núcleo. Token `0x02000092`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.IManipulationCanvasViewModel`, `PaintStudio.ViewModel.IDialMenuContextManager`) : `PaintStudio.ViewModel.CanvasToolViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.CanvasToolViewModel`

classe, núcleo. Token `0x02000093`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICanvasToolViewModel`, `PaintStudio.ViewModel.__ICanvasToolViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.IManipulationCanvasViewModel`, `PaintStudio.ViewModel.IDialMenuContextManager`) | construtor |
| 2 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 3 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 4 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 5 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 6 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 7 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 8 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 9 | `get_ManipulationComponent` | getter | get_ManipulationComponent() : `PaintStudio.ViewModel.IManipulationViewModel` | acessor da propriedade `ManipulationComponent` |
| 10 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `CanvasViewModel` (núcleo)

Estado do canvas: dimensões, fundo, vista e histórico. Fala com `ICanvasService`, `IAppStateTracker`, `IEdpService` e `IUndoService`.

#### `PaintStudio.ViewModel.ICanvasViewModel`

interface, núcleo. Token `0x020001d9`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetToolsViewModel` | metodo | SetToolsViewModel(`PaintStudio.ViewModel.IToolsViewModel`) | finalidade DESCONHECIDO |
| 2 | `get_IsCanvasVisible` | getter | get_IsCanvasVisible() : `bool` | acessor da propriedade `IsCanvasVisible` |
| 3 | `set_IsCanvasVisible` | setter | set_IsCanvasVisible(`bool`) | acessor da propriedade `IsCanvasVisible` |
| 4 | `get_IsRecording` | getter | get_IsRecording() : `bool` | acessor da propriedade `IsRecording` |
| 5 | `set_IsRecording` | setter | set_IsRecording(`bool`) | acessor da propriedade `IsRecording` |
| 6 | `get_IsCanvasTransparent` | getter | get_IsCanvasTransparent() : `bool` | acessor da propriedade `IsCanvasTransparent` |
| 7 | `set_IsCanvasTransparent` | setter | set_IsCanvasTransparent(`bool`) | acessor da propriedade `IsCanvasTransparent` |
| 8 | `get_UndoHistorySliderPosition` | getter | get_UndoHistorySliderPosition() : `r4` | acessor da propriedade `UndoHistorySliderPosition` |
| 9 | `set_UndoHistorySliderPosition` | setter | set_UndoHistorySliderPosition(`r4`) | acessor da propriedade `UndoHistorySliderPosition` |
| 10 | `get_IsHistorySliderEnabled` | getter | get_IsHistorySliderEnabled() : `bool` | acessor da propriedade `IsHistorySliderEnabled` |
| 11 | `get_UndoHistorySliderMaximumValue` | getter | get_UndoHistorySliderMaximumValue() : `r4` | acessor da propriedade `UndoHistorySliderMaximumValue` |
| 12 | `set_UndoHistorySliderMaximumValue` | setter | set_UndoHistorySliderMaximumValue(`r4`) | acessor da propriedade `UndoHistorySliderMaximumValue` |
| 13 | `get_IsHistoryOpen` | getter | get_IsHistoryOpen() : `bool` | acessor da propriedade `IsHistoryOpen` |
| 14 | `set_IsHistoryOpen` | setter | set_IsHistoryOpen(`bool`) | acessor da propriedade `IsHistoryOpen` |
| 15 | `get_RotateCanvas` | getter | get_RotateCanvas() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RotateCanvas` |
| 16 | `get_Undo` | getter | get_Undo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Undo` |
| 17 | `get_RightClickUndo` | getter | get_RightClickUndo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickUndo` |
| 18 | `get_ViewOptionsUndo` | getter | get_ViewOptionsUndo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ViewOptionsUndo` |
| 19 | `get_Redo` | getter | get_Redo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Redo` |
| 20 | `get_RightClickRedo` | getter | get_RightClickRedo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickRedo` |
| 21 | `get_ViewOptionsRedo` | getter | get_ViewOptionsRedo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ViewOptionsRedo` |
| 22 | `OnHistorySizeChanged` | metodo | OnHistorySizeChanged() | finalidade DESCONHECIDO |
| 23 | `get_HistoryOpen` | getter | get_HistoryOpen() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `HistoryOpen` |
| 24 | `get_HistorySliderDragCompleted` | getter | get_HistorySliderDragCompleted() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `HistorySliderDragCompleted` |
| 25 | `get_VideoExportEnabled` | getter | get_VideoExportEnabled() : `bool` | acessor da propriedade `VideoExportEnabled` |
| 26 | `SetSwapChainPanel` | metodo | SetSwapChainPanel(`Windows.UI.Xaml.Controls.SwapChainPanel`) | finalidade DESCONHECIDO |
| 27 | `ViewReady` | metodo | ViewReady() | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__ICanvasViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200026d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ExportToVideo` | getter | get_ExportToVideo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ExportToVideo` |

#### `PaintStudio.ViewModel.__ICanvasViewModelFactory`

interface, núcleo. Token `0x0200026e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.ICanvasService`, `CoreEngine.IUndoService`, `Configuration.IManager`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.ILoadingViewModel`, `CoreEngine.IEdpService`, `PaintStudio.ViewModel.IDialMenuContextManager`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`, `PaintStudio.ViewModel.VideoExportViewModel`) : `PaintStudio.ViewModel.CanvasViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.CanvasViewModel`

classe, núcleo. Token `0x0200026f`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICanvasViewModel`, `PaintStudio.ViewModel.__ICanvasViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.ICanvasService`, `CoreEngine.IUndoService`, `Configuration.IManager`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.ILoadingViewModel`, `CoreEngine.IEdpService`, `PaintStudio.ViewModel.IDialMenuContextManager`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`, `PaintStudio.ViewModel.VideoExportViewModel`) | construtor |
| 2 | `SetToolsViewModel` | metodo | SetToolsViewModel(`PaintStudio.ViewModel.IToolsViewModel`) | finalidade DESCONHECIDO |
| 3 | `get_IsCanvasVisible` | getter | get_IsCanvasVisible() : `bool` | acessor da propriedade `IsCanvasVisible` |
| 4 | `set_IsCanvasVisible` | setter | set_IsCanvasVisible(`bool`) | acessor da propriedade `IsCanvasVisible` |
| 5 | `get_IsRecording` | getter | get_IsRecording() : `bool` | acessor da propriedade `IsRecording` |
| 6 | `set_IsRecording` | setter | set_IsRecording(`bool`) | acessor da propriedade `IsRecording` |
| 7 | `get_IsCanvasTransparent` | getter | get_IsCanvasTransparent() : `bool` | acessor da propriedade `IsCanvasTransparent` |
| 8 | `set_IsCanvasTransparent` | setter | set_IsCanvasTransparent(`bool`) | acessor da propriedade `IsCanvasTransparent` |
| 9 | `get_RotateCanvas` | getter | get_RotateCanvas() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RotateCanvas` |
| 10 | `get_Undo` | getter | get_Undo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Undo` |
| 11 | `get_RightClickUndo` | getter | get_RightClickUndo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickUndo` |
| 12 | `get_ViewOptionsUndo` | getter | get_ViewOptionsUndo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ViewOptionsUndo` |
| 13 | `get_UndoHistorySliderPosition` | getter | get_UndoHistorySliderPosition() : `r4` | acessor da propriedade `UndoHistorySliderPosition` |
| 14 | `set_UndoHistorySliderPosition` | setter | set_UndoHistorySliderPosition(`r4`) | acessor da propriedade `UndoHistorySliderPosition` |
| 15 | `get_IsHistorySliderEnabled` | getter | get_IsHistorySliderEnabled() : `bool` | acessor da propriedade `IsHistorySliderEnabled` |
| 16 | `get_IsHistoryOpen` | getter | get_IsHistoryOpen() : `bool` | acessor da propriedade `IsHistoryOpen` |
| 17 | `set_IsHistoryOpen` | setter | set_IsHistoryOpen(`bool`) | acessor da propriedade `IsHistoryOpen` |
| 18 | `get_HistoryOpen` | getter | get_HistoryOpen() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `HistoryOpen` |
| 19 | `get_HistorySliderDragCompleted` | getter | get_HistorySliderDragCompleted() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `HistorySliderDragCompleted` |
| 20 | `get_VideoExportEnabled` | getter | get_VideoExportEnabled() : `bool` | acessor da propriedade `VideoExportEnabled` |
| 21 | `get_UndoHistorySliderMaximumValue` | getter | get_UndoHistorySliderMaximumValue() : `r4` | acessor da propriedade `UndoHistorySliderMaximumValue` |
| 22 | `set_UndoHistorySliderMaximumValue` | setter | set_UndoHistorySliderMaximumValue(`r4`) | acessor da propriedade `UndoHistorySliderMaximumValue` |
| 23 | `OnHistorySizeChanged` | metodo | OnHistorySizeChanged() | finalidade DESCONHECIDO |
| 24 | `get_Redo` | getter | get_Redo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Redo` |
| 25 | `get_RightClickRedo` | getter | get_RightClickRedo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickRedo` |
| 26 | `get_ViewOptionsRedo` | getter | get_ViewOptionsRedo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ViewOptionsRedo` |
| 27 | `get_ExportToVideo` | getter | get_ExportToVideo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ExportToVideo` |
| 28 | `SetSwapChainPanel` | metodo | SetSwapChainPanel(`Windows.UI.Xaml.Controls.SwapChainPanel`) | finalidade DESCONHECIDO |
| 29 | `ViewReady` | metodo | ViewReady() | finalidade DESCONHECIDO |
| 30 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `CastViewModel` (núcleo)

Disponibilidade da vista no mundo, com verificação assíncrona.

#### `PaintStudio.ViewModel.ICastViewModel`

interface, núcleo. Token `0x0200009c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ViewInWorld` | getter | get_ViewInWorld() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `ViewInWorld` |
| 2 | `get_IsViewInWorldAvailable` | getter | get_IsViewInWorldAvailable() : `bool` | acessor da propriedade `IsViewInWorldAvailable` |
| 3 | `get_IsViewInWorldEnabled` | getter | get_IsViewInWorldEnabled() : `bool` | acessor da propriedade `IsViewInWorldEnabled` |
| 4 | `PostLaunchInitialise` | metodo | PostLaunchInitialise() | INFERIDO pelo nome: operação de poste |
| 5 | `UpdateViewInWorldAvailability` | metodo | UpdateViewInWorldAvailability() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |

#### `PaintStudio.ViewModel.__ICastViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200009d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.CastViewModel`

classe, núcleo. Token `0x0200009e`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICastViewModel`, `PaintStudio.ViewModel.__ICastViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ViewInWorld` | getter | get_ViewInWorld() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `ViewInWorld` |
| 2 | `get_IsViewInWorldAvailable` | getter | get_IsViewInWorldAvailable() : `bool` | acessor da propriedade `IsViewInWorldAvailable` |
| 3 | `PostLaunchInitialise` | metodo | PostLaunchInitialise() | INFERIDO pelo nome: operação de poste |
| 4 | `get_IsViewInWorldEnabled` | getter | get_IsViewInWorldEnabled() : `bool` | acessor da propriedade `IsViewInWorldEnabled` |
| 5 | `UpdateViewInWorldAvailability` | metodo | UpdateViewInWorldAvailability() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 6 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ClipboardViewModel` (núcleo)

Área de transferência do documento. Fala com `IClipboardService`, `ISelectionService` e `IAppStateTracker`, e pede confirmação assíncrona ao sair com conteúdo.

#### `PaintStudio.ViewModel.IClipboardViewModel`

interface, núcleo. Token `0x02000045`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_On3DClipboardContentExportStateChanged` | adder | add_On3DClipboardContentExportStateChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `On3DClipboardContentExportStateChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_On3DClipboardContentExportStateChanged` | remover | remove_On3DClipboardContentExportStateChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `On3DClipboardContentExportStateChanged`; quem o dispara é DESCONHECIDO |
| 3 | `add_OnPasting` | adder | add_OnPasting(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnPasting`; quem o dispara é DESCONHECIDO |
| 4 | `remove_OnPasting` | remover | remove_OnPasting(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnPasting`; quem o dispara é DESCONHECIDO |
| 5 | `get_Cut` | getter | get_Cut() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cut` |
| 6 | `get_CutRightClick` | getter | get_CutRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CutRightClick` |
| 7 | `get_Copy` | getter | get_Copy() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Copy` |
| 8 | `get_CopyRightClick` | getter | get_CopyRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CopyRightClick` |
| 9 | `get_Paste` | getter | get_Paste() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Paste` |
| 10 | `get_PasteSideBar` | getter | get_PasteSideBar() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteSideBar` |
| 11 | `get_PasteStartScreen` | getter | get_PasteStartScreen() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteStartScreen` |
| 12 | `get_PasteTextBox` | getter | get_PasteTextBox() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteTextBox` |
| 13 | `get_PasteRightClick` | getter | get_PasteRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteRightClick` |
| 14 | `get_PasteViewOptions` | getter | get_PasteViewOptions() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteViewOptions` |
| 15 | `get_Import` | getter | get_Import() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Import` |
| 16 | `get_InAppContentNeedsExport` | getter | get_InAppContentNeedsExport() : `bool` | acessor da propriedade `InAppContentNeedsExport` |
| 17 | `SetToolsVM` | metodo | SetToolsVM(`PaintStudio.ViewModel.IToolsViewModel`) | finalidade DESCONHECIDO |
| 18 | `ReevaluateCommands` | metodo | ReevaluateCommands() | finalidade DESCONHECIDO |
| 19 | `ReevaluatePasteCommands` | metodo | ReevaluatePasteCommands() | finalidade DESCONHECIDO |
| 20 | `ReevaluateCopyCommands` | metodo | ReevaluateCopyCommands() | finalidade DESCONHECIDO |
| 21 | `Flush` | metodo | Flush() | finalidade DESCONHECIDO |
| 22 | `SetClipboardContentToStowedPackage` | metodo | SetClipboardContentToStowedPackage() | finalidade DESCONHECIDO |
| 23 | `RecheckClipboardChangedStatus` | metodo | RecheckClipboardChangedStatus() | finalidade DESCONHECIDO |
| 24 | `ShowLostClipboardOnExitPrompt` | metodo | ShowLostClipboardOnExitPrompt() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |

#### `PaintStudio.ViewModel.__IClipboardViewModelProtectedVirtuals`

interface, núcleo. Token `0x02000262`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IClipboardViewModelFactory`

interface, núcleo. Token `0x02000263`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IClipboardService`, `CoreEngine.ISelectionService`, `PaintStudio.ViewModel.FocusAlerter`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.ILoadingViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`) : `PaintStudio.ViewModel.ClipboardViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ClipboardViewModel`

classe, núcleo. Token `0x02000264`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IClipboardViewModel`, `PaintStudio.ViewModel.__IClipboardViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IClipboardService`, `CoreEngine.ISelectionService`, `PaintStudio.ViewModel.FocusAlerter`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.ILoadingViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`) | construtor |
| 2 | `add_On3DClipboardContentExportStateChanged` | adder | add_On3DClipboardContentExportStateChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `On3DClipboardContentExportStateChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_On3DClipboardContentExportStateChanged` | remover | remove_On3DClipboardContentExportStateChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `On3DClipboardContentExportStateChanged`; quem o dispara é DESCONHECIDO |
| 4 | `add_OnPasting` | adder | add_OnPasting(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnPasting`; quem o dispara é DESCONHECIDO |
| 5 | `remove_OnPasting` | remover | remove_OnPasting(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnPasting`; quem o dispara é DESCONHECIDO |
| 6 | `get_Cut` | getter | get_Cut() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cut` |
| 7 | `get_CutRightClick` | getter | get_CutRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CutRightClick` |
| 8 | `get_Copy` | getter | get_Copy() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Copy` |
| 9 | `get_CopyRightClick` | getter | get_CopyRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CopyRightClick` |
| 10 | `get_Paste` | getter | get_Paste() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Paste` |
| 11 | `get_PasteSideBar` | getter | get_PasteSideBar() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteSideBar` |
| 12 | `get_PasteViewOptions` | getter | get_PasteViewOptions() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteViewOptions` |
| 13 | `get_PasteStartScreen` | getter | get_PasteStartScreen() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteStartScreen` |
| 14 | `get_PasteTextBox` | getter | get_PasteTextBox() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteTextBox` |
| 15 | `get_PasteRightClick` | getter | get_PasteRightClick() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PasteRightClick` |
| 16 | `get_Import` | getter | get_Import() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Import` |
| 17 | `get_InAppContentNeedsExport` | getter | get_InAppContentNeedsExport() : `bool` | acessor da propriedade `InAppContentNeedsExport` |
| 18 | `SetToolsVM` | metodo | SetToolsVM(`PaintStudio.ViewModel.IToolsViewModel`) | finalidade DESCONHECIDO |
| 19 | `ReevaluateCommands` | metodo | ReevaluateCommands() | finalidade DESCONHECIDO |
| 20 | `ReevaluatePasteCommands` | metodo | ReevaluatePasteCommands() | finalidade DESCONHECIDO |
| 21 | `ReevaluateCopyCommands` | metodo | ReevaluateCopyCommands() | finalidade DESCONHECIDO |
| 22 | `Flush` | metodo | Flush() | finalidade DESCONHECIDO |
| 23 | `SetClipboardContentToStowedPackage` | metodo | SetClipboardContentToStowedPackage() | finalidade DESCONHECIDO |
| 24 | `RecheckClipboardChangedStatus` | metodo | RecheckClipboardChangedStatus() | finalidade DESCONHECIDO |
| 25 | `ShowLostClipboardOnExitPrompt` | metodo | ShowLostClipboardOnExitPrompt() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 26 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ColorPaletteViewModel` (núcleo)

Paleta de cores do documento e cor selecionada.

#### `PaintStudio.ViewModel.IColorPaletteViewModel`

interface, núcleo. Token `0x0200013f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PermanentColors` | getter | get_PermanentColors() : `Windows.Foundation.Collections.IObservableVector`1<class:740>` | acessor da propriedade `PermanentColors` |
| 2 | `get_CustomColors` | getter | get_CustomColors() : `Windows.Foundation.Collections.IObservableVector`1<class:740>` | acessor da propriedade `CustomColors` |
| 3 | `get_AllColors` | getter | get_AllColors() : `Windows.Foundation.Collections.IObservableVector`1<class:740>` | acessor da propriedade `AllColors` |
| 4 | `AddCustomColor` | metodo | AddCustomColor(`PaintStudio.ViewModel.ColorViewModel`) | INFERIDO pelo nome: operação de adição |
| 5 | `RestoreSessionCustomColors` | metodo | RestoreSessionCustomColors() | finalidade DESCONHECIDO |
| 6 | `UpdateCustomColorAtIndex` | metodo | UpdateCustomColorAtIndex(`u4`, `PaintStudio.ViewModel.ColorViewModel`) | INFERIDO pelo nome: operação de atualização |
| 7 | `GetIndexOfColorInAllColorsList` | metodo | GetIndexOfColorInAllColorsList(`PaintStudio.ViewModel.ColorViewModel`) : `i4` | finalidade DESCONHECIDO |
| 8 | `GetColorViewModelFromColor` | metodo | GetColorViewModelFromColor(`Windows.UI.Color`) : `PaintStudio.ViewModel.ColorViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IColorPaletteViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000270`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ColorPaletteViewModel`

classe, núcleo. Token `0x02000271`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IColorPaletteViewModel`, `PaintStudio.ViewModel.__IColorPaletteViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `get_PermanentColors` | getter | get_PermanentColors() : `Windows.Foundation.Collections.IObservableVector`1<class:740>` | acessor da propriedade `PermanentColors` |
| 3 | `get_CustomColors` | getter | get_CustomColors() : `Windows.Foundation.Collections.IObservableVector`1<class:740>` | acessor da propriedade `CustomColors` |
| 4 | `get_AllColors` | getter | get_AllColors() : `Windows.Foundation.Collections.IObservableVector`1<class:740>` | acessor da propriedade `AllColors` |
| 5 | `AddCustomColor` | metodo | AddCustomColor(`PaintStudio.ViewModel.ColorViewModel`) | INFERIDO pelo nome: operação de adição |
| 6 | `RestoreSessionCustomColors` | metodo | RestoreSessionCustomColors() | finalidade DESCONHECIDO |
| 7 | `UpdateCustomColorAtIndex` | metodo | UpdateCustomColorAtIndex(`u4`, `PaintStudio.ViewModel.ColorViewModel`) | INFERIDO pelo nome: operação de atualização |
| 8 | `GetIndexOfColorInAllColorsList` | metodo | GetIndexOfColorInAllColorsList(`PaintStudio.ViewModel.ColorViewModel`) : `i4` | finalidade DESCONHECIDO |
| 9 | `GetColorViewModelFromColor` | metodo | GetColorViewModelFromColor(`Windows.UI.Color`) : `PaintStudio.ViewModel.ColorViewModel` | finalidade DESCONHECIDO |
| 10 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ColorPipetteViewModel` (núcleo)

Conta-gotas. Fala com `CoreEngine.Camera.ICameraService`, `IColorPipetteTool` e `IHelpService`.

#### `PaintStudio.ViewModel.IColorPipetteViewModel`

interface, núcleo. Token `0x020000c0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PipetteCenter` | getter | get_PipetteCenter() : `Windows.Foundation.Point` | acessor da propriedade `PipetteCenter` |
| 2 | `set_PipetteCenter` | setter | set_PipetteCenter(`Windows.Foundation.Point`) | acessor da propriedade `PipetteCenter` |
| 3 | `get_ColorSample` | getter | get_ColorSample() : `Windows.UI.Color` | acessor da propriedade `ColorSample` |
| 4 | `get_MaterialPreview` | getter | get_MaterialPreview() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `MaterialPreview` |
| 5 | `set_MaterialPreview` | setter | set_MaterialPreview(`Windows.UI.Xaml.Media.ImageSource`) | acessor da propriedade `MaterialPreview` |
| 6 | `get_PickColorCommand` | getter | get_PickColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickColorCommand` |
| 7 | `get_TargetColorPalette` | getter | get_TargetColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `TargetColorPalette` |
| 8 | `set_TargetColorPalette` | setter | set_TargetColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `TargetColorPalette` |
| 9 | `add_PipetteSampledColor` | adder | add_PipetteSampledColor(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PipetteSampledColor`; quem o dispara é DESCONHECIDO |
| 10 | `remove_PipetteSampledColor` | remover | remove_PipetteSampledColor(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PipetteSampledColor`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IColorPipetteViewModelProtectedVirtuals`

interface, núcleo. Token `0x020000c1`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IColorPipetteViewModelFactory`

interface, núcleo. Token `0x020000c2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.IColorPipetteTool`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.Camera.ICameraService`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.FocusAlerter`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.ColorPipetteViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ColorPipetteViewModel`

classe, núcleo. Token `0x020000c3`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IColorPipetteViewModel`, `PaintStudio.ViewModel.__IColorPipetteViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.IColorPipetteTool`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.Camera.ICameraService`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.FocusAlerter`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_PipetteCenter` | getter | get_PipetteCenter() : `Windows.Foundation.Point` | acessor da propriedade `PipetteCenter` |
| 3 | `set_PipetteCenter` | setter | set_PipetteCenter(`Windows.Foundation.Point`) | acessor da propriedade `PipetteCenter` |
| 4 | `get_ColorSample` | getter | get_ColorSample() : `Windows.UI.Color` | acessor da propriedade `ColorSample` |
| 5 | `get_MaterialPreview` | getter | get_MaterialPreview() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `MaterialPreview` |
| 6 | `set_MaterialPreview` | setter | set_MaterialPreview(`Windows.UI.Xaml.Media.ImageSource`) | acessor da propriedade `MaterialPreview` |
| 7 | `get_PickColorCommand` | getter | get_PickColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickColorCommand` |
| 8 | `get_TargetColorPalette` | getter | get_TargetColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `TargetColorPalette` |
| 9 | `set_TargetColorPalette` | setter | set_TargetColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `TargetColorPalette` |
| 10 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 11 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 12 | `add_PipetteSampledColor` | adder | add_PipetteSampledColor(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PipetteSampledColor`; quem o dispara é DESCONHECIDO |
| 13 | `remove_PipetteSampledColor` | remover | remove_PipetteSampledColor(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PipetteSampledColor`; quem o dispara é DESCONHECIDO |
| 14 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ColorViewModel` (núcleo)

Cor do documento: canais, alfa e conversionões. É usada pelos stickers, pelas formas e pelas ferramentas de pintura.

#### `PaintStudio.ViewModel.__IColorViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000b6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Color` | getter | get_Color() : `Windows.UI.Color` | acessor da propriedade `Color` |
| 2 | `set_Color` | setter | set_Color(`Windows.UI.Color`) | acessor da propriedade `Color` |
| 3 | `get_Diffuse` | getter | get_Diffuse() : `Windows.UI.Color` | acessor da propriedade `Diffuse` |
| 4 | `get_Specular` | getter | get_Specular() : `Windows.UI.Color` | acessor da propriedade `Specular` |
| 5 | `SetDiffuseAndSpecular` | metodo | SetDiffuseAndSpecular(`Windows.UI.Color`, `Windows.UI.Color`) | finalidade DESCONHECIDO |
| 6 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 7 | `set_Name` | setter | set_Name(`string`) | acessor da propriedade `Name` |
| 8 | `get_HexCode` | getter | get_HexCode() : `string` | acessor da propriedade `HexCode` |
| 9 | `get_IsSelected` | getter | get_IsSelected() : `bool` | acessor da propriedade `IsSelected` |
| 10 | `set_IsSelected` | setter | set_IsSelected(`bool`) | acessor da propriedade `IsSelected` |
| 11 | `get_Id` | getter | get_Id() : `i4` | acessor da propriedade `Id` |
| 12 | `HasDiffuseSpecular` | metodo | HasDiffuseSpecular() : `bool` | finalidade DESCONHECIDO |
| 13 | `ClearDiffuseSpecular` | metodo | ClearDiffuseSpecular() | INFERIDO pelo nome: operação de limpeza |

#### `PaintStudio.ViewModel.__IColorViewModelFactory`

interface, núcleo. Token `0x020000b7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`Windows.UI.Color`) : `PaintStudio.ViewModel.ColorViewModel` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Helpers.HSVColor`) : `PaintStudio.ViewModel.ColorViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IColorViewModelStatics`

interface, núcleo. Token `0x020000b8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateFromRGB` | metodo | CreateFromRGB(`u1`, `u1`, `u1`) : `PaintStudio.ViewModel.ColorViewModel` | INFERIDO pelo nome: operação de criação |
| 2 | `CreateFromRGB` | metodo | CreateFromRGB(`string`, `CommonUtils.Localisation.ILocalisationManager`, `u1`, `u1`, `u1`) : `PaintStudio.ViewModel.ColorViewModel` | INFERIDO pelo nome: operação de criação |

#### `PaintStudio.ViewModel.ColorViewModel`

classe, núcleo. Token `0x020000b9`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IColorViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Helpers.HSVColor`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`Windows.UI.Color`) | construtor |
| 3 | `.ctor` | metodo | .ctor() | construtor |
| 4 | `CreateFromRGB` | metodo | CreateFromRGB(`string`, `CommonUtils.Localisation.ILocalisationManager`, `u1`, `u1`, `u1`) : `PaintStudio.ViewModel.ColorViewModel` | método estático |
| 5 | `CreateFromRGB` | metodo | CreateFromRGB(`u1`, `u1`, `u1`) : `PaintStudio.ViewModel.ColorViewModel` | método estático |
| 6 | `get_Color` | getter | get_Color() : `Windows.UI.Color` | acessor da propriedade `Color` |
| 7 | `set_Color` | setter | set_Color(`Windows.UI.Color`) | acessor da propriedade `Color` |
| 8 | `get_Diffuse` | getter | get_Diffuse() : `Windows.UI.Color` | acessor da propriedade `Diffuse` |
| 9 | `get_Specular` | getter | get_Specular() : `Windows.UI.Color` | acessor da propriedade `Specular` |
| 10 | `SetDiffuseAndSpecular` | metodo | SetDiffuseAndSpecular(`Windows.UI.Color`, `Windows.UI.Color`) | finalidade DESCONHECIDO |
| 11 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 12 | `set_Name` | setter | set_Name(`string`) | acessor da propriedade `Name` |
| 13 | `get_HexCode` | getter | get_HexCode() : `string` | acessor da propriedade `HexCode` |
| 14 | `get_IsSelected` | getter | get_IsSelected() : `bool` | acessor da propriedade `IsSelected` |
| 15 | `set_IsSelected` | setter | set_IsSelected(`bool`) | acessor da propriedade `IsSelected` |
| 16 | `get_Id` | getter | get_Id() : `i4` | acessor da propriedade `Id` |
| 17 | `HasDiffuseSpecular` | metodo | HasDiffuseSpecular() : `bool` | finalidade DESCONHECIDO |
| 18 | `ClearDiffuseSpecular` | metodo | ClearDiffuseSpecular() | INFERIDO pelo nome: operação de limpeza |

### Família `CreateBoxSelectionTool` (núcleo)

Capacidade de ferramenta que cria uma seleção rectangular.

#### `PaintStudio.ViewModel.ICreateBoxSelectionTool`

interface, núcleo. Token `0x02000107`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 2 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 3 | `get_SupportsTapToSelect` | getter | get_SupportsTapToSelect() : `bool` | acessor da propriedade `SupportsTapToSelect` |
| 4 | `get_WasTapped` | getter | get_WasTapped() : `bool` | acessor da propriedade `WasTapped` |
| 5 | `set_WasTapped` | setter | set_WasTapped(`bool`) | acessor da propriedade `WasTapped` |
| 6 | `get_ShouldReset` | getter | get_ShouldReset() : `bool` | acessor da propriedade `ShouldReset` |
| 7 | `set_ShouldReset` | setter | set_ShouldReset(`bool`) | acessor da propriedade `ShouldReset` |
| 8 | `get_CurrentlySelecting` | getter | get_CurrentlySelecting() : `bool` | acessor da propriedade `CurrentlySelecting` |
| 9 | `set_CurrentlySelecting` | setter | set_CurrentlySelecting(`bool`) | acessor da propriedade `CurrentlySelecting` |
| 10 | `get_HasInitialSelection` | getter | get_HasInitialSelection() : `bool` | acessor da propriedade `HasInitialSelection` |
| 11 | `set_HasInitialSelection` | setter | set_HasInitialSelection(`bool`) | acessor da propriedade `HasInitialSelection` |
| 12 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 13 | `get_PointerPosition` | getter | get_PointerPosition() : `Windows.Foundation.Point` | acessor da propriedade `PointerPosition` |
| 14 | `set_PointerPosition` | setter | set_PointerPosition(`Windows.Foundation.Point`) | acessor da propriedade `PointerPosition` |

### Família `CropInvokerViewModel` (núcleo)

Aplica o recorte ao documento. Fala com `CoreEngine.IManipulation2dTool` e com a seleção.

#### `PaintStudio.ViewModel.__ICropInvokerViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000fc`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `OnToolIsSelectedChanged` | metodo | OnToolIsSelectedChanged(`object`, `bool`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__ICropInvokerViewModelProtectedVirtuals`

interface, núcleo. Token `0x020000fd`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ICropInvokerViewModelFactory`

interface, núcleo. Token `0x020000fe`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IManipulation2dTool`, `PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ICameraViewModel`, `CoreEngine.ISelectionService`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.IViewModelToolNavigator`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.CropInvokerViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.CropInvokerViewModel`

classe, núcleo. Token `0x020000ff`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.ISelectableInvokerViewModel`, `PaintStudio.ViewModel.__ICropInvokerViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__ICropInvokerViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IManipulation2dTool`, `PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ICameraViewModel`, `CoreEngine.ISelectionService`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.IViewModelToolNavigator`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_Invoke` | getter | get_Invoke() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Invoke` |
| 3 | `get_IsActive` | getter | get_IsActive() : `bool` | acessor da propriedade `IsActive` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 6 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 7 | `add_IsActiveChanged` | adder | add_IsActiveChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 8 | `remove_IsActiveChanged` | remover | remove_IsActiveChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 9 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 10 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 11 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 12 | `OnToolIsSelectedChanged` | metodo | OnToolIsSelectedChanged(`object`, `bool`) | finalidade DESCONHECIDO |
| 13 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `CropToolViewModel` (núcleo)

Ferramenta de recorte: só monta o comando e deixa o corte ao invocador.

#### `PaintStudio.ViewModel.__ICropToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000103`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ConfirmCropCommand` | getter | get_ConfirmCropCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ConfirmCropCommand` |
| 2 | `CropSelection` | metodo | CropSelection() | INFERIDO pelo nome: operação de recorte |
| 3 | `SelectCropTool` | metodo | SelectCropTool() | INFERIDO pelo nome: operação de seleção |
| 4 | `get_IsManipulatingCropArea` | getter | get_IsManipulatingCropArea() : `bool` | acessor da propriedade `IsManipulatingCropArea` |
| 5 | `set_IsManipulatingCropArea` | setter | set_IsManipulatingCropArea(`bool`) | acessor da propriedade `IsManipulatingCropArea` |
| 6 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 7 | `get_IsNewCropUI` | getter | get_IsNewCropUI() : `bool` | acessor da propriedade `IsNewCropUI` |
| 8 | `add_CropToolIsSelectedChanged` | adder | add_CropToolIsSelectedChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CropToolIsSelectedChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_CropToolIsSelectedChanged` | remover | remove_CropToolIsSelectedChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CropToolIsSelectedChanged`; quem o dispara é DESCONHECIDO |
| 10 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 11 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 12 | `get_CanvasArea` | getter | get_CanvasArea() : `Windows.Foundation.Rect` | acessor da propriedade `CanvasArea` |
| 13 | `get_WidthString` | getter | get_WidthString() : `string` | acessor da propriedade `WidthString` |
| 14 | `get_HeightString` | getter | get_HeightString() : `string` | acessor da propriedade `HeightString` |

#### `PaintStudio.ViewModel.__ICropToolViewModelProtectedNonVirtuals`

interface, núcleo. Token `0x02000104`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ICropToolViewModelProtectedVirtuals`

interface, núcleo. Token `0x02000105`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.CropToolViewModel`

classe, núcleo. Token `0x02000106`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IRedoOverrider`, `PaintStudio.ViewModel.IUndoRedoOverrider`, `PaintStudio.ViewModel.__ICropToolViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__ICropToolViewModelProtectedNonVirtuals`, `PaintStudio.ViewModel.__ICropToolViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 2 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 3 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 4 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 5 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 6 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 7 | `get_ConfirmCropCommand` | getter | get_ConfirmCropCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ConfirmCropCommand` |
| 8 | `CropSelection` | metodo | CropSelection() | INFERIDO pelo nome: operação de recorte |
| 9 | `SelectCropTool` | metodo | SelectCropTool() | INFERIDO pelo nome: operação de seleção |
| 10 | `get_IsManipulatingCropArea` | getter | get_IsManipulatingCropArea() : `bool` | acessor da propriedade `IsManipulatingCropArea` |
| 11 | `set_IsManipulatingCropArea` | setter | set_IsManipulatingCropArea(`bool`) | acessor da propriedade `IsManipulatingCropArea` |
| 12 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 13 | `get_IsNewCropUI` | getter | get_IsNewCropUI() : `bool` | acessor da propriedade `IsNewCropUI` |
| 14 | `add_CropToolIsSelectedChanged` | adder | add_CropToolIsSelectedChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CropToolIsSelectedChanged`; quem o dispara é DESCONHECIDO |
| 15 | `remove_CropToolIsSelectedChanged` | remover | remove_CropToolIsSelectedChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CropToolIsSelectedChanged`; quem o dispara é DESCONHECIDO |
| 16 | `get_IsInCustomUndoRedoMode` | getter | get_IsInCustomUndoRedoMode() : `bool` | acessor da propriedade `IsInCustomUndoRedoMode` |
| 17 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 18 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 19 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 20 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |
| 21 | `add_HasIsInCustomUndoRedoModeChanged` | adder | add_HasIsInCustomUndoRedoModeChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 22 | `remove_HasIsInCustomUndoRedoModeChanged` | remover | remove_HasIsInCustomUndoRedoModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 23 | `add_HasCustomRedoChanged` | adder | add_HasCustomRedoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 24 | `remove_HasCustomRedoChanged` | remover | remove_HasCustomRedoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 25 | `CustomRedo` | metodo | CustomRedo() : `bool` | finalidade DESCONHECIDO |
| 26 | `get_HasCustomRedoStep` | getter | get_HasCustomRedoStep() : `bool` | acessor da propriedade `HasCustomRedoStep` |
| 27 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 28 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 29 | `get_CanvasArea` | getter | get_CanvasArea() : `Windows.Foundation.Rect` | acessor da propriedade `CanvasArea` |
| 30 | `get_WidthString` | getter | get_WidthString() : `string` | acessor da propriedade `WidthString` |
| 31 | `get_HeightString` | getter | get_HeightString() : `string` | acessor da propriedade `HeightString` |
| 32 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `CustomStickerToolViewModel` (núcleo)

Ferramenta de sticker personalizado. Recebe `CoreEngine.StickerFactoryOutput`.

#### `PaintStudio.ViewModel.__ICustomStickerToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000112`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.CustomStickerToolViewModel`

classe, núcleo. Token `0x02000113`. Estende `PaintStudio.ViewModel.StickerToolViewModel`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__ICustomStickerToolViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `Interact` | metodo | Interact(`Windows.Foundation.Point`) | finalidade DESCONHECIDO |
| 2 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 3 | `SmartSelectCancelled` | metodo | SmartSelectCancelled(`CoreEngine.StickerFactoryOutput`) | finalidade DESCONHECIDO |
| 4 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `DialMenuContextManager` (núcleo)

Estado do menu do dial: contexto ativo e itens. Fala com `CoreEngine.IAppStateTracker`.

#### `PaintStudio.ViewModel.IDialMenuContextManager`

interface, núcleo. Token `0x0200013a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Bounds` | getter | get_Bounds() : `Windows.Foundation.Rect` | acessor da propriedade `Bounds` |
| 2 | `set_Bounds` | setter | set_Bounds(`Windows.Foundation.Rect`) | acessor da propriedade `Bounds` |
| 3 | `get_RotationResolution` | getter | get_RotationResolution() : `r8` | acessor da propriedade `RotationResolution` |
| 4 | `get_RotationDelta` | getter | get_RotationDelta() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RotationDelta` |
| 5 | `get_TotalContextRotation` | getter | get_TotalContextRotation() : `r8` | acessor da propriedade `TotalContextRotation` |
| 6 | `set_TotalContextRotation` | setter | set_TotalContextRotation(`r8`) | acessor da propriedade `TotalContextRotation` |
| 7 | `get_DialClicked` | getter | get_DialClicked() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DialClicked` |
| 8 | `get_SelectedMenuItem` | getter | get_SelectedMenuItem() : `PaintStudio.ViewModel.DialMenuContextData` | acessor da propriedade `SelectedMenuItem` |
| 9 | `set_SelectedMenuItem` | setter | set_SelectedMenuItem(`PaintStudio.ViewModel.DialMenuContextData`) | acessor da propriedade `SelectedMenuItem` |
| 10 | `get_Helper` | getter | get_Helper() : `PaintStudio.ViewModel.IDialMenuContextHelper` | acessor da propriedade `Helper` |
| 11 | `get_ActiveItems` | getter | get_ActiveItems() : `Windows.Foundation.Collections.IObservableVector`1<class:1252>` | acessor da propriedade `ActiveItems` |
| 12 | `set_ActiveItems` | setter | set_ActiveItems(`Windows.Foundation.Collections.IObservableVector`1<class:1252>`) | acessor da propriedade `ActiveItems` |
| 13 | `AddContext` | metodo | AddContext(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialRotationChanged`, `CommonUtils.SimpleEventHandlerBool`, `CommonUtils.SimpleEventHandler`, `r8`) | INFERIDO pelo nome: operação de adição |
| 14 | `AddContext` | metodo | AddContext(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialRotationChanged`, `CommonUtils.SimpleEventHandlerBool`, `r8`) | INFERIDO pelo nome: operação de adição |
| 15 | `AddContext` | metodo | AddContext(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialRotationChanged`, `CommonUtils.SimpleEventHandlerBool`) | INFERIDO pelo nome: operação de adição |
| 16 | `RemoveContext` | metodo | RemoveContext(`PaintStudio.ViewModel.DialMenuContextData`) | INFERIDO pelo nome: operação de remoção |
| 17 | `UpdateContextType` | metodo | UpdateContextType(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialMenuContextData`) | INFERIDO pelo nome: operação de atualização |
| 18 | `ClearContexts` | metodo | ClearContexts() | INFERIDO pelo nome: operação de limpeza |
| 19 | `RefreshContexts` | metodo | RefreshContexts() | INFERIDO pelo nome: operação de atualização |
| 20 | `get_DialInputEnabled` | getter | get_DialInputEnabled() : `bool` | acessor da propriedade `DialInputEnabled` |
| 21 | `set_DialInputEnabled` | setter | set_DialInputEnabled(`bool`) | acessor da propriedade `DialInputEnabled` |

#### `PaintStudio.ViewModel.__IDialMenuContextManagerPublicNonVirtuals`

interface, núcleo. Token `0x02000143`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_DialRotation` | getter | get_DialRotation() : `r8` | acessor da propriedade `DialRotation` |

#### `PaintStudio.ViewModel.__IDialMenuContextManagerFactory`

interface, núcleo. Token `0x02000144`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.DialMenuContextManager` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.DialMenuContextManager`

classe, núcleo. Token `0x02000145`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IDialMenuContextManager`, `PaintStudio.ViewModel.__IDialMenuContextManagerPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `get_Bounds` | getter | get_Bounds() : `Windows.Foundation.Rect` | acessor da propriedade `Bounds` |
| 3 | `set_Bounds` | setter | set_Bounds(`Windows.Foundation.Rect`) | acessor da propriedade `Bounds` |
| 4 | `get_RotationResolution` | getter | get_RotationResolution() : `r8` | acessor da propriedade `RotationResolution` |
| 5 | `get_TotalContextRotation` | getter | get_TotalContextRotation() : `r8` | acessor da propriedade `TotalContextRotation` |
| 6 | `set_TotalContextRotation` | setter | set_TotalContextRotation(`r8`) | acessor da propriedade `TotalContextRotation` |
| 7 | `get_RotationDelta` | getter | get_RotationDelta() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RotationDelta` |
| 8 | `get_DialClicked` | getter | get_DialClicked() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DialClicked` |
| 9 | `get_SelectedMenuItem` | getter | get_SelectedMenuItem() : `PaintStudio.ViewModel.DialMenuContextData` | acessor da propriedade `SelectedMenuItem` |
| 10 | `set_SelectedMenuItem` | setter | set_SelectedMenuItem(`PaintStudio.ViewModel.DialMenuContextData`) | acessor da propriedade `SelectedMenuItem` |
| 11 | `get_ActiveItems` | getter | get_ActiveItems() : `Windows.Foundation.Collections.IObservableVector`1<class:1252>` | acessor da propriedade `ActiveItems` |
| 12 | `set_ActiveItems` | setter | set_ActiveItems(`Windows.Foundation.Collections.IObservableVector`1<class:1252>`) | acessor da propriedade `ActiveItems` |
| 13 | `get_Helper` | getter | get_Helper() : `PaintStudio.ViewModel.IDialMenuContextHelper` | acessor da propriedade `Helper` |
| 14 | `get_DialInputEnabled` | getter | get_DialInputEnabled() : `bool` | acessor da propriedade `DialInputEnabled` |
| 15 | `set_DialInputEnabled` | setter | set_DialInputEnabled(`bool`) | acessor da propriedade `DialInputEnabled` |
| 16 | `AddContext` | metodo | AddContext(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialRotationChanged`, `CommonUtils.SimpleEventHandlerBool`, `CommonUtils.SimpleEventHandler`, `r8`) | INFERIDO pelo nome: operação de adição |
| 17 | `AddContext` | metodo | AddContext(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialRotationChanged`, `CommonUtils.SimpleEventHandlerBool`, `r8`) | INFERIDO pelo nome: operação de adição |
| 18 | `AddContext` | metodo | AddContext(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialRotationChanged`, `CommonUtils.SimpleEventHandlerBool`) | INFERIDO pelo nome: operação de adição |
| 19 | `RemoveContext` | metodo | RemoveContext(`PaintStudio.ViewModel.DialMenuContextData`) | INFERIDO pelo nome: operação de remoção |
| 20 | `UpdateContextType` | metodo | UpdateContextType(`PaintStudio.ViewModel.DialMenuContextData`, `PaintStudio.ViewModel.DialMenuContextData`) | INFERIDO pelo nome: operação de atualização |
| 21 | `ClearContexts` | metodo | ClearContexts() | INFERIDO pelo nome: operação de limpeza |
| 22 | `RefreshContexts` | metodo | RefreshContexts() | INFERIDO pelo nome: operação de atualização |
| 23 | `get_DialRotation` | getter | get_DialRotation() : `r8` | acessor da propriedade `DialRotation` |

### Família `DrawingTool` (núcleo)

Ferramenta de desenho. Recebe o `CoreEngine.ToolType` que representa.

#### `PaintStudio.ViewModel.IDrawingTool`

interface, núcleo. Token `0x020000ba`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Size` | getter | get_Size() : `i4` | acessor da propriedade `Size` |
| 2 | `set_Size` | setter | set_Size(`i4`) | acessor da propriedade `Size` |
| 3 | `get_MaxSize` | getter | get_MaxSize() : `i4` | acessor da propriedade `MaxSize` |
| 4 | `get_MinSize` | getter | get_MinSize() : `i4` | acessor da propriedade `MinSize` |
| 5 | `get_SupportsOpacity` | getter | get_SupportsOpacity() : `bool` | acessor da propriedade `SupportsOpacity` |
| 6 | `get_Opacity` | getter | get_Opacity() : `i4` | acessor da propriedade `Opacity` |
| 7 | `set_Opacity` | setter | set_Opacity(`i4`) | acessor da propriedade `Opacity` |
| 8 | `StartStroke` | metodo | StartStroke(`CommonUtils.PointerData`) | INFERIDO pelo nome: operação de arranque |
| 9 | `DrawStroke` | metodo | DrawStroke(`CommonUtils.PointerData`) | INFERIDO pelo nome: operação de desenho |
| 10 | `EndStroke` | metodo | EndStroke(`CommonUtils.PointerData`) | finalidade DESCONHECIDO |
| 11 | `CancelDraw` | metodo | CancelDraw() | INFERIDO pelo nome: operação de cancelamento |
| 12 | `RefreshColor` | metodo | RefreshColor() | INFERIDO pelo nome: operação de atualização |
| 13 | `GetCoreEngineToolType` | metodo | GetCoreEngineToolType() : `CoreEngine.ToolType` | finalidade DESCONHECIDO |
| 14 | `add_SizeValueChanged` | adder | add_SizeValueChanged(`Windows.Foundation.EventHandler`1<class:744>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SizeValueChanged`; quem o dispara é DESCONHECIDO |
| 15 | `remove_SizeValueChanged` | remover | remove_SizeValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SizeValueChanged`; quem o dispara é DESCONHECIDO |
| 16 | `add_OpacityValueChanged` | adder | add_OpacityValueChanged(`Windows.Foundation.EventHandler`1<class:744>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 17 | `remove_OpacityValueChanged` | remover | remove_OpacityValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IDrawingToolProtectedVirtuals`

interface, núcleo. Token `0x02000213`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `UpdateCursorType` | metodo | UpdateCursorType(`i4`) | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.__IDrawingToolProtectedFactory`

interface, núcleo. Token `0x02000214`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.DrawingTool`

classe, núcleo. Token `0x02000215`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IDrawingTool`, `PaintStudio.ViewModel.__IDrawingToolProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `StartStroke` | metodo | StartStroke(`CommonUtils.PointerData`) | INFERIDO pelo nome: operação de arranque |
| 2 | `DrawStroke` | metodo | DrawStroke(`CommonUtils.PointerData`) | INFERIDO pelo nome: operação de desenho |
| 3 | `EndStroke` | metodo | EndStroke(`CommonUtils.PointerData`) | finalidade DESCONHECIDO |
| 4 | `CancelDraw` | metodo | CancelDraw() | INFERIDO pelo nome: operação de cancelamento |
| 5 | `RefreshColor` | metodo | RefreshColor() | INFERIDO pelo nome: operação de atualização |
| 6 | `GetCoreEngineToolType` | metodo | GetCoreEngineToolType() : `CoreEngine.ToolType` | finalidade DESCONHECIDO |
| 7 | `get_Size` | getter | get_Size() : `i4` | acessor da propriedade `Size` |
| 8 | `set_Size` | setter | set_Size(`i4`) | acessor da propriedade `Size` |
| 9 | `get_MaxSize` | getter | get_MaxSize() : `i4` | acessor da propriedade `MaxSize` |
| 10 | `get_MinSize` | getter | get_MinSize() : `i4` | acessor da propriedade `MinSize` |
| 11 | `get_SupportsOpacity` | getter | get_SupportsOpacity() : `bool` | acessor da propriedade `SupportsOpacity` |
| 12 | `get_Opacity` | getter | get_Opacity() : `i4` | acessor da propriedade `Opacity` |
| 13 | `set_Opacity` | setter | set_Opacity(`i4`) | acessor da propriedade `Opacity` |
| 14 | `add_SizeValueChanged` | adder | add_SizeValueChanged(`Windows.Foundation.EventHandler`1<class:744>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SizeValueChanged`; quem o dispara é DESCONHECIDO |
| 15 | `remove_SizeValueChanged` | remover | remove_SizeValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SizeValueChanged`; quem o dispara é DESCONHECIDO |
| 16 | `add_OpacityValueChanged` | adder | add_OpacityValueChanged(`Windows.Foundation.EventHandler`1<class:744>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 17 | `remove_OpacityValueChanged` | remover | remove_OpacityValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 18 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 19 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 20 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 21 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 22 | `UpdateCursorType` | metodo | UpdateCursorType(`i4`) | INFERIDO pelo nome: operação de atualização |
| 23 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `FileOperationsHelper` (núcleo)

Operações de ficheiro do ponto de vista da aplicação: novo, abrir, importar, carregar sessão e gravar. É a maior ponte para o motor: `IAppStateTracker`, `IClipboardService`, `IEdpService`, `IExport3dObjectTool`, `IFileManager`, `ISceneInfoService` e `ISessionManager`.

#### `PaintStudio.ViewModel.IFileOperationsHelper`

interface, núcleo. Token `0x02000043`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SceneContains3DContent` | getter | get_SceneContains3DContent() : `bool` | acessor da propriedade `SceneContains3DContent` |
| 2 | `add_OnFileSaved` | adder | add_OnFileSaved(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileSaved`; quem o dispara é DESCONHECIDO |
| 3 | `remove_OnFileSaved` | remover | remove_OnFileSaved(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileSaved`; quem o dispara é DESCONHECIDO |
| 4 | `add_OnFileLoaded` | adder | add_OnFileLoaded(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileLoaded`; quem o dispara é DESCONHECIDO |
| 5 | `remove_OnFileLoaded` | remover | remove_OnFileLoaded(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileLoaded`; quem o dispara é DESCONHECIDO |
| 6 | `add_OnFileShared` | adder | add_OnFileShared(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileShared`; quem o dispara é DESCONHECIDO |
| 7 | `remove_OnFileShared` | remover | remove_OnFileShared(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileShared`; quem o dispara é DESCONHECIDO |
| 8 | `add_OnFileExportUnsuccessful` | adder | add_OnFileExportUnsuccessful(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileExportUnsuccessful`; quem o dispara é DESCONHECIDO |
| 9 | `remove_OnFileExportUnsuccessful` | remover | remove_OnFileExportUnsuccessful(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileExportUnsuccessful`; quem o dispara é DESCONHECIDO |
| 10 | `add_ShowSaveAsPaneRequested` | adder | add_ShowSaveAsPaneRequested(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowSaveAsPaneRequested`; quem o dispara é DESCONHECIDO |
| 11 | `remove_ShowSaveAsPaneRequested` | remover | remove_ShowSaveAsPaneRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowSaveAsPaneRequested`; quem o dispara é DESCONHECIDO |
| 12 | `Open` | metodo | Open(`Windows.Storage.StorageFile`, `CommonUtils.OpenTriggerType`, `bool`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 13 | `Open` | metodo | Open(`Windows.Storage.StorageFile`, `CommonUtils.OpenTriggerType`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 14 | `Import` | metodo | Import() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 15 | `LoadSession` | metodo | LoadSession(`PaintStudio.ViewModel.IPaintSessionViewModel`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 16 | `New` | metodo | New() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 17 | `SaveAsSession` | metodo | SaveAsSession() | INFERIDO pelo nome: operação de gravação |
| 18 | `SaveAs` | metodo | SaveAs() | INFERIDO pelo nome: operação de gravação |
| 19 | `SaveAs` | metodo | SaveAs(`string`) | INFERIDO pelo nome: operação de gravação |
| 20 | `Save` | metodo | Save() | INFERIDO pelo nome: operação de gravação |
| 21 | `Export` | metodo | Export(`CoreEngine.FileType`) | INFERIDO pelo nome: operação de exportação |
| 22 | `Share` | metodo | Share() | INFERIDO pelo nome: operação de partilha |
| 23 | `Print` | metodo | Print() | INFERIDO pelo nome: operação de impressão |
| 24 | `Print3D` | metodo | Print3D() | INFERIDO pelo nome: operação de impressão em 3D |
| 25 | `StartOutputCentreExport2D` | metodo | StartOutputCentreExport2D() | INFERIDO pelo nome: operação de arranque |
| 26 | `CancelOutputCentreExport2D` | metodo | CancelOutputCentreExport2D() | INFERIDO pelo nome: operação de cancelamento |
| 27 | `CompleteOutputCentreExport2D` | metodo | CompleteOutputCentreExport2D(`Windows.UI.Xaml.Media.Imaging.WriteableBitmap`, `string`, `bool`) | INFERIDO pelo nome: operação de conclusão |
| 28 | `CompleteOutputCentreExportVideo` | metodo | CompleteOutputCentreExportVideo(`string`, `PaintStudio.ViewModel.WriteFileCallback`) | INFERIDO pelo nome: operação de conclusão |
| 29 | `ShowLostChangesOnExitPrompt` | metodo | ShowLostChangesOnExitPrompt() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |

#### `PaintStudio.ViewModel.__IFileOperationsHelperProtectedVirtuals`

interface, núcleo. Token `0x02000178`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IFileOperationsHelperFactory`

interface, núcleo. Token `0x02000179`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IFileManager`, `CoreEngine.ISessionManager`, `CoreEngine.IClipboardService`, `CoreEngine.IAppStateTracker`, `CoreEngine.IExport3dObjectTool`, `PaintStudio.ViewModel.IToolsViewModel`, `PaintStudio.ViewModel.ILoadingViewModel`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.ISceneInfoService`, `CoreEngine.IEdpService`, `Configuration.IManager`, `PaintStudio.ViewModel.INativePublishViewModel`, `Configuration.IManager`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.FileOperationsHelper` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FileOperationsHelper`

classe, núcleo. Token `0x0200017a`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.__IFileOperationsHelperProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IFileManager`, `CoreEngine.ISessionManager`, `CoreEngine.IClipboardService`, `CoreEngine.IAppStateTracker`, `CoreEngine.IExport3dObjectTool`, `PaintStudio.ViewModel.IToolsViewModel`, `PaintStudio.ViewModel.ILoadingViewModel`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.ISceneInfoService`, `CoreEngine.IEdpService`, `Configuration.IManager`, `PaintStudio.ViewModel.INativePublishViewModel`, `Configuration.IManager`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_SceneContains3DContent` | getter | get_SceneContains3DContent() : `bool` | acessor da propriedade `SceneContains3DContent` |
| 3 | `add_OnFileSaved` | adder | add_OnFileSaved(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileSaved`; quem o dispara é DESCONHECIDO |
| 4 | `remove_OnFileSaved` | remover | remove_OnFileSaved(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileSaved`; quem o dispara é DESCONHECIDO |
| 5 | `add_OnFileLoaded` | adder | add_OnFileLoaded(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileLoaded`; quem o dispara é DESCONHECIDO |
| 6 | `remove_OnFileLoaded` | remover | remove_OnFileLoaded(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileLoaded`; quem o dispara é DESCONHECIDO |
| 7 | `add_OnFileShared` | adder | add_OnFileShared(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileShared`; quem o dispara é DESCONHECIDO |
| 8 | `remove_OnFileShared` | remover | remove_OnFileShared(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileShared`; quem o dispara é DESCONHECIDO |
| 9 | `add_OnFileExportUnsuccessful` | adder | add_OnFileExportUnsuccessful(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnFileExportUnsuccessful`; quem o dispara é DESCONHECIDO |
| 10 | `remove_OnFileExportUnsuccessful` | remover | remove_OnFileExportUnsuccessful(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnFileExportUnsuccessful`; quem o dispara é DESCONHECIDO |
| 11 | `Open` | metodo | Open(`Windows.Storage.StorageFile`, `CommonUtils.OpenTriggerType`, `bool`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 12 | `Open` | metodo | Open(`Windows.Storage.StorageFile`, `CommonUtils.OpenTriggerType`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 13 | `New` | metodo | New() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 14 | `SaveAsSession` | metodo | SaveAsSession() | INFERIDO pelo nome: operação de gravação |
| 15 | `SaveAs` | metodo | SaveAs() | INFERIDO pelo nome: operação de gravação |
| 16 | `SaveAs` | metodo | SaveAs(`string`) | INFERIDO pelo nome: operação de gravação |
| 17 | `Save` | metodo | Save() | INFERIDO pelo nome: operação de gravação |
| 18 | `Import` | metodo | Import() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 19 | `Export` | metodo | Export(`CoreEngine.FileType`) | INFERIDO pelo nome: operação de exportação |
| 20 | `Share` | metodo | Share() | INFERIDO pelo nome: operação de partilha |
| 21 | `Print` | metodo | Print() | INFERIDO pelo nome: operação de impressão |
| 22 | `Print3D` | metodo | Print3D() | INFERIDO pelo nome: operação de impressão em 3D |
| 23 | `LoadSession` | metodo | LoadSession(`PaintStudio.ViewModel.IPaintSessionViewModel`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 24 | `StartOutputCentreExport2D` | metodo | StartOutputCentreExport2D() | INFERIDO pelo nome: operação de arranque |
| 25 | `CancelOutputCentreExport2D` | metodo | CancelOutputCentreExport2D() | INFERIDO pelo nome: operação de cancelamento |
| 26 | `CompleteOutputCentreExport2D` | metodo | CompleteOutputCentreExport2D(`Windows.UI.Xaml.Media.Imaging.WriteableBitmap`, `string`, `bool`) | INFERIDO pelo nome: operação de conclusão |
| 27 | `CompleteOutputCentreExportVideo` | metodo | CompleteOutputCentreExportVideo(`string`, `PaintStudio.ViewModel.WriteFileCallback`) | INFERIDO pelo nome: operação de conclusão |
| 28 | `ShowLostChangesOnExitPrompt` | metodo | ShowLostChangesOnExitPrompt() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 29 | `add_ShowSaveAsPaneRequested` | adder | add_ShowSaveAsPaneRequested(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowSaveAsPaneRequested`; quem o dispara é DESCONHECIDO |
| 30 | `remove_ShowSaveAsPaneRequested` | remover | remove_ShowSaveAsPaneRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowSaveAsPaneRequested`; quem o dispara é DESCONHECIDO |

### Família `FilePickerBlock` (núcleo)

Bloco de seleção de ficheiro. Fala com `CoreEngine.IAppStateTracker`.

#### `PaintStudio.ViewModel.__IFilePickerBlockPublicNonVirtuals`

interface, núcleo. Token `0x02000116`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PickerText` | getter | get_PickerText() : `string` | acessor da propriedade `PickerText` |
| 2 | `get_PickFileCommand` | getter | get_PickFileCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickFileCommand` |
| 3 | `get_RecentFilesWithThumbnails` | getter | get_RecentFilesWithThumbnails() : `Windows.Foundation.Collections.IVector`1<class:1108>` | acessor da propriedade `RecentFilesWithThumbnails` |
| 4 | `set_RecentFilesWithThumbnails` | setter | set_RecentFilesWithThumbnails(`Windows.Foundation.Collections.IVector`1<class:1108>`) | acessor da propriedade `RecentFilesWithThumbnails` |
| 5 | `get_PickRecentFileCommand` | getter | get_PickRecentFileCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickRecentFileCommand` |
| 6 | `get_CurrentFile` | getter | get_CurrentFile() : `Windows.Storage.StorageFile` | acessor da propriedade `CurrentFile` |
| 7 | `set_CurrentFile` | setter | set_CurrentFile(`Windows.Storage.StorageFile`) | acessor da propriedade `CurrentFile` |
| 8 | `add_FilePicked` | adder | add_FilePicked(`Windows.Foundation.EventHandler`1<class:165>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `FilePicked`; quem o dispara é DESCONHECIDO |
| 9 | `remove_FilePicked` | remover | remove_FilePicked(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `FilePicked`; quem o dispara é DESCONHECIDO |
| 10 | `add_FilePickCancelled` | adder | add_FilePickCancelled(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `FilePickCancelled`; quem o dispara é DESCONHECIDO |
| 11 | `remove_FilePickCancelled` | remover | remove_FilePickCancelled(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `FilePickCancelled`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IFilePickerBlockProtectedNonVirtuals`

interface, núcleo. Token `0x02000117`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IFilePickerBlockFactory`

interface, núcleo. Token `0x02000118`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<string>`, `CoreEngine.IAppStateTracker`, `Windows.Storage.Pickers.PickerLocationId`, `string`, `bool`) : `PaintStudio.ViewModel.FilePickerBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FilePickerBlock`

classe, núcleo. Token `0x02000119`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IFilePickerBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IFilePickerBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<string>`, `CoreEngine.IAppStateTracker`, `Windows.Storage.Pickers.PickerLocationId`, `string`, `bool`) | construtor |
| 2 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_PickerText` | getter | get_PickerText() : `string` | acessor da propriedade `PickerText` |
| 6 | `get_PickFileCommand` | getter | get_PickFileCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickFileCommand` |
| 7 | `get_RecentFilesWithThumbnails` | getter | get_RecentFilesWithThumbnails() : `Windows.Foundation.Collections.IVector`1<class:1108>` | acessor da propriedade `RecentFilesWithThumbnails` |
| 8 | `set_RecentFilesWithThumbnails` | setter | set_RecentFilesWithThumbnails(`Windows.Foundation.Collections.IVector`1<class:1108>`) | acessor da propriedade `RecentFilesWithThumbnails` |
| 9 | `get_PickRecentFileCommand` | getter | get_PickRecentFileCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickRecentFileCommand` |
| 10 | `get_CurrentFile` | getter | get_CurrentFile() : `Windows.Storage.StorageFile` | acessor da propriedade `CurrentFile` |
| 11 | `set_CurrentFile` | setter | set_CurrentFile(`Windows.Storage.StorageFile`) | acessor da propriedade `CurrentFile` |
| 12 | `add_FilePicked` | adder | add_FilePicked(`Windows.Foundation.EventHandler`1<class:165>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `FilePicked`; quem o dispara é DESCONHECIDO |
| 13 | `remove_FilePicked` | remover | remove_FilePicked(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `FilePicked`; quem o dispara é DESCONHECIDO |
| 14 | `add_FilePickCancelled` | adder | add_FilePickCancelled(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `FilePickCancelled`; quem o dispara é DESCONHECIDO |
| 15 | `remove_FilePickCancelled` | remover | remove_FilePickCancelled(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `FilePickCancelled`; quem o dispara é DESCONHECIDO |
| 16 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `FileWithThumbnail` (núcleo)

Ficheiro com miniatura, usado no ecrã inicial e no diálogo de abertura.

#### `PaintStudio.ViewModel.__IFileWithThumbnailPublicNonVirtuals`

interface, núcleo. Token `0x02000114`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FileName` | getter | get_FileName() : `string` | acessor da propriedade `FileName` |
| 2 | `get_FilePath` | getter | get_FilePath() : `string` | acessor da propriedade `FilePath` |
| 3 | `get_OriginalPath` | getter | get_OriginalPath() : `string` | acessor da propriedade `OriginalPath` |
| 4 | `get_Thumbnail` | getter | get_Thumbnail() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `Thumbnail` |
| 5 | `set_Thumbnail` | setter | set_Thumbnail(`Windows.UI.Xaml.Media.ImageSource`) | acessor da propriedade `Thumbnail` |

#### `PaintStudio.ViewModel.FileWithThumbnail`

classe, núcleo. Token `0x02000115`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IFileWithThumbnailPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FileName` | getter | get_FileName() : `string` | acessor da propriedade `FileName` |
| 2 | `get_FilePath` | getter | get_FilePath() : `string` | acessor da propriedade `FilePath` |
| 3 | `get_OriginalPath` | getter | get_OriginalPath() : `string` | acessor da propriedade `OriginalPath` |
| 4 | `get_Thumbnail` | getter | get_Thumbnail() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `Thumbnail` |
| 5 | `set_Thumbnail` | setter | set_Thumbnail(`Windows.UI.Xaml.Media.ImageSource`) | acessor da propriedade `Thumbnail` |

### Família `FillClickTool` (núcleo)

Ferramenta de preenchimento por clique. Fala com `CoreEngine.IFillBucketTool` e `IHelpService`.

#### `PaintStudio.ViewModel.IFillClickTool`

interface, núcleo. Token `0x020001f2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IPointClickTool`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Tolerance` | getter | get_Tolerance() : `i4` | acessor da propriedade `Tolerance` |
| 2 | `set_Tolerance` | setter | set_Tolerance(`i4`) | acessor da propriedade `Tolerance` |
| 3 | `get_EdgeTolerance` | getter | get_EdgeTolerance() : `i4` | acessor da propriedade `EdgeTolerance` |
| 4 | `set_EdgeTolerance` | setter | set_EdgeTolerance(`i4`) | acessor da propriedade `EdgeTolerance` |
| 5 | `get_AngleLimit` | getter | get_AngleLimit() : `i4` | acessor da propriedade `AngleLimit` |
| 6 | `set_AngleLimit` | setter | set_AngleLimit(`i4`) | acessor da propriedade `AngleLimit` |
| 7 | `get_Opacity` | getter | get_Opacity() : `i4` | acessor da propriedade `Opacity` |
| 8 | `set_Opacity` | setter | set_Opacity(`i4`) | acessor da propriedade `Opacity` |
| 9 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.__IFillClickToolPublicNonVirtuals`

interface, núcleo. Token `0x020001f3`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IFillClickToolFactory`

interface, núcleo. Token `0x020001f4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.IFillBucketTool`, `PaintStudio.ViewModel.IFreeRotateViewModel`, `PaintStudio.ViewModel.ISelectableColorPalette`, `Configuration.IManager`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `CommonUtils.ApplicationSettingsContainer`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.IDialMenuContextManager`) : `PaintStudio.ViewModel.FillClickTool` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FillClickTool`

classe, núcleo. Token `0x020001f5`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IFreeRotatable`, `PaintStudio.ViewModel.IPointClickTool`, `PaintStudio.ViewModel.IFillClickTool`, `PaintStudio.ViewModel.__IFillClickToolPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.IFillBucketTool`, `PaintStudio.ViewModel.IFreeRotateViewModel`, `PaintStudio.ViewModel.ISelectableColorPalette`, `Configuration.IManager`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `CommonUtils.ApplicationSettingsContainer`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.IDialMenuContextManager`) | construtor |
| 2 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 3 | `Interact` | metodo | Interact(`Windows.Foundation.Point`) | finalidade DESCONHECIDO |
| 4 | `get_Tolerance` | getter | get_Tolerance() : `i4` | acessor da propriedade `Tolerance` |
| 5 | `set_Tolerance` | setter | set_Tolerance(`i4`) | acessor da propriedade `Tolerance` |
| 6 | `get_EdgeTolerance` | getter | get_EdgeTolerance() : `i4` | acessor da propriedade `EdgeTolerance` |
| 7 | `set_EdgeTolerance` | setter | set_EdgeTolerance(`i4`) | acessor da propriedade `EdgeTolerance` |
| 8 | `get_AngleLimit` | getter | get_AngleLimit() : `i4` | acessor da propriedade `AngleLimit` |
| 9 | `set_AngleLimit` | setter | set_AngleLimit(`i4`) | acessor da propriedade `AngleLimit` |
| 10 | `get_Opacity` | getter | get_Opacity() : `i4` | acessor da propriedade `Opacity` |
| 11 | `set_Opacity` | setter | set_Opacity(`i4`) | acessor da propriedade `Opacity` |
| 12 | `get_FreeRotateComponent` | getter | get_FreeRotateComponent() : `PaintStudio.ViewModel.IFreeRotateViewModel` | acessor da propriedade `FreeRotateComponent` |
| 13 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 14 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 15 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 16 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `FilterViewModel` (núcleo)

Filtros de visualização. Fala com `CoreEngine.ISceneEnvService`.

#### `PaintStudio.ViewModel.IFilterViewModel`

interface, núcleo. Token `0x020000db`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_AllFilters` | getter | get_AllFilters() : `Windows.Foundation.Collections.IObservableVector`1<class:920>` | acessor da propriedade `AllFilters` |
| 2 | `get_SelectedIndex` | getter | get_SelectedIndex() : `i4` | acessor da propriedade `SelectedIndex` |
| 3 | `set_SelectedIndex` | setter | set_SelectedIndex(`i4`) | acessor da propriedade `SelectedIndex` |
| 4 | `get_SelectedFilter` | getter | get_SelectedFilter() : `PaintStudio.ViewModel.ViewerFilter` | acessor da propriedade `SelectedFilter` |
| 5 | `get_CurrentContext` | getter | get_CurrentContext() : `PaintStudio.ViewModel.FilterContext` | acessor da propriedade `CurrentContext` |
| 6 | `set_CurrentContext` | setter | set_CurrentContext(`PaintStudio.ViewModel.FilterContext`) | acessor da propriedade `CurrentContext` |
| 7 | `add_FilterChanged` | adder | add_FilterChanged(`Windows.Foundation.EventHandler`1<class:876>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `FilterChanged`; quem o dispara é DESCONHECIDO |
| 8 | `remove_FilterChanged` | remover | remove_FilterChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `FilterChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IFilterViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000dc`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_LightingVM` | getter | get_LightingVM() : `PaintStudio.ViewModel.ILightingViewModel` | acessor da propriedade `LightingVM` |

#### `PaintStudio.ViewModel.__IFilterViewModelProtectedVirtuals`

interface, núcleo. Token `0x020000dd`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IFilterViewModelFactory`

interface, núcleo. Token `0x020000de`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.ISceneEnvService`, `Configuration.IManager`, `Configuration.IManager`, `PaintStudio.ViewModel.ILightingViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.FilterViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FilterViewModel`

classe, núcleo. Token `0x020000df`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IFilterViewModel`, `PaintStudio.ViewModel.__IFilterViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IFilterViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.ISceneEnvService`, `Configuration.IManager`, `Configuration.IManager`, `PaintStudio.ViewModel.ILightingViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_AllFilters` | getter | get_AllFilters() : `Windows.Foundation.Collections.IObservableVector`1<class:920>` | acessor da propriedade `AllFilters` |
| 3 | `get_SelectedIndex` | getter | get_SelectedIndex() : `i4` | acessor da propriedade `SelectedIndex` |
| 4 | `set_SelectedIndex` | setter | set_SelectedIndex(`i4`) | acessor da propriedade `SelectedIndex` |
| 5 | `get_SelectedFilter` | getter | get_SelectedFilter() : `PaintStudio.ViewModel.ViewerFilter` | acessor da propriedade `SelectedFilter` |
| 6 | `get_CurrentContext` | getter | get_CurrentContext() : `PaintStudio.ViewModel.FilterContext` | acessor da propriedade `CurrentContext` |
| 7 | `set_CurrentContext` | setter | set_CurrentContext(`PaintStudio.ViewModel.FilterContext`) | acessor da propriedade `CurrentContext` |
| 8 | `add_FilterChanged` | adder | add_FilterChanged(`Windows.Foundation.EventHandler`1<class:876>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `FilterChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_FilterChanged` | remover | remove_FilterChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `FilterChanged`; quem o dispara é DESCONHECIDO |
| 10 | `get_LightingVM` | getter | get_LightingVM() : `PaintStudio.ViewModel.ILightingViewModel` | acessor da propriedade `LightingVM` |

### Família `FrameCameraTool` (núcleo)

Ferramenta de enquadramento de câmara. Fala com `CoreEngine.IHelpService`.

#### `PaintStudio.ViewModel.__IFrameCameraToolPublicNonVirtuals`

interface, núcleo. Token `0x020001ab`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IFrameCameraToolFactory`

interface, núcleo. Token `0x020001ac`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IHelpService`) : `PaintStudio.ViewModel.FrameCameraTool` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FrameCameraTool`

classe, núcleo. Token `0x020001ad`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IFrameCameraToolPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IHelpService`) | construtor |
| 2 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 3 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 4 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `FreeHandShapeTool` (núcleo)

Ferramenta de desenho livre de formas.

#### `PaintStudio.ViewModel.__IFreeHandShapeToolPublicNonVirtuals`

interface, núcleo. Token `0x02000180`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PlaneSpacePoints` | getter | get_PlaneSpacePoints() : `Windows.Foundation.Collections.IObservableVector`1<valuetype:189>` | acessor da propriedade `PlaneSpacePoints` |
| 2 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 3 | `get_DrawingStroke` | getter | get_DrawingStroke() : `bool` | acessor da propriedade `DrawingStroke` |
| 4 | `get_ClockFill` | getter | get_ClockFill() : `r4` | acessor da propriedade `ClockFill` |
| 5 | `set_ClockFill` | setter | set_ClockFill(`r4`) | acessor da propriedade `ClockFill` |
| 6 | `get_VisualScalar` | getter | get_VisualScalar() : `r8` | acessor da propriedade `VisualScalar` |
| 7 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 8 | `get_PointerPressedCommand` | getter | get_PointerPressedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerPressedCommand` |
| 9 | `get_PointerMovedCommand` | getter | get_PointerMovedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerMovedCommand` |
| 10 | `get_PointerReleasedCommand` | getter | get_PointerReleasedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerReleasedCommand` |
| 11 | `OnExtrusionStarted` | metodo | OnExtrusionStarted() | finalidade DESCONHECIDO |
| 12 | `OnExtrusionCompleted` | metodo | OnExtrusionCompleted() | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FreeHandShapeTool`

classe, núcleo. Token `0x02000181`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IFreeHandShapeToolPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PlaneSpacePoints` | getter | get_PlaneSpacePoints() : `Windows.Foundation.Collections.IObservableVector`1<valuetype:189>` | acessor da propriedade `PlaneSpacePoints` |
| 2 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 3 | `get_DrawingStroke` | getter | get_DrawingStroke() : `bool` | acessor da propriedade `DrawingStroke` |
| 4 | `get_ClockFill` | getter | get_ClockFill() : `r4` | acessor da propriedade `ClockFill` |
| 5 | `set_ClockFill` | setter | set_ClockFill(`r4`) | acessor da propriedade `ClockFill` |
| 6 | `get_VisualScalar` | getter | get_VisualScalar() : `r8` | acessor da propriedade `VisualScalar` |
| 7 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 8 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 9 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 10 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 11 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 12 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 13 | `get_PointerPressedCommand` | getter | get_PointerPressedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerPressedCommand` |
| 14 | `get_PointerMovedCommand` | getter | get_PointerMovedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerMovedCommand` |
| 15 | `get_PointerReleasedCommand` | getter | get_PointerReleasedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerReleasedCommand` |
| 16 | `OnExtrusionStarted` | metodo | OnExtrusionStarted() | finalidade DESCONHECIDO |
| 17 | `OnExtrusionCompleted` | metodo | OnExtrusionCompleted() | finalidade DESCONHECIDO |
| 18 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 19 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `FreeRotateViewModel` (núcleo)

Rotação livre da cena, com o ângulo e o estado de rotação em curso.

#### `PaintStudio.ViewModel.IFreeRotateViewModel`

interface, núcleo. Token `0x0200017d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FreeRotationStartedCommand` | getter | get_FreeRotationStartedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `FreeRotationStartedCommand` |
| 2 | `get_FreeRotationChangedCommand` | getter | get_FreeRotationChangedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `FreeRotationChangedCommand` |
| 3 | `get_FreeRotationFinishedCommand` | getter | get_FreeRotationFinishedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `FreeRotationFinishedCommand` |
| 4 | `get_FreeRotationAnchorStartingPosition` | getter | get_FreeRotationAnchorStartingPosition() : `Windows.Foundation.Point` | acessor da propriedade `FreeRotationAnchorStartingPosition` |
| 5 | `get_ResetRotationCommand` | getter | get_ResetRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetRotationCommand` |
| 6 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 7 | `get_IsFreeRotateEnabled` | getter | get_IsFreeRotateEnabled() : `bool` | acessor da propriedade `IsFreeRotateEnabled` |
| 8 | `ResetRotation` | metodo | ResetRotation() | INFERIDO pelo nome: operação de reposição |
| 9 | `ClearObjectRotationSnapshots` | metodo | ClearObjectRotationSnapshots() | INFERIDO pelo nome: operação de limpeza |
| 10 | `CompleteFreeRotation` | metodo | CompleteFreeRotation() | INFERIDO pelo nome: operação de conclusão |
| 11 | `CancelFreeRotation` | metodo | CancelFreeRotation() | INFERIDO pelo nome: operação de cancelamento |

#### `PaintStudio.ViewModel.__IFreeRotateViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200017e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.FreeRotateViewModel`

classe, núcleo. Token `0x0200017f`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IFreeRotateViewModel`, `PaintStudio.ViewModel.__IFreeRotateViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FreeRotationStartedCommand` | getter | get_FreeRotationStartedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `FreeRotationStartedCommand` |
| 2 | `get_FreeRotationChangedCommand` | getter | get_FreeRotationChangedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `FreeRotationChangedCommand` |
| 3 | `get_FreeRotationFinishedCommand` | getter | get_FreeRotationFinishedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `FreeRotationFinishedCommand` |
| 4 | `get_FreeRotationAnchorStartingPosition` | getter | get_FreeRotationAnchorStartingPosition() : `Windows.Foundation.Point` | acessor da propriedade `FreeRotationAnchorStartingPosition` |
| 5 | `get_ResetRotationCommand` | getter | get_ResetRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetRotationCommand` |
| 6 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 7 | `get_IsFreeRotateEnabled` | getter | get_IsFreeRotateEnabled() : `bool` | acessor da propriedade `IsFreeRotateEnabled` |
| 8 | `ResetRotation` | metodo | ResetRotation() | INFERIDO pelo nome: operação de reposição |
| 9 | `ClearObjectRotationSnapshots` | metodo | ClearObjectRotationSnapshots() | INFERIDO pelo nome: operação de limpeza |
| 10 | `CompleteFreeRotation` | metodo | CompleteFreeRotation() | INFERIDO pelo nome: operação de conclusão |
| 11 | `CancelFreeRotation` | metodo | CancelFreeRotation() | INFERIDO pelo nome: operação de cancelamento |
| 12 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `FreehandPathViewModel` (núcleo)

Ponto de um traço em modo de desenho livre. Recebe `CoreEngine.IFreehandPathCreator` e `IAppStateTracker`.

#### `PaintStudio.ViewModel.__IFreehandPathViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200015a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 2 | `get_VisualScalar` | getter | get_VisualScalar() : `r4` | acessor da propriedade `VisualScalar` |
| 3 | `get_PathStarted` | getter | get_PathStarted() : `bool` | acessor da propriedade `PathStarted` |
| 4 | `get_PointerPressedCommand` | getter | get_PointerPressedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerPressedCommand` |
| 5 | `get_PointerMovedCommand` | getter | get_PointerMovedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerMovedCommand` |
| 6 | `get_PointerReleasedCommand` | getter | get_PointerReleasedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerReleasedCommand` |

#### `PaintStudio.ViewModel.__IFreehandPathViewModelFactory`

interface, núcleo. Token `0x0200015b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IFreehandPathCreator`, `CoreEngine.IAppStateTracker`) : `PaintStudio.ViewModel.FreehandPathViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FreehandPathViewModel`

classe, núcleo. Token `0x0200015c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IFreehandPathViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IFreehandPathCreator`, `CoreEngine.IAppStateTracker`) | construtor |
| 2 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 3 | `get_VisualScalar` | getter | get_VisualScalar() : `r4` | acessor da propriedade `VisualScalar` |
| 4 | `get_PathStarted` | getter | get_PathStarted() : `bool` | acessor da propriedade `PathStarted` |
| 5 | `get_PointerPressedCommand` | getter | get_PointerPressedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerPressedCommand` |
| 6 | `get_PointerMovedCommand` | getter | get_PointerMovedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerMovedCommand` |
| 7 | `get_PointerReleasedCommand` | getter | get_PointerReleasedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PointerReleasedCommand` |
| 8 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `HelpAndFeedbackViewModel` (núcleo)

Ecrã de ajuda e comentários. Fala com `CoreEngine.IAppStateTracker`.

#### `PaintStudio.ViewModel.IHelpAndFeedbackViewModel`

interface, núcleo. Token `0x02000183`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_HelpAndFeedbackItems` | getter | get_HelpAndFeedbackItems() : `Windows.Foundation.Collections.IVector`1<class:1544>` | acessor da propriedade `HelpAndFeedbackItems` |

#### `PaintStudio.ViewModel.__IHelpAndFeedbackViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000187`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IHelpAndFeedbackViewModelFactory`

interface, núcleo. Token `0x02000188`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.IAppViewModel`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.HelpAndFeedbackViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.HelpAndFeedbackViewModel`

classe, núcleo. Token `0x02000189`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IHelpAndFeedbackViewModel`, `PaintStudio.ViewModel.__IHelpAndFeedbackViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.IAppViewModel`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `get_HelpAndFeedbackItems` | getter | get_HelpAndFeedbackItems() : `Windows.Foundation.Collections.IVector`1<class:1544>` | acessor da propriedade `HelpAndFeedbackItems` |
| 3 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `HelpViewModel` (núcleo)

Ecrã de ajuda. Fala com `CoreEngine.IHelpService`.

#### `PaintStudio.ViewModel.IHelpViewModel`

interface, núcleo. Token `0x0200018a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CurrentVideoUri` | getter | get_CurrentVideoUri() : `Windows.Foundation.Uri` | acessor da propriedade `CurrentVideoUri` |
| 2 | `get_VideoStartedPlayingCommand` | getter | get_VideoStartedPlayingCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `VideoStartedPlayingCommand` |
| 3 | `get_HasSeenBefore` | getter | get_HasSeenBefore() : `bool` | acessor da propriedade `HasSeenBefore` |
| 4 | `get_IsHelpVisible` | getter | get_IsHelpVisible() : `bool` | acessor da propriedade `IsHelpVisible` |

#### `PaintStudio.ViewModel.__IHelpViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200018b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IHelpViewModelFactory`

interface, núcleo. Token `0x0200018c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IHelpService`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.HelpViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.HelpViewModel`

classe, núcleo. Token `0x0200018d`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IHelpViewModel`, `PaintStudio.ViewModel.__IHelpViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IHelpService`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_CurrentVideoUri` | getter | get_CurrentVideoUri() : `Windows.Foundation.Uri` | acessor da propriedade `CurrentVideoUri` |
| 3 | `get_VideoStartedPlayingCommand` | getter | get_VideoStartedPlayingCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `VideoStartedPlayingCommand` |
| 4 | `get_HasSeenBefore` | getter | get_HasSeenBefore() : `bool` | acessor da propriedade `HasSeenBefore` |
| 5 | `get_IsHelpVisible` | getter | get_IsHelpVisible() : `bool` | acessor da propriedade `IsHelpVisible` |

### Família `Import3dObjectViewModel` (núcleo)

Importação de objetos 3D. Recebe `CoreEngine.IImport3dObjectTool` e `IHelpService` e descarrega ficheiros por URI de criação.

#### `PaintStudio.ViewModel.IImport3dObjectViewModel`

interface, núcleo. Token `0x02000170`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `ImportModel` | metodo | ImportModel(`Windows.Storage.StorageFile`, `bool`) : `Windows.Foundation.IAsyncActionWithProgress`1<i4>` | assíncrono, devolve `Windows.Foundation.IAsyncActionWithProgress`1<i4>` |
| 2 | `Download3dObjectFromManifestUri` | metodo | Download3dObjectFromManifestUri(`Windows.Foundation.Uri`, `string`, `string`, `string`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 3 | `Download3dObjectFromCreationUri` | metodo | Download3dObjectFromCreationUri(`Windows.Foundation.Uri`, `string`, `string`, `string`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |

#### `PaintStudio.ViewModel.__IImport3dObjectViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000195`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IImport3dObjectViewModelFactory`

interface, núcleo. Token `0x02000196`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.IImport3dObjectTool`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `CoreEngine.IHelpService`) : `PaintStudio.ViewModel.Import3dObjectViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Import3dObjectViewModel`

classe, núcleo. Token `0x02000197`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IImport3dObjectViewModel`, `PaintStudio.ViewModel.__IImport3dObjectViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.IImport3dObjectTool`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `CoreEngine.IHelpService`) | construtor |
| 2 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 3 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 4 | `ImportModel` | metodo | ImportModel(`Windows.Storage.StorageFile`, `bool`) : `Windows.Foundation.IAsyncActionWithProgress`1<i4>` | assíncrono, devolve `Windows.Foundation.IAsyncActionWithProgress`1<i4>` |
| 5 | `Download3dObjectFromManifestUri` | metodo | Download3dObjectFromManifestUri(`Windows.Foundation.Uri`, `string`, `string`, `string`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 6 | `Download3dObjectFromCreationUri` | metodo | Download3dObjectFromCreationUri(`Windows.Foundation.Uri`, `string`, `string`, `string`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 7 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `LightingViewModel` (núcleo)

Iluminação da cena. Fala com `CoreEngine.ISceneEnvService`.

#### `PaintStudio.ViewModel.ILightingViewModel`

interface, núcleo. Token `0x020000e0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CircleColor` | getter | get_CircleColor() : `string` | acessor da propriedade `CircleColor` |
| 2 | `set_CircleColor` | setter | set_CircleColor(`string`) | acessor da propriedade `CircleColor` |
| 3 | `get_LightingRotation` | getter | get_LightingRotation() : `r8` | acessor da propriedade `LightingRotation` |
| 4 | `set_LightingRotation` | setter | set_LightingRotation(`r8`) | acessor da propriedade `LightingRotation` |
| 5 | `UpdateRotation` | metodo | UpdateRotation() | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.__ILightingViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000e1`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ILightingViewModelFactory`

interface, núcleo. Token `0x020000e2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.ISceneEnvService`) : `PaintStudio.ViewModel.LightingViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.LightingViewModel`

classe, núcleo. Token `0x020000e3`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.ILightingViewModel`, `PaintStudio.ViewModel.__ILightingViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.ISceneEnvService`) | construtor |
| 2 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 5 | `get_CircleColor` | getter | get_CircleColor() : `string` | acessor da propriedade `CircleColor` |
| 6 | `set_CircleColor` | setter | set_CircleColor(`string`) | acessor da propriedade `CircleColor` |
| 7 | `get_LightingRotation` | getter | get_LightingRotation() : `r8` | acessor da propriedade `LightingRotation` |
| 8 | `set_LightingRotation` | setter | set_LightingRotation(`r8`) | acessor da propriedade `LightingRotation` |
| 9 | `UpdateRotation` | metodo | UpdateRotation() | INFERIDO pelo nome: operação de atualização |

### Família `LineManipulateTool` (núcleo)

Capacidade de ferramenta que manipula uma linha.

#### `PaintStudio.ViewModel.ILineManipulateTool`

interface, núcleo. Token `0x0200019b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ScreenSpacePoints` | getter | get_ScreenSpacePoints() : `Windows.Foundation.Collections.IObservableVector`1<valuetype:189>` | acessor da propriedade `ScreenSpacePoints` |
| 2 | `get_IsLineComplete` | getter | get_IsLineComplete() : `bool` | acessor da propriedade `IsLineComplete` |
| 3 | `set_IsLineComplete` | setter | set_IsLineComplete(`bool`) | acessor da propriedade `IsLineComplete` |
| 4 | `get_IsManipulationCompleted` | getter | get_IsManipulationCompleted() : `bool` | acessor da propriedade `IsManipulationCompleted` |
| 5 | `set_IsManipulationCompleted` | setter | set_IsManipulationCompleted(`bool`) | acessor da propriedade `IsManipulationCompleted` |
| 6 | `get_PointerOverLine` | getter | get_PointerOverLine() : `bool` | acessor da propriedade `PointerOverLine` |
| 7 | `set_PointerOverLine` | setter | set_PointerOverLine(`bool`) | acessor da propriedade `PointerOverLine` |
| 8 | `get_LockTo45Degrees` | getter | get_LockTo45Degrees() : `bool` | acessor da propriedade `LockTo45Degrees` |
| 9 | `set_LockTo45Degrees` | setter | set_LockTo45Degrees(`bool`) | acessor da propriedade `LockTo45Degrees` |
| 10 | `get_MaxLinePoints` | getter | get_MaxLinePoints() : `i4` | acessor da propriedade `MaxLinePoints` |
| 11 | `get_PointManipulatorTypeName` | getter | get_PointManipulatorTypeName() : `string` | acessor da propriedade `PointManipulatorTypeName` |
| 12 | `GetPointManipulatorName` | metodo | GetPointManipulatorName(`i4`) : `string` | finalidade DESCONHECIDO |

### Família `LineStickerToolViewModel` (núcleo)

Ferramenta de stickers em linha.

#### `PaintStudio.ViewModel.__ILineStickerToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200019c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SupportsSelectionFlipping` | getter | get_SupportsSelectionFlipping() : `bool` | acessor da propriedade `SupportsSelectionFlipping` |
| 2 | `get_LineBoundsPadding` | getter | get_LineBoundsPadding() : `r4` | acessor da propriedade `LineBoundsPadding` |

#### `PaintStudio.ViewModel.LineStickerToolViewModel`

classe, núcleo. Token `0x0200019d`. Estende `PaintStudio.ViewModel.StickerToolViewModel`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ILineManipulateTool`, `PaintStudio.ViewModel.__ILineStickerToolViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ScreenSpacePoints` | getter | get_ScreenSpacePoints() : `Windows.Foundation.Collections.IObservableVector`1<valuetype:189>` | acessor da propriedade `ScreenSpacePoints` |
| 2 | `get_IsManipulationCompleted` | getter | get_IsManipulationCompleted() : `bool` | acessor da propriedade `IsManipulationCompleted` |
| 3 | `set_IsManipulationCompleted` | setter | set_IsManipulationCompleted(`bool`) | acessor da propriedade `IsManipulationCompleted` |
| 4 | `get_PointerOverLine` | getter | get_PointerOverLine() : `bool` | acessor da propriedade `PointerOverLine` |
| 5 | `set_PointerOverLine` | setter | set_PointerOverLine(`bool`) | acessor da propriedade `PointerOverLine` |
| 6 | `get_LockTo45Degrees` | getter | get_LockTo45Degrees() : `bool` | acessor da propriedade `LockTo45Degrees` |
| 7 | `set_LockTo45Degrees` | setter | set_LockTo45Degrees(`bool`) | acessor da propriedade `LockTo45Degrees` |
| 8 | `get_IsLineComplete` | getter | get_IsLineComplete() : `bool` | acessor da propriedade `IsLineComplete` |
| 9 | `set_IsLineComplete` | setter | set_IsLineComplete(`bool`) | acessor da propriedade `IsLineComplete` |
| 10 | `get_MaxLinePoints` | getter | get_MaxLinePoints() : `i4` | acessor da propriedade `MaxLinePoints` |
| 11 | `get_PointManipulatorTypeName` | getter | get_PointManipulatorTypeName() : `string` | acessor da propriedade `PointManipulatorTypeName` |
| 12 | `GetPointManipulatorName` | metodo | GetPointManipulatorName(`i4`) : `string` | finalidade DESCONHECIDO |
| 13 | `Interact` | metodo | Interact(`Windows.Foundation.Point`) | finalidade DESCONHECIDO |
| 14 | `get_IsMaintainAspectRatioAllowed` | getter | get_IsMaintainAspectRatioAllowed() : `bool` | acessor da propriedade `IsMaintainAspectRatioAllowed` |
| 15 | `CancelStickerPlacement` | metodo | CancelStickerPlacement() | INFERIDO pelo nome: operação de cancelamento |
| 16 | `GetSelectedAreaImpl` | metodo | GetSelectedAreaImpl() : `Windows.Foundation.Rect` | finalidade DESCONHECIDO |
| 17 | `SetSelectedAreaImpl` | metodo | SetSelectedAreaImpl(`Windows.Foundation.Rect`) | finalidade DESCONHECIDO |
| 18 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 19 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 20 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 21 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 22 | `get_SupportsSelectionFlipping` | getter | get_SupportsSelectionFlipping() : `bool` | acessor da propriedade `SupportsSelectionFlipping` |
| 23 | `get_LineBoundsPadding` | getter | get_LineBoundsPadding() : `r4` | acessor da propriedade `LineBoundsPadding` |
| 24 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `LoadingViewModel` (núcleo)

Estado de carregamento. Fala com `CoreEngine.IAppStateTracker`.

#### `PaintStudio.ViewModel.ILoadingViewModel`

interface, núcleo. Token `0x020000a9`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `RequestCancellation` | metodo | RequestCancellation(`u4`) | INFERIDO pelo nome: operação de pedido |
| 2 | `ShowBusy` | metodo | ShowBusy(`CommonUtils.SimpleEventHandler`, `Windows.Foundation.Uri`, `string`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 3 | `ShowBusy` | metodo | ShowBusy(`CommonUtils.SimpleEventHandler`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 4 | `ShowUncancellableBusy` | metodo | ShowUncancellableBusy(`string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 5 | `ShowUncancellableBusyCustomTemplate` | metodo | ShowUncancellableBusyCustomTemplate(`string`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 6 | `ShowBusyProgress` | metodo | ShowBusyProgress(`CommonUtils.SimpleEventHandler`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 7 | `UpdateLoadingOverlayAsCancellable` | metodo | UpdateLoadingOverlayAsCancellable(`u4`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de atualização |
| 8 | `UpdateProgress` | metodo | UpdateProgress(`u4`, `r8`) | INFERIDO pelo nome: operação de atualização |
| 9 | `HideBusy` | metodo | HideBusy(`u4`) | INFERIDO pelo nome: operação de ocultação |
| 10 | `get_IsLoadingOverlayOpen` | getter | get_IsLoadingOverlayOpen() : `bool` | acessor da propriedade `IsLoadingOverlayOpen` |
| 11 | `get_LoadingOverlayCancelCommand` | getter | get_LoadingOverlayCancelCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LoadingOverlayCancelCommand` |
| 12 | `get_Image` | getter | get_Image() : `Windows.Foundation.Uri` | acessor da propriedade `Image` |
| 13 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 14 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 15 | `get_Progress` | getter | get_Progress() : `r8` | acessor da propriedade `Progress` |
| 16 | `get_ShouldShowProgress` | getter | get_ShouldShowProgress() : `bool` | acessor da propriedade `ShouldShowProgress` |

#### `PaintStudio.ViewModel.__ILoadingViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000aa`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CancelButtonVisible` | getter | get_CancelButtonVisible() : `bool` | acessor da propriedade `CancelButtonVisible` |
| 2 | `get_CustomTemplate` | getter | get_CustomTemplate() : `string` | acessor da propriedade `CustomTemplate` |

#### `PaintStudio.ViewModel.__ILoadingViewModelFactory`

interface, núcleo. Token `0x020000ab`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IAppStateTracker`) : `PaintStudio.ViewModel.LoadingViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.LoadingViewModel`

classe, núcleo. Token `0x020000ac`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ILoadingViewModel`, `PaintStudio.ViewModel.__ILoadingViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IAppStateTracker`) | construtor |
| 2 | `ShowBusy` | metodo | ShowBusy(`CommonUtils.SimpleEventHandler`, `Windows.Foundation.Uri`, `string`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 3 | `ShowBusy` | metodo | ShowBusy(`CommonUtils.SimpleEventHandler`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 4 | `ShowUncancellableBusy` | metodo | ShowUncancellableBusy(`string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 5 | `ShowUncancellableBusyCustomTemplate` | metodo | ShowUncancellableBusyCustomTemplate(`string`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 6 | `ShowBusyProgress` | metodo | ShowBusyProgress(`CommonUtils.SimpleEventHandler`, `string`, `bool`) : `u4` | INFERIDO pelo nome: operação de mostração |
| 7 | `RequestCancellation` | metodo | RequestCancellation(`u4`) | INFERIDO pelo nome: operação de pedido |
| 8 | `UpdateLoadingOverlayAsCancellable` | metodo | UpdateLoadingOverlayAsCancellable(`u4`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de atualização |
| 9 | `HideBusy` | metodo | HideBusy(`u4`) | INFERIDO pelo nome: operação de ocultação |
| 10 | `UpdateProgress` | metodo | UpdateProgress(`u4`, `r8`) | INFERIDO pelo nome: operação de atualização |
| 11 | `get_IsLoadingOverlayOpen` | getter | get_IsLoadingOverlayOpen() : `bool` | acessor da propriedade `IsLoadingOverlayOpen` |
| 12 | `get_LoadingOverlayCancelCommand` | getter | get_LoadingOverlayCancelCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LoadingOverlayCancelCommand` |
| 13 | `get_Image` | getter | get_Image() : `Windows.Foundation.Uri` | acessor da propriedade `Image` |
| 14 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 15 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 16 | `get_Progress` | getter | get_Progress() : `r8` | acessor da propriedade `Progress` |
| 17 | `get_ShouldShowProgress` | getter | get_ShouldShowProgress() : `bool` | acessor da propriedade `ShouldShowProgress` |
| 18 | `get_CancelButtonVisible` | getter | get_CancelButtonVisible() : `bool` | acessor da propriedade `CancelButtonVisible` |
| 19 | `get_CustomTemplate` | getter | get_CustomTemplate() : `string` | acessor da propriedade `CustomTemplate` |
| 20 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `Manipulation2dViewModel` (núcleo)

Estado da manipulação 2D: seleção, deslocamento, escala e rotação no plano.

#### `PaintStudio.ViewModel.IManipulation2dViewModel`

interface, núcleo. Token `0x020001f6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IManipulationViewModel`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Delete` | getter | get_Delete() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Delete` |
| 2 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 3 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 4 | `get_HideManipulator` | getter | get_HideManipulator() : `bool` | acessor da propriedade `HideManipulator` |
| 5 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 6 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 7 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 8 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 9 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 10 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 11 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 12 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 13 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 14 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 15 | `get_HorizontalFlipped` | getter | get_HorizontalFlipped() : `bool` | acessor da propriedade `HorizontalFlipped` |
| 16 | `set_HorizontalFlipped` | setter | set_HorizontalFlipped(`bool`) | acessor da propriedade `HorizontalFlipped` |
| 17 | `get_VerticalFlipped` | getter | get_VerticalFlipped() : `bool` | acessor da propriedade `VerticalFlipped` |
| 18 | `set_VerticalFlipped` | setter | set_VerticalFlipped(`bool`) | acessor da propriedade `VerticalFlipped` |
| 19 | `get_MenuItems` | getter | get_MenuItems() : `object` | acessor da propriedade `MenuItems` |

#### `PaintStudio.ViewModel.__IManipulation2dViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020001f7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 2 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 3 | `get_HasInitialSelection` | getter | get_HasInitialSelection() : `bool` | acessor da propriedade `HasInitialSelection` |

#### `PaintStudio.ViewModel.__IManipulation2dViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001f8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Manipulation2dViewModel`

classe, núcleo. Token `0x020001f9`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IScalableManipulationTool`, `PaintStudio.ViewModel.IManipulationViewModel`, `PaintStudio.ViewModel.IManipulation2dViewModel`, `PaintStudio.ViewModel.__IManipulation2dViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IManipulation2dViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_MarqueeSelectionEventRequested` | adder | add_MarqueeSelectionEventRequested(`PaintStudio.ViewModel.MarqueeSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 2 | `remove_MarqueeSelectionEventRequested` | remover | remove_MarqueeSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 3 | `add_PointSelectionEventRequested` | adder | add_PointSelectionEventRequested(`PaintStudio.ViewModel.PointSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 4 | `remove_PointSelectionEventRequested` | remover | remove_PointSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 5 | `add_InteractorChangeRequested` | adder | add_InteractorChangeRequested(`PaintStudio.ViewModel.InteractorChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 6 | `remove_InteractorChangeRequested` | remover | remove_InteractorChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 7 | `get_ManipulationInteractors` | getter | get_ManipulationInteractors() : `Windows.Foundation.Collections.IVectorView`1<valuetype:420>` | acessor da propriedade `ManipulationInteractors` |
| 8 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 9 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 10 | `get_HideManipulator` | getter | get_HideManipulator() : `bool` | acessor da propriedade `HideManipulator` |
| 11 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 12 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 13 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 14 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 15 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 16 | `Reactivate` | metodo | Reactivate() | finalidade DESCONHECIDO |
| 17 | `AboutToDeactivate` | metodo | AboutToDeactivate() | finalidade DESCONHECIDO |
| 18 | `get_Delete` | getter | get_Delete() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Delete` |
| 19 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 20 | `get_MenuItems` | getter | get_MenuItems() : `object` | acessor da propriedade `MenuItems` |
| 21 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 22 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 23 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 24 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 25 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 26 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 27 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 28 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 29 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 30 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 31 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 32 | `get_HorizontalFlipped` | getter | get_HorizontalFlipped() : `bool` | acessor da propriedade `HorizontalFlipped` |
| 33 | `set_HorizontalFlipped` | setter | set_HorizontalFlipped(`bool`) | acessor da propriedade `HorizontalFlipped` |
| 34 | `get_VerticalFlipped` | getter | get_VerticalFlipped() : `bool` | acessor da propriedade `VerticalFlipped` |
| 35 | `set_VerticalFlipped` | setter | set_VerticalFlipped(`bool`) | acessor da propriedade `VerticalFlipped` |
| 36 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 37 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 38 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 39 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |
| 40 | `IncreaseSize` | metodo | IncreaseSize() | finalidade DESCONHECIDO |
| 41 | `DecreaseSize` | metodo | DecreaseSize() | finalidade DESCONHECIDO |
| 42 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 43 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 44 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 45 | `get_HasInitialSelection` | getter | get_HasInitialSelection() : `bool` | acessor da propriedade `HasInitialSelection` |

### Família `Manipulation3dViewModel` (núcleo)

Estado da manipulação 3D: modos de eixo e de manipulação da cena.

#### `PaintStudio.ViewModel.IManipulation3dViewModel`

interface, núcleo. Token `0x020001fa`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IManipulationViewModel`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SuppressSnapping` | getter | get_SuppressSnapping() : `bool` | acessor da propriedade `SuppressSnapping` |
| 2 | `set_SuppressSnapping` | setter | set_SuppressSnapping(`bool`) | acessor da propriedade `SuppressSnapping` |
| 3 | `get_FromArrowKeys` | getter | get_FromArrowKeys() : `bool` | acessor da propriedade `FromArrowKeys` |
| 4 | `set_FromArrowKeys` | setter | set_FromArrowKeys(`bool`) | acessor da propriedade `FromArrowKeys` |
| 5 | `get_ManipulationArea` | getter | get_ManipulationArea() : `Windows.Foundation.Rect` | acessor da propriedade `ManipulationArea` |
| 6 | `get_ManipulatorTransform` | getter | get_ManipulatorTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ManipulatorTransform` |
| 7 | `get_PitchPlaneTransform` | getter | get_PitchPlaneTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `PitchPlaneTransform` |
| 8 | `get_YawPlaneTransform` | getter | get_YawPlaneTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `YawPlaneTransform` |
| 9 | `get_RollPlaneTransform` | getter | get_RollPlaneTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `RollPlaneTransform` |
| 10 | `get_IsXYPositioning` | getter | get_IsXYPositioning() : `bool` | acessor da propriedade `IsXYPositioning` |
| 11 | `set_IsXYPositioning` | setter | set_IsXYPositioning(`bool`) | acessor da propriedade `IsXYPositioning` |
| 12 | `get_IsZPositioning` | getter | get_IsZPositioning() : `bool` | acessor da propriedade `IsZPositioning` |
| 13 | `set_IsZPositioning` | setter | set_IsZPositioning(`bool`) | acessor da propriedade `IsZPositioning` |
| 14 | `get_IsEditInFreeview` | getter | get_IsEditInFreeview() : `bool` | acessor da propriedade `IsEditInFreeview` |
| 15 | `get_HideManipulator` | getter | get_HideManipulator() : `bool` | acessor da propriedade `HideManipulator` |
| 16 | `get_ScaleAnchor` | getter | get_ScaleAnchor() : `object` | acessor da propriedade `ScaleAnchor` |
| 17 | `set_ScaleAnchor` | setter | set_ScaleAnchor(`object`) | acessor da propriedade `ScaleAnchor` |
| 18 | `get_ScaleCenterLock` | getter | get_ScaleCenterLock() : `bool` | acessor da propriedade `ScaleCenterLock` |
| 19 | `set_ScaleCenterLock` | setter | set_ScaleCenterLock(`bool`) | acessor da propriedade `ScaleCenterLock` |
| 20 | `get_SupportsNonUniformScale` | getter | get_SupportsNonUniformScale() : `bool` | acessor da propriedade `SupportsNonUniformScale` |
| 21 | `get_ShowingOutline` | getter | get_ShowingOutline() : `bool` | acessor da propriedade `ShowingOutline` |
| 22 | `get_ManipulationCursor` | getter | get_ManipulationCursor() : `PaintStudio.Cursors.CustomCursor` | acessor da propriedade `ManipulationCursor` |
| 23 | `get_PointerPosition` | getter | get_PointerPosition() : `Windows.Foundation.Point` | acessor da propriedade `PointerPosition` |
| 24 | `set_PointerPosition` | setter | set_PointerPosition(`Windows.Foundation.Point`) | acessor da propriedade `PointerPosition` |
| 25 | `get_Delete` | getter | get_Delete() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Delete` |
| 26 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 27 | `get_XYTranslateCommand` | getter | get_XYTranslateCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `XYTranslateCommand` |
| 28 | `get_ZTranslateCommand` | getter | get_ZTranslateCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ZTranslateCommand` |
| 29 | `get_ScaleCommand` | getter | get_ScaleCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ScaleCommand` |
| 30 | `get_SelectPointCommand` | getter | get_SelectPointCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectPointCommand` |
| 31 | `get_ManipulationCompletedCommand` | getter | get_ManipulationCompletedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ManipulationCompletedCommand` |
| 32 | `get_PitchRotationCommand` | getter | get_PitchRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PitchRotationCommand` |
| 33 | `get_YawRotationCommand` | getter | get_YawRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `YawRotationCommand` |
| 34 | `get_RollRotationCommand` | getter | get_RollRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RollRotationCommand` |
| 35 | `get_TestPoint` | getter | get_TestPoint() : `PaintStudio.ViewModel.Commands.PointTestCommand` | acessor da propriedade `TestPoint` |
| 36 | `get_PitchRotationPixelDelta` | getter | get_PitchRotationPixelDelta() : `r4` | acessor da propriedade `PitchRotationPixelDelta` |
| 37 | `get_YawRotationPixelDelta` | getter | get_YawRotationPixelDelta() : `r4` | acessor da propriedade `YawRotationPixelDelta` |
| 38 | `get_RotationRingSize` | getter | get_RotationRingSize() : `r4` | acessor da propriedade `RotationRingSize` |
| 39 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 40 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 41 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 42 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 43 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 44 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 45 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 46 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 47 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 48 | `get_IsScaling` | getter | get_IsScaling() : `bool` | acessor da propriedade `IsScaling` |
| 49 | `set_IsScaling` | setter | set_IsScaling(`bool`) | acessor da propriedade `IsScaling` |
| 50 | `get_MenuItems` | getter | get_MenuItems() : `object` | acessor da propriedade `MenuItems` |

#### `PaintStudio.ViewModel.__IManipulation3dViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001fb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Manipulation3dViewModel`

classe, núcleo. Token `0x020001fc`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IScalableManipulationTool`, `PaintStudio.ViewModel.IManipulationViewModel`, `PaintStudio.ViewModel.IManipulation3dViewModel`, `PaintStudio.ViewModel.__IManipulation3dViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ManipulationArea` | getter | get_ManipulationArea() : `Windows.Foundation.Rect` | acessor da propriedade `ManipulationArea` |
| 2 | `get_ManipulatorTransform` | getter | get_ManipulatorTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ManipulatorTransform` |
| 3 | `get_PitchPlaneTransform` | getter | get_PitchPlaneTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `PitchPlaneTransform` |
| 4 | `get_YawPlaneTransform` | getter | get_YawPlaneTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `YawPlaneTransform` |
| 5 | `get_RollPlaneTransform` | getter | get_RollPlaneTransform() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `RollPlaneTransform` |
| 6 | `get_IsScaling` | getter | get_IsScaling() : `bool` | acessor da propriedade `IsScaling` |
| 7 | `set_IsScaling` | setter | set_IsScaling(`bool`) | acessor da propriedade `IsScaling` |
| 8 | `get_SuppressSnapping` | getter | get_SuppressSnapping() : `bool` | acessor da propriedade `SuppressSnapping` |
| 9 | `set_SuppressSnapping` | setter | set_SuppressSnapping(`bool`) | acessor da propriedade `SuppressSnapping` |
| 10 | `get_HideManipulator` | getter | get_HideManipulator() : `bool` | acessor da propriedade `HideManipulator` |
| 11 | `get_FromArrowKeys` | getter | get_FromArrowKeys() : `bool` | acessor da propriedade `FromArrowKeys` |
| 12 | `set_FromArrowKeys` | setter | set_FromArrowKeys(`bool`) | acessor da propriedade `FromArrowKeys` |
| 13 | `get_IsXYPositioning` | getter | get_IsXYPositioning() : `bool` | acessor da propriedade `IsXYPositioning` |
| 14 | `set_IsXYPositioning` | setter | set_IsXYPositioning(`bool`) | acessor da propriedade `IsXYPositioning` |
| 15 | `get_IsZPositioning` | getter | get_IsZPositioning() : `bool` | acessor da propriedade `IsZPositioning` |
| 16 | `set_IsZPositioning` | setter | set_IsZPositioning(`bool`) | acessor da propriedade `IsZPositioning` |
| 17 | `get_XYTranslateCommand` | getter | get_XYTranslateCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `XYTranslateCommand` |
| 18 | `get_ZTranslateCommand` | getter | get_ZTranslateCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ZTranslateCommand` |
| 19 | `get_PitchRotationCommand` | getter | get_PitchRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PitchRotationCommand` |
| 20 | `get_YawRotationCommand` | getter | get_YawRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `YawRotationCommand` |
| 21 | `get_RollRotationCommand` | getter | get_RollRotationCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RollRotationCommand` |
| 22 | `get_SupportsNonUniformScale` | getter | get_SupportsNonUniformScale() : `bool` | acessor da propriedade `SupportsNonUniformScale` |
| 23 | `get_ScaleAnchor` | getter | get_ScaleAnchor() : `object` | acessor da propriedade `ScaleAnchor` |
| 24 | `set_ScaleAnchor` | setter | set_ScaleAnchor(`object`) | acessor da propriedade `ScaleAnchor` |
| 25 | `get_ScaleCenterLock` | getter | get_ScaleCenterLock() : `bool` | acessor da propriedade `ScaleCenterLock` |
| 26 | `set_ScaleCenterLock` | setter | set_ScaleCenterLock(`bool`) | acessor da propriedade `ScaleCenterLock` |
| 27 | `get_ScaleCommand` | getter | get_ScaleCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ScaleCommand` |
| 28 | `get_Delete` | getter | get_Delete() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Delete` |
| 29 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 30 | `get_ManipulationCompletedCommand` | getter | get_ManipulationCompletedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ManipulationCompletedCommand` |
| 31 | `get_SelectPointCommand` | getter | get_SelectPointCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectPointCommand` |
| 32 | `get_TestPoint` | getter | get_TestPoint() : `PaintStudio.ViewModel.Commands.PointTestCommand` | acessor da propriedade `TestPoint` |
| 33 | `get_PitchRotationPixelDelta` | getter | get_PitchRotationPixelDelta() : `r4` | acessor da propriedade `PitchRotationPixelDelta` |
| 34 | `get_YawRotationPixelDelta` | getter | get_YawRotationPixelDelta() : `r4` | acessor da propriedade `YawRotationPixelDelta` |
| 35 | `get_ShowingOutline` | getter | get_ShowingOutline() : `bool` | acessor da propriedade `ShowingOutline` |
| 36 | `get_IsEditInFreeview` | getter | get_IsEditInFreeview() : `bool` | acessor da propriedade `IsEditInFreeview` |
| 37 | `get_ManipulationCursor` | getter | get_ManipulationCursor() : `PaintStudio.Cursors.CustomCursor` | acessor da propriedade `ManipulationCursor` |
| 38 | `get_PointerPosition` | getter | get_PointerPosition() : `Windows.Foundation.Point` | acessor da propriedade `PointerPosition` |
| 39 | `set_PointerPosition` | setter | set_PointerPosition(`Windows.Foundation.Point`) | acessor da propriedade `PointerPosition` |
| 40 | `get_MenuItems` | getter | get_MenuItems() : `object` | acessor da propriedade `MenuItems` |
| 41 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 42 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 43 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 44 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 45 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 46 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 47 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 48 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 49 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 50 | `get_RotationRingSize` | getter | get_RotationRingSize() : `r4` | acessor da propriedade `RotationRingSize` |
| 51 | `get_ManipulationInteractors` | getter | get_ManipulationInteractors() : `Windows.Foundation.Collections.IVectorView`1<valuetype:420>` | acessor da propriedade `ManipulationInteractors` |
| 52 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 53 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 54 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 55 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 56 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 57 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 58 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 59 | `Reactivate` | metodo | Reactivate() | finalidade DESCONHECIDO |
| 60 | `AboutToDeactivate` | metodo | AboutToDeactivate() | finalidade DESCONHECIDO |
| 61 | `add_MarqueeSelectionEventRequested` | adder | add_MarqueeSelectionEventRequested(`PaintStudio.ViewModel.MarqueeSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 62 | `remove_MarqueeSelectionEventRequested` | remover | remove_MarqueeSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 63 | `add_PointSelectionEventRequested` | adder | add_PointSelectionEventRequested(`PaintStudio.ViewModel.PointSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 64 | `remove_PointSelectionEventRequested` | remover | remove_PointSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 65 | `add_InteractorChangeRequested` | adder | add_InteractorChangeRequested(`PaintStudio.ViewModel.InteractorChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 66 | `remove_InteractorChangeRequested` | remover | remove_InteractorChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 67 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 68 | `IncreaseSize` | metodo | IncreaseSize() | finalidade DESCONHECIDO |
| 69 | `DecreaseSize` | metodo | DecreaseSize() | finalidade DESCONHECIDO |

### Família `ManipulationCanvasViewModel` (núcleo)

Junção da manipulação com o canvas, com a parte de 2D e a de 3D.

#### `PaintStudio.ViewModel.IManipulationCanvasViewModel`

interface, núcleo. Token `0x02000098`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IManipulationViewModel`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ManipulationArea` | getter | get_ManipulationArea() : `Windows.Foundation.Rect` | acessor da propriedade `ManipulationArea` |
| 2 | `set_ManipulationArea` | setter | set_ManipulationArea(`Windows.Foundation.Rect`) | acessor da propriedade `ManipulationArea` |
| 3 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 4 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 5 | `get_IsCanvasVisible` | getter | get_IsCanvasVisible() : `bool` | acessor da propriedade `IsCanvasVisible` |
| 6 | `add_CanvasVisibilityChanged` | adder | add_CanvasVisibilityChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanvasVisibilityChanged`; quem o dispara é DESCONHECIDO |
| 7 | `remove_CanvasVisibilityChanged` | remover | remove_CanvasVisibilityChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanvasVisibilityChanged`; quem o dispara é DESCONHECIDO |
| 8 | `get_InImageMode` | getter | get_InImageMode() : `bool` | acessor da propriedade `InImageMode` |
| 9 | `set_InImageMode` | setter | set_InImageMode(`bool`) | acessor da propriedade `InImageMode` |

#### `PaintStudio.ViewModel.__IManipulationCanvasViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001fd`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ManipulationCanvasViewModel`

classe, núcleo. Token `0x020001fe`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IManipulationViewModel`, `PaintStudio.ViewModel.IManipulationCanvasViewModel`, `PaintStudio.ViewModel.__IManipulationCanvasViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ManipulationArea` | getter | get_ManipulationArea() : `Windows.Foundation.Rect` | acessor da propriedade `ManipulationArea` |
| 2 | `set_ManipulationArea` | setter | set_ManipulationArea(`Windows.Foundation.Rect`) | acessor da propriedade `ManipulationArea` |
| 3 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 4 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 5 | `get_IsCanvasVisible` | getter | get_IsCanvasVisible() : `bool` | acessor da propriedade `IsCanvasVisible` |
| 6 | `get_InImageMode` | getter | get_InImageMode() : `bool` | acessor da propriedade `InImageMode` |
| 7 | `set_InImageMode` | setter | set_InImageMode(`bool`) | acessor da propriedade `InImageMode` |
| 8 | `add_CanvasVisibilityChanged` | adder | add_CanvasVisibilityChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanvasVisibilityChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_CanvasVisibilityChanged` | remover | remove_CanvasVisibilityChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanvasVisibilityChanged`; quem o dispara é DESCONHECIDO |
| 10 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 11 | `add_MarqueeSelectionEventRequested` | adder | add_MarqueeSelectionEventRequested(`PaintStudio.ViewModel.MarqueeSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 12 | `remove_MarqueeSelectionEventRequested` | remover | remove_MarqueeSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 13 | `add_PointSelectionEventRequested` | adder | add_PointSelectionEventRequested(`PaintStudio.ViewModel.PointSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 14 | `remove_PointSelectionEventRequested` | remover | remove_PointSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 15 | `add_InteractorChangeRequested` | adder | add_InteractorChangeRequested(`PaintStudio.ViewModel.InteractorChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 16 | `remove_InteractorChangeRequested` | remover | remove_InteractorChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 17 | `get_ManipulationInteractors` | getter | get_ManipulationInteractors() : `Windows.Foundation.Collections.IVectorView`1<valuetype:420>` | acessor da propriedade `ManipulationInteractors` |
| 18 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 19 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 20 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 21 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 22 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 23 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 24 | `Reactivate` | metodo | Reactivate() | finalidade DESCONHECIDO |
| 25 | `AboutToDeactivate` | metodo | AboutToDeactivate() | finalidade DESCONHECIDO |
| 26 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 27 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ManipulationTool` (núcleo)

Ferramenta de manipulação. Fala com `CoreEngine.Camera.ICameraService`, `ICanvasService`, `ISelectionService` e `IAppStateTracker`.

#### `PaintStudio.ViewModel.IManipulationTool`

interface, núcleo. Token `0x020001ff`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ManipulationComponent` | getter | get_ManipulationComponent() : `PaintStudio.ViewModel.IManipulationViewModel` | acessor da propriedade `ManipulationComponent` |
| 2 | `RegisterManipulationAndContextHanlder` | metodo | RegisterManipulationAndContextHanlder(`CommonUtils.SelectionCapability`, `PaintStudio.ViewModel.IManipulationViewModel`, `string`) | INFERIDO pelo nome: operação de registo |

#### `PaintStudio.ViewModel.__IManipulationToolPublicNonVirtuals`

interface, núcleo. Token `0x02000200`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `OnSelectionChanged` | metodo | OnSelectionChanged() | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IManipulationToolProtectedVirtuals`

interface, núcleo. Token `0x02000201`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IManipulationToolFactory`

interface, núcleo. Token `0x02000202`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `PaintStudio.ViewModel.FocusAlerter`, `CoreEngine.Camera.ICameraService`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.ISelectableColorPalette`, `PaintStudio.ViewModel.IClipboardViewModel`, `CoreEngine.ISelectionService`, `PaintStudio.ViewModel.ContextViewModel`, `CoreEngine.ICanvasService`, `PaintStudio.ViewModel.ISelectionTool`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`) : `PaintStudio.ViewModel.ManipulationTool` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ManipulationTool`

classe, núcleo. Token `0x02000203`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IRedoOverrider`, `PaintStudio.ViewModel.IUndoRedoOverrider`, `PaintStudio.ViewModel.IManipulationTool`, `PaintStudio.ViewModel.__IManipulationToolPublicNonVirtuals`, `PaintStudio.ViewModel.__IManipulationToolProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `PaintStudio.ViewModel.FocusAlerter`, `CoreEngine.Camera.ICameraService`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.ISelectableColorPalette`, `PaintStudio.ViewModel.IClipboardViewModel`, `CoreEngine.ISelectionService`, `PaintStudio.ViewModel.ContextViewModel`, `CoreEngine.ICanvasService`, `PaintStudio.ViewModel.ISelectionTool`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`) | construtor |
| 2 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 3 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 4 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 5 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 6 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 7 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 8 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 9 | `get_PresentsContext` | getter | get_PresentsContext() : `bool` | acessor da propriedade `PresentsContext` |
| 10 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 11 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 12 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 13 | `RegisterManipulationAndContextHanlder` | metodo | RegisterManipulationAndContextHanlder(`CommonUtils.SelectionCapability`, `PaintStudio.ViewModel.IManipulationViewModel`, `string`) | INFERIDO pelo nome: operação de registo |
| 14 | `get_ManipulationComponent` | getter | get_ManipulationComponent() : `PaintStudio.ViewModel.IManipulationViewModel` | acessor da propriedade `ManipulationComponent` |
| 15 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 16 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 17 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 18 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |
| 19 | `add_HasIsInCustomUndoRedoModeChanged` | adder | add_HasIsInCustomUndoRedoModeChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 20 | `remove_HasIsInCustomUndoRedoModeChanged` | remover | remove_HasIsInCustomUndoRedoModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 21 | `get_IsInCustomUndoRedoMode` | getter | get_IsInCustomUndoRedoMode() : `bool` | acessor da propriedade `IsInCustomUndoRedoMode` |
| 22 | `add_HasCustomRedoChanged` | adder | add_HasCustomRedoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 23 | `remove_HasCustomRedoChanged` | remover | remove_HasCustomRedoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 24 | `CustomRedo` | metodo | CustomRedo() : `bool` | finalidade DESCONHECIDO |
| 25 | `get_HasCustomRedoStep` | getter | get_HasCustomRedoStep() : `bool` | acessor da propriedade `HasCustomRedoStep` |
| 26 | `OnSelectionChanged` | metodo | OnSelectionChanged() | finalidade DESCONHECIDO |
| 27 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ManipulationViewModel` (núcleo)

Contrato comum à manipulação 2D e 3D da cena.

#### `PaintStudio.ViewModel.IManipulationViewModel`

interface, núcleo. Token `0x02000097`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ManipulationInteractors` | getter | get_ManipulationInteractors() : `Windows.Foundation.Collections.IVectorView`1<valuetype:420>` | acessor da propriedade `ManipulationInteractors` |
| 2 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 3 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 4 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 5 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 6 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 7 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 8 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 9 | `AboutToDeactivate` | metodo | AboutToDeactivate() | finalidade DESCONHECIDO |
| 10 | `Reactivate` | metodo | Reactivate() | finalidade DESCONHECIDO |
| 11 | `add_MarqueeSelectionEventRequested` | adder | add_MarqueeSelectionEventRequested(`PaintStudio.ViewModel.MarqueeSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 12 | `remove_MarqueeSelectionEventRequested` | remover | remove_MarqueeSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 13 | `add_PointSelectionEventRequested` | adder | add_PointSelectionEventRequested(`PaintStudio.ViewModel.PointSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 14 | `remove_PointSelectionEventRequested` | remover | remove_PointSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 15 | `add_InteractorChangeRequested` | adder | add_InteractorChangeRequested(`PaintStudio.ViewModel.InteractorChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 16 | `remove_InteractorChangeRequested` | remover | remove_InteractorChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |

### Família `MaterialViewModel` (núcleo)

Lista de materiais e material ativo da cena. Não recebe serviço do motor, mas escreve em `LightingViewModel` e `FilterViewModel`.

#### `PaintStudio.ViewModel.IMaterialViewModel`

interface, núcleo. Token `0x020000c4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Id` | getter | get_Id() : `u4` | acessor da propriedade `Id` |
| 2 | `get_MaterialName` | getter | get_MaterialName() : `string` | acessor da propriedade `MaterialName` |
| 3 | `get_Smoothness` | getter | get_Smoothness() : `r4` | acessor da propriedade `Smoothness` |
| 4 | `get_Metallic` | getter | get_Metallic() : `r4` | acessor da propriedade `Metallic` |
| 5 | `MaterialToDiffuse` | metodo | MaterialToDiffuse(`Windows.UI.Color`) : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 6 | `MaterialToSpecular` | metodo | MaterialToSpecular(`Windows.UI.Color`) : `Windows.UI.Color` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IMaterialViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000c5`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Material` | getter | get_Material() : `CommonUtils.Material` | acessor da propriedade `Material` |

#### `PaintStudio.ViewModel.__IMaterialViewModelFactory`

interface, núcleo. Token `0x020000c6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`u4`, `string`, `r4`, `r4`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.MaterialViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IMaterialViewModelStatics`

interface, núcleo. Token `0x020000c7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateDefaultMaterials` | metodo | CreateDefaultMaterials(`CommonUtils.Localisation.ILocalisationManager`) : `Windows.Foundation.Collections.IVector`1<class:784>` | INFERIDO pelo nome: operação de criação |

#### `PaintStudio.ViewModel.MaterialViewModel`

classe, núcleo. Token `0x020000c8`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IStringable`, `PaintStudio.ViewModel.IMaterialViewModel`, `PaintStudio.ViewModel.__IMaterialViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateDefaultMaterials` | metodo | CreateDefaultMaterials(`CommonUtils.Localisation.ILocalisationManager`) : `Windows.Foundation.Collections.IVector`1<class:784>` | método estático |
| 2 | `.ctor` | metodo | .ctor(`u4`, `string`, `r4`, `r4`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 3 | `ToString` | metodo | ToString() : `string` | finalidade DESCONHECIDO |
| 4 | `get_Id` | getter | get_Id() : `u4` | acessor da propriedade `Id` |
| 5 | `get_MaterialName` | getter | get_MaterialName() : `string` | acessor da propriedade `MaterialName` |
| 6 | `get_Smoothness` | getter | get_Smoothness() : `r4` | acessor da propriedade `Smoothness` |
| 7 | `get_Metallic` | getter | get_Metallic() : `r4` | acessor da propriedade `Metallic` |
| 8 | `MaterialToDiffuse` | metodo | MaterialToDiffuse(`Windows.UI.Color`) : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 9 | `MaterialToSpecular` | metodo | MaterialToSpecular(`Windows.UI.Color`) : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 10 | `get_Material` | getter | get_Material() : `CommonUtils.Material` | acessor da propriedade `Material` |

### Família `MemoryLimitChecker` (núcleo)

Verifica o limite de memória. Fala com `CoreEngine.IMemoryReporterService`.

#### `PaintStudio.ViewModel.__IMemoryLimitCheckerPublicNonVirtuals`

interface, núcleo. Token `0x0200001f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CheckMemoryAndAct` | metodo | CheckMemoryAndAct() | INFERIDO pelo nome: operação de verificação |

#### `PaintStudio.ViewModel.__IMemoryLimitCheckerFactory`

interface, núcleo. Token `0x02000020`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IMemoryReporterService`, `PaintStudio.ViewModel.INotificationManager`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.MemoryLimitChecker` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.MemoryLimitChecker`

classe, núcleo. Token `0x02000021`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IMemoryLimitCheckerPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IMemoryReporterService`, `PaintStudio.ViewModel.INotificationManager`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `CheckMemoryAndAct` | metodo | CheckMemoryAndAct() | INFERIDO pelo nome: operação de verificação |

### Família `OpenViewModel` (núcleo)

Fluxo de abertura: escolha de ficheiro, miniaturas e sessão nova.

#### `PaintStudio.ViewModel.IOpenViewModel`

interface, núcleo. Token `0x0200017c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `RefreshSessionsIfChanged` | metodo | RefreshSessionsIfChanged() | INFERIDO pelo nome: operação de atualização |
| 2 | `add_OpenStarted` | adder | add_OpenStarted(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpenStarted`; quem o dispara é DESCONHECIDO |
| 3 | `remove_OpenStarted` | remover | remove_OpenStarted(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpenStarted`; quem o dispara é DESCONHECIDO |
| 4 | `add_OpenComplete` | adder | add_OpenComplete(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpenComplete`; quem o dispara é DESCONHECIDO |
| 5 | `remove_OpenComplete` | remover | remove_OpenComplete(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpenComplete`; quem o dispara é DESCONHECIDO |
| 6 | `add_CloseMenuRequested` | adder | add_CloseMenuRequested(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CloseMenuRequested`; quem o dispara é DESCONHECIDO |
| 7 | `remove_CloseMenuRequested` | remover | remove_CloseMenuRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CloseMenuRequested`; quem o dispara é DESCONHECIDO |
| 8 | `get_PickFromFile` | getter | get_PickFromFile() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickFromFile` |
| 9 | `get_Import` | getter | get_Import() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Import` |
| 10 | `get_ResetProjectStates` | getter | get_ResetProjectStates() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetProjectStates` |
| 11 | `get_IsPanelOpen` | getter | get_IsPanelOpen() : `bool` | acessor da propriedade `IsPanelOpen` |
| 12 | `set_IsPanelOpen` | setter | set_IsPanelOpen(`bool`) | acessor da propriedade `IsPanelOpen` |
| 13 | `get_HasAutoRecoveredSessions` | getter | get_HasAutoRecoveredSessions() : `bool` | acessor da propriedade `HasAutoRecoveredSessions` |
| 14 | `get_AutoRecoveredSessions` | getter | get_AutoRecoveredSessions() : `Windows.Foundation.Collections.IVector`1<class:1516>` | acessor da propriedade `AutoRecoveredSessions` |
| 15 | `get_AutoRecoverExpansionText` | getter | get_AutoRecoverExpansionText() : `string` | acessor da propriedade `AutoRecoverExpansionText` |
| 16 | `get_AutoRecoverExpansionTooltip` | getter | get_AutoRecoverExpansionTooltip() : `string` | acessor da propriedade `AutoRecoverExpansionTooltip` |
| 17 | `get_AutoRecoverIsExpanded` | getter | get_AutoRecoverIsExpanded() : `bool` | acessor da propriedade `AutoRecoverIsExpanded` |
| 18 | `set_AutoRecoverIsExpanded` | setter | set_AutoRecoverIsExpanded(`bool`) | acessor da propriedade `AutoRecoverIsExpanded` |
| 19 | `get_UserHasProjectsToEdit` | getter | get_UserHasProjectsToEdit() : `bool` | acessor da propriedade `UserHasProjectsToEdit` |
| 20 | `get_HasMoreThanOneUnsavedSession` | getter | get_HasMoreThanOneUnsavedSession() : `bool` | acessor da propriedade `HasMoreThanOneUnsavedSession` |
| 21 | `get_HasSavedSessions` | getter | get_HasSavedSessions() : `bool` | acessor da propriedade `HasSavedSessions` |
| 22 | `get_SavedSessions` | getter | get_SavedSessions() : `Windows.Foundation.Collections.IVector`1<class:1516>` | acessor da propriedade `SavedSessions` |

#### `PaintStudio.ViewModel.__IOpenViewModelProtectedVirtuals`

interface, núcleo. Token `0x02000249`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.OpenViewModel`

classe, núcleo. Token `0x0200024a`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IOpenViewModel`, `PaintStudio.ViewModel.__IOpenViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `RefreshSessionsIfChanged` | metodo | RefreshSessionsIfChanged() | INFERIDO pelo nome: operação de atualização |
| 2 | `add_OpenStarted` | adder | add_OpenStarted(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpenStarted`; quem o dispara é DESCONHECIDO |
| 3 | `remove_OpenStarted` | remover | remove_OpenStarted(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpenStarted`; quem o dispara é DESCONHECIDO |
| 4 | `add_OpenComplete` | adder | add_OpenComplete(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpenComplete`; quem o dispara é DESCONHECIDO |
| 5 | `remove_OpenComplete` | remover | remove_OpenComplete(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpenComplete`; quem o dispara é DESCONHECIDO |
| 6 | `add_CloseMenuRequested` | adder | add_CloseMenuRequested(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CloseMenuRequested`; quem o dispara é DESCONHECIDO |
| 7 | `remove_CloseMenuRequested` | remover | remove_CloseMenuRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CloseMenuRequested`; quem o dispara é DESCONHECIDO |
| 8 | `get_PickFromFile` | getter | get_PickFromFile() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PickFromFile` |
| 9 | `get_ResetProjectStates` | getter | get_ResetProjectStates() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetProjectStates` |
| 10 | `get_IsPanelOpen` | getter | get_IsPanelOpen() : `bool` | acessor da propriedade `IsPanelOpen` |
| 11 | `set_IsPanelOpen` | setter | set_IsPanelOpen(`bool`) | acessor da propriedade `IsPanelOpen` |
| 12 | `get_HasAutoRecoveredSessions` | getter | get_HasAutoRecoveredSessions() : `bool` | acessor da propriedade `HasAutoRecoveredSessions` |
| 13 | `get_AutoRecoveredSessions` | getter | get_AutoRecoveredSessions() : `Windows.Foundation.Collections.IVector`1<class:1516>` | acessor da propriedade `AutoRecoveredSessions` |
| 14 | `get_AutoRecoverExpansionText` | getter | get_AutoRecoverExpansionText() : `string` | acessor da propriedade `AutoRecoverExpansionText` |
| 15 | `get_AutoRecoverExpansionTooltip` | getter | get_AutoRecoverExpansionTooltip() : `string` | acessor da propriedade `AutoRecoverExpansionTooltip` |
| 16 | `get_AutoRecoverIsExpanded` | getter | get_AutoRecoverIsExpanded() : `bool` | acessor da propriedade `AutoRecoverIsExpanded` |
| 17 | `set_AutoRecoverIsExpanded` | setter | set_AutoRecoverIsExpanded(`bool`) | acessor da propriedade `AutoRecoverIsExpanded` |
| 18 | `get_HasSavedSessions` | getter | get_HasSavedSessions() : `bool` | acessor da propriedade `HasSavedSessions` |
| 19 | `get_UserHasProjectsToEdit` | getter | get_UserHasProjectsToEdit() : `bool` | acessor da propriedade `UserHasProjectsToEdit` |
| 20 | `get_HasMoreThanOneUnsavedSession` | getter | get_HasMoreThanOneUnsavedSession() : `bool` | acessor da propriedade `HasMoreThanOneUnsavedSession` |
| 21 | `get_SavedSessions` | getter | get_SavedSessions() : `Windows.Foundation.Collections.IVector`1<class:1516>` | acessor da propriedade `SavedSessions` |
| 22 | `get_Import` | getter | get_Import() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Import` |
| 23 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `OutputCentre3DViewModel` (núcleo)

Pré-visualização do modelo 3D em edição.

#### `PaintStudio.ViewModel.IOutputCentre3DViewModel`

interface, núcleo. Token `0x020001a7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_OkCommand` | getter | get_OkCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `OkCommand` |
| 2 | `get_FrameCommand` | getter | get_FrameCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `FrameCommand` |
| 3 | `get_CancelCommand` | getter | get_CancelCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `CancelCommand` |
| 4 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 5 | `get_Is3DViewOn` | getter | get_Is3DViewOn() : `bool` | acessor da propriedade `Is3DViewOn` |
| 6 | `set_Is3DViewOn` | setter | set_Is3DViewOn(`bool`) | acessor da propriedade `Is3DViewOn` |
| 7 | `get_CanToggle3DView` | getter | get_CanToggle3DView() : `bool` | acessor da propriedade `CanToggle3DView` |
| 8 | `get_ImageDimensionsPrefix` | getter | get_ImageDimensionsPrefix() : `string` | acessor da propriedade `ImageDimensionsPrefix` |
| 9 | `get_ImageDimensionsText` | getter | get_ImageDimensionsText() : `string` | acessor da propriedade `ImageDimensionsText` |
| 10 | `get_InteractorTypes` | getter | get_InteractorTypes() : `Windows.Foundation.Collections.IVector`1<valuetype:420>` | acessor da propriedade `InteractorTypes` |
| 11 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 12 | `get_KeyMappings` | getter | get_KeyMappings() : `Windows.Foundation.Collections.IObservableVector`1<class:340>` | acessor da propriedade `KeyMappings` |
| 13 | `get_FrameWidth` | getter | get_FrameWidth() : `i4` | acessor da propriedade `FrameWidth` |
| 14 | `get_FrameHeight` | getter | get_FrameHeight() : `i4` | acessor da propriedade `FrameHeight` |
| 15 | `get_ImageWidth` | getter | get_ImageWidth() : `i4` | acessor da propriedade `ImageWidth` |
| 16 | `get_ImageHeight` | getter | get_ImageHeight() : `i4` | acessor da propriedade `ImageHeight` |
| 17 | `get_ImageWidthLogical` | getter | get_ImageWidthLogical() : `r4` | acessor da propriedade `ImageWidthLogical` |
| 18 | `get_ImageHeightLogical` | getter | get_ImageHeightLogical() : `r4` | acessor da propriedade `ImageHeightLogical` |
| 19 | `get_ImageSource` | getter | get_ImageSource() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `ImageSource` |
| 20 | `get_IsCustomAspectRatioOptionsEnabled` | getter | get_IsCustomAspectRatioOptionsEnabled() : `bool` | acessor da propriedade `IsCustomAspectRatioOptionsEnabled` |
| 21 | `get_IsLoadingAnimationCompleted` | getter | get_IsLoadingAnimationCompleted() : `bool` | acessor da propriedade `IsLoadingAnimationCompleted` |
| 22 | `set_IsLoadingAnimationCompleted` | setter | set_IsLoadingAnimationCompleted(`bool`) | acessor da propriedade `IsLoadingAnimationCompleted` |
| 23 | `get_ShouldShowViewControls` | getter | get_ShouldShowViewControls() : `bool` | acessor da propriedade `ShouldShowViewControls` |
| 24 | `set_ShouldShowViewControls` | setter | set_ShouldShowViewControls(`bool`) | acessor da propriedade `ShouldShowViewControls` |
| 25 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`) | finalidade DESCONHECIDO |
| 26 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IOutputCentre3DViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020001a9`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.OutputCentre3DViewModel`

classe, núcleo. Token `0x020001aa`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IOutputCentre3DViewModel`, `PaintStudio.ViewModel.__IOutputCentre3DViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FrameCommand` | getter | get_FrameCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `FrameCommand` |
| 2 | `get_CancelCommand` | getter | get_CancelCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `CancelCommand` |
| 3 | `get_OkCommand` | getter | get_OkCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `OkCommand` |
| 4 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 5 | `get_Is3DViewOn` | getter | get_Is3DViewOn() : `bool` | acessor da propriedade `Is3DViewOn` |
| 6 | `set_Is3DViewOn` | setter | set_Is3DViewOn(`bool`) | acessor da propriedade `Is3DViewOn` |
| 7 | `get_CanToggle3DView` | getter | get_CanToggle3DView() : `bool` | acessor da propriedade `CanToggle3DView` |
| 8 | `get_InteractorTypes` | getter | get_InteractorTypes() : `Windows.Foundation.Collections.IVector`1<valuetype:420>` | acessor da propriedade `InteractorTypes` |
| 9 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 10 | `get_KeyMappings` | getter | get_KeyMappings() : `Windows.Foundation.Collections.IObservableVector`1<class:340>` | acessor da propriedade `KeyMappings` |
| 11 | `get_ImageSource` | getter | get_ImageSource() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `ImageSource` |
| 12 | `get_FrameWidth` | getter | get_FrameWidth() : `i4` | acessor da propriedade `FrameWidth` |
| 13 | `get_FrameHeight` | getter | get_FrameHeight() : `i4` | acessor da propriedade `FrameHeight` |
| 14 | `get_ImageWidth` | getter | get_ImageWidth() : `i4` | acessor da propriedade `ImageWidth` |
| 15 | `get_ImageHeight` | getter | get_ImageHeight() : `i4` | acessor da propriedade `ImageHeight` |
| 16 | `get_ImageWidthLogical` | getter | get_ImageWidthLogical() : `r4` | acessor da propriedade `ImageWidthLogical` |
| 17 | `get_ImageHeightLogical` | getter | get_ImageHeightLogical() : `r4` | acessor da propriedade `ImageHeightLogical` |
| 18 | `get_IsLoadingAnimationCompleted` | getter | get_IsLoadingAnimationCompleted() : `bool` | acessor da propriedade `IsLoadingAnimationCompleted` |
| 19 | `set_IsLoadingAnimationCompleted` | setter | set_IsLoadingAnimationCompleted(`bool`) | acessor da propriedade `IsLoadingAnimationCompleted` |
| 20 | `get_IsCustomAspectRatioOptionsEnabled` | getter | get_IsCustomAspectRatioOptionsEnabled() : `bool` | acessor da propriedade `IsCustomAspectRatioOptionsEnabled` |
| 21 | `get_ShouldShowViewControls` | getter | get_ShouldShowViewControls() : `bool` | acessor da propriedade `ShouldShowViewControls` |
| 22 | `set_ShouldShowViewControls` | setter | set_ShouldShowViewControls(`bool`) | acessor da propriedade `ShouldShowViewControls` |
| 23 | `get_ImageDimensionsText` | getter | get_ImageDimensionsText() : `string` | acessor da propriedade `ImageDimensionsText` |
| 24 | `get_ImageDimensionsPrefix` | getter | get_ImageDimensionsPrefix() : `string` | acessor da propriedade `ImageDimensionsPrefix` |
| 25 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`) | finalidade DESCONHECIDO |
| 26 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |

### Família `OutputCentreFileViewModel` (núcleo)

Contrato comum às pré-visualizações do centro de saída.

#### `PaintStudio.ViewModel.IOutputCentreFileViewModel`

interface, núcleo. Token `0x020001ae`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_ShowLoadingAnimation` | adder | add_ShowLoadingAnimation(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 2 | `remove_ShowLoadingAnimation` | remover | remove_ShowLoadingAnimation(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 3 | `add_HideLoadingAnimation` | adder | add_HideLoadingAnimation(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HideLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 4 | `remove_HideLoadingAnimation` | remover | remove_HideLoadingAnimation(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HideLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 5 | `add_OnExportCancelled` | adder | add_OnExportCancelled(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnExportCancelled`; quem o dispara é DESCONHECIDO |
| 6 | `remove_OnExportCancelled` | remover | remove_OnExportCancelled(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnExportCancelled`; quem o dispara é DESCONHECIDO |
| 7 | `get_OutputInformation` | getter | get_OutputInformation() : `Windows.Foundation.Collections.IObservableVector`1<class:220>` | acessor da propriedade `OutputInformation` |
| 8 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 9 | `get_ViewportTemplateKey` | getter | get_ViewportTemplateKey() : `string` | acessor da propriedade `ViewportTemplateKey` |
| 10 | `get_ShouldDisableSidebarOnLoading` | getter | get_ShouldDisableSidebarOnLoading() : `bool` | acessor da propriedade `ShouldDisableSidebarOnLoading` |
| 11 | `get_ImageSource` | getter | get_ImageSource() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `ImageSource` |
| 12 | `get_WidthLogical` | getter | get_WidthLogical() : `r4` | acessor da propriedade `WidthLogical` |
| 13 | `get_HeightLogical` | getter | get_HeightLogical() : `r4` | acessor da propriedade `HeightLogical` |
| 14 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`, `bool`, `bool`) | finalidade DESCONHECIDO |
| 15 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |
| 16 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 17 | `SetFileExtension` | metodo | SetFileExtension(`string`) | finalidade DESCONHECIDO |
| 18 | `Save` | metodo | Save() | INFERIDO pelo nome: operação de gravação |
| 19 | `Cancel` | metodo | Cancel() | INFERIDO pelo nome: operação de cancelamento |

### Família `OutputCentreImageViewModel` (núcleo)

Pré-visualização de uma imagem. Fala com `CoreEngine.ICanvasService` e `IFileManager`.

#### `PaintStudio.ViewModel.__IOutputCentreImageViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001af`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IOutputCentreImageViewModelFactory`

interface, núcleo. Token `0x020001b0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.ICanvasService`, `CoreEngine.IFileManager`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.OutputCentreImageViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.OutputCentreImageViewModel`

classe, núcleo. Token `0x020001b1`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IOutputCentreFileViewModel`, `PaintStudio.ViewModel.__IOutputCentreImageViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.ICanvasService`, `CoreEngine.IFileManager`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `add_ShowLoadingAnimation` | adder | add_ShowLoadingAnimation(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 3 | `remove_ShowLoadingAnimation` | remover | remove_ShowLoadingAnimation(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 4 | `add_HideLoadingAnimation` | adder | add_HideLoadingAnimation(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HideLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 5 | `remove_HideLoadingAnimation` | remover | remove_HideLoadingAnimation(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HideLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 6 | `add_OnExportCancelled` | adder | add_OnExportCancelled(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnExportCancelled`; quem o dispara é DESCONHECIDO |
| 7 | `remove_OnExportCancelled` | remover | remove_OnExportCancelled(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnExportCancelled`; quem o dispara é DESCONHECIDO |
| 8 | `get_OutputInformation` | getter | get_OutputInformation() : `Windows.Foundation.Collections.IObservableVector`1<class:220>` | acessor da propriedade `OutputInformation` |
| 9 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 10 | `get_ViewportTemplateKey` | getter | get_ViewportTemplateKey() : `string` | acessor da propriedade `ViewportTemplateKey` |
| 11 | `get_ImageSource` | getter | get_ImageSource() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `ImageSource` |
| 12 | `get_WidthLogical` | getter | get_WidthLogical() : `r4` | acessor da propriedade `WidthLogical` |
| 13 | `get_HeightLogical` | getter | get_HeightLogical() : `r4` | acessor da propriedade `HeightLogical` |
| 14 | `get_ShouldDisableSidebarOnLoading` | getter | get_ShouldDisableSidebarOnLoading() : `bool` | acessor da propriedade `ShouldDisableSidebarOnLoading` |
| 15 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 16 | `SetFileExtension` | metodo | SetFileExtension(`string`) | finalidade DESCONHECIDO |
| 17 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`, `bool`, `bool`) | finalidade DESCONHECIDO |
| 18 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |
| 19 | `Save` | metodo | Save() | INFERIDO pelo nome: operação de gravação |
| 20 | `Cancel` | metodo | Cancel() | INFERIDO pelo nome: operação de cancelamento |

### Família `OutputCentrePreviewViewModel` (núcleo)

Pré-visualização do resultado antes de gravar.

#### `PaintStudio.ViewModel.__IOutputCentrePreviewViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020001ba`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OutputCentreEntered` | adder | add_OutputCentreEntered(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OutputCentreEntered`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OutputCentreEntered` | remover | remove_OutputCentreEntered(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OutputCentreEntered`; quem o dispara é DESCONHECIDO |
| 3 | `add_OutputCentreExited` | adder | add_OutputCentreExited(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OutputCentreExited`; quem o dispara é DESCONHECIDO |
| 4 | `remove_OutputCentreExited` | remover | remove_OutputCentreExited(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OutputCentreExited`; quem o dispara é DESCONHECIDO |
| 5 | `get_CurrentFileTypeViewModel` | getter | get_CurrentFileTypeViewModel() : `PaintStudio.ViewModel.IOutputCentreFileViewModel` | acessor da propriedade `CurrentFileTypeViewModel` |
| 6 | `get_AvailableFileTypes` | getter | get_AvailableFileTypes() : `Windows.Foundation.Collections.IVector`1<class:1744>` | acessor da propriedade `AvailableFileTypes` |
| 7 | `get_SelectedFileType` | getter | get_SelectedFileType() : `PaintStudio.ViewModel.SaveChoice` | acessor da propriedade `SelectedFileType` |
| 8 | `set_SelectedFileType` | setter | set_SelectedFileType(`PaintStudio.ViewModel.SaveChoice`) | acessor da propriedade `SelectedFileType` |
| 9 | `get_KeyMappings` | getter | get_KeyMappings() : `Windows.Foundation.Collections.IObservableVector`1<class:340>` | acessor da propriedade `KeyMappings` |
| 10 | `get_OutputInformation` | getter | get_OutputInformation() : `Windows.Foundation.Collections.IObservableVector`1<class:220>` | acessor da propriedade `OutputInformation` |
| 11 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 12 | `get_SaveCommand` | getter | get_SaveCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `SaveCommand` |
| 13 | `get_CancelCommand` | getter | get_CancelCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `CancelCommand` |
| 14 | `get_GoToAdjustAngleAndFramingPageCommand` | getter | get_GoToAdjustAngleAndFramingPageCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `GoToAdjustAngleAndFramingPageCommand` |
| 15 | `get_IsLoadingAnimationCompleted` | getter | get_IsLoadingAnimationCompleted() : `bool` | acessor da propriedade `IsLoadingAnimationCompleted` |
| 16 | `set_IsLoadingAnimationCompleted` | setter | set_IsLoadingAnimationCompleted(`bool`) | acessor da propriedade `IsLoadingAnimationCompleted` |
| 17 | `get_HasDoneFirstLoad` | getter | get_HasDoneFirstLoad() : `bool` | acessor da propriedade `HasDoneFirstLoad` |
| 18 | `set_HasDoneFirstLoad` | setter | set_HasDoneFirstLoad(`bool`) | acessor da propriedade `HasDoneFirstLoad` |
| 19 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`, `bool`) | finalidade DESCONHECIDO |
| 20 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IOutputCentrePreviewViewModelProtectedNonVirtuals`

interface, núcleo. Token `0x020001bb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IOutputCentrePreviewViewModelProtectedFactory`

interface, núcleo. Token `0x020001bc`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.OutputCentrePreviewViewModel`

classe, núcleo. Token `0x020001bd`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IOutputCentrePreviewViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IOutputCentrePreviewViewModelProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OutputCentreEntered` | adder | add_OutputCentreEntered(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OutputCentreEntered`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OutputCentreEntered` | remover | remove_OutputCentreEntered(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OutputCentreEntered`; quem o dispara é DESCONHECIDO |
| 3 | `add_OutputCentreExited` | adder | add_OutputCentreExited(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OutputCentreExited`; quem o dispara é DESCONHECIDO |
| 4 | `remove_OutputCentreExited` | remover | remove_OutputCentreExited(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OutputCentreExited`; quem o dispara é DESCONHECIDO |
| 5 | `get_CurrentFileTypeViewModel` | getter | get_CurrentFileTypeViewModel() : `PaintStudio.ViewModel.IOutputCentreFileViewModel` | acessor da propriedade `CurrentFileTypeViewModel` |
| 6 | `get_AvailableFileTypes` | getter | get_AvailableFileTypes() : `Windows.Foundation.Collections.IVector`1<class:1744>` | acessor da propriedade `AvailableFileTypes` |
| 7 | `get_SelectedFileType` | getter | get_SelectedFileType() : `PaintStudio.ViewModel.SaveChoice` | acessor da propriedade `SelectedFileType` |
| 8 | `set_SelectedFileType` | setter | set_SelectedFileType(`PaintStudio.ViewModel.SaveChoice`) | acessor da propriedade `SelectedFileType` |
| 9 | `get_KeyMappings` | getter | get_KeyMappings() : `Windows.Foundation.Collections.IObservableVector`1<class:340>` | acessor da propriedade `KeyMappings` |
| 10 | `get_OutputInformation` | getter | get_OutputInformation() : `Windows.Foundation.Collections.IObservableVector`1<class:220>` | acessor da propriedade `OutputInformation` |
| 11 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 12 | `get_SaveCommand` | getter | get_SaveCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `SaveCommand` |
| 13 | `get_CancelCommand` | getter | get_CancelCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `CancelCommand` |
| 14 | `get_GoToAdjustAngleAndFramingPageCommand` | getter | get_GoToAdjustAngleAndFramingPageCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `GoToAdjustAngleAndFramingPageCommand` |
| 15 | `get_IsLoadingAnimationCompleted` | getter | get_IsLoadingAnimationCompleted() : `bool` | acessor da propriedade `IsLoadingAnimationCompleted` |
| 16 | `set_IsLoadingAnimationCompleted` | setter | set_IsLoadingAnimationCompleted(`bool`) | acessor da propriedade `IsLoadingAnimationCompleted` |
| 17 | `get_HasDoneFirstLoad` | getter | get_HasDoneFirstLoad() : `bool` | acessor da propriedade `HasDoneFirstLoad` |
| 18 | `set_HasDoneFirstLoad` | setter | set_HasDoneFirstLoad(`bool`) | acessor da propriedade `HasDoneFirstLoad` |
| 19 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`, `bool`) | finalidade DESCONHECIDO |
| 20 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |

### Família `OutputCentreVideoViewModel` (núcleo)

Pré-visualização de um vídeo com animação da câmara. Fala com `AnimationService`, `Camera.ICameraService`, `ICanvasService`, `IDocumentManager`, `IEdpService`, `IFileManager` e `Quality.IQualitySettingsService`.

#### `PaintStudio.ViewModel.__IOutputCentreVideoViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001c5`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IOutputCentreVideoViewModelFactory`

interface, núcleo. Token `0x020001c6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.ICanvasService`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `CoreEngine.IFileManager`, `CoreEngine.Camera.ICameraService`, `CoreEngine.Quality.IQualitySettingsService`, `Configuration.IManager`, `CoreEngine.IEdpService`, `CoreEngine.IDocumentManager`, `CoreEngine.AnimationService`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.ILoadingViewModel`, `CommonUtils.ApplicationSettingsContainer`, `PaintStudio.ViewModel.VideoExportViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.OutputCentreVideoViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.OutputCentreVideoViewModel`

classe, núcleo. Token `0x020001c7`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IOutputCentreFileViewModel`, `PaintStudio.ViewModel.__IOutputCentreVideoViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.ICanvasService`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `CoreEngine.IFileManager`, `CoreEngine.Camera.ICameraService`, `CoreEngine.Quality.IQualitySettingsService`, `Configuration.IManager`, `CoreEngine.IEdpService`, `CoreEngine.IDocumentManager`, `CoreEngine.AnimationService`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.ILoadingViewModel`, `CommonUtils.ApplicationSettingsContainer`, `PaintStudio.ViewModel.VideoExportViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `add_ShowLoadingAnimation` | adder | add_ShowLoadingAnimation(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 3 | `remove_ShowLoadingAnimation` | remover | remove_ShowLoadingAnimation(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 4 | `add_HideLoadingAnimation` | adder | add_HideLoadingAnimation(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HideLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 5 | `remove_HideLoadingAnimation` | remover | remove_HideLoadingAnimation(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HideLoadingAnimation`; quem o dispara é DESCONHECIDO |
| 6 | `add_OnExportCancelled` | adder | add_OnExportCancelled(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnExportCancelled`; quem o dispara é DESCONHECIDO |
| 7 | `remove_OnExportCancelled` | remover | remove_OnExportCancelled(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnExportCancelled`; quem o dispara é DESCONHECIDO |
| 8 | `get_OutputInformation` | getter | get_OutputInformation() : `Windows.Foundation.Collections.IObservableVector`1<class:220>` | acessor da propriedade `OutputInformation` |
| 9 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 10 | `get_ViewportTemplateKey` | getter | get_ViewportTemplateKey() : `string` | acessor da propriedade `ViewportTemplateKey` |
| 11 | `get_ImageSource` | getter | get_ImageSource() : `Windows.UI.Xaml.Media.ImageSource` | acessor da propriedade `ImageSource` |
| 12 | `get_WidthLogical` | getter | get_WidthLogical() : `r4` | acessor da propriedade `WidthLogical` |
| 13 | `get_HeightLogical` | getter | get_HeightLogical() : `r4` | acessor da propriedade `HeightLogical` |
| 14 | `get_ShouldDisableSidebarOnLoading` | getter | get_ShouldDisableSidebarOnLoading() : `bool` | acessor da propriedade `ShouldDisableSidebarOnLoading` |
| 15 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 16 | `SetFileExtension` | metodo | SetFileExtension(`string`) | finalidade DESCONHECIDO |
| 17 | `OnNavigatedTo` | metodo | OnNavigatedTo(`object`, `bool`, `bool`) | finalidade DESCONHECIDO |
| 18 | `OnNavigatedFrom` | metodo | OnNavigatedFrom(`object`) | finalidade DESCONHECIDO |
| 19 | `Save` | metodo | Save() | INFERIDO pelo nome: operação de gravação |
| 20 | `Cancel` | metodo | Cancel() | INFERIDO pelo nome: operação de cancelamento |

### Família `PaintSessionViewModel` (núcleo)

Sessão de pintura: nome, cena eformas de ficheiro. Recebe `CoreEngine.ISession` e `ISessionMutexReleaseToken`.

#### `PaintStudio.ViewModel.IPaintSessionViewModel`

interface, núcleo. Token `0x0200017b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_SessionOpened` | adder | add_SessionOpened(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SessionOpened`; quem o dispara é DESCONHECIDO |
| 2 | `remove_SessionOpened` | remover | remove_SessionOpened(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SessionOpened`; quem o dispara é DESCONHECIDO |
| 3 | `add_SessionOpenStarted` | adder | add_SessionOpenStarted(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SessionOpenStarted`; quem o dispara é DESCONHECIDO |
| 4 | `remove_SessionOpenStarted` | remover | remove_SessionOpenStarted(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SessionOpenStarted`; quem o dispara é DESCONHECIDO |
| 5 | `add_CloseFileMenuRequested` | adder | add_CloseFileMenuRequested(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CloseFileMenuRequested`; quem o dispara é DESCONHECIDO |
| 6 | `remove_CloseFileMenuRequested` | remover | remove_CloseFileMenuRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CloseFileMenuRequested`; quem o dispara é DESCONHECIDO |
| 7 | `get_SessionName` | getter | get_SessionName() : `string` | acessor da propriedade `SessionName` |
| 8 | `set_SessionName` | setter | set_SessionName(`string`) | acessor da propriedade `SessionName` |
| 9 | `get_SessionTimeStampString` | getter | get_SessionTimeStampString() : `string` | acessor da propriedade `SessionTimeStampString` |
| 10 | `get_Path` | getter | get_Path() : `string` | acessor da propriedade `Path` |
| 11 | `get_CaptureUri` | getter | get_CaptureUri() : `Windows.Foundation.Uri` | acessor da propriedade `CaptureUri` |
| 12 | `get_OpenSessionCommand` | getter | get_OpenSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OpenSessionCommand` |
| 13 | `get_DeleteSessionCommand` | getter | get_DeleteSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DeleteSessionCommand` |
| 14 | `get_ConfirmNameChangedCommand` | getter | get_ConfirmNameChangedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ConfirmNameChangedCommand` |
| 15 | `get_RightClickOpenSessionCommand` | getter | get_RightClickOpenSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickOpenSessionCommand` |
| 16 | `get_RightClickDeleteSessionCommand` | getter | get_RightClickDeleteSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickDeleteSessionCommand` |
| 17 | `get_RightClickSaveSessionCommand` | getter | get_RightClickSaveSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickSaveSessionCommand` |
| 18 | `get_IsRecovered` | getter | get_IsRecovered() : `bool` | acessor da propriedade `IsRecovered` |
| 19 | `set_IsRecovered` | setter | set_IsRecovered(`bool`) | acessor da propriedade `IsRecovered` |
| 20 | `GetSession` | metodo | GetSession() : `CoreEngine.ISession` | finalidade DESCONHECIDO |
| 21 | `OpenSession` | metodo | OpenSession(`CoreEngine.ISessionMutexReleaseToken`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |

#### `PaintStudio.ViewModel.__IPaintSessionViewModelProtectedVirtuals`

interface, núcleo. Token `0x02000247`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.PaintSessionViewModel`

classe, núcleo. Token `0x02000248`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IPaintSessionViewModel`, `PaintStudio.ViewModel.__IPaintSessionViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_SessionOpened` | adder | add_SessionOpened(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SessionOpened`; quem o dispara é DESCONHECIDO |
| 2 | `remove_SessionOpened` | remover | remove_SessionOpened(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SessionOpened`; quem o dispara é DESCONHECIDO |
| 3 | `add_SessionOpenStarted` | adder | add_SessionOpenStarted(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SessionOpenStarted`; quem o dispara é DESCONHECIDO |
| 4 | `remove_SessionOpenStarted` | remover | remove_SessionOpenStarted(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SessionOpenStarted`; quem o dispara é DESCONHECIDO |
| 5 | `add_CloseFileMenuRequested` | adder | add_CloseFileMenuRequested(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CloseFileMenuRequested`; quem o dispara é DESCONHECIDO |
| 6 | `remove_CloseFileMenuRequested` | remover | remove_CloseFileMenuRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CloseFileMenuRequested`; quem o dispara é DESCONHECIDO |
| 7 | `get_SessionName` | getter | get_SessionName() : `string` | acessor da propriedade `SessionName` |
| 8 | `set_SessionName` | setter | set_SessionName(`string`) | acessor da propriedade `SessionName` |
| 9 | `get_SessionTimeStampString` | getter | get_SessionTimeStampString() : `string` | acessor da propriedade `SessionTimeStampString` |
| 10 | `get_Path` | getter | get_Path() : `string` | acessor da propriedade `Path` |
| 11 | `get_CaptureUri` | getter | get_CaptureUri() : `Windows.Foundation.Uri` | acessor da propriedade `CaptureUri` |
| 12 | `get_OpenSessionCommand` | getter | get_OpenSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OpenSessionCommand` |
| 13 | `get_DeleteSessionCommand` | getter | get_DeleteSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DeleteSessionCommand` |
| 14 | `get_ConfirmNameChangedCommand` | getter | get_ConfirmNameChangedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ConfirmNameChangedCommand` |
| 15 | `get_RightClickOpenSessionCommand` | getter | get_RightClickOpenSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickOpenSessionCommand` |
| 16 | `get_RightClickDeleteSessionCommand` | getter | get_RightClickDeleteSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickDeleteSessionCommand` |
| 17 | `get_RightClickSaveSessionCommand` | getter | get_RightClickSaveSessionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickSaveSessionCommand` |
| 18 | `get_IsRecovered` | getter | get_IsRecovered() : `bool` | acessor da propriedade `IsRecovered` |
| 19 | `set_IsRecovered` | setter | set_IsRecovered(`bool`) | acessor da propriedade `IsRecovered` |
| 20 | `GetSession` | metodo | GetSession() : `CoreEngine.ISession` | finalidade DESCONHECIDO |
| 21 | `OpenSession` | metodo | OpenSession(`CoreEngine.ISessionMutexReleaseToken`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 22 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `PathEditorViewModel` (núcleo)

Editor de trajetos. Recebe `CoreEngine.IPathEditorWrapper` e `IAppStateTracker`.

#### `PaintStudio.ViewModel.__IPathEditorViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020001ca`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PathPoints` | getter | get_PathPoints() : `Windows.Foundation.Collections.IObservableVector`1<object>` | acessor da propriedade `PathPoints` |

#### `PaintStudio.ViewModel.__IPathEditorViewModelFactory`

interface, núcleo. Token `0x020001cb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IPathEditorWrapper`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.PathEditorViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.PathEditorViewModel`

classe, núcleo. Token `0x020001cc`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IPathEditorViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IPathEditorWrapper`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_PathPoints` | getter | get_PathPoints() : `Windows.Foundation.Collections.IObservableVector`1<object>` | acessor da propriedade `PathPoints` |
| 3 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `PathPointViewModel` (núcleo)

Ponto de um traço. Recebe `CoreEngine.IPathEditorWrapper` e `IAppStateTracker`, e publica `ProjectionMatrix` e os comandos de pressão, deslocamento e libertação.

#### `PaintStudio.ViewModel.__IPathPointViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000005`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_PointIndex` | getter | get_PointIndex() : `u4` | acessor da propriedade `PointIndex` |
| 2 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 3 | `set_ProjectionMatrix` | setter | set_ProjectionMatrix(`Windows.UI.Xaml.Media.Media3D.Matrix3D`) | acessor da propriedade `ProjectionMatrix` |
| 4 | `get_Selected` | getter | get_Selected() : `bool` | acessor da propriedade `Selected` |
| 5 | `set_Selected` | setter | set_Selected(`bool`) | acessor da propriedade `Selected` |
| 6 | `get_ClockFill` | getter | get_ClockFill() : `r4` | acessor da propriedade `ClockFill` |
| 7 | `get_PathPointPressedCommand` | getter | get_PathPointPressedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PathPointPressedCommand` |
| 8 | `get_PathPointMovedCommand` | getter | get_PathPointMovedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PathPointMovedCommand` |
| 9 | `get_PathPointReleasedCommand` | getter | get_PathPointReleasedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PathPointReleasedCommand` |
| 10 | `SetPointInvalid` | metodo | SetPointInvalid() | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IPathPointViewModelFactory`

interface, núcleo. Token `0x02000006`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`u4`, `CoreEngine.IPathEditorWrapper`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.PathPointViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.PathPointViewModel`

classe, núcleo. Token `0x02000007`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IPathPointViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`u4`, `CoreEngine.IPathEditorWrapper`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_PointIndex` | getter | get_PointIndex() : `u4` | acessor da propriedade `PointIndex` |
| 3 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 4 | `set_ProjectionMatrix` | setter | set_ProjectionMatrix(`Windows.UI.Xaml.Media.Media3D.Matrix3D`) | acessor da propriedade `ProjectionMatrix` |
| 5 | `get_Selected` | getter | get_Selected() : `bool` | acessor da propriedade `Selected` |
| 6 | `set_Selected` | setter | set_Selected(`bool`) | acessor da propriedade `Selected` |
| 7 | `get_ClockFill` | getter | get_ClockFill() : `r4` | acessor da propriedade `ClockFill` |
| 8 | `get_PathPointPressedCommand` | getter | get_PathPointPressedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PathPointPressedCommand` |
| 9 | `get_PathPointMovedCommand` | getter | get_PathPointMovedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PathPointMovedCommand` |
| 10 | `get_PathPointReleasedCommand` | getter | get_PathPointReleasedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PathPointReleasedCommand` |
| 11 | `SetPointInvalid` | metodo | SetPointInvalid() | finalidade DESCONHECIDO |
| 12 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `PointClickTool` (núcleo)

Capacidade de ferramenta que reage a um clique com um ponto.

#### `PaintStudio.ViewModel.IPointClickTool`

interface, núcleo. Token `0x0200010c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `Interact` | metodo | Interact(`Windows.Foundation.Point`) | finalidade DESCONHECIDO |

### Família `PresetStickerToolViewModel` (núcleo)

Ferramenta de stickers de preset.

#### `PaintStudio.ViewModel.__IPresetStickerToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000204`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.PresetStickerToolViewModel`

classe, núcleo. Token `0x02000205`. Estende `PaintStudio.ViewModel.StickerToolViewModel`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IPresetStickerToolViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `QualitySettingsViewModel` (núcleo)

Qualidade de renderização da cena, lida e escrita através de `OutputCentreVideoViewModel` e de `CoreEngine.Quality.IQualitySettingsService`.

#### `PaintStudio.ViewModel.IQualitySettingsViewModel`

interface, núcleo. Token `0x0200024f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_QualityLevel` | getter | get_QualityLevel() : `i4` | acessor da propriedade `QualityLevel` |
| 2 | `set_QualityLevel` | setter | set_QualityLevel(`i4`) | acessor da propriedade `QualityLevel` |
| 3 | `get_RecommendedQualityLevel` | getter | get_RecommendedQualityLevel() : `i4` | acessor da propriedade `RecommendedQualityLevel` |
| 4 | `get_QualityText` | getter | get_QualityText() : `string` | acessor da propriedade `QualityText` |
| 5 | `set_Smooth3DFiltering` | setter | set_Smooth3DFiltering(`bool`) | acessor da propriedade `Smooth3DFiltering` |
| 6 | `get_Smooth3DFiltering` | getter | get_Smooth3DFiltering() : `bool` | acessor da propriedade `Smooth3DFiltering` |
| 7 | `get_Smooth3DAvailable` | getter | get_Smooth3DAvailable() : `bool` | acessor da propriedade `Smooth3DAvailable` |

#### `PaintStudio.ViewModel.__IQualitySettingsViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000250`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.QualitySettingsViewModel`

classe, núcleo. Token `0x02000251`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IQualitySettingsViewModel`, `PaintStudio.ViewModel.__IQualitySettingsViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_QualityLevel` | getter | get_QualityLevel() : `i4` | acessor da propriedade `QualityLevel` |
| 2 | `set_QualityLevel` | setter | set_QualityLevel(`i4`) | acessor da propriedade `QualityLevel` |
| 3 | `get_RecommendedQualityLevel` | getter | get_RecommendedQualityLevel() : `i4` | acessor da propriedade `RecommendedQualityLevel` |
| 4 | `get_QualityText` | getter | get_QualityText() : `string` | acessor da propriedade `QualityText` |
| 5 | `set_Smooth3DFiltering` | setter | set_Smooth3DFiltering(`bool`) | acessor da propriedade `Smooth3DFiltering` |
| 6 | `get_Smooth3DFiltering` | getter | get_Smooth3DFiltering() : `bool` | acessor da propriedade `Smooth3DFiltering` |
| 7 | `get_Smooth3DAvailable` | getter | get_Smooth3DAvailable() : `bool` | acessor da propriedade `Smooth3DAvailable` |

### Família `SaveCategoryViewModel` (núcleo)

Ecrã de escolha de destino de gravação, com a lista de botões de formato.

#### `PaintStudio.ViewModel.__ISaveCategoryViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000029`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_Subtitle` | getter | get_Subtitle() : `string` | acessor da propriedade `Subtitle` |
| 3 | `get_Buttons` | getter | get_Buttons() : `Windows.Foundation.Collections.IVector`1<class:120>` | acessor da propriedade `Buttons` |

#### `PaintStudio.ViewModel.__ISaveCategoryViewModelFactory`

interface, núcleo. Token `0x0200002a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:120>`) : `PaintStudio.ViewModel.SaveCategoryViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SaveCategoryViewModel`

classe, núcleo. Token `0x0200002b`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__ISaveCategoryViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:120>`) | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_Subtitle` | getter | get_Subtitle() : `string` | acessor da propriedade `Subtitle` |
| 4 | `get_Buttons` | getter | get_Buttons() : `Windows.Foundation.Collections.IVector`1<class:120>` | acessor da propriedade `Buttons` |

### Família `SaveChoice` (núcleo)

Escolha de formato e qualidade na gravação. É uma das poucas classes utilitárias sem base no próprio assembly.

#### `PaintStudio.ViewModel.__ISaveChoicePublicNonVirtuals`

interface, núcleo. Token `0x020001b2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 2 | `get_AutomationID` | getter | get_AutomationID() : `string` | acessor da propriedade `AutomationID` |
| 3 | `get_IsLastItemInList` | getter | get_IsLastItemInList() : `bool` | acessor da propriedade `IsLastItemInList` |
| 4 | `get_Extensions` | getter | get_Extensions() : `Windows.Foundation.Collections.IVector`1<string>` | acessor da propriedade `Extensions` |
| 5 | `get_FileType` | getter | get_FileType() : `PaintStudio.ViewModel.OutputCentreContentType` | acessor da propriedade `FileType` |

#### `PaintStudio.ViewModel.__ISaveChoiceFactory`

interface, núcleo. Token `0x020001b3`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.Foundation.Collections.IVector`1<string>`, `PaintStudio.ViewModel.OutputCentreContentType`, `bool`, `string`) : `PaintStudio.ViewModel.SaveChoice` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SaveChoice`

classe, núcleo. Token `0x020001b4`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__ISaveChoicePublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `Windows.Foundation.Collections.IVector`1<string>`, `PaintStudio.ViewModel.OutputCentreContentType`, `bool`, `string`) | construtor |
| 2 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 3 | `get_AutomationID` | getter | get_AutomationID() : `string` | acessor da propriedade `AutomationID` |
| 4 | `get_IsLastItemInList` | getter | get_IsLastItemInList() : `bool` | acessor da propriedade `IsLastItemInList` |
| 5 | `get_Extensions` | getter | get_Extensions() : `Windows.Foundation.Collections.IVector`1<string>` | acessor da propriedade `Extensions` |
| 6 | `get_FileType` | getter | get_FileType() : `PaintStudio.ViewModel.OutputCentreContentType` | acessor da propriedade `FileType` |

### Família `ScalableManipulationTool` (núcleo)

Capacidade de ferramenta que manipula com escala.

#### `PaintStudio.ViewModel.IScalableManipulationTool`

interface, núcleo. Token `0x0200010d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `IncreaseSize` | metodo | IncreaseSize() | finalidade DESCONHECIDO |
| 2 | `DecreaseSize` | metodo | DecreaseSize() | finalidade DESCONHECIDO |

### Família `SceneTool` (núcleo)

Ferramenta de cena. Recebe `CoreEngine.IHelpService` e `ISceneEnvService`.

#### `PaintStudio.ViewModel.__ISceneToolPublicNonVirtuals`

interface, núcleo. Token `0x02000209`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ISceneToolFactory`

interface, núcleo. Token `0x0200020a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.ISceneEnvService`, `Configuration.IManager`, `PaintStudio.ViewModel.IFilterViewModel`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.ILightingViewModel`) : `PaintStudio.ViewModel.SceneTool` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SceneTool`

classe, núcleo. Token `0x0200020b`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__ISceneToolPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.ISceneEnvService`, `Configuration.IManager`, `PaintStudio.ViewModel.IFilterViewModel`, `CoreEngine.IHelpService`, `PaintStudio.ViewModel.ILightingViewModel`) | construtor |
| 2 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 3 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 4 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 5 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 6 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `SelectableColorPalette` (núcleo)

Paleta de cores selecionável. Recebe `CoreEngine.IMaterialPreviewGenerator` e `IAppStateTracker`.

#### `PaintStudio.ViewModel.ISelectableColorPalette`

interface, núcleo. Token `0x020000bf`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Palette` | getter | get_Palette() : `PaintStudio.ViewModel.IColorPaletteViewModel` | acessor da propriedade `Palette` |
| 2 | `get_MaterialPreview` | getter | get_MaterialPreview() : `Windows.UI.Xaml.Media.Imaging.SurfaceImageSource` | acessor da propriedade `MaterialPreview` |
| 3 | `set_MaterialPreview` | setter | set_MaterialPreview(`Windows.UI.Xaml.Media.Imaging.SurfaceImageSource`) | acessor da propriedade `MaterialPreview` |
| 4 | `get_AvailableMaterials` | getter | get_AvailableMaterials() : `Windows.Foundation.Collections.IVector`1<class:784>` | acessor da propriedade `AvailableMaterials` |
| 5 | `get_SelectedMaterial` | getter | get_SelectedMaterial() : `PaintStudio.ViewModel.IMaterialViewModel` | acessor da propriedade `SelectedMaterial` |
| 6 | `get_SelectedMaterialIndex` | getter | get_SelectedMaterialIndex() : `i4` | acessor da propriedade `SelectedMaterialIndex` |
| 7 | `set_SelectedMaterialIndex` | setter | set_SelectedMaterialIndex(`i4`) | acessor da propriedade `SelectedMaterialIndex` |
| 8 | `get_MaterialsEnabled` | getter | get_MaterialsEnabled() : `bool` | acessor da propriedade `MaterialsEnabled` |
| 9 | `set_MaterialsEnabled` | setter | set_MaterialsEnabled(`bool`) | acessor da propriedade `MaterialsEnabled` |
| 10 | `get_SelectedColor` | getter | get_SelectedColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `SelectedColor` |
| 11 | `set_SelectedColor` | setter | set_SelectedColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `SelectedColor` |
| 12 | `get_SelectedColorIndex` | getter | get_SelectedColorIndex() : `i4` | acessor da propriedade `SelectedColorIndex` |
| 13 | `set_SelectedColorIndex` | setter | set_SelectedColorIndex(`i4`) | acessor da propriedade `SelectedColorIndex` |
| 14 | `get_CurrentCustomColor` | getter | get_CurrentCustomColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `CurrentCustomColor` |
| 15 | `set_CurrentCustomColor` | setter | set_CurrentCustomColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `CurrentCustomColor` |
| 16 | `get_CurrentDefaultColor` | getter | get_CurrentDefaultColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `CurrentDefaultColor` |
| 17 | `set_CurrentDefaultColor` | setter | set_CurrentDefaultColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `CurrentDefaultColor` |
| 18 | `get_DialSelectedColor` | getter | get_DialSelectedColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `DialSelectedColor` |
| 19 | `set_DialSelectedColor` | setter | set_DialSelectedColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `DialSelectedColor` |
| 20 | `get_AddCustomColorCommand` | getter | get_AddCustomColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `AddCustomColorCommand` |
| 21 | `get_EditCustomColorCommand` | getter | get_EditCustomColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `EditCustomColorCommand` |
| 22 | `get_EditSelectedColorCommand` | getter | get_EditSelectedColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `EditSelectedColorCommand` |
| 23 | `GetConvertedDiffuse` | metodo | GetConvertedDiffuse() : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 24 | `GetConvertedSpecular` | metodo | GetConvertedSpecular() : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 25 | `SetColorAndMaterial` | metodo | SetColorAndMaterial(`PaintStudio.ViewModel.ColorViewModel`, `PaintStudio.ViewModel.IMaterialViewModel`) | finalidade DESCONHECIDO |
| 26 | `add_SelectedColorChanged` | adder | add_SelectedColorChanged(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedColorChanged`; quem o dispara é DESCONHECIDO |
| 27 | `remove_SelectedColorChanged` | remover | remove_SelectedColorChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedColorChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__ISelectableColorPaletteProtectedVirtuals`

interface, núcleo. Token `0x02000140`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ISelectableColorPaletteFactory`

interface, núcleo. Token `0x02000141`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.IColorPaletteViewModel`, `PaintStudio.ViewModel.ColorViewModel`, `PaintStudio.ViewModel.IHsvColorPickerViewModel`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.ApplicationSettingsContainer`, `bool`) : `PaintStudio.ViewModel.SelectableColorPalette` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.IColorPaletteViewModel`, `PaintStudio.ViewModel.ColorViewModel`, `PaintStudio.ViewModel.IHsvColorPickerViewModel`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.ApplicationSettingsContainer`, `CoreEngine.IMaterialPreviewGenerator`, `Windows.Foundation.Collections.IVector`1<class:784>`, `bool`) : `PaintStudio.ViewModel.SelectableColorPalette` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SelectableColorPalette`

classe, núcleo. Token `0x02000142`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.ISelectableColorPalette`, `PaintStudio.ViewModel.__ISelectableColorPaletteProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.IColorPaletteViewModel`, `PaintStudio.ViewModel.ColorViewModel`, `PaintStudio.ViewModel.IHsvColorPickerViewModel`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.ApplicationSettingsContainer`, `CoreEngine.IMaterialPreviewGenerator`, `Windows.Foundation.Collections.IVector`1<class:784>`, `bool`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.IColorPaletteViewModel`, `PaintStudio.ViewModel.ColorViewModel`, `PaintStudio.ViewModel.IHsvColorPickerViewModel`, `CoreEngine.IAppStateTracker`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.ApplicationSettingsContainer`, `bool`) | construtor |
| 3 | `get_Palette` | getter | get_Palette() : `PaintStudio.ViewModel.IColorPaletteViewModel` | acessor da propriedade `Palette` |
| 4 | `get_MaterialPreview` | getter | get_MaterialPreview() : `Windows.UI.Xaml.Media.Imaging.SurfaceImageSource` | acessor da propriedade `MaterialPreview` |
| 5 | `set_MaterialPreview` | setter | set_MaterialPreview(`Windows.UI.Xaml.Media.Imaging.SurfaceImageSource`) | acessor da propriedade `MaterialPreview` |
| 6 | `get_AvailableMaterials` | getter | get_AvailableMaterials() : `Windows.Foundation.Collections.IVector`1<class:784>` | acessor da propriedade `AvailableMaterials` |
| 7 | `get_SelectedMaterial` | getter | get_SelectedMaterial() : `PaintStudio.ViewModel.IMaterialViewModel` | acessor da propriedade `SelectedMaterial` |
| 8 | `get_SelectedMaterialIndex` | getter | get_SelectedMaterialIndex() : `i4` | acessor da propriedade `SelectedMaterialIndex` |
| 9 | `set_SelectedMaterialIndex` | setter | set_SelectedMaterialIndex(`i4`) | acessor da propriedade `SelectedMaterialIndex` |
| 10 | `get_MaterialsEnabled` | getter | get_MaterialsEnabled() : `bool` | acessor da propriedade `MaterialsEnabled` |
| 11 | `set_MaterialsEnabled` | setter | set_MaterialsEnabled(`bool`) | acessor da propriedade `MaterialsEnabled` |
| 12 | `get_SelectedColor` | getter | get_SelectedColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `SelectedColor` |
| 13 | `set_SelectedColor` | setter | set_SelectedColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `SelectedColor` |
| 14 | `get_DialSelectedColor` | getter | get_DialSelectedColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `DialSelectedColor` |
| 15 | `set_DialSelectedColor` | setter | set_DialSelectedColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `DialSelectedColor` |
| 16 | `get_SelectedColorIndex` | getter | get_SelectedColorIndex() : `i4` | acessor da propriedade `SelectedColorIndex` |
| 17 | `set_SelectedColorIndex` | setter | set_SelectedColorIndex(`i4`) | acessor da propriedade `SelectedColorIndex` |
| 18 | `get_CurrentCustomColor` | getter | get_CurrentCustomColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `CurrentCustomColor` |
| 19 | `set_CurrentCustomColor` | setter | set_CurrentCustomColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `CurrentCustomColor` |
| 20 | `get_CurrentDefaultColor` | getter | get_CurrentDefaultColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `CurrentDefaultColor` |
| 21 | `set_CurrentDefaultColor` | setter | set_CurrentDefaultColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `CurrentDefaultColor` |
| 22 | `get_AddCustomColorCommand` | getter | get_AddCustomColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `AddCustomColorCommand` |
| 23 | `get_EditCustomColorCommand` | getter | get_EditCustomColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `EditCustomColorCommand` |
| 24 | `get_EditSelectedColorCommand` | getter | get_EditSelectedColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `EditSelectedColorCommand` |
| 25 | `SetColorAndMaterial` | metodo | SetColorAndMaterial(`PaintStudio.ViewModel.ColorViewModel`, `PaintStudio.ViewModel.IMaterialViewModel`) | finalidade DESCONHECIDO |
| 26 | `add_SelectedColorChanged` | adder | add_SelectedColorChanged(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedColorChanged`; quem o dispara é DESCONHECIDO |
| 27 | `remove_SelectedColorChanged` | remover | remove_SelectedColorChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedColorChanged`; quem o dispara é DESCONHECIDO |
| 28 | `GetConvertedDiffuse` | metodo | GetConvertedDiffuse() : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 29 | `GetConvertedSpecular` | metodo | GetConvertedSpecular() : `Windows.UI.Color` | finalidade DESCONHECIDO |

### Família `SelectedActivityChangedHandler` (núcleo)

Delegado que sinaliza uma mudança de `CoreEngine.ActivityType`.

#### `PaintStudio.ViewModel.SelectedActivityChangedHandler`

delegado, núcleo. Token `0x02000225`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CoreEngine.ActivityType`) | INFERIDO pelo nome: operação de invocação |

### Família `SelectionTool` (núcleo)

Ferramenta de seleção. Recebe `Camera.ICameraService`, `IAppStateTracker`, `ISelectionService` e `ISelectionTool`.

#### `PaintStudio.ViewModel.ISelectionTool`

interface, núcleo. Token `0x02000172`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SelectPointCommand` | getter | get_SelectPointCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectPointCommand` |
| 2 | `get_SelectMarqueeCommand` | getter | get_SelectMarqueeCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectMarqueeCommand` |
| 3 | `get_SelectAllCommand` | getter | get_SelectAllCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectAllCommand` |
| 4 | `get_RightClickSelectAllCommand` | getter | get_RightClickSelectAllCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickSelectAllCommand` |
| 5 | `get_SelectCanvasCommand` | getter | get_SelectCanvasCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectCanvasCommand` |
| 6 | `get_BeginSelectionCommand` | getter | get_BeginSelectionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `BeginSelectionCommand` |
| 7 | `get_ResetSelectionCommand` | getter | get_ResetSelectionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetSelectionCommand` |
| 8 | `get_SelectionUpdatedCommand` | getter | get_SelectionUpdatedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectionUpdatedCommand` |
| 9 | `get_MultiselectModeEnabled` | getter | get_MultiselectModeEnabled() : `bool` | acessor da propriedade `MultiselectModeEnabled` |
| 10 | `set_MultiselectModeEnabled` | setter | set_MultiselectModeEnabled(`bool`) | acessor da propriedade `MultiselectModeEnabled` |
| 11 | `get_CurrentlySelecting` | getter | get_CurrentlySelecting() : `bool` | acessor da propriedade `CurrentlySelecting` |
| 12 | `set_CurrentlySelecting` | setter | set_CurrentlySelecting(`bool`) | acessor da propriedade `CurrentlySelecting` |
| 13 | `get_IsEditInFreeview` | getter | get_IsEditInFreeview() : `bool` | acessor da propriedade `IsEditInFreeview` |
| 14 | `get_WidthString` | getter | get_WidthString() : `string` | acessor da propriedade `WidthString` |
| 15 | `get_HeightString` | getter | get_HeightString() : `string` | acessor da propriedade `HeightString` |
| 16 | `ResetSelection` | metodo | ResetSelection() | INFERIDO pelo nome: operação de reposição |
| 17 | `add_MultiselectModeChanged` | adder | add_MultiselectModeChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MultiselectModeChanged`; quem o dispara é DESCONHECIDO |
| 18 | `remove_MultiselectModeChanged` | remover | remove_MultiselectModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MultiselectModeChanged`; quem o dispara é DESCONHECIDO |
| 19 | `add_OnMarqueeSelectionFinished` | adder | add_OnMarqueeSelectionFinished(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnMarqueeSelectionFinished`; quem o dispara é DESCONHECIDO |
| 20 | `remove_OnMarqueeSelectionFinished` | remover | remove_OnMarqueeSelectionFinished(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnMarqueeSelectionFinished`; quem o dispara é DESCONHECIDO |
| 21 | `add_OnSelectionActiveChanged` | adder | add_OnSelectionActiveChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnSelectionActiveChanged`; quem o dispara é DESCONHECIDO |
| 22 | `remove_OnSelectionActiveChanged` | remover | remove_OnSelectionActiveChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnSelectionActiveChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__ISelectionToolProtectedVirtuals`

interface, núcleo. Token `0x0200020c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ISelectionToolFactory`

interface, núcleo. Token `0x0200020d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.ISelectionTool`, `CoreEngine.Camera.ICameraService`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `CoreEngine.ISelectionService`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.SelectionTool` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SelectionTool`

classe, núcleo. Token `0x0200020e`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ISelectionTool`, `PaintStudio.ViewModel.__ISelectionToolProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ToolType`, `string`, `string`, `string`, `string`, `PaintStudio.Cursors.CustomCursor`, `CoreEngine.ISelectionTool`, `CoreEngine.Camera.ICameraService`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `CoreEngine.ISelectionService`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 3 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 4 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 5 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 6 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 7 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 8 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 9 | `get_SelectPointCommand` | getter | get_SelectPointCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectPointCommand` |
| 10 | `get_SelectMarqueeCommand` | getter | get_SelectMarqueeCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectMarqueeCommand` |
| 11 | `get_SelectAllCommand` | getter | get_SelectAllCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectAllCommand` |
| 12 | `get_RightClickSelectAllCommand` | getter | get_RightClickSelectAllCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RightClickSelectAllCommand` |
| 13 | `get_SelectCanvasCommand` | getter | get_SelectCanvasCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectCanvasCommand` |
| 14 | `get_BeginSelectionCommand` | getter | get_BeginSelectionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `BeginSelectionCommand` |
| 15 | `get_ResetSelectionCommand` | getter | get_ResetSelectionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ResetSelectionCommand` |
| 16 | `get_SelectionUpdatedCommand` | getter | get_SelectionUpdatedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectionUpdatedCommand` |
| 17 | `get_WidthString` | getter | get_WidthString() : `string` | acessor da propriedade `WidthString` |
| 18 | `get_HeightString` | getter | get_HeightString() : `string` | acessor da propriedade `HeightString` |
| 19 | `get_MultiselectModeEnabled` | getter | get_MultiselectModeEnabled() : `bool` | acessor da propriedade `MultiselectModeEnabled` |
| 20 | `set_MultiselectModeEnabled` | setter | set_MultiselectModeEnabled(`bool`) | acessor da propriedade `MultiselectModeEnabled` |
| 21 | `get_CurrentlySelecting` | getter | get_CurrentlySelecting() : `bool` | acessor da propriedade `CurrentlySelecting` |
| 22 | `set_CurrentlySelecting` | setter | set_CurrentlySelecting(`bool`) | acessor da propriedade `CurrentlySelecting` |
| 23 | `get_IsEditInFreeview` | getter | get_IsEditInFreeview() : `bool` | acessor da propriedade `IsEditInFreeview` |
| 24 | `ResetSelection` | metodo | ResetSelection() | INFERIDO pelo nome: operação de reposição |
| 25 | `add_MultiselectModeChanged` | adder | add_MultiselectModeChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MultiselectModeChanged`; quem o dispara é DESCONHECIDO |
| 26 | `remove_MultiselectModeChanged` | remover | remove_MultiselectModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MultiselectModeChanged`; quem o dispara é DESCONHECIDO |
| 27 | `add_OnMarqueeSelectionFinished` | adder | add_OnMarqueeSelectionFinished(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnMarqueeSelectionFinished`; quem o dispara é DESCONHECIDO |
| 28 | `remove_OnMarqueeSelectionFinished` | remover | remove_OnMarqueeSelectionFinished(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnMarqueeSelectionFinished`; quem o dispara é DESCONHECIDO |
| 29 | `add_OnSelectionActiveChanged` | adder | add_OnSelectionActiveChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnSelectionActiveChanged`; quem o dispara é DESCONHECIDO |
| 30 | `remove_OnSelectionActiveChanged` | remover | remove_OnSelectionActiveChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnSelectionActiveChanged`; quem o dispara é DESCONHECIDO |
| 31 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `SelectionToolInvokerViewModel` (núcleo)

Invoca as operações de seleção e devolve o `CoreEngine.ActivityType` que ocorreu.

#### `PaintStudio.ViewModel.__ISelectionToolInvokerViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020001da`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `OnActivityUpdated` | metodo | OnActivityUpdated(`CoreEngine.ActivityType`) | finalidade DESCONHECIDO |
| 2 | `OnSelectionChanged` | metodo | OnSelectionChanged() | finalidade DESCONHECIDO |
| 3 | `OnCanvasVisibilityChanged` | metodo | OnCanvasVisibilityChanged(`bool`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__ISelectionToolInvokerViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001db`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.SelectionToolInvokerViewModel`

classe, núcleo. Token `0x020001dc`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.ISelectableInvokerViewModel`, `PaintStudio.ViewModel.__ISelectionToolInvokerViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__ISelectionToolInvokerViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Invoke` | getter | get_Invoke() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Invoke` |
| 2 | `get_IsActive` | getter | get_IsActive() : `bool` | acessor da propriedade `IsActive` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 5 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 6 | `add_IsActiveChanged` | adder | add_IsActiveChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 7 | `remove_IsActiveChanged` | remover | remove_IsActiveChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 8 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 9 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 10 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 11 | `OnActivityUpdated` | metodo | OnActivityUpdated(`CoreEngine.ActivityType`) | finalidade DESCONHECIDO |
| 12 | `OnSelectionChanged` | metodo | OnSelectionChanged() | finalidade DESCONHECIDO |
| 13 | `OnCanvasVisibilityChanged` | metodo | OnCanvasVisibilityChanged(`bool`) | finalidade DESCONHECIDO |

### Família `Shape3dToolViewModel` (núcleo)

Ferramenta que cria e edita formas 3D na cena. O motor é chamado por comando, não por parâmetro de assinatura.

#### `PaintStudio.ViewModel.__IShape3dToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200020f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `DrawDefaultShapeAtOrigin` | metodo | DrawDefaultShapeAtOrigin() | INFERIDO pelo nome: operação de desenho |
| 2 | `get_ManipulationAreaAnchor` | getter | get_ManipulationAreaAnchor() : `object` | acessor da propriedade `ManipulationAreaAnchor` |
| 3 | `set_ManipulationAreaAnchor` | setter | set_ManipulationAreaAnchor(`object`) | acessor da propriedade `ManipulationAreaAnchor` |

#### `PaintStudio.ViewModel.Shape3dToolViewModel`

classe, núcleo. Token `0x02000210`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICreateBoxSelectionTool`, `PaintStudio.ViewModel.__IShape3dToolViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 2 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 3 | `DrawDefaultShapeAtOrigin` | metodo | DrawDefaultShapeAtOrigin() | INFERIDO pelo nome: operação de desenho |
| 4 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 5 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 6 | `get_HasInitialSelection` | getter | get_HasInitialSelection() : `bool` | acessor da propriedade `HasInitialSelection` |
| 7 | `set_HasInitialSelection` | setter | set_HasInitialSelection(`bool`) | acessor da propriedade `HasInitialSelection` |
| 8 | `get_ShouldReset` | getter | get_ShouldReset() : `bool` | acessor da propriedade `ShouldReset` |
| 9 | `set_ShouldReset` | setter | set_ShouldReset(`bool`) | acessor da propriedade `ShouldReset` |
| 10 | `get_CurrentlySelecting` | getter | get_CurrentlySelecting() : `bool` | acessor da propriedade `CurrentlySelecting` |
| 11 | `set_CurrentlySelecting` | setter | set_CurrentlySelecting(`bool`) | acessor da propriedade `CurrentlySelecting` |
| 12 | `get_SupportsTapToSelect` | getter | get_SupportsTapToSelect() : `bool` | acessor da propriedade `SupportsTapToSelect` |
| 13 | `get_WasTapped` | getter | get_WasTapped() : `bool` | acessor da propriedade `WasTapped` |
| 14 | `set_WasTapped` | setter | set_WasTapped(`bool`) | acessor da propriedade `WasTapped` |
| 15 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 16 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 17 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 18 | `get_ManipulationAreaAnchor` | getter | get_ManipulationAreaAnchor() : `object` | acessor da propriedade `ManipulationAreaAnchor` |
| 19 | `set_ManipulationAreaAnchor` | setter | set_ManipulationAreaAnchor(`object`) | acessor da propriedade `ManipulationAreaAnchor` |
| 20 | `get_PointerPosition` | getter | get_PointerPosition() : `Windows.Foundation.Point` | acessor da propriedade `PointerPosition` |
| 21 | `set_PointerPosition` | setter | set_PointerPosition(`Windows.Foundation.Point`) | acessor da propriedade `PointerPosition` |
| 22 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ShapeStickerToolGroup` (núcleo)

Família de tipos cujo nome é `ShapeStickerToolGroup`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__IShapeStickerToolGroupPublicNonVirtuals`

interface, núcleo. Token `0x020001e2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `AddAdditionalTool` | metodo | AddAdditionalTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de adição |

#### `PaintStudio.ViewModel.ShapeStickerToolGroup`

classe, núcleo. Token `0x020001e3`. Estende `PaintStudio.ViewModel.ToolGroup`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IShapeStickerToolGroupPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 2 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 3 | `AddToolboxBlock` | metodo | AddToolboxBlock(`PaintStudio.ViewModel.IToolBoxBlock`) | INFERIDO pelo nome: operação de adição |
| 4 | `UpdateSelectedTool` | metodo | UpdateSelectedTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de atualização |
| 5 | `UpdateSelectedToolsBlocks` | metodo | UpdateSelectedToolsBlocks() | INFERIDO pelo nome: operação de atualização |
| 6 | `ContainsTool` | metodo | ContainsTool(`PaintStudio.ViewModel.ITool`) : `bool` | finalidade DESCONHECIDO |
| 7 | `AddAdditionalTool` | metodo | AddAdditionalTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de adição |
| 8 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ShapeStickerToolViewModel` (núcleo)

Ferramenta de stickers com forma.

#### `PaintStudio.ViewModel.__IShapeStickerToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000211`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ShapeStickerToolViewModel`

classe, núcleo. Token `0x02000212`. Estende `PaintStudio.ViewModel.StickerToolViewModel`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IShapeStickerToolViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 2 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `Simple3dBrushViewModel` (núcleo)

Pincel 3D simples, usado para pintar sobre a cena.

#### `PaintStudio.ViewModel.__ISimple3dBrushViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000216`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ISimple3dBrushViewModelProtectedFactory`

interface, núcleo. Token `0x02000217`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Simple3dBrushViewModel`

classe, núcleo. Token `0x02000218`. Estende `PaintStudio.ViewModel.DrawingTool`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IFreeRotatable`, `PaintStudio.ViewModel.__ISimple3dBrushViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 2 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 3 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 4 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 5 | `get_FreeRotateComponent` | getter | get_FreeRotateComponent() : `PaintStudio.ViewModel.IFreeRotateViewModel` | acessor da propriedade `FreeRotateComponent` |
| 6 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `SmartSelectInvokerViewModel` (núcleo)

Invoca a seleção inteligente. Recebe `CoreEngine.ISmartSelectInvoker` e `IAppStateTracker`.

#### `PaintStudio.ViewModel.__ISmartSelectInvokerViewModelProtectedVirtuals`

interface, núcleo. Token `0x020001e7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ISmartSelectInvokerViewModelFactory`

interface, núcleo. Token `0x020001e8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.ISmartSelectInvoker`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.ICameraViewModel`) : `PaintStudio.ViewModel.SmartSelectInvokerViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SmartSelectInvokerViewModel`

classe, núcleo. Token `0x020001e9`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.ISelectableInvokerViewModel`, `PaintStudio.ViewModel.__ISmartSelectInvokerViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.ISmartSelectInvoker`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.ICameraViewModel`) | construtor |
| 2 | `get_Invoke` | getter | get_Invoke() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Invoke` |
| 3 | `get_IsActive` | getter | get_IsActive() : `bool` | acessor da propriedade `IsActive` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 6 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 7 | `add_IsActiveChanged` | adder | add_IsActiveChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 8 | `remove_IsActiveChanged` | remover | remove_IsActiveChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 9 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 10 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 11 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `SmartSelectToolViewModel` (núcleo)

Ferramenta de seleção inteligente, que chama `CoreEngine.ISmartSelectInvoker` através de `SmartSelectInvokerViewModel`.

#### `PaintStudio.ViewModel.ISmartSelectToolViewModel`

interface, núcleo. Token `0x02000219`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IManipulationViewModel`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_IsAddStrokeMode` | getter | get_IsAddStrokeMode() : `bool` | acessor da propriedade `IsAddStrokeMode` |
| 2 | `set_IsAddStrokeMode` | setter | set_IsAddStrokeMode(`bool`) | acessor da propriedade `IsAddStrokeMode` |
| 3 | `get_IsActivelyUpdatingArea` | getter | get_IsActivelyUpdatingArea() : `bool` | acessor da propriedade `IsActivelyUpdatingArea` |
| 4 | `set_IsActivelyUpdatingArea` | setter | set_IsActivelyUpdatingArea(`bool`) | acessor da propriedade `IsActivelyUpdatingArea` |
| 5 | `get_ShouldShowSmartSelectOverlay` | getter | get_ShouldShowSmartSelectOverlay() : `bool` | acessor da propriedade `ShouldShowSmartSelectOverlay` |
| 6 | `set_ShouldShowSmartSelectOverlay` | setter | set_ShouldShowSmartSelectOverlay(`bool`) | acessor da propriedade `ShouldShowSmartSelectOverlay` |
| 7 | `get_ShouldHideSmartSelectOverlay` | getter | get_ShouldHideSmartSelectOverlay() : `bool` | acessor da propriedade `ShouldHideSmartSelectOverlay` |
| 8 | `set_ShouldHideSmartSelectOverlay` | setter | set_ShouldHideSmartSelectOverlay(`bool`) | acessor da propriedade `ShouldHideSmartSelectOverlay` |
| 9 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 10 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 11 | `get_CanvasArea` | getter | get_CanvasArea() : `Windows.Foundation.Rect` | acessor da propriedade `CanvasArea` |
| 12 | `get_LineDrawnCommand` | getter | get_LineDrawnCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LineDrawnCommand` |
| 13 | `get_ScreenSpacePoints` | getter | get_ScreenSpacePoints() : `Windows.Foundation.Collections.IObservableVector`1<valuetype:189>` | acessor da propriedade `ScreenSpacePoints` |

#### `PaintStudio.ViewModel.__ISmartSelectToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200021a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 2 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__ISmartSelectToolViewModelProtectedVirtuals`

interface, núcleo. Token `0x0200021b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.SmartSelectToolViewModel`

classe, núcleo. Token `0x0200021c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IRedoOverrider`, `PaintStudio.ViewModel.IUndoRedoOverrider`, `PaintStudio.ViewModel.IManipulationViewModel`, `PaintStudio.ViewModel.ISmartSelectToolViewModel`, `PaintStudio.ViewModel.__ISmartSelectToolViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__ISmartSelectToolViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 2 | `get_ScreenSpacePoints` | getter | get_ScreenSpacePoints() : `Windows.Foundation.Collections.IObservableVector`1<valuetype:189>` | acessor da propriedade `ScreenSpacePoints` |
| 3 | `get_ManipulationInteractors` | getter | get_ManipulationInteractors() : `Windows.Foundation.Collections.IVectorView`1<valuetype:420>` | acessor da propriedade `ManipulationInteractors` |
| 4 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 5 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 6 | `get_CanvasArea` | getter | get_CanvasArea() : `Windows.Foundation.Rect` | acessor da propriedade `CanvasArea` |
| 7 | `get_LineDrawnCommand` | getter | get_LineDrawnCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LineDrawnCommand` |
| 8 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 9 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 10 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 11 | `get_IsAddStrokeMode` | getter | get_IsAddStrokeMode() : `bool` | acessor da propriedade `IsAddStrokeMode` |
| 12 | `set_IsAddStrokeMode` | setter | set_IsAddStrokeMode(`bool`) | acessor da propriedade `IsAddStrokeMode` |
| 13 | `get_IsActivelyUpdatingArea` | getter | get_IsActivelyUpdatingArea() : `bool` | acessor da propriedade `IsActivelyUpdatingArea` |
| 14 | `set_IsActivelyUpdatingArea` | setter | set_IsActivelyUpdatingArea(`bool`) | acessor da propriedade `IsActivelyUpdatingArea` |
| 15 | `get_ShouldShowSmartSelectOverlay` | getter | get_ShouldShowSmartSelectOverlay() : `bool` | acessor da propriedade `ShouldShowSmartSelectOverlay` |
| 16 | `set_ShouldShowSmartSelectOverlay` | setter | set_ShouldShowSmartSelectOverlay(`bool`) | acessor da propriedade `ShouldShowSmartSelectOverlay` |
| 17 | `get_ShouldHideSmartSelectOverlay` | getter | get_ShouldHideSmartSelectOverlay() : `bool` | acessor da propriedade `ShouldHideSmartSelectOverlay` |
| 18 | `set_ShouldHideSmartSelectOverlay` | setter | set_ShouldHideSmartSelectOverlay(`bool`) | acessor da propriedade `ShouldHideSmartSelectOverlay` |
| 19 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 20 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 21 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 22 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 23 | `Reactivate` | metodo | Reactivate() | finalidade DESCONHECIDO |
| 24 | `add_MarqueeSelectionEventRequested` | adder | add_MarqueeSelectionEventRequested(`PaintStudio.ViewModel.MarqueeSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 25 | `remove_MarqueeSelectionEventRequested` | remover | remove_MarqueeSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `MarqueeSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 26 | `add_PointSelectionEventRequested` | adder | add_PointSelectionEventRequested(`PaintStudio.ViewModel.PointSelectionEventRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 27 | `remove_PointSelectionEventRequested` | remover | remove_PointSelectionEventRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointSelectionEventRequested`; quem o dispara é DESCONHECIDO |
| 28 | `add_InteractorChangeRequested` | adder | add_InteractorChangeRequested(`PaintStudio.ViewModel.InteractorChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 29 | `remove_InteractorChangeRequested` | remover | remove_InteractorChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `InteractorChangeRequested`; quem o dispara é DESCONHECIDO |
| 30 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 31 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 32 | `AboutToDeactivate` | metodo | AboutToDeactivate() | finalidade DESCONHECIDO |
| 33 | `get_IsInCustomUndoRedoMode` | getter | get_IsInCustomUndoRedoMode() : `bool` | acessor da propriedade `IsInCustomUndoRedoMode` |
| 34 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 35 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 36 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 37 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |
| 38 | `add_HasIsInCustomUndoRedoModeChanged` | adder | add_HasIsInCustomUndoRedoModeChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 39 | `remove_HasIsInCustomUndoRedoModeChanged` | remover | remove_HasIsInCustomUndoRedoModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 40 | `add_HasCustomRedoChanged` | adder | add_HasCustomRedoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 41 | `remove_HasCustomRedoChanged` | remover | remove_HasCustomRedoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 42 | `CustomRedo` | metodo | CustomRedo() : `bool` | finalidade DESCONHECIDO |
| 43 | `get_HasCustomRedoStep` | getter | get_HasCustomRedoStep() : `bool` | acessor da propriedade `HasCustomRedoStep` |

### Família `StartViewModel` (núcleo)

Ecrã inicial: ficheiros recentes e novo projeto. Recebe `CoreEngine.IFileManager`, `IAppStateTracker` e devolve `CoreEngine.StartScreenData`.

#### `PaintStudio.ViewModel.IStartViewModel`

interface, núcleo. Token `0x02000255`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_StartScreenStateChanged` | adder | add_StartScreenStateChanged(`Windows.Foundation.EventHandler`1<valuetype:437>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `StartScreenStateChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_StartScreenStateChanged` | remover | remove_StartScreenStateChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `StartScreenStateChanged`; quem o dispara é DESCONHECIDO |
| 3 | `get_LightDismiss` | getter | get_LightDismiss() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismiss` |
| 4 | `get_LightDismissKeyboard` | getter | get_LightDismissKeyboard() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismissKeyboard` |
| 5 | `get_CreateNew` | getter | get_CreateNew() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CreateNew` |
| 6 | `get_OpenProject` | getter | get_OpenProject() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OpenProject` |
| 7 | `get_OpenSecondaryChallenge` | getter | get_OpenSecondaryChallenge() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OpenSecondaryChallenge` |
| 8 | `get_PlayVideo` | getter | get_PlayVideo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlayVideo` |
| 9 | `get_StopVideo` | getter | get_StopVideo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StopVideo` |
| 10 | `get_PlaybackPlayedCommand` | getter | get_PlaybackPlayedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackPlayedCommand` |
| 11 | `get_PlaybackStoppedCommand` | getter | get_PlaybackStoppedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackStoppedCommand` |
| 12 | `get_PlaybackPausedCommand` | getter | get_PlaybackPausedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackPausedCommand` |
| 13 | `get_SelectVideoCommand` | getter | get_SelectVideoCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectVideoCommand` |
| 14 | `get_SelectTipsButtonCommand` | getter | get_SelectTipsButtonCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectTipsButtonCommand` |
| 15 | `get_PlaybackNotSupportedCommand` | getter | get_PlaybackNotSupportedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackNotSupportedCommand` |
| 16 | `get_ReshowStartScreenCommand` | getter | get_ReshowStartScreenCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `ReshowStartScreenCommand` |
| 17 | `get_Video` | getter | get_Video() : `PaintStudio.ViewModel.VideoViewModel` | acessor da propriedade `Video` |
| 18 | `set_Video` | setter | set_Video(`PaintStudio.ViewModel.VideoViewModel`) | acessor da propriedade `Video` |
| 19 | `get_Tip` | getter | get_Tip() : `PaintStudio.ViewModel.ThumbnailViewModel` | acessor da propriedade `Tip` |
| 20 | `set_Tip` | setter | set_Tip(`PaintStudio.ViewModel.ThumbnailViewModel`) | acessor da propriedade `Tip` |
| 21 | `get_SecondaryChallenge` | getter | get_SecondaryChallenge() : `PaintStudio.ViewModel.ThumbnailViewModel` | acessor da propriedade `SecondaryChallenge` |
| 22 | `set_SecondaryChallenge` | setter | set_SecondaryChallenge(`PaintStudio.ViewModel.ThumbnailViewModel`) | acessor da propriedade `SecondaryChallenge` |
| 23 | `get_VideoIsFullScreen` | getter | get_VideoIsFullScreen() : `bool` | acessor da propriedade `VideoIsFullScreen` |
| 24 | `set_VideoIsFullScreen` | setter | set_VideoIsFullScreen(`bool`) | acessor da propriedade `VideoIsFullScreen` |
| 25 | `get_ShouldShowSecondaryChallenge` | getter | get_ShouldShowSecondaryChallenge() : `bool` | acessor da propriedade `ShouldShowSecondaryChallenge` |
| 26 | `set_ShouldShowSecondaryChallenge` | setter | set_ShouldShowSecondaryChallenge(`bool`) | acessor da propriedade `ShouldShowSecondaryChallenge` |
| 27 | `get_ShouldShowOnlineContent` | getter | get_ShouldShowOnlineContent() : `bool` | acessor da propriedade `ShouldShowOnlineContent` |
| 28 | `set_ShouldShowOnlineContent` | setter | set_ShouldShowOnlineContent(`bool`) | acessor da propriedade `ShouldShowOnlineContent` |
| 29 | `get_Show` | getter | get_Show() : `bool` | acessor da propriedade `Show` |
| 30 | `InitialiseStartScreenContent` | metodo | InitialiseStartScreenContent() | finalidade DESCONHECIDO |
| 31 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 32 | `LoadQuest` | metodo | LoadQuest(`CoreEngine.StartScreenData`) | INFERIDO pelo nome: operação de carregamento |
| 33 | `LoadVideo` | metodo | LoadVideo(`CoreEngine.StartScreenData`) | INFERIDO pelo nome: operação de carregamento |
| 34 | `LightDismissImpl` | metodo | LightDismissImpl(`CommonUtils.StartScreenChangeVisibilityReason`) | finalidade DESCONHECIDO |
| 35 | `ShowStartScreen` | metodo | ShowStartScreen(`bool`, `CommonUtils.StartScreenChangeVisibilityReason`) | INFERIDO pelo nome: operação de mostração |

#### `PaintStudio.ViewModel.__IStartViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000256`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_IsLandingPageOpen` | getter | get_IsLandingPageOpen() : `bool` | acessor da propriedade `IsLandingPageOpen` |
| 2 | `get_IsVideoPlayerPageOpen` | getter | get_IsVideoPlayerPageOpen() : `bool` | acessor da propriedade `IsVideoPlayerPageOpen` |
| 3 | `get_IsLoading` | getter | get_IsLoading() : `bool` | acessor da propriedade `IsLoading` |
| 4 | `get_ShowLandingPageCommand` | getter | get_ShowLandingPageCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ShowLandingPageCommand` |

#### `PaintStudio.ViewModel.__IStartViewModelProtectedVirtuals`

interface, núcleo. Token `0x02000257`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IStartViewModelFactory`

interface, núcleo. Token `0x02000258`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`bool`, `CommonUtils.Localisation.ILocalisationManager`, `Configuration.IManager`, `Configuration.IManager`, `PaintStudio.ViewModel.IClipboardViewModel`, `CoreEngine.IFileManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.IToolsViewModel`, `PaintStudio.ViewModel.ICommunityDiscoverViewModel`, `PaintStudio.ViewModel.IDialMenuContextManager`, `PaintStudio.ViewModel.IFileMenuHelper`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`, `PaintStudio.ViewModel.PaintDeferral`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.StartViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.StartViewModel`

classe, núcleo. Token `0x02000259`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IStartViewModel`, `PaintStudio.ViewModel.__IStartViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IStartViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`bool`, `CommonUtils.Localisation.ILocalisationManager`, `Configuration.IManager`, `Configuration.IManager`, `PaintStudio.ViewModel.IClipboardViewModel`, `CoreEngine.IFileManager`, `CoreEngine.IAppStateTracker`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.IToolsViewModel`, `PaintStudio.ViewModel.ICommunityDiscoverViewModel`, `PaintStudio.ViewModel.IDialMenuContextManager`, `PaintStudio.ViewModel.IFileMenuHelper`, `Windows.Foundation.Collections.IObservableVector`1<class:340>`, `PaintStudio.ViewModel.PaintDeferral`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `add_StartScreenStateChanged` | adder | add_StartScreenStateChanged(`Windows.Foundation.EventHandler`1<valuetype:437>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `StartScreenStateChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_StartScreenStateChanged` | remover | remove_StartScreenStateChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `StartScreenStateChanged`; quem o dispara é DESCONHECIDO |
| 4 | `get_LightDismiss` | getter | get_LightDismiss() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismiss` |
| 5 | `get_LightDismissKeyboard` | getter | get_LightDismissKeyboard() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismissKeyboard` |
| 6 | `get_CreateNew` | getter | get_CreateNew() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CreateNew` |
| 7 | `get_OpenProject` | getter | get_OpenProject() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OpenProject` |
| 8 | `get_OpenSecondaryChallenge` | getter | get_OpenSecondaryChallenge() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OpenSecondaryChallenge` |
| 9 | `get_PlaybackPlayedCommand` | getter | get_PlaybackPlayedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackPlayedCommand` |
| 10 | `get_PlaybackStoppedCommand` | getter | get_PlaybackStoppedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackStoppedCommand` |
| 11 | `get_PlaybackPausedCommand` | getter | get_PlaybackPausedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackPausedCommand` |
| 12 | `get_SelectVideoCommand` | getter | get_SelectVideoCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectVideoCommand` |
| 13 | `get_SelectTipsButtonCommand` | getter | get_SelectTipsButtonCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SelectTipsButtonCommand` |
| 14 | `get_PlaybackNotSupportedCommand` | getter | get_PlaybackNotSupportedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlaybackNotSupportedCommand` |
| 15 | `get_ReshowStartScreenCommand` | getter | get_ReshowStartScreenCommand() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `ReshowStartScreenCommand` |
| 16 | `get_Video` | getter | get_Video() : `PaintStudio.ViewModel.VideoViewModel` | acessor da propriedade `Video` |
| 17 | `set_Video` | setter | set_Video(`PaintStudio.ViewModel.VideoViewModel`) | acessor da propriedade `Video` |
| 18 | `get_Tip` | getter | get_Tip() : `PaintStudio.ViewModel.ThumbnailViewModel` | acessor da propriedade `Tip` |
| 19 | `set_Tip` | setter | set_Tip(`PaintStudio.ViewModel.ThumbnailViewModel`) | acessor da propriedade `Tip` |
| 20 | `get_SecondaryChallenge` | getter | get_SecondaryChallenge() : `PaintStudio.ViewModel.ThumbnailViewModel` | acessor da propriedade `SecondaryChallenge` |
| 21 | `set_SecondaryChallenge` | setter | set_SecondaryChallenge(`PaintStudio.ViewModel.ThumbnailViewModel`) | acessor da propriedade `SecondaryChallenge` |
| 22 | `get_PlayVideo` | getter | get_PlayVideo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `PlayVideo` |
| 23 | `get_StopVideo` | getter | get_StopVideo() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `StopVideo` |
| 24 | `get_VideoIsFullScreen` | getter | get_VideoIsFullScreen() : `bool` | acessor da propriedade `VideoIsFullScreen` |
| 25 | `set_VideoIsFullScreen` | setter | set_VideoIsFullScreen(`bool`) | acessor da propriedade `VideoIsFullScreen` |
| 26 | `get_ShouldShowOnlineContent` | getter | get_ShouldShowOnlineContent() : `bool` | acessor da propriedade `ShouldShowOnlineContent` |
| 27 | `set_ShouldShowOnlineContent` | setter | set_ShouldShowOnlineContent(`bool`) | acessor da propriedade `ShouldShowOnlineContent` |
| 28 | `get_ShouldShowSecondaryChallenge` | getter | get_ShouldShowSecondaryChallenge() : `bool` | acessor da propriedade `ShouldShowSecondaryChallenge` |
| 29 | `set_ShouldShowSecondaryChallenge` | setter | set_ShouldShowSecondaryChallenge(`bool`) | acessor da propriedade `ShouldShowSecondaryChallenge` |
| 30 | `get_Show` | getter | get_Show() : `bool` | acessor da propriedade `Show` |
| 31 | `ShowStartScreen` | metodo | ShowStartScreen(`bool`, `CommonUtils.StartScreenChangeVisibilityReason`) | INFERIDO pelo nome: operação de mostração |
| 32 | `InitialiseStartScreenContent` | metodo | InitialiseStartScreenContent() | finalidade DESCONHECIDO |
| 33 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 34 | `LoadQuest` | metodo | LoadQuest(`CoreEngine.StartScreenData`) | INFERIDO pelo nome: operação de carregamento |
| 35 | `LoadVideo` | metodo | LoadVideo(`CoreEngine.StartScreenData`) | INFERIDO pelo nome: operação de carregamento |
| 36 | `LightDismissImpl` | metodo | LightDismissImpl(`CommonUtils.StartScreenChangeVisibilityReason`) | finalidade DESCONHECIDO |
| 37 | `get_IsLandingPageOpen` | getter | get_IsLandingPageOpen() : `bool` | acessor da propriedade `IsLandingPageOpen` |
| 38 | `get_IsVideoPlayerPageOpen` | getter | get_IsVideoPlayerPageOpen() : `bool` | acessor da propriedade `IsVideoPlayerPageOpen` |
| 39 | `get_IsLoading` | getter | get_IsLoading() : `bool` | acessor da propriedade `IsLoading` |
| 40 | `get_ShowLandingPageCommand` | getter | get_ShowLandingPageCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ShowLandingPageCommand` |

### Família `StickerLineOption` (núcleo)

Opções de linha de sticker.

#### `PaintStudio.ViewModel.__IStickerLineOptionProtectedVirtuals`

interface, núcleo. Token `0x02000127`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.StickerLineOption`

classe, núcleo. Token `0x02000128`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.IStickerOption`, `PaintStudio.ViewModel.__IStickerLineOptionProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_StickerOptionSelected` | adder | add_StickerOptionSelected(`PaintStudio.ViewModel.StickerOptionSelectedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 2 | `remove_StickerOptionSelected` | remover | remove_StickerOptionSelected(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 3 | `get_Key` | getter | get_Key() : `string` | acessor da propriedade `Key` |
| 4 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 5 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 6 | `get_Capability` | getter | get_Capability() : `CommonUtils.SelectionCapability` | acessor da propriedade `Capability` |
| 7 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 8 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 9 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 10 | `Select` | metodo | Select() | INFERIDO pelo nome: operação de seleção |

### Família `StickerOption` (núcleo)

Contrato das opções de um sticker.

#### `PaintStudio.ViewModel.IStickerOption`

interface, núcleo. Token `0x02000120`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_StickerOptionSelected` | adder | add_StickerOptionSelected(`PaintStudio.ViewModel.StickerOptionSelectedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 2 | `remove_StickerOptionSelected` | remover | remove_StickerOptionSelected(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 3 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 4 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 5 | `get_Key` | getter | get_Key() : `string` | acessor da propriedade `Key` |
| 6 | `get_Capability` | getter | get_Capability() : `CommonUtils.SelectionCapability` | acessor da propriedade `Capability` |
| 7 | `Select` | metodo | Select() | INFERIDO pelo nome: operação de seleção |

### Família `StickerPresetOption` (núcleo)

Opções de preset de sticker, com os comandos que alteram o preset.

#### `PaintStudio.ViewModel.__IStickerPresetOptionPublicNonVirtuals`

interface, núcleo. Token `0x02000121`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Extension` | getter | get_Extension() : `string` | acessor da propriedade `Extension` |

#### `PaintStudio.ViewModel.__IStickerPresetOptionProtectedVirtuals`

interface, núcleo. Token `0x02000122`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IStickerPresetOptionFactory`

interface, núcleo. Token `0x02000123`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`) : `PaintStudio.ViewModel.StickerPresetOption` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.StickerPresetOption`

classe, núcleo. Token `0x02000124`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.IStickerOption`, `PaintStudio.ViewModel.__IStickerPresetOptionPublicNonVirtuals`, `PaintStudio.ViewModel.__IStickerPresetOptionProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`) | construtor |
| 2 | `add_StickerOptionSelected` | adder | add_StickerOptionSelected(`PaintStudio.ViewModel.StickerOptionSelectedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 3 | `remove_StickerOptionSelected` | remover | remove_StickerOptionSelected(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 4 | `get_Key` | getter | get_Key() : `string` | acessor da propriedade `Key` |
| 5 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 6 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 7 | `get_Capability` | getter | get_Capability() : `CommonUtils.SelectionCapability` | acessor da propriedade `Capability` |
| 8 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 9 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 10 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 11 | `get_Extension` | getter | get_Extension() : `string` | acessor da propriedade `Extension` |
| 12 | `Select` | metodo | Select() | INFERIDO pelo nome: operação de seleção |

### Família `StickerShapeOption` (núcleo)

Opções de forma de sticker.

#### `PaintStudio.ViewModel.__IStickerShapeOptionProtectedVirtuals`

interface, núcleo. Token `0x02000125`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.StickerShapeOption`

classe, núcleo. Token `0x02000126`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.IStickerOption`, `PaintStudio.ViewModel.__IStickerShapeOptionProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_StickerOptionSelected` | adder | add_StickerOptionSelected(`PaintStudio.ViewModel.StickerOptionSelectedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 2 | `remove_StickerOptionSelected` | remover | remove_StickerOptionSelected(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `StickerOptionSelected`; quem o dispara é DESCONHECIDO |
| 3 | `get_Key` | getter | get_Key() : `string` | acessor da propriedade `Key` |
| 4 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 5 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 6 | `get_Capability` | getter | get_Capability() : `CommonUtils.SelectionCapability` | acessor da propriedade `Capability` |
| 7 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 8 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 9 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 10 | `Select` | metodo | Select() | INFERIDO pelo nome: operação de seleção |

### Família `StickerToolGroup` (núcleo)

Grupo de ferramentas de sticker.

#### `PaintStudio.ViewModel.__IStickerToolGroupPublicNonVirtuals`

interface, núcleo. Token `0x020001ed`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.StickerToolGroup`

classe, núcleo. Token `0x020001ee`. Estende `PaintStudio.ViewModel.ToolGroup`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IStickerToolGroupPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `AddToolboxBlock` | metodo | AddToolboxBlock(`PaintStudio.ViewModel.IToolBoxBlock`) | INFERIDO pelo nome: operação de adição |
| 2 | `UpdateSelectedTool` | metodo | UpdateSelectedTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de atualização |
| 3 | `UpdateSelectedToolsBlocks` | metodo | UpdateSelectedToolsBlocks() | INFERIDO pelo nome: operação de atualização |
| 4 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `StickerToolViewModel` (núcleo)

Base das ferramentas de sticker. Recebe `CoreEngine.StickerFactoryOutput` e devolve-o ao utilizador.

#### `PaintStudio.ViewModel.IStickerToolViewModel`

interface, núcleo. Token `0x02000109`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 2 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 3 | `get_Opacity` | getter | get_Opacity() : `i4` | acessor da propriedade `Opacity` |
| 4 | `set_Opacity` | setter | set_Opacity(`i4`) | acessor da propriedade `Opacity` |
| 5 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 6 | `get_Delete` | getter | get_Delete() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Delete` |
| 7 | `get_IsMaintainAspectRatioAllowed` | getter | get_IsMaintainAspectRatioAllowed() : `bool` | acessor da propriedade `IsMaintainAspectRatioAllowed` |
| 8 | `add_OpacityValueChanged` | adder | add_OpacityValueChanged(`Windows.Foundation.EventHandler`1<class:1060>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_OpacityValueChanged` | remover | remove_OpacityValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 10 | `CancelStickerPlacement` | metodo | CancelStickerPlacement() | INFERIDO pelo nome: operação de cancelamento |
| 11 | `SmartSelectCancelled` | metodo | SmartSelectCancelled(`CoreEngine.StickerFactoryOutput`) | finalidade DESCONHECIDO |
| 12 | `add_OnStickerPlacementFinished` | adder | add_OnStickerPlacementFinished(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnStickerPlacementFinished`; quem o dispara é DESCONHECIDO |
| 13 | `remove_OnStickerPlacementFinished` | remover | remove_OnStickerPlacementFinished(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnStickerPlacementFinished`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IStickerToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200010e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_HorizontalFlipped` | getter | get_HorizontalFlipped() : `bool` | acessor da propriedade `HorizontalFlipped` |
| 2 | `set_HorizontalFlipped` | setter | set_HorizontalFlipped(`bool`) | acessor da propriedade `HorizontalFlipped` |
| 3 | `get_VerticalFlipped` | getter | get_VerticalFlipped() : `bool` | acessor da propriedade `VerticalFlipped` |
| 4 | `set_VerticalFlipped` | setter | set_VerticalFlipped(`bool`) | acessor da propriedade `VerticalFlipped` |
| 5 | `get_ManipulationComponent` | getter | get_ManipulationComponent() : `PaintStudio.ViewModel.IBoxManipulateTool` | acessor da propriedade `ManipulationComponent` |
| 6 | `SetSelectedIndex` | metodo | SetSelectedIndex(`i4`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IStickerToolViewModelProtectedVirtuals`

interface, núcleo. Token `0x0200010f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IStickerToolViewModelProtectedFactory`

interface, núcleo. Token `0x02000110`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.StickerToolViewModel`

classe, núcleo. Token `0x02000111`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICreateBoxSelectionTool`, `PaintStudio.ViewModel.IBoxManipulateTool`, `PaintStudio.ViewModel.IStickerToolViewModel`, `PaintStudio.ViewModel.IActionButtonViewModel`, `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IFreeRotatable`, `PaintStudio.ViewModel.IPointClickTool`, `PaintStudio.ViewModel.IScalableManipulationTool`, `PaintStudio.ViewModel.__IStickerToolViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IStickerToolViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 2 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 3 | `get_SupportsTapToSelect` | getter | get_SupportsTapToSelect() : `bool` | acessor da propriedade `SupportsTapToSelect` |
| 4 | `get_WasTapped` | getter | get_WasTapped() : `bool` | acessor da propriedade `WasTapped` |
| 5 | `set_WasTapped` | setter | set_WasTapped(`bool`) | acessor da propriedade `WasTapped` |
| 6 | `get_ShouldReset` | getter | get_ShouldReset() : `bool` | acessor da propriedade `ShouldReset` |
| 7 | `set_ShouldReset` | setter | set_ShouldReset(`bool`) | acessor da propriedade `ShouldReset` |
| 8 | `get_CurrentlySelecting` | getter | get_CurrentlySelecting() : `bool` | acessor da propriedade `CurrentlySelecting` |
| 9 | `set_CurrentlySelecting` | setter | set_CurrentlySelecting(`bool`) | acessor da propriedade `CurrentlySelecting` |
| 10 | `get_HasInitialSelection` | getter | get_HasInitialSelection() : `bool` | acessor da propriedade `HasInitialSelection` |
| 11 | `set_HasInitialSelection` | setter | set_HasInitialSelection(`bool`) | acessor da propriedade `HasInitialSelection` |
| 12 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 13 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 14 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 15 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 16 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 17 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 18 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 19 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 20 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 21 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 22 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 23 | `get_Active` | getter | get_Active() : `bool` | acessor da propriedade `Active` |
| 24 | `set_Active` | setter | set_Active(`bool`) | acessor da propriedade `Active` |
| 25 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 26 | `get_PointerPosition` | getter | get_PointerPosition() : `Windows.Foundation.Point` | acessor da propriedade `PointerPosition` |
| 27 | `set_PointerPosition` | setter | set_PointerPosition(`Windows.Foundation.Point`) | acessor da propriedade `PointerPosition` |
| 28 | `get_LightDismissCommand` | getter | get_LightDismissCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismissCommand` |
| 29 | `get_Opacity` | getter | get_Opacity() : `i4` | acessor da propriedade `Opacity` |
| 30 | `set_Opacity` | setter | set_Opacity(`i4`) | acessor da propriedade `Opacity` |
| 31 | `add_OpacityValueChanged` | adder | add_OpacityValueChanged(`Windows.Foundation.EventHandler`1<class:1060>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 32 | `remove_OpacityValueChanged` | remover | remove_OpacityValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OpacityValueChanged`; quem o dispara é DESCONHECIDO |
| 33 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 34 | `get_Delete` | getter | get_Delete() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Delete` |
| 35 | `get_IsMaintainAspectRatioAllowed` | getter | get_IsMaintainAspectRatioAllowed() : `bool` | acessor da propriedade `IsMaintainAspectRatioAllowed` |
| 36 | `CancelStickerPlacement` | metodo | CancelStickerPlacement() | INFERIDO pelo nome: operação de cancelamento |
| 37 | `get_ActionCommand` | getter | get_ActionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ActionCommand` |
| 38 | `get_CommitActionCommand` | getter | get_CommitActionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CommitActionCommand` |
| 39 | `get_SupportsAction` | getter | get_SupportsAction() : `bool` | acessor da propriedade `SupportsAction` |
| 40 | `get_ActionButtonId` | getter | get_ActionButtonId() : `string` | acessor da propriedade `ActionButtonId` |
| 41 | `get_ActionButtonName` | getter | get_ActionButtonName() : `string` | acessor da propriedade `ActionButtonName` |
| 42 | `get_CommitActionButtonName` | getter | get_CommitActionButtonName() : `string` | acessor da propriedade `CommitActionButtonName` |
| 43 | `get_CommitActionButtonId` | getter | get_CommitActionButtonId() : `string` | acessor da propriedade `CommitActionButtonId` |
| 44 | `get_HorizontalFlipped` | getter | get_HorizontalFlipped() : `bool` | acessor da propriedade `HorizontalFlipped` |
| 45 | `set_HorizontalFlipped` | setter | set_HorizontalFlipped(`bool`) | acessor da propriedade `HorizontalFlipped` |
| 46 | `get_VerticalFlipped` | getter | get_VerticalFlipped() : `bool` | acessor da propriedade `VerticalFlipped` |
| 47 | `set_VerticalFlipped` | setter | set_VerticalFlipped(`bool`) | acessor da propriedade `VerticalFlipped` |
| 48 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 49 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 50 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 51 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 52 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 53 | `Interact` | metodo | Interact(`Windows.Foundation.Point`) | finalidade DESCONHECIDO |
| 54 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 55 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 56 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 57 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |
| 58 | `IncreaseSize` | metodo | IncreaseSize() | finalidade DESCONHECIDO |
| 59 | `DecreaseSize` | metodo | DecreaseSize() | finalidade DESCONHECIDO |
| 60 | `get_FreeRotateComponent` | getter | get_FreeRotateComponent() : `PaintStudio.ViewModel.IFreeRotateViewModel` | acessor da propriedade `FreeRotateComponent` |
| 61 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 62 | `get_ManipulationComponent` | getter | get_ManipulationComponent() : `PaintStudio.ViewModel.IBoxManipulateTool` | acessor da propriedade `ManipulationComponent` |
| 63 | `SetSelectedIndex` | metodo | SetSelectedIndex(`i4`) | finalidade DESCONHECIDO |
| 64 | `SmartSelectCancelled` | metodo | SmartSelectCancelled(`CoreEngine.StickerFactoryOutput`) | finalidade DESCONHECIDO |
| 65 | `add_OnStickerPlacementFinished` | adder | add_OnStickerPlacementFinished(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnStickerPlacementFinished`; quem o dispara é DESCONHECIDO |
| 66 | `remove_OnStickerPlacementFinished` | remover | remove_OnStickerPlacementFinished(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnStickerPlacementFinished`; quem o dispara é DESCONHECIDO |
| 67 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `TextFormat` (núcleo)

Formato de texto: fonte, tamanho, cor, alinhamento e opções de desenho.

#### `PaintStudio.ViewModel.__ITextFormatPublicNonVirtuals`

interface, núcleo. Token `0x0200026b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FontFamily` | getter | get_FontFamily() : `string` | acessor da propriedade `FontFamily` |
| 2 | `set_FontFamily` | setter | set_FontFamily(`string`) | acessor da propriedade `FontFamily` |
| 3 | `get_FontSize` | getter | get_FontSize() : `i4` | acessor da propriedade `FontSize` |
| 4 | `set_FontSize` | setter | set_FontSize(`i4`) | acessor da propriedade `FontSize` |
| 5 | `get_Bold` | getter | get_Bold() : `bool` | acessor da propriedade `Bold` |
| 6 | `set_Bold` | setter | set_Bold(`bool`) | acessor da propriedade `Bold` |
| 7 | `get_Italic` | getter | get_Italic() : `bool` | acessor da propriedade `Italic` |
| 8 | `set_Italic` | setter | set_Italic(`bool`) | acessor da propriedade `Italic` |
| 9 | `get_Underlined` | getter | get_Underlined() : `bool` | acessor da propriedade `Underlined` |
| 10 | `set_Underlined` | setter | set_Underlined(`bool`) | acessor da propriedade `Underlined` |
| 11 | `get_Strikethrough` | getter | get_Strikethrough() : `bool` | acessor da propriedade `Strikethrough` |
| 12 | `set_Strikethrough` | setter | set_Strikethrough(`bool`) | acessor da propriedade `Strikethrough` |
| 13 | `get_BevelExtent` | getter | get_BevelExtent() : `i4` | acessor da propriedade `BevelExtent` |
| 14 | `set_BevelExtent` | setter | set_BevelExtent(`i4`) | acessor da propriedade `BevelExtent` |
| 15 | `get_DepthExtent` | getter | get_DepthExtent() : `i4` | acessor da propriedade `DepthExtent` |
| 16 | `set_DepthExtent` | setter | set_DepthExtent(`i4`) | acessor da propriedade `DepthExtent` |
| 17 | `get_MaxBevelExtent` | getter | get_MaxBevelExtent() : `i4` | acessor da propriedade `MaxBevelExtent` |
| 18 | `get_MaxDepthExtent` | getter | get_MaxDepthExtent() : `i4` | acessor da propriedade `MaxDepthExtent` |
| 19 | `get_Alignment` | getter | get_Alignment() : `Windows.UI.Xaml.TextAlignment` | acessor da propriedade `Alignment` |
| 20 | `set_Alignment` | setter | set_Alignment(`Windows.UI.Xaml.TextAlignment`) | acessor da propriedade `Alignment` |
| 21 | `get_ForegroundColor` | getter | get_ForegroundColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `ForegroundColor` |
| 22 | `set_ForegroundColor` | setter | set_ForegroundColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `ForegroundColor` |

#### `PaintStudio.ViewModel.TextFormat`

classe, núcleo. Token `0x0200026c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__ITextFormatPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `get_FontFamily` | getter | get_FontFamily() : `string` | acessor da propriedade `FontFamily` |
| 3 | `set_FontFamily` | setter | set_FontFamily(`string`) | acessor da propriedade `FontFamily` |
| 4 | `get_FontSize` | getter | get_FontSize() : `i4` | acessor da propriedade `FontSize` |
| 5 | `set_FontSize` | setter | set_FontSize(`i4`) | acessor da propriedade `FontSize` |
| 6 | `get_Bold` | getter | get_Bold() : `bool` | acessor da propriedade `Bold` |
| 7 | `set_Bold` | setter | set_Bold(`bool`) | acessor da propriedade `Bold` |
| 8 | `get_Italic` | getter | get_Italic() : `bool` | acessor da propriedade `Italic` |
| 9 | `set_Italic` | setter | set_Italic(`bool`) | acessor da propriedade `Italic` |
| 10 | `get_Underlined` | getter | get_Underlined() : `bool` | acessor da propriedade `Underlined` |
| 11 | `set_Underlined` | setter | set_Underlined(`bool`) | acessor da propriedade `Underlined` |
| 12 | `get_Strikethrough` | getter | get_Strikethrough() : `bool` | acessor da propriedade `Strikethrough` |
| 13 | `set_Strikethrough` | setter | set_Strikethrough(`bool`) | acessor da propriedade `Strikethrough` |
| 14 | `get_BevelExtent` | getter | get_BevelExtent() : `i4` | acessor da propriedade `BevelExtent` |
| 15 | `set_BevelExtent` | setter | set_BevelExtent(`i4`) | acessor da propriedade `BevelExtent` |
| 16 | `get_DepthExtent` | getter | get_DepthExtent() : `i4` | acessor da propriedade `DepthExtent` |
| 17 | `set_DepthExtent` | setter | set_DepthExtent(`i4`) | acessor da propriedade `DepthExtent` |
| 18 | `get_MaxBevelExtent` | getter | get_MaxBevelExtent() : `i4` | acessor da propriedade `MaxBevelExtent` |
| 19 | `get_MaxDepthExtent` | getter | get_MaxDepthExtent() : `i4` | acessor da propriedade `MaxDepthExtent` |
| 20 | `get_Alignment` | getter | get_Alignment() : `Windows.UI.Xaml.TextAlignment` | acessor da propriedade `Alignment` |
| 21 | `set_Alignment` | setter | set_Alignment(`Windows.UI.Xaml.TextAlignment`) | acessor da propriedade `Alignment` |
| 22 | `get_ForegroundColor` | getter | get_ForegroundColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `ForegroundColor` |
| 23 | `set_ForegroundColor` | setter | set_ForegroundColor(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `ForegroundColor` |

### Família `TextPackage` (núcleo)

Conteúdo de texto pronto a aplicar, com o texto, o formato e a seleção.

#### `PaintStudio.ViewModel.__ITextPackagePublicNonVirtuals`

interface, núcleo. Token `0x0200021d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Format` | getter | get_Format() : `PaintStudio.ViewModel.StringFormat` | acessor da propriedade `Format` |
| 2 | `set_Format` | setter | set_Format(`PaintStudio.ViewModel.StringFormat`) | acessor da propriedade `Format` |
| 3 | `get_TextData` | getter | get_TextData() : `string` | acessor da propriedade `TextData` |
| 4 | `set_TextData` | setter | set_TextData(`string`) | acessor da propriedade `TextData` |

#### `PaintStudio.ViewModel.__ITextPackageFactory`

interface, núcleo. Token `0x0200021e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.StringFormat`, `string`) : `PaintStudio.ViewModel.TextPackage` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.TextPackage`

classe, núcleo. Token `0x0200021f`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__ITextPackagePublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.StringFormat`, `string`) | construtor |
| 2 | `get_Format` | getter | get_Format() : `PaintStudio.ViewModel.StringFormat` | acessor da propriedade `Format` |
| 3 | `set_Format` | setter | set_Format(`PaintStudio.ViewModel.StringFormat`) | acessor da propriedade `Format` |
| 4 | `get_TextData` | getter | get_TextData() : `string` | acessor da propriedade `TextData` |
| 5 | `set_TextData` | setter | set_TextData(`string`) | acessor da propriedade `TextData` |

### Família `TextTool` (núcleo)

Ferramenta de texto. Recebe a seleção de um bloco de texto e produz `TextPackage`.

#### `PaintStudio.ViewModel.ITextTool`

interface, núcleo. Token `0x02000220`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ToggleGridCommand` | getter | get_ToggleGridCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ToggleGridCommand` |
| 2 | `get_WidthFlipped` | getter | get_WidthFlipped() : `bool` | acessor da propriedade `WidthFlipped` |
| 3 | `set_WidthFlipped` | setter | set_WidthFlipped(`bool`) | acessor da propriedade `WidthFlipped` |
| 4 | `get_HeightFlipped` | getter | get_HeightFlipped() : `bool` | acessor da propriedade `HeightFlipped` |
| 5 | `set_HeightFlipped` | setter | set_HeightFlipped(`bool`) | acessor da propriedade `HeightFlipped` |
| 6 | `get_XYTranslateCommand` | getter | get_XYTranslateCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `XYTranslateCommand` |
| 7 | `get_IsXYPositioning` | getter | get_IsXYPositioning() : `bool` | acessor da propriedade `IsXYPositioning` |
| 8 | `set_IsXYPositioning` | setter | set_IsXYPositioning(`bool`) | acessor da propriedade `IsXYPositioning` |
| 9 | `TranslateXY` | metodo | TranslateXY(`Windows.Foundation.Point`, `bool`) | finalidade DESCONHECIDO |
| 10 | `get_ScaleAnchor` | getter | get_ScaleAnchor() : `object` | acessor da propriedade `ScaleAnchor` |
| 11 | `set_ScaleAnchor` | setter | set_ScaleAnchor(`object`) | acessor da propriedade `ScaleAnchor` |
| 12 | `get_ScaleCenterLock` | getter | get_ScaleCenterLock() : `bool` | acessor da propriedade `ScaleCenterLock` |
| 13 | `set_ScaleCenterLock` | setter | set_ScaleCenterLock(`bool`) | acessor da propriedade `ScaleCenterLock` |
| 14 | `get_ScaleCommand` | getter | get_ScaleCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ScaleCommand` |
| 15 | `get_IsScaling` | getter | get_IsScaling() : `bool` | acessor da propriedade `IsScaling` |
| 16 | `set_IsScaling` | setter | set_IsScaling(`bool`) | acessor da propriedade `IsScaling` |
| 17 | `Scale` | metodo | Scale(`Windows.Foundation.Point`) | INFERIDO pelo nome: operação de escala |
| 18 | `get_Dimension` | getter | get_Dimension() : `Windows.Foundation.Size` | acessor da propriedade `Dimension` |
| 19 | `set_Dimension` | setter | set_Dimension(`Windows.Foundation.Size`) | acessor da propriedade `Dimension` |
| 20 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 21 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 22 | `get_ManipulationCompletedCommand` | getter | get_ManipulationCompletedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ManipulationCompletedCommand` |
| 23 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 24 | `get_UseNativeResolutionScaling` | getter | get_UseNativeResolutionScaling() : `bool` | acessor da propriedade `UseNativeResolutionScaling` |
| 25 | `set_UseNativeResolutionScaling` | setter | set_UseNativeResolutionScaling(`bool`) | acessor da propriedade `UseNativeResolutionScaling` |
| 26 | `get_TextTexture` | getter | get_TextTexture() : `object` | acessor da propriedade `TextTexture` |
| 27 | `set_TextTexture` | setter | set_TextTexture(`object`) | acessor da propriedade `TextTexture` |
| 28 | `get_Text3dGlyphStates` | getter | get_Text3dGlyphStates() : `CommonUtils.Text3dGlyphStateCollectionCX` | acessor da propriedade `Text3dGlyphStates` |
| 29 | `set_Text3dGlyphStates` | setter | set_Text3dGlyphStates(`CommonUtils.Text3dGlyphStateCollectionCX`) | acessor da propriedade `Text3dGlyphStates` |
| 30 | `get_Text3dLoadedGlyphStates` | getter | get_Text3dLoadedGlyphStates() : `CommonUtils.Text3dGlyphStateCollectionCX` | acessor da propriedade `Text3dLoadedGlyphStates` |
| 31 | `set_Text3dLoadedGlyphStates` | setter | set_Text3dLoadedGlyphStates(`CommonUtils.Text3dGlyphStateCollectionCX`) | acessor da propriedade `Text3dLoadedGlyphStates` |
| 32 | `get_TextureRect` | getter | get_TextureRect() : `Windows.Foundation.Rect` | acessor da propriedade `TextureRect` |
| 33 | `set_TextureRect` | setter | set_TextureRect(`Windows.Foundation.Rect`) | acessor da propriedade `TextureRect` |
| 34 | `get_WasTapped` | getter | get_WasTapped() : `bool` | acessor da propriedade `WasTapped` |
| 35 | `set_WasTapped` | setter | set_WasTapped(`bool`) | acessor da propriedade `WasTapped` |
| 36 | `get_DefaultFontFamily` | getter | get_DefaultFontFamily() : `string` | acessor da propriedade `DefaultFontFamily` |
| 37 | `get_SelectedTextFormat` | getter | get_SelectedTextFormat() : `PaintStudio.ViewModel.TextFormat` | acessor da propriedade `SelectedTextFormat` |
| 38 | `set_SelectedTextFormat` | setter | set_SelectedTextFormat(`PaintStudio.ViewModel.TextFormat`) | acessor da propriedade `SelectedTextFormat` |
| 39 | `get_TextBackground` | getter | get_TextBackground() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `TextBackground` |
| 40 | `set_TextBackground` | setter | set_TextBackground(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `TextBackground` |
| 41 | `get_HasBackgroundColor` | getter | get_HasBackgroundColor() : `bool` | acessor da propriedade `HasBackgroundColor` |
| 42 | `set_HasBackgroundColor` | setter | set_HasBackgroundColor(`bool`) | acessor da propriedade `HasBackgroundColor` |
| 43 | `get_PerformPaste` | getter | get_PerformPaste() : `bool` | acessor da propriedade `PerformPaste` |
| 44 | `set_PerformPaste` | setter | set_PerformPaste(`bool`) | acessor da propriedade `PerformPaste` |
| 45 | `get_DataToPaste` | getter | get_DataToPaste() : `string` | acessor da propriedade `DataToPaste` |
| 46 | `get_IsDataToPasteRtf` | getter | get_IsDataToPasteRtf() : `bool` | acessor da propriedade `IsDataToPasteRtf` |
| 47 | `get_ErrorCommand` | getter | get_ErrorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ErrorCommand` |
| 48 | `get_UnsupportedFontFamily` | getter | get_UnsupportedFontFamily() : `bool` | acessor da propriedade `UnsupportedFontFamily` |
| 49 | `set_UnsupportedFontFamily` | setter | set_UnsupportedFontFamily(`bool`) | acessor da propriedade `UnsupportedFontFamily` |
| 50 | `get_ShouldSelectAllText` | getter | get_ShouldSelectAllText() : `bool` | acessor da propriedade `ShouldSelectAllText` |

#### `PaintStudio.ViewModel.__ITextToolPublicNonVirtuals`

interface, núcleo. Token `0x02000222`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 2 | `add_OnTextToolFinished` | adder | add_OnTextToolFinished(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnTextToolFinished`; quem o dispara é DESCONHECIDO |
| 3 | `remove_OnTextToolFinished` | remover | remove_OnTextToolFinished(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnTextToolFinished`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__ITextToolProtectedNonVirtuals`

interface, núcleo. Token `0x02000223`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.TextTool`

classe, núcleo. Token `0x02000224`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.ICreateBoxSelectionTool`, `PaintStudio.ViewModel.IBoxManipulateTool`, `PaintStudio.ViewModel.ITextTool`, `PaintStudio.ViewModel.ISelectAllOverrider`, `PaintStudio.ViewModel.__ITextToolPublicNonVirtuals`, `PaintStudio.ViewModel.__ITextToolProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ToggleGridCommand` | getter | get_ToggleGridCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ToggleGridCommand` |
| 2 | `get_WidthFlipped` | getter | get_WidthFlipped() : `bool` | acessor da propriedade `WidthFlipped` |
| 3 | `set_WidthFlipped` | setter | set_WidthFlipped(`bool`) | acessor da propriedade `WidthFlipped` |
| 4 | `get_HeightFlipped` | getter | get_HeightFlipped() : `bool` | acessor da propriedade `HeightFlipped` |
| 5 | `set_HeightFlipped` | setter | set_HeightFlipped(`bool`) | acessor da propriedade `HeightFlipped` |
| 6 | `get_XYTranslateCommand` | getter | get_XYTranslateCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `XYTranslateCommand` |
| 7 | `get_IsXYPositioning` | getter | get_IsXYPositioning() : `bool` | acessor da propriedade `IsXYPositioning` |
| 8 | `set_IsXYPositioning` | setter | set_IsXYPositioning(`bool`) | acessor da propriedade `IsXYPositioning` |
| 9 | `TranslateXY` | metodo | TranslateXY(`Windows.Foundation.Point`, `bool`) | finalidade DESCONHECIDO |
| 10 | `get_ScaleAnchor` | getter | get_ScaleAnchor() : `object` | acessor da propriedade `ScaleAnchor` |
| 11 | `set_ScaleAnchor` | setter | set_ScaleAnchor(`object`) | acessor da propriedade `ScaleAnchor` |
| 12 | `get_ScaleCenterLock` | getter | get_ScaleCenterLock() : `bool` | acessor da propriedade `ScaleCenterLock` |
| 13 | `set_ScaleCenterLock` | setter | set_ScaleCenterLock(`bool`) | acessor da propriedade `ScaleCenterLock` |
| 14 | `get_ScaleCommand` | getter | get_ScaleCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ScaleCommand` |
| 15 | `get_IsScaling` | getter | get_IsScaling() : `bool` | acessor da propriedade `IsScaling` |
| 16 | `set_IsScaling` | setter | set_IsScaling(`bool`) | acessor da propriedade `IsScaling` |
| 17 | `Scale` | metodo | Scale(`Windows.Foundation.Point`) | INFERIDO pelo nome: operação de escala |
| 18 | `get_Dimension` | getter | get_Dimension() : `Windows.Foundation.Size` | acessor da propriedade `Dimension` |
| 19 | `set_Dimension` | setter | set_Dimension(`Windows.Foundation.Size`) | acessor da propriedade `Dimension` |
| 20 | `get_ManipulationCompletedCommand` | getter | get_ManipulationCompletedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ManipulationCompletedCommand` |
| 21 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 22 | `get_UseNativeResolutionScaling` | getter | get_UseNativeResolutionScaling() : `bool` | acessor da propriedade `UseNativeResolutionScaling` |
| 23 | `set_UseNativeResolutionScaling` | setter | set_UseNativeResolutionScaling(`bool`) | acessor da propriedade `UseNativeResolutionScaling` |
| 24 | `get_TextTexture` | getter | get_TextTexture() : `object` | acessor da propriedade `TextTexture` |
| 25 | `set_TextTexture` | setter | set_TextTexture(`object`) | acessor da propriedade `TextTexture` |
| 26 | `get_Text3dGlyphStates` | getter | get_Text3dGlyphStates() : `CommonUtils.Text3dGlyphStateCollectionCX` | acessor da propriedade `Text3dGlyphStates` |
| 27 | `set_Text3dGlyphStates` | setter | set_Text3dGlyphStates(`CommonUtils.Text3dGlyphStateCollectionCX`) | acessor da propriedade `Text3dGlyphStates` |
| 28 | `get_Text3dLoadedGlyphStates` | getter | get_Text3dLoadedGlyphStates() : `CommonUtils.Text3dGlyphStateCollectionCX` | acessor da propriedade `Text3dLoadedGlyphStates` |
| 29 | `set_Text3dLoadedGlyphStates` | setter | set_Text3dLoadedGlyphStates(`CommonUtils.Text3dGlyphStateCollectionCX`) | acessor da propriedade `Text3dLoadedGlyphStates` |
| 30 | `get_TextureRect` | getter | get_TextureRect() : `Windows.Foundation.Rect` | acessor da propriedade `TextureRect` |
| 31 | `set_TextureRect` | setter | set_TextureRect(`Windows.Foundation.Rect`) | acessor da propriedade `TextureRect` |
| 32 | `get_WasTapped` | getter | get_WasTapped() : `bool` | acessor da propriedade `WasTapped` |
| 33 | `set_WasTapped` | setter | set_WasTapped(`bool`) | acessor da propriedade `WasTapped` |
| 34 | `get_DefaultFontFamily` | getter | get_DefaultFontFamily() : `string` | acessor da propriedade `DefaultFontFamily` |
| 35 | `get_SelectedTextFormat` | getter | get_SelectedTextFormat() : `PaintStudio.ViewModel.TextFormat` | acessor da propriedade `SelectedTextFormat` |
| 36 | `set_SelectedTextFormat` | setter | set_SelectedTextFormat(`PaintStudio.ViewModel.TextFormat`) | acessor da propriedade `SelectedTextFormat` |
| 37 | `get_TextBackground` | getter | get_TextBackground() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `TextBackground` |
| 38 | `set_TextBackground` | setter | set_TextBackground(`PaintStudio.ViewModel.ColorViewModel`) | acessor da propriedade `TextBackground` |
| 39 | `get_HasBackgroundColor` | getter | get_HasBackgroundColor() : `bool` | acessor da propriedade `HasBackgroundColor` |
| 40 | `set_HasBackgroundColor` | setter | set_HasBackgroundColor(`bool`) | acessor da propriedade `HasBackgroundColor` |
| 41 | `get_PerformPaste` | getter | get_PerformPaste() : `bool` | acessor da propriedade `PerformPaste` |
| 42 | `set_PerformPaste` | setter | set_PerformPaste(`bool`) | acessor da propriedade `PerformPaste` |
| 43 | `get_ErrorCommand` | getter | get_ErrorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ErrorCommand` |
| 44 | `get_SelectedArea` | getter | get_SelectedArea() : `Windows.Foundation.Rect` | acessor da propriedade `SelectedArea` |
| 45 | `set_SelectedArea` | setter | set_SelectedArea(`Windows.Foundation.Rect`) | acessor da propriedade `SelectedArea` |
| 46 | `get_SupportsRotation` | getter | get_SupportsRotation() : `bool` | acessor da propriedade `SupportsRotation` |
| 47 | `get_IsRotating` | getter | get_IsRotating() : `bool` | acessor da propriedade `IsRotating` |
| 48 | `set_IsRotating` | setter | set_IsRotating(`bool`) | acessor da propriedade `IsRotating` |
| 49 | `get_ZRotation` | getter | get_ZRotation() : `r4` | acessor da propriedade `ZRotation` |
| 50 | `set_ZRotation` | setter | set_ZRotation(`r4`) | acessor da propriedade `ZRotation` |
| 51 | `get_YRotation` | getter | get_YRotation() : `r4` | acessor da propriedade `YRotation` |
| 52 | `set_YRotation` | setter | set_YRotation(`r4`) | acessor da propriedade `YRotation` |
| 53 | `get_XRotation` | getter | get_XRotation() : `r4` | acessor da propriedade `XRotation` |
| 54 | `set_XRotation` | setter | set_XRotation(`r4`) | acessor da propriedade `XRotation` |
| 55 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 56 | `get_HasInitialSelection` | getter | get_HasInitialSelection() : `bool` | acessor da propriedade `HasInitialSelection` |
| 57 | `set_HasInitialSelection` | setter | set_HasInitialSelection(`bool`) | acessor da propriedade `HasInitialSelection` |
| 58 | `get_CurrentlyManipulating` | getter | get_CurrentlyManipulating() : `bool` | acessor da propriedade `CurrentlyManipulating` |
| 59 | `set_CurrentlyManipulating` | setter | set_CurrentlyManipulating(`bool`) | acessor da propriedade `CurrentlyManipulating` |
| 60 | `get_CurrentlySelecting` | getter | get_CurrentlySelecting() : `bool` | acessor da propriedade `CurrentlySelecting` |
| 61 | `set_CurrentlySelecting` | setter | set_CurrentlySelecting(`bool`) | acessor da propriedade `CurrentlySelecting` |
| 62 | `get_SupportsTapToSelect` | getter | get_SupportsTapToSelect() : `bool` | acessor da propriedade `SupportsTapToSelect` |
| 63 | `get_ShouldReset` | getter | get_ShouldReset() : `bool` | acessor da propriedade `ShouldReset` |
| 64 | `set_ShouldReset` | setter | set_ShouldReset(`bool`) | acessor da propriedade `ShouldReset` |
| 65 | `get_ShouldSelectAllText` | getter | get_ShouldSelectAllText() : `bool` | acessor da propriedade `ShouldSelectAllText` |
| 66 | `get_DataToPaste` | getter | get_DataToPaste() : `string` | acessor da propriedade `DataToPaste` |
| 67 | `get_IsDataToPasteRtf` | getter | get_IsDataToPasteRtf() : `bool` | acessor da propriedade `IsDataToPasteRtf` |
| 68 | `SelectAll` | metodo | SelectAll() : `bool` | INFERIDO pelo nome: operação de seleção |
| 69 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 70 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 71 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 72 | `get_Cancel` | getter | get_Cancel() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Cancel` |
| 73 | `get_UnsupportedFontFamily` | getter | get_UnsupportedFontFamily() : `bool` | acessor da propriedade `UnsupportedFontFamily` |
| 74 | `set_UnsupportedFontFamily` | setter | set_UnsupportedFontFamily(`bool`) | acessor da propriedade `UnsupportedFontFamily` |
| 75 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 76 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 77 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 78 | `get_PointerPosition` | getter | get_PointerPosition() : `Windows.Foundation.Point` | acessor da propriedade `PointerPosition` |
| 79 | `set_PointerPosition` | setter | set_PointerPosition(`Windows.Foundation.Point`) | acessor da propriedade `PointerPosition` |
| 80 | `get_MaintainAspectRatioByDefault` | getter | get_MaintainAspectRatioByDefault() : `bool` | acessor da propriedade `MaintainAspectRatioByDefault` |
| 81 | `get_LightDismissCommand` | getter | get_LightDismissCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `LightDismissCommand` |
| 82 | `add_OnTextToolFinished` | adder | add_OnTextToolFinished(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnTextToolFinished`; quem o dispara é DESCONHECIDO |
| 83 | `remove_OnTextToolFinished` | remover | remove_OnTextToolFinished(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnTextToolFinished`; quem o dispara é DESCONHECIDO |
| 84 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ThumbnailViewModel` (núcleo)

Miniatura de um ficheiro e o seu estado de carregamento.

#### `PaintStudio.ViewModel.__IThumbnailViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200025d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Preview` | getter | get_Preview() : `Windows.UI.Xaml.Media.Imaging.BitmapImage` | acessor da propriedade `Preview` |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |

#### `PaintStudio.ViewModel.ThumbnailViewModel`

classe, núcleo. Token `0x0200025e`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IThumbnailViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Preview` | getter | get_Preview() : `Windows.UI.Xaml.Media.Imaging.BitmapImage` | acessor da propriedade `Preview` |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |

### Família `Tool` (núcleo)

Contrato de uma ferramenta que o utilizador escolhe na barra. Só se sabe que existe e que é implementada por tipos concretos do mesmo conjunto.

#### `PaintStudio.ViewModel.ITool`

interface, núcleo. Token `0x02000064`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlockProvider`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ToolType` | getter | get_ToolType() : `PaintStudio.ViewModel.ToolType` | acessor da propriedade `ToolType` |
| 2 | `get_ToolID` | getter | get_ToolID() : `string` | acessor da propriedade `ToolID` |
| 3 | `get_ToolName` | getter | get_ToolName() : `string` | acessor da propriedade `ToolName` |
| 4 | `get_ToolNameHeader` | getter | get_ToolNameHeader() : `string` | acessor da propriedade `ToolNameHeader` |
| 5 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 6 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 7 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 8 | `get_ToolCursor` | getter | get_ToolCursor() : `PaintStudio.Cursors.CustomCursor` | acessor da propriedade `ToolCursor` |
| 9 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 10 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 11 | `get_Enabled` | getter | get_Enabled() : `bool` | acessor da propriedade `Enabled` |
| 12 | `set_Enabled` | setter | set_Enabled(`bool`) | acessor da propriedade `Enabled` |
| 13 | `get_ToolInteractorTypes` | getter | get_ToolInteractorTypes() : `Windows.Foundation.Collections.IVector`1<valuetype:420>` | acessor da propriedade `ToolInteractorTypes` |
| 14 | `set_ToolInteractorTypes` | setter | set_ToolInteractorTypes(`Windows.Foundation.Collections.IVector`1<valuetype:420>`) | acessor da propriedade `ToolInteractorTypes` |
| 15 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 16 | `add_SupportsFreeViewModeChanged` | adder | add_SupportsFreeViewModeChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SupportsFreeViewModeChanged`; quem o dispara é DESCONHECIDO |
| 17 | `remove_SupportsFreeViewModeChanged` | remover | remove_SupportsFreeViewModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SupportsFreeViewModeChanged`; quem o dispara é DESCONHECIDO |
| 18 | `add_OnInteractorTypesChanged` | adder | add_OnInteractorTypesChanged(`PaintStudio.ViewModel.InteractorTypesChangedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnInteractorTypesChanged`; quem o dispara é DESCONHECIDO |
| 19 | `remove_OnInteractorTypesChanged` | remover | remove_OnInteractorTypesChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnInteractorTypesChanged`; quem o dispara é DESCONHECIDO |
| 20 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 21 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 22 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 23 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 24 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 25 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 26 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 27 | `SetDefaultHelpContext` | metodo | SetDefaultHelpContext() | finalidade DESCONHECIDO |
| 28 | `OnPostSelected` | metodo | OnPostSelected() | finalidade DESCONHECIDO |
| 29 | `get_PresentsContext` | getter | get_PresentsContext() : `bool` | acessor da propriedade `PresentsContext` |
| 30 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 31 | `add_OnEnabledChanged` | adder | add_OnEnabledChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnEnabledChanged`; quem o dispara é DESCONHECIDO |
| 32 | `remove_OnEnabledChanged` | remover | remove_OnEnabledChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnEnabledChanged`; quem o dispara é DESCONHECIDO |

### Família `ToolBase` (núcleo)

Base de todas as ferramentas. Expõe o que toda a ferramenta tem de ter para entrar na barra de ferramentas e para expor o seu estado, o seu nome e o seu contexto de ecrã. A finalidade exacta de cada membro é DESCONHECIDO.

#### `PaintStudio.ViewModel.__IToolBasePublicNonVirtuals`

interface, núcleo. Token `0x0200008c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_ToolChangeRequested` | adder | add_ToolChangeRequested(`PaintStudio.ViewModel.ToolChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ToolChangeRequested`; quem o dispara é DESCONHECIDO |
| 2 | `remove_ToolChangeRequested` | remover | remove_ToolChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ToolChangeRequested`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IToolBaseProtectedNonVirtuals`

interface, núcleo. Token `0x0200008d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetToolNameHeader` | metodo | SetToolNameHeader(`string`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IToolBaseProtectedVirtuals`

interface, núcleo. Token `0x0200008e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 2 | `set_ColorPalette` | setter | set_ColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `ColorPalette` |

#### `PaintStudio.ViewModel.__IToolBaseProtectedFactory`

interface, núcleo. Token `0x0200008f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ToolBase`

classe, núcleo. Token `0x02000090`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlockProvider`, `PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IToolBasePublicNonVirtuals`, `PaintStudio.ViewModel.__IToolBaseProtectedNonVirtuals`, `PaintStudio.ViewModel.__IToolBaseProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ToolType` | getter | get_ToolType() : `PaintStudio.ViewModel.ToolType` | acessor da propriedade `ToolType` |
| 2 | `get_ToolID` | getter | get_ToolID() : `string` | acessor da propriedade `ToolID` |
| 3 | `get_ToolName` | getter | get_ToolName() : `string` | acessor da propriedade `ToolName` |
| 4 | `get_ToolNameHeader` | getter | get_ToolNameHeader() : `string` | acessor da propriedade `ToolNameHeader` |
| 5 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 6 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 7 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 8 | `get_ToolCursor` | getter | get_ToolCursor() : `PaintStudio.Cursors.CustomCursor` | acessor da propriedade `ToolCursor` |
| 9 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 10 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 11 | `set_ColorPalette` | setter | set_ColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `ColorPalette` |
| 12 | `get_Enabled` | getter | get_Enabled() : `bool` | acessor da propriedade `Enabled` |
| 13 | `set_Enabled` | setter | set_Enabled(`bool`) | acessor da propriedade `Enabled` |
| 14 | `get_ToolInteractorTypes` | getter | get_ToolInteractorTypes() : `Windows.Foundation.Collections.IVector`1<valuetype:420>` | acessor da propriedade `ToolInteractorTypes` |
| 15 | `set_ToolInteractorTypes` | setter | set_ToolInteractorTypes(`Windows.Foundation.Collections.IVector`1<valuetype:420>`) | acessor da propriedade `ToolInteractorTypes` |
| 16 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 17 | `add_SupportsFreeViewModeChanged` | adder | add_SupportsFreeViewModeChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SupportsFreeViewModeChanged`; quem o dispara é DESCONHECIDO |
| 18 | `remove_SupportsFreeViewModeChanged` | remover | remove_SupportsFreeViewModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SupportsFreeViewModeChanged`; quem o dispara é DESCONHECIDO |
| 19 | `add_OnInteractorTypesChanged` | adder | add_OnInteractorTypesChanged(`PaintStudio.ViewModel.InteractorTypesChangedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnInteractorTypesChanged`; quem o dispara é DESCONHECIDO |
| 20 | `remove_OnInteractorTypesChanged` | remover | remove_OnInteractorTypesChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnInteractorTypesChanged`; quem o dispara é DESCONHECIDO |
| 21 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 22 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 23 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 24 | `CancelTransaction` | metodo | CancelTransaction() | INFERIDO pelo nome: operação de cancelamento |
| 25 | `PrepareUndo` | metodo | PrepareUndo() | finalidade DESCONHECIDO |
| 26 | `PrepareRedo` | metodo | PrepareRedo() | finalidade DESCONHECIDO |
| 27 | `PinchZooming` | metodo | PinchZooming() | finalidade DESCONHECIDO |
| 28 | `SetDefaultHelpContext` | metodo | SetDefaultHelpContext() | finalidade DESCONHECIDO |
| 29 | `OnPostSelected` | metodo | OnPostSelected() | finalidade DESCONHECIDO |
| 30 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |
| 31 | `add_ToolChangeRequested` | adder | add_ToolChangeRequested(`PaintStudio.ViewModel.ToolChangeRequestedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ToolChangeRequested`; quem o dispara é DESCONHECIDO |
| 32 | `remove_ToolChangeRequested` | remover | remove_ToolChangeRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ToolChangeRequested`; quem o dispara é DESCONHECIDO |
| 33 | `get_PresentsContext` | getter | get_PresentsContext() : `bool` | acessor da propriedade `PresentsContext` |
| 34 | `get_OffersSelection` | getter | get_OffersSelection() : `bool` | acessor da propriedade `OffersSelection` |
| 35 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 36 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 37 | `add_OnEnabledChanged` | adder | add_OnEnabledChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnEnabledChanged`; quem o dispara é DESCONHECIDO |
| 38 | `remove_OnEnabledChanged` | remover | remove_OnEnabledChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnEnabledChanged`; quem o dispara é DESCONHECIDO |
| 39 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 40 | `SetToolNameHeader` | metodo | SetToolNameHeader(`string`) | finalidade DESCONHECIDO |
| 41 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ToolGroup` (núcleo)

Agrupamento de ferramentas que aparece como um só item e alterna entre elas.

#### `PaintStudio.ViewModel.IToolGroup`

interface, núcleo. Token `0x020001de`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `AddToolboxBlock` | metodo | AddToolboxBlock(`PaintStudio.ViewModel.IToolBoxBlock`) | INFERIDO pelo nome: operação de adição |
| 2 | `AddCommandBlock` | metodo | AddCommandBlock(`PaintStudio.ViewModel.CommandBlock`) | INFERIDO pelo nome: operação de adição |
| 3 | `ContainsTool` | metodo | ContainsTool(`PaintStudio.ViewModel.ITool`) : `bool` | finalidade DESCONHECIDO |
| 4 | `FindTool` | metodo | FindTool(`PaintStudio.ViewModel.ToolType`) : `PaintStudio.ViewModel.ITool` | finalidade DESCONHECIDO |
| 5 | `get_DefaultTool` | getter | get_DefaultTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `DefaultTool` |
| 6 | `set_DefaultTool` | setter | set_DefaultTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `DefaultTool` |
| 7 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 8 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 9 | `get_ClearedManipulationTool` | getter | get_ClearedManipulationTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `ClearedManipulationTool` |
| 10 | `set_ClearedManipulationTool` | setter | set_ClearedManipulationTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `ClearedManipulationTool` |
| 11 | `get_ToolSelectionEnabled` | getter | get_ToolSelectionEnabled() : `bool` | acessor da propriedade `ToolSelectionEnabled` |
| 12 | `set_ToolSelectionEnabled` | setter | set_ToolSelectionEnabled(`bool`) | acessor da propriedade `ToolSelectionEnabled` |
| 13 | `add_SelectedToolChanged` | adder | add_SelectedToolChanged(`PaintStudio.ViewModel.SelectedToolChangedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 14 | `remove_SelectedToolChanged` | remover | remove_SelectedToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 15 | `VerifySelectedTool` | metodo | VerifySelectedTool() | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IToolGroupProtectedVirtuals`

interface, núcleo. Token `0x020001df`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IToolGroupProtectedFactory`

interface, núcleo. Token `0x020001e0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ToolGroup`

classe, núcleo. Token `0x020001e1`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IAccessKeyProvider`, `PaintStudio.ViewModel.IToolGroup`, `PaintStudio.ViewModel.__IToolGroupProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `ContainsTool` | metodo | ContainsTool(`PaintStudio.ViewModel.ITool`) : `bool` | finalidade DESCONHECIDO |
| 2 | `FindTool` | metodo | FindTool(`PaintStudio.ViewModel.ToolType`) : `PaintStudio.ViewModel.ITool` | finalidade DESCONHECIDO |
| 3 | `get_DefaultTool` | getter | get_DefaultTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `DefaultTool` |
| 4 | `set_DefaultTool` | setter | set_DefaultTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `DefaultTool` |
| 5 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 6 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 7 | `get_ClearedManipulationTool` | getter | get_ClearedManipulationTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `ClearedManipulationTool` |
| 8 | `set_ClearedManipulationTool` | setter | set_ClearedManipulationTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `ClearedManipulationTool` |
| 9 | `get_AccessKey` | getter | get_AccessKey() : `string` | acessor da propriedade `AccessKey` |
| 10 | `get_ToolSelectionEnabled` | getter | get_ToolSelectionEnabled() : `bool` | acessor da propriedade `ToolSelectionEnabled` |
| 11 | `set_ToolSelectionEnabled` | setter | set_ToolSelectionEnabled(`bool`) | acessor da propriedade `ToolSelectionEnabled` |
| 12 | `add_SelectedToolChanged` | adder | add_SelectedToolChanged(`PaintStudio.ViewModel.SelectedToolChangedDelegate`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 13 | `remove_SelectedToolChanged` | remover | remove_SelectedToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 14 | `AddToolboxBlock` | metodo | AddToolboxBlock(`PaintStudio.ViewModel.IToolBoxBlock`) | INFERIDO pelo nome: operação de adição |
| 15 | `AddCommandBlock` | metodo | AddCommandBlock(`PaintStudio.ViewModel.CommandBlock`) | INFERIDO pelo nome: operação de adição |
| 16 | `VerifySelectedTool` | metodo | VerifySelectedTool() | finalidade DESCONHECIDO |
| 17 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `ToolViewModelInjector` (núcleo)

Injeta a instância de view model de uma ferramenta a partir da fábrica declarada pela própria ferramenta.

#### `PaintStudio.ViewModel.IToolViewModelInjector`

interface, núcleo. Token `0x020000f6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `UpdateActiveTool` | metodo | UpdateActiveTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de atualização |

### Família `ToolsViewModel` (núcleo)

Lista de ferramentas disponíveis e esquema da barra de ferramentas. Recebe o `CustomCursor` do alvo e decide que ferramenta fica ativa, mas não fala com o motor diretamente: delega em cada ferramenta.

#### `PaintStudio.ViewModel.IToolsViewModel`

interface, núcleo. Token `0x020000f5`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnActiveToolChanged` | adder | add_OnActiveToolChanged(`PaintStudio.ViewModel.OnActiveToolChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnActiveToolChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnActiveToolChanged` | remover | remove_OnActiveToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnActiveToolChanged`; quem o dispara é DESCONHECIDO |
| 3 | `add_OnSupportToolChanged` | adder | add_OnSupportToolChanged(`PaintStudio.ViewModel.OnSupportToolChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnSupportToolChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_OnSupportToolChanged` | remover | remove_OnSupportToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnSupportToolChanged`; quem o dispara é DESCONHECIDO |
| 5 | `get_ToolSelectionEnabled` | getter | get_ToolSelectionEnabled() : `bool` | acessor da propriedade `ToolSelectionEnabled` |
| 6 | `get_PreviousToolTab` | getter | get_PreviousToolTab() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `PreviousToolTab` |
| 7 | `get_Tools` | getter | get_Tools() : `Windows.Foundation.Collections.IVector`1<class:400>` | acessor da propriedade `Tools` |
| 8 | `get_SelectedToolTab` | getter | get_SelectedToolTab() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedToolTab` |
| 9 | `set_SelectedToolTab` | setter | set_SelectedToolTab(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedToolTab` |
| 10 | `get_SidebarTool` | getter | get_SidebarTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SidebarTool` |
| 11 | `set_SidebarTool` | setter | set_SidebarTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SidebarTool` |
| 12 | `get_ActiveTool` | getter | get_ActiveTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `ActiveTool` |
| 13 | `set_ActiveTool` | setter | set_ActiveTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `ActiveTool` |
| 14 | `get_SupportTool` | getter | get_SupportTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SupportTool` |
| 15 | `set_SupportTool` | setter | set_SupportTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SupportTool` |
| 16 | `get_CurrentToolCursor` | getter | get_CurrentToolCursor() : `PaintStudio.Cursors.CustomCursor` | acessor da propriedade `CurrentToolCursor` |
| 17 | `set_CurrentToolCursor` | setter | set_CurrentToolCursor(`PaintStudio.Cursors.CustomCursor`) | acessor da propriedade `CurrentToolCursor` |
| 18 | `get_DragAndDroppedStorageItems` | getter | get_DragAndDroppedStorageItems() : `Windows.ApplicationModel.DataTransfer.DataPackageView` | acessor da propriedade `DragAndDroppedStorageItems` |
| 19 | `set_DragAndDroppedStorageItems` | setter | set_DragAndDroppedStorageItems(`Windows.ApplicationModel.DataTransfer.DataPackageView`) | acessor da propriedade `DragAndDroppedStorageItems` |
| 20 | `get_SelectToolVM` | getter | get_SelectToolVM() : `PaintStudio.ViewModel.ISelectionTool` | acessor da propriedade `SelectToolVM` |
| 21 | `get_Import3dTool` | getter | get_Import3dTool() : `PaintStudio.ViewModel.IImport3dObjectViewModel` | acessor da propriedade `Import3dTool` |
| 22 | `get_InputQueue` | getter | get_InputQueue() : `PaintStudio.ViewModel.IInputQueue` | acessor da propriedade `InputQueue` |
| 23 | `get_InputPreview` | getter | get_InputPreview() : `PaintStudio.ViewModel.IInputPreview` | acessor da propriedade `InputPreview` |
| 24 | `get_SidebarNarratorText` | getter | get_SidebarNarratorText() : `string` | acessor da propriedade `SidebarNarratorText` |
| 25 | `get_IsPinchZooming` | getter | get_IsPinchZooming() : `bool` | acessor da propriedade `IsPinchZooming` |
| 26 | `set_IsPinchZooming` | setter | set_IsPinchZooming(`bool`) | acessor da propriedade `IsPinchZooming` |
| 27 | `PrepareToolsForUndo` | metodo | PrepareToolsForUndo() | finalidade DESCONHECIDO |
| 28 | `PrepareToolsForRedo` | metodo | PrepareToolsForRedo() | finalidade DESCONHECIDO |
| 29 | `PrepareToolsForFileOperations` | metodo | PrepareToolsForFileOperations() | finalidade DESCONHECIDO |
| 30 | `ResetSessionDefaults` | metodo | ResetSessionDefaults() | INFERIDO pelo nome: operação de reposição |
| 31 | `ChangeToTool` | metodo | ChangeToTool(`PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |
| 32 | `ChangeToPublishView` | metodo | ChangeToPublishView() | finalidade DESCONHECIDO |
| 33 | `ChangeToCommunityTab` | metodo | ChangeToCommunityTab() | finalidade DESCONHECIDO |
| 34 | `SwitchToCanvasTab` | metodo | SwitchToCanvasTab() | INFERIDO pelo nome: operação de mudança |
| 35 | `ResetActiveToolTab` | metodo | ResetActiveToolTab() | INFERIDO pelo nome: operação de reposição |
| 36 | `GoBackToPreviousToolTab` | metodo | GoBackToPreviousToolTab() | finalidade DESCONHECIDO |
| 37 | `CancelAllToolActions` | metodo | CancelAllToolActions() | INFERIDO pelo nome: operação de cancelamento |
| 38 | `get_IsPipetteSelected` | getter | get_IsPipetteSelected() : `bool` | acessor da propriedade `IsPipetteSelected` |
| 39 | `set_IsPipetteSelected` | setter | set_IsPipetteSelected(`bool`) | acessor da propriedade `IsPipetteSelected` |
| 40 | `FindTool` | metodo | FindTool(`PaintStudio.ViewModel.ToolType`) : `PaintStudio.ViewModel.ITool` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IToolsViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020000f7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ChangeToCanvasToolCanvasModeCommand` | getter | get_ChangeToCanvasToolCanvasModeCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ChangeToCanvasToolCanvasModeCommand` |

#### `PaintStudio.ViewModel.__IToolsViewModelProtectedVirtuals`

interface, núcleo. Token `0x020000f8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ToolsViewModel`

classe, núcleo. Token `0x020000f9`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IToolsViewModel`, `PaintStudio.ViewModel.IToolViewModelInjector`, `PaintStudio.ViewModel.__IToolsViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IToolsViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnActiveToolChanged` | adder | add_OnActiveToolChanged(`PaintStudio.ViewModel.OnActiveToolChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnActiveToolChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnActiveToolChanged` | remover | remove_OnActiveToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnActiveToolChanged`; quem o dispara é DESCONHECIDO |
| 3 | `add_OnSupportToolChanged` | adder | add_OnSupportToolChanged(`PaintStudio.ViewModel.OnSupportToolChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnSupportToolChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_OnSupportToolChanged` | remover | remove_OnSupportToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnSupportToolChanged`; quem o dispara é DESCONHECIDO |
| 5 | `get_ToolSelectionEnabled` | getter | get_ToolSelectionEnabled() : `bool` | acessor da propriedade `ToolSelectionEnabled` |
| 6 | `get_Tools` | getter | get_Tools() : `Windows.Foundation.Collections.IVector`1<class:400>` | acessor da propriedade `Tools` |
| 7 | `get_SelectToolVM` | getter | get_SelectToolVM() : `PaintStudio.ViewModel.ISelectionTool` | acessor da propriedade `SelectToolVM` |
| 8 | `get_PreviousToolTab` | getter | get_PreviousToolTab() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `PreviousToolTab` |
| 9 | `get_DragAndDroppedStorageItems` | getter | get_DragAndDroppedStorageItems() : `Windows.ApplicationModel.DataTransfer.DataPackageView` | acessor da propriedade `DragAndDroppedStorageItems` |
| 10 | `set_DragAndDroppedStorageItems` | setter | set_DragAndDroppedStorageItems(`Windows.ApplicationModel.DataTransfer.DataPackageView`) | acessor da propriedade `DragAndDroppedStorageItems` |
| 11 | `get_SelectedToolTab` | getter | get_SelectedToolTab() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedToolTab` |
| 12 | `set_SelectedToolTab` | setter | set_SelectedToolTab(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedToolTab` |
| 13 | `get_SidebarTool` | getter | get_SidebarTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SidebarTool` |
| 14 | `set_SidebarTool` | setter | set_SidebarTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SidebarTool` |
| 15 | `get_SidebarNarratorText` | getter | get_SidebarNarratorText() : `string` | acessor da propriedade `SidebarNarratorText` |
| 16 | `get_ActiveTool` | getter | get_ActiveTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `ActiveTool` |
| 17 | `set_ActiveTool` | setter | set_ActiveTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `ActiveTool` |
| 18 | `get_SupportTool` | getter | get_SupportTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SupportTool` |
| 19 | `set_SupportTool` | setter | set_SupportTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SupportTool` |
| 20 | `get_CurrentToolCursor` | getter | get_CurrentToolCursor() : `PaintStudio.Cursors.CustomCursor` | acessor da propriedade `CurrentToolCursor` |
| 21 | `set_CurrentToolCursor` | setter | set_CurrentToolCursor(`PaintStudio.Cursors.CustomCursor`) | acessor da propriedade `CurrentToolCursor` |
| 22 | `get_Import3dTool` | getter | get_Import3dTool() : `PaintStudio.ViewModel.IImport3dObjectViewModel` | acessor da propriedade `Import3dTool` |
| 23 | `get_InputQueue` | getter | get_InputQueue() : `PaintStudio.ViewModel.IInputQueue` | acessor da propriedade `InputQueue` |
| 24 | `get_InputPreview` | getter | get_InputPreview() : `PaintStudio.ViewModel.IInputPreview` | acessor da propriedade `InputPreview` |
| 25 | `get_IsPipetteSelected` | getter | get_IsPipetteSelected() : `bool` | acessor da propriedade `IsPipetteSelected` |
| 26 | `set_IsPipetteSelected` | setter | set_IsPipetteSelected(`bool`) | acessor da propriedade `IsPipetteSelected` |
| 27 | `get_IsPinchZooming` | getter | get_IsPinchZooming() : `bool` | acessor da propriedade `IsPinchZooming` |
| 28 | `set_IsPinchZooming` | setter | set_IsPinchZooming(`bool`) | acessor da propriedade `IsPinchZooming` |
| 29 | `PrepareToolsForUndo` | metodo | PrepareToolsForUndo() | finalidade DESCONHECIDO |
| 30 | `PrepareToolsForRedo` | metodo | PrepareToolsForRedo() | finalidade DESCONHECIDO |
| 31 | `ResetSessionDefaults` | metodo | ResetSessionDefaults() | INFERIDO pelo nome: operação de reposição |
| 32 | `PrepareToolsForFileOperations` | metodo | PrepareToolsForFileOperations() | finalidade DESCONHECIDO |
| 33 | `GoBackToPreviousToolTab` | metodo | GoBackToPreviousToolTab() | finalidade DESCONHECIDO |
| 34 | `ChangeToTool` | metodo | ChangeToTool(`PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |
| 35 | `ChangeToPublishView` | metodo | ChangeToPublishView() | finalidade DESCONHECIDO |
| 36 | `ChangeToCommunityTab` | metodo | ChangeToCommunityTab() | finalidade DESCONHECIDO |
| 37 | `SwitchToCanvasTab` | metodo | SwitchToCanvasTab() | INFERIDO pelo nome: operação de mudança |
| 38 | `ResetActiveToolTab` | metodo | ResetActiveToolTab() | INFERIDO pelo nome: operação de reposição |
| 39 | `UpdateActiveTool` | metodo | UpdateActiveTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de atualização |
| 40 | `FindTool` | metodo | FindTool(`PaintStudio.ViewModel.ToolType`) : `PaintStudio.ViewModel.ITool` | finalidade DESCONHECIDO |
| 41 | `CancelAllToolActions` | metodo | CancelAllToolActions() | INFERIDO pelo nome: operação de cancelamento |
| 42 | `get_ChangeToCanvasToolCanvasModeCommand` | getter | get_ChangeToCanvasToolCanvasModeCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ChangeToCanvasToolCanvasModeCommand` |

### Família `UnitsHelper` (núcleo)

Conversão entre as unidades internas e as unidades de ficheiro. É uma classe utilitária com métodos estáticos.

#### `PaintStudio.ViewModel.__IUnitsHelperPublicNonVirtuals`

interface, núcleo. Token `0x0200007f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IUnitsHelperStatics`

interface, núcleo. Token `0x02000080`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `UnitName` | metodo | UnitName(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | finalidade DESCONHECIDO |
| 2 | `UnitSuffix` | metodo | UnitSuffix(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | finalidade DESCONHECIDO |
| 3 | `TextFormat` | metodo | TextFormat(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | finalidade DESCONHECIDO |
| 4 | `SpeechFormat` | metodo | SpeechFormat(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.UnitsHelper`

classe, núcleo. Token `0x02000081`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IUnitsHelperPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `UnitName` | metodo | UnitName(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | método estático |
| 2 | `UnitSuffix` | metodo | UnitSuffix(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | método estático |
| 3 | `TextFormat` | metodo | TextFormat(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | método estático |
| 4 | `SpeechFormat` | metodo | SpeechFormat(`PaintStudio.ViewModel.Units`, `CommonUtils.Localisation.ILocalisationManager`) : `string` | método estático |
| 5 | `.ctor` | metodo | .ctor() | construtor |

### Família `VideoExportViewModel` (núcleo)

Exportação de vídeo. Recebe `CoreEngine.IVideoExportService` e `IEdpService`.

#### `PaintStudio.ViewModel.__IVideoExportViewModelPublicNonVirtuals`

interface, núcleo. Token `0x020001b6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnVideoExportEnabledChanged` | adder | add_OnVideoExportEnabledChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnVideoExportEnabledChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnVideoExportEnabledChanged` | remover | remove_OnVideoExportEnabledChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnVideoExportEnabledChanged`; quem o dispara é DESCONHECIDO |
| 3 | `get_VideoExportEnabled` | getter | get_VideoExportEnabled() : `bool` | acessor da propriedade `VideoExportEnabled` |
| 4 | `get_CanSave` | getter | get_CanSave() : `bool` | acessor da propriedade `CanSave` |
| 5 | `get_IsRecording` | getter | get_IsRecording() : `bool` | acessor da propriedade `IsRecording` |
| 6 | `set_IsRecording` | setter | set_IsRecording(`bool`) | acessor da propriedade `IsRecording` |
| 7 | `ExportToVideo` | metodo | ExportToVideo() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 8 | `Cancel` | metodo | Cancel() | INFERIDO pelo nome: operação de cancelamento |

#### `PaintStudio.ViewModel.__IVideoExportViewModelProtectedNonVirtuals`

interface, núcleo. Token `0x020001b7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IVideoExportViewModelFactory`

interface, núcleo. Token `0x020001b8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CoreEngine.IVideoExportService`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IEdpService`, `PaintStudio.ViewModel.ILoadingViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.VideoExportViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.VideoExportViewModel`

classe, núcleo. Token `0x020001b9`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IVideoExportViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IVideoExportViewModelProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CoreEngine.IVideoExportService`, `CommonUtils.Localisation.ILocalisationManager`, `CoreEngine.IEdpService`, `PaintStudio.ViewModel.ILoadingViewModel`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `add_OnVideoExportEnabledChanged` | adder | add_OnVideoExportEnabledChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnVideoExportEnabledChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_OnVideoExportEnabledChanged` | remover | remove_OnVideoExportEnabledChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnVideoExportEnabledChanged`; quem o dispara é DESCONHECIDO |
| 4 | `get_VideoExportEnabled` | getter | get_VideoExportEnabled() : `bool` | acessor da propriedade `VideoExportEnabled` |
| 5 | `get_CanSave` | getter | get_CanSave() : `bool` | acessor da propriedade `CanSave` |
| 6 | `get_IsRecording` | getter | get_IsRecording() : `bool` | acessor da propriedade `IsRecording` |
| 7 | `set_IsRecording` | setter | set_IsRecording(`bool`) | acessor da propriedade `IsRecording` |
| 8 | `ExportToVideo` | metodo | ExportToVideo() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 9 | `Cancel` | metodo | Cancel() | INFERIDO pelo nome: operação de cancelamento |

### Família `VideoViewModel` (núcleo)

Estado de um vídeo importado na cena.

#### `PaintStudio.ViewModel.__IVideoViewModelPublicNonVirtuals`

interface, núcleo. Token `0x0200025f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ThumbnailData` | getter | get_ThumbnailData() : `PaintStudio.ViewModel.ThumbnailViewModel` | acessor da propriedade `ThumbnailData` |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_Uri` | getter | get_Uri() : `Windows.Foundation.Uri` | acessor da propriedade `Uri` |
| 4 | `get_Captions` | getter | get_Captions() : `Windows.Foundation.Uri` | acessor da propriedade `Captions` |
| 5 | `get_CaptionsLanguage` | getter | get_CaptionsLanguage() : `string` | acessor da propriedade `CaptionsLanguage` |
| 6 | `get_IsCaptionsEnabledByDefault` | getter | get_IsCaptionsEnabledByDefault() : `bool` | acessor da propriedade `IsCaptionsEnabledByDefault` |
| 7 | `get_PlaybackPosition` | getter | get_PlaybackPosition() : `Windows.Foundation.TimeSpan` | acessor da propriedade `PlaybackPosition` |
| 8 | `set_PlaybackPosition` | setter | set_PlaybackPosition(`Windows.Foundation.TimeSpan`) | acessor da propriedade `PlaybackPosition` |

#### `PaintStudio.ViewModel.__IVideoViewModelFactory`

interface, núcleo. Token `0x02000260`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`Windows.UI.Xaml.Media.Imaging.BitmapImage`, `Windows.Foundation.Uri`, `string`, `Windows.Foundation.Uri`, `string`, `bool`) : `PaintStudio.ViewModel.VideoViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.VideoViewModel`

classe, núcleo. Token `0x02000261`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IVideoViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`Windows.UI.Xaml.Media.Imaging.BitmapImage`, `Windows.Foundation.Uri`, `string`, `Windows.Foundation.Uri`, `string`, `bool`) | construtor |
| 2 | `get_ThumbnailData` | getter | get_ThumbnailData() : `PaintStudio.ViewModel.ThumbnailViewModel` | acessor da propriedade `ThumbnailData` |
| 3 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 4 | `get_Uri` | getter | get_Uri() : `Windows.Foundation.Uri` | acessor da propriedade `Uri` |
| 5 | `get_Captions` | getter | get_Captions() : `Windows.Foundation.Uri` | acessor da propriedade `Captions` |
| 6 | `get_CaptionsLanguage` | getter | get_CaptionsLanguage() : `string` | acessor da propriedade `CaptionsLanguage` |
| 7 | `get_IsCaptionsEnabledByDefault` | getter | get_IsCaptionsEnabledByDefault() : `bool` | acessor da propriedade `IsCaptionsEnabledByDefault` |
| 8 | `get_PlaybackPosition` | getter | get_PlaybackPosition() : `Windows.Foundation.TimeSpan` | acessor da propriedade `PlaybackPosition` |
| 9 | `set_PlaybackPosition` | setter | set_PlaybackPosition(`Windows.Foundation.TimeSpan`) | acessor da propriedade `PlaybackPosition` |

### Família `ViewModelToolNavigator` (núcleo)

Navega de uma ferramenta para outra mantendo o contexto partilhado.

#### `PaintStudio.ViewModel.IViewModelToolNavigator`

interface, núcleo. Token `0x020000fb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `RequestTool` | metodo | RequestTool(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de pedido |

### Família `VolumeBrushToolViewModel` (núcleo)

Pincel de volume. Recebe `CoreEngine.IVolumeBrushTool` e `IHelpService`.

#### `PaintStudio.ViewModel.__IVolumeBrushToolViewModelPublicNonVirtuals`

interface, núcleo. Token `0x02000229`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FreehandPathVM` | getter | get_FreehandPathVM() : `PaintStudio.ViewModel.FreehandPathViewModel` | acessor da propriedade `FreehandPathVM` |
| 2 | `get_ClockFill` | getter | get_ClockFill() : `r4` | acessor da propriedade `ClockFill` |
| 3 | `get_CompleteEditPosition` | getter | get_CompleteEditPosition() : `Windows.Foundation.Point` | acessor da propriedade `CompleteEditPosition` |
| 4 | `get_CompleteEdit` | getter | get_CompleteEdit() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CompleteEdit` |
| 5 | `get_CancelEdit` | getter | get_CancelEdit() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CancelEdit` |
| 6 | `get_SelectEditableStrokeCommands` | getter | get_SelectEditableStrokeCommands() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `SelectEditableStrokeCommands` |
| 7 | `get_PathEditorVM` | getter | get_PathEditorVM() : `PaintStudio.ViewModel.PathEditorViewModel` | acessor da propriedade `PathEditorVM` |

#### `PaintStudio.ViewModel.__IVolumeBrushToolViewModelProtectedVirtuals`

interface, núcleo. Token `0x0200022a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IVolumeBrushToolViewModelFactory`

interface, núcleo. Token `0x0200022b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CoreEngine.IVolumeBrushTool`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `CoreEngine.IHelpService`, `CoreEngine.IAppStateTracker`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) : `PaintStudio.ViewModel.VolumeBrushToolViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.VolumeBrushToolViewModel`

classe, núcleo. Token `0x0200022c`. Estende `PaintStudio.ViewModel.ToolBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IRedoOverrider`, `PaintStudio.ViewModel.IUndoRedoOverrider`, `PaintStudio.ViewModel.ISelectAllOverrider`, `PaintStudio.ViewModel.__IVolumeBrushToolViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IVolumeBrushToolViewModelProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CoreEngine.IVolumeBrushTool`, `CommonUtils.Localisation.ILocalisationManager`, `CommonUtils.IDialogHelper`, `CoreEngine.IHelpService`, `CoreEngine.IAppStateTracker`, `bool`, `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`) | construtor |
| 2 | `get_FreehandPathVM` | getter | get_FreehandPathVM() : `PaintStudio.ViewModel.FreehandPathViewModel` | acessor da propriedade `FreehandPathVM` |
| 3 | `get_ClockFill` | getter | get_ClockFill() : `r4` | acessor da propriedade `ClockFill` |
| 4 | `get_CompleteEditPosition` | getter | get_CompleteEditPosition() : `Windows.Foundation.Point` | acessor da propriedade `CompleteEditPosition` |
| 5 | `get_CompleteEdit` | getter | get_CompleteEdit() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CompleteEdit` |
| 6 | `get_CancelEdit` | getter | get_CancelEdit() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CancelEdit` |
| 7 | `get_SelectEditableStrokeCommands` | getter | get_SelectEditableStrokeCommands() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `SelectEditableStrokeCommands` |
| 8 | `get_PathEditorVM` | getter | get_PathEditorVM() : `PaintStudio.ViewModel.PathEditorViewModel` | acessor da propriedade `PathEditorVM` |
| 9 | `GetSelected` | metodo | GetSelected() : `bool` | finalidade DESCONHECIDO |
| 10 | `SetSelected` | metodo | SetSelected(`bool`) | finalidade DESCONHECIDO |
| 11 | `get_SupportsFreeViewMode` | getter | get_SupportsFreeViewMode() : `bool` | acessor da propriedade `SupportsFreeViewMode` |
| 12 | `CompleteTransaction` | metodo | CompleteTransaction() | INFERIDO pelo nome: operação de conclusão |
| 13 | `SelectAll` | metodo | SelectAll() : `bool` | INFERIDO pelo nome: operação de seleção |
| 14 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 15 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 16 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 17 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |
| 18 | `add_HasIsInCustomUndoRedoModeChanged` | adder | add_HasIsInCustomUndoRedoModeChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 19 | `remove_HasIsInCustomUndoRedoModeChanged` | remover | remove_HasIsInCustomUndoRedoModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 20 | `get_IsInCustomUndoRedoMode` | getter | get_IsInCustomUndoRedoMode() : `bool` | acessor da propriedade `IsInCustomUndoRedoMode` |
| 21 | `add_HasCustomRedoChanged` | adder | add_HasCustomRedoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 22 | `remove_HasCustomRedoChanged` | remover | remove_HasCustomRedoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 23 | `CustomRedo` | metodo | CustomRedo() : `bool` | finalidade DESCONHECIDO |
| 24 | `get_HasCustomRedoStep` | getter | get_HasCustomRedoStep() : `bool` | acessor da propriedade `HasCustomRedoStep` |
| 25 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `AboutClosedEventHandler` (UI)

Delegado do fecho do ecrã sobre.

#### `PaintStudio.ViewModel.AboutClosedEventHandler`

delegado, UI. Token `0x0200002c`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.IAboutViewModel`) | INFERIDO pelo nome: operação de invocação |

### Família `AboutViewModel` (UI)

Ecrã sobre.

#### `PaintStudio.ViewModel.IAboutViewModel`

interface, UI. Token `0x0200002d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_LicenseUrl` | getter | get_LicenseUrl() : `string` | acessor da propriedade `LicenseUrl` |
| 2 | `get_PrivacyUrl` | getter | get_PrivacyUrl() : `string` | acessor da propriedade `PrivacyUrl` |
| 3 | `get_ServicesAgreementUrl` | getter | get_ServicesAgreementUrl() : `string` | acessor da propriedade `ServicesAgreementUrl` |
| 4 | `get_VersionNum` | getter | get_VersionNum() : `string` | acessor da propriedade `VersionNum` |
| 5 | `get_TermsAndConditionsUrl` | getter | get_TermsAndConditionsUrl() : `string` | acessor da propriedade `TermsAndConditionsUrl` |

#### `PaintStudio.ViewModel.__IAboutViewModelPublicNonVirtuals`

interface, UI. Token `0x0200002e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IAboutViewModelFactory`

interface, UI. Token `0x0200002f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.AboutViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.AboutViewModel`

classe, UI. Token `0x02000030`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IAboutViewModel`, `PaintStudio.ViewModel.__IAboutViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `get_LicenseUrl` | getter | get_LicenseUrl() : `string` | acessor da propriedade `LicenseUrl` |
| 3 | `get_PrivacyUrl` | getter | get_PrivacyUrl() : `string` | acessor da propriedade `PrivacyUrl` |
| 4 | `get_ServicesAgreementUrl` | getter | get_ServicesAgreementUrl() : `string` | acessor da propriedade `ServicesAgreementUrl` |
| 5 | `get_TermsAndConditionsUrl` | getter | get_TermsAndConditionsUrl() : `string` | acessor da propriedade `TermsAndConditionsUrl` |
| 6 | `get_VersionNum` | getter | get_VersionNum() : `string` | acessor da propriedade `VersionNum` |

### Família `AccessKeyProvider` (UI)

Teclas de acesso para leitores de ecrã.

#### `PaintStudio.ViewModel.IAccessKeyProvider`

interface, UI. Token `0x020000cd`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_AccessKey` | getter | get_AccessKey() : `string` | acessor da propriedade `AccessKey` |

### Família `ActionButtonViewModel` (UI)

Família de tipos cujo nome é `ActionButtonViewModel`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.IActionButtonViewModel`

interface, UI. Token `0x0200010a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ActionCommand` | getter | get_ActionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ActionCommand` |
| 2 | `get_CommitActionCommand` | getter | get_CommitActionCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CommitActionCommand` |
| 3 | `get_SupportsAction` | getter | get_SupportsAction() : `bool` | acessor da propriedade `SupportsAction` |
| 4 | `get_ActionButtonId` | getter | get_ActionButtonId() : `string` | acessor da propriedade `ActionButtonId` |
| 5 | `get_CommitActionButtonId` | getter | get_CommitActionButtonId() : `string` | acessor da propriedade `CommitActionButtonId` |
| 6 | `get_ActionButtonName` | getter | get_ActionButtonName() : `string` | acessor da propriedade `ActionButtonName` |
| 7 | `get_CommitActionButtonName` | getter | get_CommitActionButtonName() : `string` | acessor da propriedade `CommitActionButtonName` |

### Família `AppConfig` (UI)

Família de tipos cujo nome é `AppConfig`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.IAppConfig`

interface, UI. Token `0x02000038`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `InitInboxConfigValues` | metodo | InitInboxConfigValues() : `Configuration.IManager` | finalidade DESCONHECIDO |
| 2 | `InitCloudConfigValues` | metodo | InitCloudConfigValues() : `Configuration.IManager` | finalidade DESCONHECIDO |
| 3 | `InitAppConfigValues` | metodo | InitAppConfigValues() | finalidade DESCONHECIDO |
| 4 | `SetUpPersistentValues` | metodo | SetUpPersistentValues() | finalidade DESCONHECIDO |
| 5 | `BeginCloudRetrieval` | metodo | BeginCloudRetrieval() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 6 | `ResetCloudConfigPollTimer` | metodo | ResetCloudConfigPollTimer() | INFERIDO pelo nome: operação de reposição |
| 7 | `LoadCloudConfigCache` | metodo | LoadCloudConfigCache() | INFERIDO pelo nome: operação de carregamento |
| 8 | `add_AppConfigUpdated` | adder | add_AppConfigUpdated(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `AppConfigUpdated`; quem o dispara é DESCONHECIDO |
| 9 | `remove_AppConfigUpdated` | remover | remove_AppConfigUpdated(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `AppConfigUpdated`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IAppConfigProtectedVirtuals`

interface, UI. Token `0x02000039`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.AppConfig`

classe, UI. Token `0x0200003a`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IAppConfig`, `PaintStudio.ViewModel.__IAppConfigProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `InitInboxConfigValues` | metodo | InitInboxConfigValues() : `Configuration.IManager` | finalidade DESCONHECIDO |
| 2 | `InitCloudConfigValues` | metodo | InitCloudConfigValues() : `Configuration.IManager` | finalidade DESCONHECIDO |
| 3 | `InitAppConfigValues` | metodo | InitAppConfigValues() | finalidade DESCONHECIDO |
| 4 | `SetUpPersistentValues` | metodo | SetUpPersistentValues() | finalidade DESCONHECIDO |
| 5 | `BeginCloudRetrieval` | metodo | BeginCloudRetrieval() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 6 | `ResetCloudConfigPollTimer` | metodo | ResetCloudConfigPollTimer() | INFERIDO pelo nome: operação de reposição |
| 7 | `LoadCloudConfigCache` | metodo | LoadCloudConfigCache() | INFERIDO pelo nome: operação de carregamento |
| 8 | `add_AppConfigUpdated` | adder | add_AppConfigUpdated(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `AppConfigUpdated`; quem o dispara é DESCONHECIDO |
| 9 | `remove_AppConfigUpdated` | remover | remove_AppConfigUpdated(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `AppConfigUpdated`; quem o dispara é DESCONHECIDO |

### Família `AutomationDataViewModel` (UI)

Dados de automação para leitores de ecrã.

#### `PaintStudio.ViewModel.IAutomationDataViewModel`

interface, UI. Token `0x0200005e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_DoesCurrentFileNeedToBeSaved` | getter | get_DoesCurrentFileNeedToBeSaved() : `bool` | acessor da propriedade `DoesCurrentFileNeedToBeSaved` |
| 2 | `get_EnterpriseMode` | getter | get_EnterpriseMode() : `string` | acessor da propriedade `EnterpriseMode` |
| 3 | `get_DoesClipboardContainSceneNodeData` | getter | get_DoesClipboardContainSceneNodeData() : `bool` | acessor da propriedade `DoesClipboardContainSceneNodeData` |
| 4 | `get_AppState` | getter | get_AppState() : `string` | acessor da propriedade `AppState` |
| 5 | `get_PanPosition` | getter | get_PanPosition() : `string` | acessor da propriedade `PanPosition` |
| 6 | `get_ZoomPercentage` | getter | get_ZoomPercentage() : `string` | acessor da propriedade `ZoomPercentage` |

#### `PaintStudio.ViewModel.__IAutomationDataViewModelPublicNonVirtuals`

interface, UI. Token `0x0200005f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.AutomationDataViewModel`

classe, UI. Token `0x02000060`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IAutomationDataViewModel`, `PaintStudio.ViewModel.__IAutomationDataViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_DoesCurrentFileNeedToBeSaved` | getter | get_DoesCurrentFileNeedToBeSaved() : `bool` | acessor da propriedade `DoesCurrentFileNeedToBeSaved` |
| 2 | `get_EnterpriseMode` | getter | get_EnterpriseMode() : `string` | acessor da propriedade `EnterpriseMode` |
| 3 | `get_DoesClipboardContainSceneNodeData` | getter | get_DoesClipboardContainSceneNodeData() : `bool` | acessor da propriedade `DoesClipboardContainSceneNodeData` |
| 4 | `get_AppState` | getter | get_AppState() : `string` | acessor da propriedade `AppState` |
| 5 | `get_PanPosition` | getter | get_PanPosition() : `string` | acessor da propriedade `PanPosition` |
| 6 | `get_ZoomPercentage` | getter | get_ZoomPercentage() : `string` | acessor da propriedade `ZoomPercentage` |

### Família `BaseToolBoxBlock` (UI)

Base dos blocos da barra de ferramentas.

#### `PaintStudio.ViewModel.__IBaseToolBoxBlockProtectedVirtuals`

interface, UI. Token `0x02000066`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IBaseToolBoxBlockProtectedFactory`

interface, UI. Token `0x02000067`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.BaseToolBoxBlock`

classe, UI. Token `0x02000068`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.IToolBoxBlock`, `PaintStudio.ViewModel.__IBaseToolBoxBlockProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 2 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_Tools` | getter | get_Tools() : `Windows.Foundation.Collections.IVector`1<class:400>` | acessor da propriedade `Tools` |
| 5 | `set_Tools` | setter | set_Tools(`Windows.Foundation.Collections.IVector`1<class:400>`) | acessor da propriedade `Tools` |
| 6 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 7 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 8 | `add_SelectedToolChanged` | adder | add_SelectedToolChanged(`Windows.Foundation.EventHandler`1<class:400>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_SelectedToolChanged` | remover | remove_SelectedToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 10 | `get_CompressedTooltip` | getter | get_CompressedTooltip() : `string` | acessor da propriedade `CompressedTooltip` |

### Família `BindableBase` (UI)

Base de tudo o que notifica mudanças de propriedade. Estende `Windows.UI.Xaml.DependencyObject` e implementa `INotifyPropertyChanged` e `ICustomPropertyProvider`, o que a torna um objeto de interface do Windows e não uma classe de frontend.

#### `PaintStudio.ViewModel.__IBindableBaseProtectedVirtuals`

interface, UI. Token `0x02000002`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `OnPropertyChanged` | metodo | OnPropertyChanged(`string`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IBindableBaseProtectedFactory`

interface, UI. Token `0x02000003`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.BindableBase`

classe, UI. Token `0x02000004`. Estende `Windows.UI.Xaml.DependencyObject`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Data.INotifyPropertyChanged`, `Windows.UI.Xaml.Data.ICustomPropertyProvider`, `PaintStudio.ViewModel.__IBindableBaseProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_PropertyChanged` | adder | add_PropertyChanged(`Windows.UI.Xaml.Data.PropertyChangedEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PropertyChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_PropertyChanged` | remover | remove_PropertyChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PropertyChanged`; quem o dispara é DESCONHECIDO |
| 3 | `GetCustomProperty` | metodo | GetCustomProperty(`string`) : `Windows.UI.Xaml.Data.ICustomProperty` | finalidade DESCONHECIDO |
| 4 | `GetIndexedProperty` | metodo | GetIndexedProperty(`string`, `Windows.UI.Xaml.Interop.TypeName`) : `Windows.UI.Xaml.Data.ICustomProperty` | finalidade DESCONHECIDO |
| 5 | `GetStringRepresentation` | metodo | GetStringRepresentation() : `string` | finalidade DESCONHECIDO |
| 6 | `get_Type` | getter | get_Type() : `Windows.UI.Xaml.Interop.TypeName` | acessor da propriedade `Type` |
| 7 | `OnPropertyChanged` | metodo | OnPropertyChanged(`string`) | finalidade DESCONHECIDO |

### Família `BindableValueOption` (UI)

Família de tipos cujo nome é `BindableValueOption`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__IBindableValueOptionPublicNonVirtuals`

interface, UI. Token `0x02000035`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_Value` | getter | get_Value() : `string` | acessor da propriedade `Value` |
| 5 | `set_Value` | setter | set_Value(`string`) | acessor da propriedade `Value` |

#### `PaintStudio.ViewModel.__IBindableValueOptionFactory`

interface, UI. Token `0x02000036`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `string`) : `PaintStudio.ViewModel.BindableValueOption` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.BindableValueOption`

classe, UI. Token `0x02000037`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IBindableValueOptionPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `string`) | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_Value` | getter | get_Value() : `string` | acessor da propriedade `Value` |
| 6 | `set_Value` | setter | set_Value(`string`) | acessor da propriedade `Value` |
| 7 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 8 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 9 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `BoundFloatBlock` (UI)

Bloco que liga um valor real a um limite.

#### `PaintStudio.ViewModel.__IBoundFloatBlockPublicNonVirtuals`

interface, UI. Token `0x0200006b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 2 | `get_ValidationAppendText` | getter | get_ValidationAppendText() : `string` | acessor da propriedade `ValidationAppendText` |
| 3 | `get_ValidationRegex` | getter | get_ValidationRegex() : `string` | acessor da propriedade `ValidationRegex` |
| 4 | `get_MaxValue` | getter | get_MaxValue() : `r4` | acessor da propriedade `MaxValue` |
| 5 | `set_MaxValue` | setter | set_MaxValue(`r4`) | acessor da propriedade `MaxValue` |
| 6 | `get_MinValue` | getter | get_MinValue() : `r4` | acessor da propriedade `MinValue` |
| 7 | `set_MinValue` | setter | set_MinValue(`r4`) | acessor da propriedade `MinValue` |
| 8 | `get_StepFrequency` | getter | get_StepFrequency() : `r4` | acessor da propriedade `StepFrequency` |
| 9 | `get_CurrentValue` | getter | get_CurrentValue() : `r4` | acessor da propriedade `CurrentValue` |
| 10 | `set_CurrentValue` | setter | set_CurrentValue(`r4`) | acessor da propriedade `CurrentValue` |
| 11 | `get_SliderId` | getter | get_SliderId() : `string` | acessor da propriedade `SliderId` |
| 12 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<r4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 13 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 14 | `add_BoundsChanged` | adder | add_BoundsChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `BoundsChanged`; quem o dispara é DESCONHECIDO |
| 15 | `remove_BoundsChanged` | remover | remove_BoundsChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `BoundsChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IBoundFloatBlockProtectedNonVirtuals`

interface, UI. Token `0x0200006c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IBoundFloatBlockFactory`

interface, UI. Token `0x0200006d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `r4`, `r4`, `r4`) : `PaintStudio.ViewModel.BoundFloatBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `string`, `r4`, `r4`, `r4`) : `PaintStudio.ViewModel.BoundFloatBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.BoundFloatBlock`

classe, UI. Token `0x0200006e`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IBoundFloatBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IBoundFloatBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `string`, `r4`, `r4`, `r4`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `r4`, `r4`, `r4`) | construtor |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 5 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 6 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 7 | `get_ValidationAppendText` | getter | get_ValidationAppendText() : `string` | acessor da propriedade `ValidationAppendText` |
| 8 | `get_ValidationRegex` | getter | get_ValidationRegex() : `string` | acessor da propriedade `ValidationRegex` |
| 9 | `get_MaxValue` | getter | get_MaxValue() : `r4` | acessor da propriedade `MaxValue` |
| 10 | `set_MaxValue` | setter | set_MaxValue(`r4`) | acessor da propriedade `MaxValue` |
| 11 | `get_MinValue` | getter | get_MinValue() : `r4` | acessor da propriedade `MinValue` |
| 12 | `set_MinValue` | setter | set_MinValue(`r4`) | acessor da propriedade `MinValue` |
| 13 | `get_StepFrequency` | getter | get_StepFrequency() : `r4` | acessor da propriedade `StepFrequency` |
| 14 | `get_CurrentValue` | getter | get_CurrentValue() : `r4` | acessor da propriedade `CurrentValue` |
| 15 | `set_CurrentValue` | setter | set_CurrentValue(`r4`) | acessor da propriedade `CurrentValue` |
| 16 | `get_SliderId` | getter | get_SliderId() : `string` | acessor da propriedade `SliderId` |
| 17 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<r4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 18 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 19 | `add_BoundsChanged` | adder | add_BoundsChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `BoundsChanged`; quem o dispara é DESCONHECIDO |
| 20 | `remove_BoundsChanged` | remover | remove_BoundsChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `BoundsChanged`; quem o dispara é DESCONHECIDO |

### Família `CheckBoxState` (UI)

Estados de uma caixa de verificação.

#### `PaintStudio.ViewModel.CheckBoxState`

enumeração, UI. Token `0x02000017`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `ColorChipSelectorBlock` (UI)

Seletor de cor em forma de amostras.

#### `PaintStudio.ViewModel.__IColorChipSelectorBlockPublicNonVirtuals`

interface, UI. Token `0x020000bb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 2 | `set_ColorPalette` | setter | set_ColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `ColorPalette` |
| 3 | `get_SelectedColorBrush` | getter | get_SelectedColorBrush() : `Windows.UI.Xaml.Media.Brush` | acessor da propriedade `SelectedColorBrush` |
| 4 | `get_SupportsBrushes` | getter | get_SupportsBrushes() : `bool` | acessor da propriedade `SupportsBrushes` |
| 5 | `get_AvailableBrushes` | getter | get_AvailableBrushes() : `Windows.Foundation.Collections.IVector`1<class:744>` | acessor da propriedade `AvailableBrushes` |
| 6 | `get_SelectedBrush` | getter | get_SelectedBrush() : `PaintStudio.ViewModel.IDrawingTool` | acessor da propriedade `SelectedBrush` |
| 7 | `set_SelectedBrush` | setter | set_SelectedBrush(`PaintStudio.ViewModel.IDrawingTool`) | acessor da propriedade `SelectedBrush` |
| 8 | `add_ColorValueChanged` | adder | add_ColorValueChanged(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_ColorValueChanged` | remover | remove_ColorValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 10 | `add_BrushSelectionChanged` | adder | add_BrushSelectionChanged(`Windows.Foundation.EventHandler`1<class:744>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `BrushSelectionChanged`; quem o dispara é DESCONHECIDO |
| 11 | `remove_BrushSelectionChanged` | remover | remove_BrushSelectionChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `BrushSelectionChanged`; quem o dispara é DESCONHECIDO |
| 12 | `SetShouldShowBrushes` | metodo | SetShouldShowBrushes(`bool`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IColorChipSelectorBlockProtectedNonVirtuals`

interface, UI. Token `0x020000bc`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IColorChipSelectorBlockFactory`

interface, UI. Token `0x020000bd`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.ColorChipSelectorBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `Windows.Foundation.Collections.IVector`1<class:744>`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.ColorChipSelectorBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ColorChipSelectorBlock`

classe, UI. Token `0x020000be`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IColorChipSelectorBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IColorChipSelectorBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `Windows.Foundation.Collections.IVector`1<class:744>`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 5 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 6 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 7 | `set_ColorPalette` | setter | set_ColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `ColorPalette` |
| 8 | `get_SelectedColorBrush` | getter | get_SelectedColorBrush() : `Windows.UI.Xaml.Media.Brush` | acessor da propriedade `SelectedColorBrush` |
| 9 | `get_SupportsBrushes` | getter | get_SupportsBrushes() : `bool` | acessor da propriedade `SupportsBrushes` |
| 10 | `get_AvailableBrushes` | getter | get_AvailableBrushes() : `Windows.Foundation.Collections.IVector`1<class:744>` | acessor da propriedade `AvailableBrushes` |
| 11 | `get_SelectedBrush` | getter | get_SelectedBrush() : `PaintStudio.ViewModel.IDrawingTool` | acessor da propriedade `SelectedBrush` |
| 12 | `set_SelectedBrush` | setter | set_SelectedBrush(`PaintStudio.ViewModel.IDrawingTool`) | acessor da propriedade `SelectedBrush` |
| 13 | `add_ColorValueChanged` | adder | add_ColorValueChanged(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 14 | `remove_ColorValueChanged` | remover | remove_ColorValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 15 | `add_BrushSelectionChanged` | adder | add_BrushSelectionChanged(`Windows.Foundation.EventHandler`1<class:744>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `BrushSelectionChanged`; quem o dispara é DESCONHECIDO |
| 16 | `remove_BrushSelectionChanged` | remover | remove_BrushSelectionChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `BrushSelectionChanged`; quem o dispara é DESCONHECIDO |
| 17 | `SetShouldShowBrushes` | metodo | SetShouldShowBrushes(`bool`) | finalidade DESCONHECIDO |
| 18 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `CommandBlock` (UI)

Bloco que executa um comando.

#### `PaintStudio.ViewModel.__ICommandBlockPublicNonVirtuals`

interface, UI. Token `0x020000c9`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |

#### `PaintStudio.ViewModel.__ICommandBlockFactory`

interface, UI. Token `0x020000ca`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.CommandBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.CommandBlock` | finalidade DESCONHECIDO |
| 3 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.CommandBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__ICommandBlockStatics`

interface, UI. Token `0x020000cb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateCmdBlock` | metodo | CreateCmdBlock(`Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.CommandBlock` | INFERIDO pelo nome: operação de criação |
| 2 | `CreateCmdBlock` | metodo | CreateCmdBlock(`Windows.UI.Xaml.Input.ICommand`, `string`) : `PaintStudio.ViewModel.CommandBlock` | INFERIDO pelo nome: operação de criação |

#### `PaintStudio.ViewModel.CommandBlock`

classe, UI. Token `0x020000cc`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ICommandBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 3 | `.ctor` | metodo | .ctor(`string`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 4 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 5 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 6 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 7 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 8 | `CreateCmdBlock` | metodo | CreateCmdBlock(`Windows.UI.Xaml.Input.ICommand`, `string`) : `PaintStudio.ViewModel.CommandBlock` | método estático |
| 9 | `CreateCmdBlock` | metodo | CreateCmdBlock(`Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.CommandBlock` | método estático |

### Família `CompositeBlock` (UI)

Bloco que junta outros blocos.

#### `PaintStudio.ViewModel.__ICompositeBlockPublicNonVirtuals`

interface, UI. Token `0x02000099`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CompressedTooltip` | getter | get_CompressedTooltip() : `string` | acessor da propriedade `CompressedTooltip` |
| 2 | `get_CompressedHeaderIconKey` | getter | get_CompressedHeaderIconKey() : `string` | acessor da propriedade `CompressedHeaderIconKey` |
| 3 | `set_CompressedHeaderIconKey` | setter | set_CompressedHeaderIconKey(`string`) | acessor da propriedade `CompressedHeaderIconKey` |
| 4 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |

#### `PaintStudio.ViewModel.__ICompositeBlockFactory`

interface, UI. Token `0x0200009a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`) : `PaintStudio.ViewModel.CompositeBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`) : `PaintStudio.ViewModel.CompositeBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.CompositeBlock`

classe, UI. Token `0x0200009b`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ICompositeBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `string`) | construtor |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 5 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 6 | `get_CompressedTooltip` | getter | get_CompressedTooltip() : `string` | acessor da propriedade `CompressedTooltip` |
| 7 | `get_CompressedHeaderIconKey` | getter | get_CompressedHeaderIconKey() : `string` | acessor da propriedade `CompressedHeaderIconKey` |
| 8 | `set_CompressedHeaderIconKey` | setter | set_CompressedHeaderIconKey(`string`) | acessor da propriedade `CompressedHeaderIconKey` |
| 9 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |

### Família `ContextViewModel` (UI)

Família de tipos cujo nome é `ContextViewModel`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__IContextViewModelPublicNonVirtuals`

interface, UI. Token `0x0200011d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_HasContext` | getter | get_HasContext() : `bool` | acessor da propriedade `HasContext` |
| 3 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |
| 4 | `get_ClearContextCommand` | getter | get_ClearContextCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ClearContextCommand` |

#### `PaintStudio.ViewModel.ContextViewModel`

classe, UI. Token `0x0200011e`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IContextViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_HasContext` | getter | get_HasContext() : `bool` | acessor da propriedade `HasContext` |
| 4 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |
| 5 | `get_ClearContextCommand` | getter | get_ClearContextCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ClearContextCommand` |

### Família `DebugMenuViewModel` (UI)

Menu de depuração.

#### `PaintStudio.ViewModel.__IDebugMenuViewModelPublicNonVirtuals`

interface, UI. Token `0x02000161`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ActivePageName` | getter | get_ActivePageName() : `string` | acessor da propriedade `ActivePageName` |
| 2 | `get_ToggleDebugMenu` | getter | get_ToggleDebugMenu() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ToggleDebugMenu` |
| 3 | `get_IsDebugMenuVisible` | getter | get_IsDebugMenuVisible() : `bool` | acessor da propriedade `IsDebugMenuVisible` |
| 4 | `set_IsDebugMenuVisible` | setter | set_IsDebugMenuVisible(`bool`) | acessor da propriedade `IsDebugMenuVisible` |
| 5 | `get_AvailablePages` | getter | get_AvailablePages() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `AvailablePages` |
| 6 | `get_ActivePageOptions` | getter | get_ActivePageOptions() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `ActivePageOptions` |

#### `PaintStudio.ViewModel.DebugMenuViewModel`

classe, UI. Token `0x02000162`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IDebugMenuViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ActivePageName` | getter | get_ActivePageName() : `string` | acessor da propriedade `ActivePageName` |
| 2 | `get_ToggleDebugMenu` | getter | get_ToggleDebugMenu() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ToggleDebugMenu` |
| 3 | `get_IsDebugMenuVisible` | getter | get_IsDebugMenuVisible() : `bool` | acessor da propriedade `IsDebugMenuVisible` |
| 4 | `set_IsDebugMenuVisible` | setter | set_IsDebugMenuVisible(`bool`) | acessor da propriedade `IsDebugMenuVisible` |
| 5 | `get_AvailablePages` | getter | get_AvailablePages() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `AvailablePages` |
| 6 | `get_ActivePageOptions` | getter | get_ActivePageOptions() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `ActivePageOptions` |

### Família `DescriptiveCheckBox` (UI)

Caixa de verificação com descrição.

#### `PaintStudio.ViewModel.__IDescriptiveCheckBoxPublicNonVirtuals`

interface, UI. Token `0x02000013`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 2 | `get_ToolTip` | getter | get_ToolTip() : `string` | acessor da propriedade `ToolTip` |
| 3 | `get_Checked` | getter | get_Checked() : `PaintStudio.ViewModel.CheckBoxState` | acessor da propriedade `Checked` |
| 4 | `set_Checked` | setter | set_Checked(`PaintStudio.ViewModel.CheckBoxState`) | acessor da propriedade `Checked` |
| 5 | `get_IsEnabled` | getter | get_IsEnabled() : `bool` | acessor da propriedade `IsEnabled` |
| 6 | `set_IsEnabled` | setter | set_IsEnabled(`bool`) | acessor da propriedade `IsEnabled` |
| 7 | `get_IsThreeState` | getter | get_IsThreeState() : `bool` | acessor da propriedade `IsThreeState` |
| 8 | `set_IsThreeState` | setter | set_IsThreeState(`bool`) | acessor da propriedade `IsThreeState` |
| 9 | `add_CheckedChanged` | adder | add_CheckedChanged(`Windows.Foundation.EventHandler`1<valuetype:92>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CheckedChanged`; quem o dispara é DESCONHECIDO |
| 10 | `remove_CheckedChanged` | remover | remove_CheckedChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CheckedChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IDescriptiveCheckBoxProtectedNonVirtuals`

interface, UI. Token `0x02000014`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IDescriptiveCheckBoxFactory`

interface, UI. Token `0x02000015`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `string`, `bool`, `PaintStudio.ViewModel.CheckBoxState`) : `PaintStudio.ViewModel.DescriptiveCheckBox` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.DescriptiveCheckBox`

classe, UI. Token `0x02000016`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IDescriptiveCheckBoxPublicNonVirtuals`, `PaintStudio.ViewModel.__IDescriptiveCheckBoxProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `string`, `bool`, `PaintStudio.ViewModel.CheckBoxState`) | construtor |
| 2 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 3 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 4 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 5 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 6 | `get_ToolTip` | getter | get_ToolTip() : `string` | acessor da propriedade `ToolTip` |
| 7 | `get_Checked` | getter | get_Checked() : `PaintStudio.ViewModel.CheckBoxState` | acessor da propriedade `Checked` |
| 8 | `set_Checked` | setter | set_Checked(`PaintStudio.ViewModel.CheckBoxState`) | acessor da propriedade `Checked` |
| 9 | `get_IsEnabled` | getter | get_IsEnabled() : `bool` | acessor da propriedade `IsEnabled` |
| 10 | `set_IsEnabled` | setter | set_IsEnabled(`bool`) | acessor da propriedade `IsEnabled` |
| 11 | `get_IsThreeState` | getter | get_IsThreeState() : `bool` | acessor da propriedade `IsThreeState` |
| 12 | `set_IsThreeState` | setter | set_IsThreeState(`bool`) | acessor da propriedade `IsThreeState` |
| 13 | `add_CheckedChanged` | adder | add_CheckedChanged(`Windows.Foundation.EventHandler`1<valuetype:92>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CheckedChanged`; quem o dispara é DESCONHECIDO |
| 14 | `remove_CheckedChanged` | remover | remove_CheckedChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CheckedChanged`; quem o dispara é DESCONHECIDO |

### Família `DialMenuContext` (UI)

Contexto do menu do dial.

#### `PaintStudio.ViewModel.DialMenuContext`

enumeração, UI. Token `0x0200013b`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `DialMenuContextData` (UI)

Dados do contexto do menu do dial.

#### `PaintStudio.ViewModel.__IDialMenuContextDataPublicNonVirtuals`

interface, UI. Token `0x02000136`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Context` | getter | get_Context() : `PaintStudio.ViewModel.DialMenuContext` | acessor da propriedade `Context` |
| 2 | `get_DisplayText` | getter | get_DisplayText() : `string` | acessor da propriedade `DisplayText` |
| 3 | `get_IconPath` | getter | get_IconPath() : `string` | acessor da propriedade `IconPath` |

#### `PaintStudio.ViewModel.__IDialMenuContextDataFactory`

interface, UI. Token `0x02000137`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.DialMenuContext`, `string`, `string`) : `PaintStudio.ViewModel.DialMenuContextData` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IDialMenuContextDataStatics`

interface, UI. Token `0x02000138`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `Empty` | metodo | Empty() : `PaintStudio.ViewModel.DialMenuContextData` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.DialMenuContextData`

classe, UI. Token `0x02000139`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IDialMenuContextDataPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.DialMenuContext`, `string`, `string`) | construtor |
| 2 | `get_Context` | getter | get_Context() : `PaintStudio.ViewModel.DialMenuContext` | acessor da propriedade `Context` |
| 3 | `get_DisplayText` | getter | get_DisplayText() : `string` | acessor da propriedade `DisplayText` |
| 4 | `get_IconPath` | getter | get_IconPath() : `string` | acessor da propriedade `IconPath` |
| 5 | `Empty` | metodo | Empty() : `PaintStudio.ViewModel.DialMenuContextData` | método estático |

### Família `DialMenuContextHelper` (UI)

Ajudante do contexto do menu do dial.

#### `PaintStudio.ViewModel.IDialMenuContextHelper`

interface, UI. Token `0x02000134`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetColorPaletteDialMenuContexts` | metodo | SetColorPaletteDialMenuContexts(`PaintStudio.ViewModel.ISelectableColorPalette`) | finalidade DESCONHECIDO |
| 2 | `RemoveColorPaletteDialMenuContexts` | metodo | RemoveColorPaletteDialMenuContexts(`PaintStudio.ViewModel.ISelectableColorPalette`) | INFERIDO pelo nome: operação de remoção |
| 3 | `SnapDialRotationToItem` | metodo | SnapDialRotationToItem(`r8`, `PaintStudio.ViewModel.ISelectableColorPalette`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.__IDialMenuContextHelperPublicNonVirtuals`

interface, UI. Token `0x0200013c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Helpers.__IDialMenuContextHelperFactory`

interface, UI. Token `0x0200013d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.IDialMenuContextManager`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.Helpers.DialMenuContextHelper` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.DialMenuContextHelper`

classe, UI. Token `0x0200013e`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IDialMenuContextHelper`, `PaintStudio.ViewModel.Helpers.__IDialMenuContextHelperPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.IDialMenuContextManager`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `SetColorPaletteDialMenuContexts` | metodo | SetColorPaletteDialMenuContexts(`PaintStudio.ViewModel.ISelectableColorPalette`) | finalidade DESCONHECIDO |
| 3 | `RemoveColorPaletteDialMenuContexts` | metodo | RemoveColorPaletteDialMenuContexts(`PaintStudio.ViewModel.ISelectableColorPalette`) | INFERIDO pelo nome: operação de remoção |
| 4 | `SnapDialRotationToItem` | metodo | SnapDialRotationToItem(`r8`, `PaintStudio.ViewModel.ISelectableColorPalette`) | finalidade DESCONHECIDO |

### Família `DialRotationChanged` (UI)

Delegado de rotação do dial.

#### `PaintStudio.ViewModel.DialRotationChanged`

delegado, UI. Token `0x02000135`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`r8`) | INFERIDO pelo nome: operação de invocação |

### Família `DialogHelper` (UI)

Diálogos da aplicação, com um método assíncrono que devolve um inteiro.

#### `PaintStudio.ViewModel.__IDialogHelperPublicNonVirtuals`

interface, UI. Token `0x02000146`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IDialogHelperFactory`

interface, UI. Token `0x02000147`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.DialogHelper` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.DialogHelper`

classe, UI. Token `0x02000148`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `CommonUtils.IDialogHelper`, `PaintStudio.ViewModel.__IDialogHelperPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `ShowExternalResourcesDialog` | metodo | ShowExternalResourcesDialog() : `Windows.Foundation.IAsyncOperation`1<bool>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<bool>` |
| 3 | `ShowDialogWithButtons` | metodo | ShowDialogWithButtons(`string`, `string`, `string`, `Windows.Foundation.Collections.IVectorView`1<string>`) : `Windows.Foundation.IAsyncOperation`1<i4>` | assíncrono, devolve `Windows.Foundation.IAsyncOperation`1<i4>` |
| 4 | `ShowOutOfRangeDialog` | metodo | ShowOutOfRangeDialog(`string`, `string`, `string`) | INFERIDO pelo nome: operação de mostração |
| 5 | `ShowOutOfRangeDialog` | metodo | ShowOutOfRangeDialog(`string`, `string`, `string`, `string`, `string`) | INFERIDO pelo nome: operação de mostração |
| 6 | `ShowInvalidValueDialog` | metodo | ShowInvalidValueDialog(`string`) | INFERIDO pelo nome: operação de mostração |

### Família `ExpandingCompositeBlock` (UI)

Bloco que abre e fecha outros blocos.

#### `PaintStudio.ViewModel.__IExpandingCompositeBlockPublicNonVirtuals`

interface, UI. Token `0x02000149`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_IsExpanded` | getter | get_IsExpanded() : `bool` | acessor da propriedade `IsExpanded` |
| 2 | `set_IsExpanded` | setter | set_IsExpanded(`bool`) | acessor da propriedade `IsExpanded` |
| 3 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |
| 4 | `add_IsExpandedChanged` | adder | add_IsExpandedChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsExpandedChanged`; quem o dispara é DESCONHECIDO |
| 5 | `remove_IsExpandedChanged` | remover | remove_IsExpandedChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsExpandedChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IExpandingCompositeBlockProtectedNonVirtuals`

interface, UI. Token `0x0200014a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IExpandingCompositeBlockFactory`

interface, UI. Token `0x0200014b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`) : `PaintStudio.ViewModel.ExpandingCompositeBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ExpandingCompositeBlock`

classe, UI. Token `0x0200014c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IExpandingCompositeBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IExpandingCompositeBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`) | construtor |
| 2 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_IsExpanded` | getter | get_IsExpanded() : `bool` | acessor da propriedade `IsExpanded` |
| 6 | `set_IsExpanded` | setter | set_IsExpanded(`bool`) | acessor da propriedade `IsExpanded` |
| 7 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |
| 8 | `add_IsExpandedChanged` | adder | add_IsExpandedChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsExpandedChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_IsExpandedChanged` | remover | remove_IsExpandedChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsExpandedChanged`; quem o dispara é DESCONHECIDO |

### Família `FileMenuHelper` (UI)

Ações do menu de ficheiro.

#### `PaintStudio.ViewModel.IFileMenuHelper`

interface, UI. Token `0x0200014e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnOpenProjectsRequested` | adder | add_OnOpenProjectsRequested(`PaintStudio.ViewModel.OpenProjectsHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnOpenProjectsRequested`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnOpenProjectsRequested` | remover | remove_OnOpenProjectsRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnOpenProjectsRequested`; quem o dispara é DESCONHECIDO |
| 3 | `ShowOpenPane` | metodo | ShowOpenPane(`PaintStudio.ViewModel.PaintDeferral`) | INFERIDO pelo nome: operação de mostração |

#### `PaintStudio.ViewModel.__IFileMenuHelperProtectedVirtuals`

interface, UI. Token `0x0200014f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.FileMenuHelper`

classe, UI. Token `0x02000150`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IFileMenuHelper`, `PaintStudio.ViewModel.__IFileMenuHelperProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_OnOpenProjectsRequested` | adder | add_OnOpenProjectsRequested(`PaintStudio.ViewModel.OpenProjectsHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `OnOpenProjectsRequested`; quem o dispara é DESCONHECIDO |
| 2 | `remove_OnOpenProjectsRequested` | remover | remove_OnOpenProjectsRequested(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `OnOpenProjectsRequested`; quem o dispara é DESCONHECIDO |
| 3 | `ShowOpenPane` | metodo | ShowOpenPane(`PaintStudio.ViewModel.PaintDeferral`) | INFERIDO pelo nome: operação de mostração |
| 4 | `.ctor` | metodo | .ctor() | construtor |

### Família `FilterBlock` (UI)

Família de tipos cujo nome é `FilterBlock`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__IFilterBlockPublicNonVirtuals`

interface, UI. Token `0x020000d8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FilterVM` | getter | get_FilterVM() : `PaintStudio.ViewModel.IFilterViewModel` | acessor da propriedade `FilterVM` |

#### `PaintStudio.ViewModel.__IFilterBlockFactory`

interface, UI. Token `0x020000d9`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.IFilterViewModel`, `Configuration.IManager`) : `PaintStudio.ViewModel.FilterBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.FilterBlock`

classe, UI. Token `0x020000da`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IFilterBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.IFilterViewModel`, `Configuration.IManager`) | construtor |
| 2 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 3 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 4 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 5 | `get_FilterVM` | getter | get_FilterVM() : `PaintStudio.ViewModel.IFilterViewModel` | acessor da propriedade `FilterVM` |

### Família `FilterContext` (UI)

Contexto de aplicação de um filtro.

#### `PaintStudio.ViewModel.FilterContext`

enumeração, UI. Token `0x020000e7`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `FocusAlerter` (UI)

Alerta de foco para leitores de ecrã.

#### `PaintStudio.ViewModel.__IFocusAlerterPublicNonVirtuals`

interface, UI. Token `0x02000071`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_InteractorFocusRequired` | getter | get_InteractorFocusRequired() : `bool` | acessor da propriedade `InteractorFocusRequired` |
| 2 | `set_InteractorFocusRequired` | setter | set_InteractorFocusRequired(`bool`) | acessor da propriedade `InteractorFocusRequired` |
| 3 | `get_SidebarFocusRequired` | getter | get_SidebarFocusRequired() : `bool` | acessor da propriedade `SidebarFocusRequired` |
| 4 | `set_SidebarFocusRequired` | setter | set_SidebarFocusRequired(`bool`) | acessor da propriedade `SidebarFocusRequired` |
| 5 | `get_GlobalTopBarFocusRequired` | getter | get_GlobalTopBarFocusRequired() : `bool` | acessor da propriedade `GlobalTopBarFocusRequired` |
| 6 | `set_GlobalTopBarFocusRequired` | setter | set_GlobalTopBarFocusRequired(`bool`) | acessor da propriedade `GlobalTopBarFocusRequired` |
| 7 | `get_CommunityPanelFocusRequired` | getter | get_CommunityPanelFocusRequired() : `bool` | acessor da propriedade `CommunityPanelFocusRequired` |
| 8 | `set_CommunityPanelFocusRequired` | setter | set_CommunityPanelFocusRequired(`bool`) | acessor da propriedade `CommunityPanelFocusRequired` |
| 9 | `get_PreviousControlFocusRequired` | getter | get_PreviousControlFocusRequired() : `bool` | acessor da propriedade `PreviousControlFocusRequired` |
| 10 | `set_PreviousControlFocusRequired` | setter | set_PreviousControlFocusRequired(`bool`) | acessor da propriedade `PreviousControlFocusRequired` |
| 11 | `get_CanvasFocusRequired` | getter | get_CanvasFocusRequired() : `bool` | acessor da propriedade `CanvasFocusRequired` |
| 12 | `set_CanvasFocusRequired` | setter | set_CanvasFocusRequired(`bool`) | acessor da propriedade `CanvasFocusRequired` |

#### `PaintStudio.ViewModel.FocusAlerter`

classe, UI. Token `0x02000072`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IFocusAlerterPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_InteractorFocusRequired` | getter | get_InteractorFocusRequired() : `bool` | acessor da propriedade `InteractorFocusRequired` |
| 2 | `set_InteractorFocusRequired` | setter | set_InteractorFocusRequired(`bool`) | acessor da propriedade `InteractorFocusRequired` |
| 3 | `get_SidebarFocusRequired` | getter | get_SidebarFocusRequired() : `bool` | acessor da propriedade `SidebarFocusRequired` |
| 4 | `set_SidebarFocusRequired` | setter | set_SidebarFocusRequired(`bool`) | acessor da propriedade `SidebarFocusRequired` |
| 5 | `get_GlobalTopBarFocusRequired` | getter | get_GlobalTopBarFocusRequired() : `bool` | acessor da propriedade `GlobalTopBarFocusRequired` |
| 6 | `set_GlobalTopBarFocusRequired` | setter | set_GlobalTopBarFocusRequired(`bool`) | acessor da propriedade `GlobalTopBarFocusRequired` |
| 7 | `get_CommunityPanelFocusRequired` | getter | get_CommunityPanelFocusRequired() : `bool` | acessor da propriedade `CommunityPanelFocusRequired` |
| 8 | `set_CommunityPanelFocusRequired` | setter | set_CommunityPanelFocusRequired(`bool`) | acessor da propriedade `CommunityPanelFocusRequired` |
| 9 | `get_PreviousControlFocusRequired` | getter | get_PreviousControlFocusRequired() : `bool` | acessor da propriedade `PreviousControlFocusRequired` |
| 10 | `set_PreviousControlFocusRequired` | setter | set_PreviousControlFocusRequired(`bool`) | acessor da propriedade `PreviousControlFocusRequired` |
| 11 | `get_CanvasFocusRequired` | getter | get_CanvasFocusRequired() : `bool` | acessor da propriedade `CanvasFocusRequired` |
| 12 | `set_CanvasFocusRequired` | setter | set_CanvasFocusRequired(`bool`) | acessor da propriedade `CanvasFocusRequired` |
| 13 | `.ctor` | metodo | .ctor() | construtor |

### Família `FreeRotatable` (UI)

Família de tipos cujo nome é `FreeRotatable`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.IFreeRotatable`

interface, UI. Token `0x0200010b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FreeRotateComponent` | getter | get_FreeRotateComponent() : `PaintStudio.ViewModel.IFreeRotateViewModel` | acessor da propriedade `FreeRotateComponent` |

### Família `GlobalTopBarViewModel` (UI)

Barra superior global.

#### `PaintStudio.ViewModel.IGlobalTopBarViewModel`

interface, UI. Token `0x0200015d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_TopBarItems` | getter | get_TopBarItems() : `Windows.Foundation.Collections.IVector`1<class:1000>` | acessor da propriedade `TopBarItems` |
| 2 | `get_SelectedTopBarItem` | getter | get_SelectedTopBarItem() : `object` | acessor da propriedade `SelectedTopBarItem` |
| 3 | `set_SelectedTopBarItem` | setter | set_SelectedTopBarItem(`object`) | acessor da propriedade `SelectedTopBarItem` |

#### `PaintStudio.ViewModel.__IGlobalTopBarViewModelPublicNonVirtuals`

interface, UI. Token `0x0200015e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IGlobalTopBarViewModelFactory`

interface, UI. Token `0x0200015f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`Windows.Foundation.Collections.IVector`1<class:1000>`) : `PaintStudio.ViewModel.GlobalTopBarViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.GlobalTopBarViewModel`

classe, UI. Token `0x02000160`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IGlobalTopBarViewModel`, `PaintStudio.ViewModel.__IGlobalTopBarViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`Windows.Foundation.Collections.IVector`1<class:1000>`) | construtor |
| 2 | `get_TopBarItems` | getter | get_TopBarItems() : `Windows.Foundation.Collections.IVector`1<class:1000>` | acessor da propriedade `TopBarItems` |
| 3 | `get_SelectedTopBarItem` | getter | get_SelectedTopBarItem() : `object` | acessor da propriedade `SelectedTopBarItem` |
| 4 | `set_SelectedTopBarItem` | setter | set_SelectedTopBarItem(`object`) | acessor da propriedade `SelectedTopBarItem` |

### Família `GroupBlock` (UI)

Bloco que agrupa itens.

#### `PaintStudio.ViewModel.__IGroupBlockPublicNonVirtuals`

interface, UI. Token `0x0200011a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |
| 2 | `set_Blocks` | setter | set_Blocks(`Windows.Foundation.Collections.IVector`1<class:72>`) | acessor da propriedade `Blocks` |
| 3 | `get_IsEnabled` | getter | get_IsEnabled() : `bool` | acessor da propriedade `IsEnabled` |
| 4 | `set_IsEnabled` | setter | set_IsEnabled(`bool`) | acessor da propriedade `IsEnabled` |

#### `PaintStudio.ViewModel.__IGroupBlockFactory`

interface, UI. Token `0x0200011b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:72>`) : `PaintStudio.ViewModel.GroupBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:72>`, `string`) : `PaintStudio.ViewModel.GroupBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.GroupBlock`

classe, UI. Token `0x0200011c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IGroupBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:72>`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:72>`) | construtor |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 5 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 6 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IVector`1<class:72>` | acessor da propriedade `Blocks` |
| 7 | `set_Blocks` | setter | set_Blocks(`Windows.Foundation.Collections.IVector`1<class:72>`) | acessor da propriedade `Blocks` |
| 8 | `get_IsEnabled` | getter | get_IsEnabled() : `bool` | acessor da propriedade `IsEnabled` |
| 9 | `set_IsEnabled` | setter | set_IsEnabled(`bool`) | acessor da propriedade `IsEnabled` |

### Família `HasBackgroundChangedHandler` (UI)

Delegado de mudança de fundo.

#### `PaintStudio.ViewModel.HasBackgroundChangedHandler`

delegado, UI. Token `0x02000265`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`bool`) | INFERIDO pelo nome: operação de invocação |

### Família `HelpAndFeedbackItem` (UI)

Item do ecrã de ajuda.

#### `PaintStudio.ViewModel.IHelpAndFeedbackItem`

interface, UI. Token `0x02000182`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_Subtitle` | getter | get_Subtitle() : `string` | acessor da propriedade `Subtitle` |
| 3 | `get_ImageURL` | getter | get_ImageURL() : `Windows.Foundation.Uri` | acessor da propriedade `ImageURL` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_Command` | getter | get_Command() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Command` |

#### `PaintStudio.ViewModel.__IHelpAndFeedbackItemPublicNonVirtuals`

interface, UI. Token `0x02000184`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IHelpAndFeedbackItemFactory`

interface, UI. Token `0x02000185`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Uri`, `string`, `PaintStudio.ViewModel.Commands.ButtonCommand`, `string`) : `PaintStudio.ViewModel.HelpAndFeedbackItem` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.HelpAndFeedbackItem`

classe, UI. Token `0x02000186`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IHelpAndFeedbackItem`, `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IHelpAndFeedbackItemPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Uri`, `string`, `PaintStudio.ViewModel.Commands.ButtonCommand`, `string`) | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_Subtitle` | getter | get_Subtitle() : `string` | acessor da propriedade `Subtitle` |
| 4 | `get_ImageURL` | getter | get_ImageURL() : `Windows.Foundation.Uri` | acessor da propriedade `ImageURL` |
| 5 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 6 | `get_Command` | getter | get_Command() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Command` |
| 7 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 8 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 9 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `HsvColorPickerViewModel` (UI)

Família de tipos cujo nome é `HsvColorPickerViewModel`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.IHsvColorPickerViewModel`

interface, UI. Token `0x0200018e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `ShowPicker` | metodo | ShowPicker(`Windows.UI.Xaml.Input.ICommand`, `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.ColorViewModel`, `string`) | INFERIDO pelo nome: operação de mostração |
| 2 | `get_CurrentCustomColor` | getter | get_CurrentCustomColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `CurrentCustomColor` |
| 3 | `get_SaveCustomColorCommand` | getter | get_SaveCustomColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SaveCustomColorCommand` |
| 4 | `get_RejectCustomColorCommandCommand` | getter | get_RejectCustomColorCommandCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RejectCustomColorCommandCommand` |
| 5 | `get_ColorManipulationCompletedCommand` | getter | get_ColorManipulationCompletedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ColorManipulationCompletedCommand` |
| 6 | `get_HsvPickerTitle` | getter | get_HsvPickerTitle() : `string` | acessor da propriedade `HsvPickerTitle` |
| 7 | `get_HsvPickerOpen` | getter | get_HsvPickerOpen() : `bool` | acessor da propriedade `HsvPickerOpen` |
| 8 | `set_HsvPickerOpen` | setter | set_HsvPickerOpen(`bool`) | acessor da propriedade `HsvPickerOpen` |

#### `PaintStudio.ViewModel.__IHsvColorPickerViewModelPublicNonVirtuals`

interface, UI. Token `0x0200018f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IHsvColorPickerViewModelFactory`

interface, UI. Token `0x02000190`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.HsvColorPickerViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.HsvColorPickerViewModel`

classe, UI. Token `0x02000191`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IHsvColorPickerViewModel`, `PaintStudio.ViewModel.__IHsvColorPickerViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `ShowPicker` | metodo | ShowPicker(`Windows.UI.Xaml.Input.ICommand`, `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.ColorViewModel`, `string`) | INFERIDO pelo nome: operação de mostração |
| 3 | `get_CurrentCustomColor` | getter | get_CurrentCustomColor() : `PaintStudio.ViewModel.ColorViewModel` | acessor da propriedade `CurrentCustomColor` |
| 4 | `get_SaveCustomColorCommand` | getter | get_SaveCustomColorCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SaveCustomColorCommand` |
| 5 | `get_RejectCustomColorCommandCommand` | getter | get_RejectCustomColorCommandCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `RejectCustomColorCommandCommand` |
| 6 | `get_ColorManipulationCompletedCommand` | getter | get_ColorManipulationCompletedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `ColorManipulationCompletedCommand` |
| 7 | `get_HsvPickerTitle` | getter | get_HsvPickerTitle() : `string` | acessor da propriedade `HsvPickerTitle` |
| 8 | `get_HsvPickerOpen` | getter | get_HsvPickerOpen() : `bool` | acessor da propriedade `HsvPickerOpen` |
| 9 | `set_HsvPickerOpen` | setter | set_HsvPickerOpen(`bool`) | acessor da propriedade `HsvPickerOpen` |

### Família `ImageUIBlock` (UI)

Bloco de imagem.

#### `PaintStudio.ViewModel.__IImageUIBlockPublicNonVirtuals`

interface, UI. Token `0x02000192`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Uri` | getter | get_Uri() : `Windows.Foundation.Uri` | acessor da propriedade `Uri` |
| 2 | `set_Uri` | setter | set_Uri(`Windows.Foundation.Uri`) | acessor da propriedade `Uri` |

#### `PaintStudio.ViewModel.__IImageUIBlockFactory`

interface, UI. Token `0x02000193`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.Foundation.Uri`) : `PaintStudio.ViewModel.ImageUIBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Uri`, `string`) : `PaintStudio.ViewModel.ImageUIBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ImageUIBlock`

classe, UI. Token `0x02000194`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IImageUIBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Uri`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `Windows.Foundation.Uri`) | construtor |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 6 | `get_Uri` | getter | get_Uri() : `Windows.Foundation.Uri` | acessor da propriedade `Uri` |
| 7 | `set_Uri` | setter | set_Uri(`Windows.Foundation.Uri`) | acessor da propriedade `Uri` |

### Família `IndexSelectableBlock` (UI)

Bloco com itens selecionáveis por índice.

#### `PaintStudio.ViewModel.__IIndexSelectableBlockPublicNonVirtuals`

interface, UI. Token `0x0200016a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 2 | `get_CurrentValue` | getter | get_CurrentValue() : `i4` | acessor da propriedade `CurrentValue` |
| 3 | `set_CurrentValue` | setter | set_CurrentValue(`i4`) | acessor da propriedade `CurrentValue` |
| 4 | `get_ItemList` | getter | get_ItemList() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `ItemList` |
| 5 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 6 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IIndexSelectableBlockProtectedNonVirtuals`

interface, UI. Token `0x0200016b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.IndexSelectableBlock`

classe, UI. Token `0x0200016c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IIndexSelectableBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IIndexSelectableBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 2 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 3 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_CurrentValue` | getter | get_CurrentValue() : `i4` | acessor da propriedade `CurrentValue` |
| 6 | `set_CurrentValue` | setter | set_CurrentValue(`i4`) | acessor da propriedade `CurrentValue` |
| 7 | `get_ItemList` | getter | get_ItemList() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `ItemList` |
| 8 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 10 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `IndexSelectableBlockItem` (UI)

Item selecionável de um bloco com índice.

#### `PaintStudio.ViewModel.__IIndexSelectableBlockItemPublicNonVirtuals`

interface, UI. Token `0x02000167`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 2 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 3 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 4 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 5 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |

#### `PaintStudio.ViewModel.__IIndexSelectableBlockItemFactory`

interface, UI. Token `0x02000168`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`) : `PaintStudio.ViewModel.IndexSelectableBlockItem` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`) : `PaintStudio.ViewModel.IndexSelectableBlockItem` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.IndexSelectableBlockItem`

classe, UI. Token `0x02000169`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IStringable`, `PaintStudio.ViewModel.__IIndexSelectableBlockItemPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `string`) | construtor |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 5 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 6 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 7 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 8 | `ToString` | metodo | ToString() : `string` | finalidade DESCONHECIDO |

### Família `InputPreview` (UI)

Pré-visualização de um evento de entrada.

#### `PaintStudio.ViewModel.IInputPreview`

interface, UI. Token `0x020000f2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetHoverState` | metodo | SetHoverState(`CommonUtils.PointerData`) | finalidade DESCONHECIDO |

### Família `InputQueue` (UI)

Fila de eventos de entrada.

#### `PaintStudio.ViewModel.IInputQueue`

interface, UI. Token `0x020000f1`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `QueueEvent` | metodo | QueueEvent(`CommonUtils.PointerData`) | finalidade DESCONHECIDO |

### Família `InteractionMapping` (UI)

Mapeamento de uma interação para uma ação.

#### `PaintStudio.ViewModel.__IInteractionMappingPublicNonVirtuals`

interface, UI. Token `0x02000079`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_InteractionName` | getter | get_InteractionName() : `string` | acessor da propriedade `InteractionName` |
| 2 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 3 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |

#### `PaintStudio.ViewModel.__IInteractionMappingFactory`

interface, UI. Token `0x0200007a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`) : `PaintStudio.ViewModel.InteractionMapping` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.InteractionMapping`

classe, UI. Token `0x0200007b`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IInteractionMappingPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`) | construtor |
| 2 | `get_InteractionName` | getter | get_InteractionName() : `string` | acessor da propriedade `InteractionName` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |

### Família `InteractionMappingGroup` (UI)

Grupo de mapeamentos de interação.

#### `PaintStudio.ViewModel.__IInteractionMappingGroupPublicNonVirtuals`

interface, UI. Token `0x0200007c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_MappingID` | getter | get_MappingID() : `string` | acessor da propriedade `MappingID` |
| 2 | `get_InputType` | getter | get_InputType() : `string` | acessor da propriedade `InputType` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_HelpText` | getter | get_HelpText() : `string` | acessor da propriedade `HelpText` |
| 5 | `get_Mappings` | getter | get_Mappings() : `Windows.Foundation.Collections.IVector`1<class:492>` | acessor da propriedade `Mappings` |

#### `PaintStudio.ViewModel.__IInteractionMappingGroupFactory`

interface, UI. Token `0x0200007d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:492>`) : `PaintStudio.ViewModel.InteractionMappingGroup` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.InteractionMappingGroup`

classe, UI. Token `0x0200007e`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IStringable`, `PaintStudio.ViewModel.__IInteractionMappingGroupPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:492>`) | construtor |
| 2 | `get_MappingID` | getter | get_MappingID() : `string` | acessor da propriedade `MappingID` |
| 3 | `get_InputType` | getter | get_InputType() : `string` | acessor da propriedade `InputType` |
| 4 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 5 | `get_HelpText` | getter | get_HelpText() : `string` | acessor da propriedade `HelpText` |
| 6 | `get_Mappings` | getter | get_Mappings() : `Windows.Foundation.Collections.IVector`1<class:492>` | acessor da propriedade `Mappings` |
| 7 | `ToString` | metodo | ToString() : `string` | finalidade DESCONHECIDO |

### Família `InteractionMappingsViewModel` (UI)

Conjunto de mapeamentos de interação.

#### `PaintStudio.ViewModel.__IInteractionMappingsViewModelPublicNonVirtuals`

interface, UI. Token `0x02000075`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_IsOpenChanged` | adder | add_IsOpenChanged(`PaintStudio.ViewModel.IsOpenChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsOpenChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_IsOpenChanged` | remover | remove_IsOpenChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsOpenChanged`; quem o dispara é DESCONHECIDO |
| 3 | `add_SelectedMappingGroupChanged` | adder | add_SelectedMappingGroupChanged(`PaintStudio.ViewModel.SelectedMappingGroupChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedMappingGroupChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_SelectedMappingGroupChanged` | remover | remove_SelectedMappingGroupChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedMappingGroupChanged`; quem o dispara é DESCONHECIDO |
| 5 | `get_IsOpen` | getter | get_IsOpen() : `bool` | acessor da propriedade `IsOpen` |
| 6 | `set_IsOpen` | setter | set_IsOpen(`bool`) | acessor da propriedade `IsOpen` |
| 7 | `get_SelectedMappingGroup` | getter | get_SelectedMappingGroup() : `PaintStudio.ViewModel.InteractionMappingGroup` | acessor da propriedade `SelectedMappingGroup` |
| 8 | `set_SelectedMappingGroup` | setter | set_SelectedMappingGroup(`PaintStudio.ViewModel.InteractionMappingGroup`) | acessor da propriedade `SelectedMappingGroup` |
| 9 | `get_MappingGroups` | getter | get_MappingGroups() : `Windows.Foundation.Collections.IVector`1<class:504>` | acessor da propriedade `MappingGroups` |
| 10 | `SetMappingGroups` | metodo | SetMappingGroups(`Windows.Foundation.Collections.IVector`1<class:504>`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IInteractionMappingsViewModelProtectedNonVirtuals`

interface, UI. Token `0x02000076`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IInteractionMappingsViewModelFactory`

interface, UI. Token `0x02000077`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`Windows.Foundation.Collections.IVector`1<class:504>`) : `PaintStudio.ViewModel.InteractionMappingsViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.InteractionMappingsViewModel`

classe, UI. Token `0x02000078`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IInteractionMappingsViewModelPublicNonVirtuals`, `PaintStudio.ViewModel.__IInteractionMappingsViewModelProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`Windows.Foundation.Collections.IVector`1<class:504>`) | construtor |
| 2 | `add_IsOpenChanged` | adder | add_IsOpenChanged(`PaintStudio.ViewModel.IsOpenChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsOpenChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_IsOpenChanged` | remover | remove_IsOpenChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsOpenChanged`; quem o dispara é DESCONHECIDO |
| 4 | `add_SelectedMappingGroupChanged` | adder | add_SelectedMappingGroupChanged(`PaintStudio.ViewModel.SelectedMappingGroupChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedMappingGroupChanged`; quem o dispara é DESCONHECIDO |
| 5 | `remove_SelectedMappingGroupChanged` | remover | remove_SelectedMappingGroupChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedMappingGroupChanged`; quem o dispara é DESCONHECIDO |
| 6 | `get_IsOpen` | getter | get_IsOpen() : `bool` | acessor da propriedade `IsOpen` |
| 7 | `set_IsOpen` | setter | set_IsOpen(`bool`) | acessor da propriedade `IsOpen` |
| 8 | `get_SelectedMappingGroup` | getter | get_SelectedMappingGroup() : `PaintStudio.ViewModel.InteractionMappingGroup` | acessor da propriedade `SelectedMappingGroup` |
| 9 | `set_SelectedMappingGroup` | setter | set_SelectedMappingGroup(`PaintStudio.ViewModel.InteractionMappingGroup`) | acessor da propriedade `SelectedMappingGroup` |
| 10 | `get_MappingGroups` | getter | get_MappingGroups() : `Windows.Foundation.Collections.IVector`1<class:504>` | acessor da propriedade `MappingGroups` |
| 11 | `SetMappingGroups` | metodo | SetMappingGroups(`Windows.Foundation.Collections.IVector`1<class:504>`) | finalidade DESCONHECIDO |

### Família `InteractorChangeRequestedDelegate` (UI)

Delegado de pedido de mudança de interator.

#### `PaintStudio.ViewModel.InteractorChangeRequestedDelegate`

delegado, UI. Token `0x02000096`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.IManipulationViewModel`, `Windows.Foundation.Collections.IVectorView`1<valuetype:420>`) | INFERIDO pelo nome: operação de invocação |

### Família `InteractorType` (UI)

Tipos de interator.

#### `PaintStudio.ViewModel.InteractorType`

enumeração, UI. Token `0x02000069`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `InteractorTypesChangedDelegate` (UI)

Delegado de mudança da lista de interatores.

#### `PaintStudio.ViewModel.InteractorTypesChangedDelegate`

delegado, UI. Token `0x02000063`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`Windows.Foundation.Collections.IVector`1<valuetype:420>`) | INFERIDO pelo nome: operação de invocação |

### Família `InteractorViewModel` (UI)

View model de um interator.

#### `PaintStudio.ViewModel.IInteractorViewModel`

interface, UI. Token `0x02000198`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 2 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 3 | `get_ToolInteractorTypes` | getter | get_ToolInteractorTypes() : `Windows.Foundation.Collections.IVector`1<valuetype:420>` | acessor da propriedade `ToolInteractorTypes` |
| 4 | `set_ToolInteractorTypes` | setter | set_ToolInteractorTypes(`Windows.Foundation.Collections.IVector`1<valuetype:420>`) | acessor da propriedade `ToolInteractorTypes` |

#### `PaintStudio.ViewModel.__IInteractorViewModelPublicNonVirtuals`

interface, UI. Token `0x02000199`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.InteractorViewModel`

classe, UI. Token `0x0200019a`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IInteractorViewModel`, `PaintStudio.ViewModel.__IInteractorViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 3 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 4 | `get_ToolInteractorTypes` | getter | get_ToolInteractorTypes() : `Windows.Foundation.Collections.IVector`1<valuetype:420>` | acessor da propriedade `ToolInteractorTypes` |
| 5 | `set_ToolInteractorTypes` | setter | set_ToolInteractorTypes(`Windows.Foundation.Collections.IVector`1<valuetype:420>`) | acessor da propriedade `ToolInteractorTypes` |

### Família `IsOpenChangedHandler` (UI)

Delegado de mudança de estado aberto.

#### `PaintStudio.ViewModel.IsOpenChangedHandler`

delegado, UI. Token `0x02000073`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`bool`) | INFERIDO pelo nome: operação de invocação |

### Família `ItemPickerBlock` (UI)

Bloco que deixa escolher um item de uma lista.

#### `PaintStudio.ViewModel.__IItemPickerBlockPublicNonVirtuals`

interface, UI. Token `0x0200012d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Items` | getter | get_Items() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `Items` |
| 2 | `set_Items` | setter | set_Items(`Windows.Foundation.Collections.IVector`1<object>`) | acessor da propriedade `Items` |
| 3 | `get_SelectedIndex` | getter | get_SelectedIndex() : `i4` | acessor da propriedade `SelectedIndex` |
| 4 | `set_SelectedIndex` | setter | set_SelectedIndex(`i4`) | acessor da propriedade `SelectedIndex` |
| 5 | `RefreshSelectedIndex` | metodo | RefreshSelectedIndex() | INFERIDO pelo nome: operação de atualização |
| 6 | `add_SelectedIndexChanged` | adder | add_SelectedIndexChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedIndexChanged`; quem o dispara é DESCONHECIDO |
| 7 | `remove_SelectedIndexChanged` | remover | remove_SelectedIndexChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedIndexChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IItemPickerBlockProtectedNonVirtuals`

interface, UI. Token `0x0200012e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IItemPickerBlockFactory`

interface, UI. Token `0x0200012f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Collections.IVector`1<object>`, `i4`) : `PaintStudio.ViewModel.ItemPickerBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<object>`, `i4`) : `PaintStudio.ViewModel.ItemPickerBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ItemPickerBlock`

classe, UI. Token `0x02000130`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IItemPickerBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IItemPickerBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<object>`, `i4`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Collections.IVector`1<object>`, `i4`) | construtor |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 6 | `get_Items` | getter | get_Items() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `Items` |
| 7 | `set_Items` | setter | set_Items(`Windows.Foundation.Collections.IVector`1<object>`) | acessor da propriedade `Items` |
| 8 | `get_SelectedIndex` | getter | get_SelectedIndex() : `i4` | acessor da propriedade `SelectedIndex` |
| 9 | `set_SelectedIndex` | setter | set_SelectedIndex(`i4`) | acessor da propriedade `SelectedIndex` |
| 10 | `RefreshSelectedIndex` | metodo | RefreshSelectedIndex() | INFERIDO pelo nome: operação de atualização |
| 11 | `add_SelectedIndexChanged` | adder | add_SelectedIndexChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedIndexChanged`; quem o dispara é DESCONHECIDO |
| 12 | `remove_SelectedIndexChanged` | remover | remove_SelectedIndexChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedIndexChanged`; quem o dispara é DESCONHECIDO |
| 13 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `KeyMapping` (UI)

Mapa de teclas para ações.

#### `PaintStudio.ViewModel.__IKeyMappingPublicNonVirtuals`

interface, UI. Token `0x02000053`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Key` | getter | get_Key() : `Windows.System.VirtualKey` | acessor da propriedade `Key` |
| 2 | `get_KeyModifier` | getter | get_KeyModifier() : `Windows.System.VirtualKey` | acessor da propriedade `KeyModifier` |
| 3 | `get_SecondaryKeyModifier` | getter | get_SecondaryKeyModifier() : `Windows.System.VirtualKey` | acessor da propriedade `SecondaryKeyModifier` |
| 4 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 5 | `get_CommandParameter` | getter | get_CommandParameter() : `object` | acessor da propriedade `CommandParameter` |
| 6 | `get_Trigger` | getter | get_Trigger() : `PaintStudio.ViewModel.TriggerType` | acessor da propriedade `Trigger` |
| 7 | `get_HasCommandUpdated` | getter | get_HasCommandUpdated() : `bool` | acessor da propriedade `HasCommandUpdated` |
| 8 | `set_HasCommandUpdated` | setter | set_HasCommandUpdated(`bool`) | acessor da propriedade `HasCommandUpdated` |
| 9 | `get_AllowKeyPressesFromTextBox` | getter | get_AllowKeyPressesFromTextBox() : `bool` | acessor da propriedade `AllowKeyPressesFromTextBox` |
| 10 | `get_DisableInDemoMode` | getter | get_DisableInDemoMode() : `bool` | acessor da propriedade `DisableInDemoMode` |
| 11 | `CheckCanExecute` | metodo | CheckCanExecute() : `bool` | INFERIDO pelo nome: operação de verificação |

#### `PaintStudio.ViewModel.__IKeyMappingFactory`

interface, UI. Token `0x02000054`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.UI.Xaml.Input.ICommand`, `object`, `PaintStudio.ViewModel.TriggerType`) : `PaintStudio.ViewModel.KeyMapping` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.UI.Xaml.Input.ICommand`, `object`, `PaintStudio.ViewModel.TriggerType`, `bool`) : `PaintStudio.ViewModel.KeyMapping` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.KeyMapping`

classe, UI. Token `0x02000055`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IKeyMappingPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.UI.Xaml.Input.ICommand`, `object`, `PaintStudio.ViewModel.TriggerType`, `bool`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.System.VirtualKey`, `Windows.UI.Xaml.Input.ICommand`, `object`, `PaintStudio.ViewModel.TriggerType`) | construtor |
| 3 | `get_Key` | getter | get_Key() : `Windows.System.VirtualKey` | acessor da propriedade `Key` |
| 4 | `get_KeyModifier` | getter | get_KeyModifier() : `Windows.System.VirtualKey` | acessor da propriedade `KeyModifier` |
| 5 | `get_SecondaryKeyModifier` | getter | get_SecondaryKeyModifier() : `Windows.System.VirtualKey` | acessor da propriedade `SecondaryKeyModifier` |
| 6 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 7 | `get_CommandParameter` | getter | get_CommandParameter() : `object` | acessor da propriedade `CommandParameter` |
| 8 | `get_Trigger` | getter | get_Trigger() : `PaintStudio.ViewModel.TriggerType` | acessor da propriedade `Trigger` |
| 9 | `get_HasCommandUpdated` | getter | get_HasCommandUpdated() : `bool` | acessor da propriedade `HasCommandUpdated` |
| 10 | `set_HasCommandUpdated` | setter | set_HasCommandUpdated(`bool`) | acessor da propriedade `HasCommandUpdated` |
| 11 | `get_AllowKeyPressesFromTextBox` | getter | get_AllowKeyPressesFromTextBox() : `bool` | acessor da propriedade `AllowKeyPressesFromTextBox` |
| 12 | `get_DisableInDemoMode` | getter | get_DisableInDemoMode() : `bool` | acessor da propriedade `DisableInDemoMode` |
| 13 | `CheckCanExecute` | metodo | CheckCanExecute() : `bool` | INFERIDO pelo nome: operação de verificação |

### Família `ListItemAutomationPropertyProvider` (UI)

Fornece propriedades de automação a um item de lista.

#### `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`

interface, UI. Token `0x02000031`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 2 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 3 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `MarqueeSelectionEventRequestedDelegate` (UI)

Família de tipos cujo nome é `MarqueeSelectionEventRequestedDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.MarqueeSelectionEventRequestedDelegate`

delegado, UI. Token `0x02000094`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.IManipulationViewModel`, `Windows.Foundation.Rect`) | INFERIDO pelo nome: operação de invocação |

### Família `MeViewModel` (UI)

Vista do utilizador na interface.

#### `PaintStudio.ViewModel.IMeViewModel`

interface, UI. Token `0x0200023f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_State` | getter | get_State() : `string` | acessor da propriedade `State` |
| 2 | `set_State` | setter | set_State(`string`) | acessor da propriedade `State` |
| 3 | `get_LocalisedState` | getter | get_LocalisedState() : `string` | acessor da propriedade `LocalisedState` |
| 4 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 5 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 6 | `get_IsSignInEnabled` | getter | get_IsSignInEnabled() : `bool` | acessor da propriedade `IsSignInEnabled` |
| 7 | `get_ProfileImageSource` | getter | get_ProfileImageSource() : `Windows.UI.Xaml.Media.ImageBrush` | acessor da propriedade `ProfileImageSource` |
| 8 | `get_SignInOut` | getter | get_SignInOut() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `SignInOut` |
| 9 | `UpdateCommunityEnabledValues` | metodo | UpdateCommunityEnabledValues() | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.__IMeViewModelPublicNonVirtuals`

interface, UI. Token `0x02000240`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.MeViewModel`

classe, UI. Token `0x02000241`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IMeViewModel`, `PaintStudio.ViewModel.__IMeViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_SignInOut` | getter | get_SignInOut() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `SignInOut` |
| 2 | `get_State` | getter | get_State() : `string` | acessor da propriedade `State` |
| 3 | `set_State` | setter | set_State(`string`) | acessor da propriedade `State` |
| 4 | `get_LocalisedState` | getter | get_LocalisedState() : `string` | acessor da propriedade `LocalisedState` |
| 5 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 6 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 7 | `get_ProfileImageSource` | getter | get_ProfileImageSource() : `Windows.UI.Xaml.Media.ImageBrush` | acessor da propriedade `ProfileImageSource` |
| 8 | `get_IsSignInEnabled` | getter | get_IsSignInEnabled() : `bool` | acessor da propriedade `IsSignInEnabled` |
| 9 | `UpdateCommunityEnabledValues` | metodo | UpdateCommunityEnabledValues() | INFERIDO pelo nome: operação de atualização |

### Família `MegabytesQuantityViewModel` (UI)

Texto com uma quantidade em megabytes.

#### `PaintStudio.ViewModel.__IMegabytesQuantityViewModelPublicNonVirtuals`

interface, UI. Token `0x02000174`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SetBytes` | metodo | SetBytes(`u8`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.__IMegabytesQuantityViewModelFactory`

interface, UI. Token `0x02000175`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.MegabytesQuantityViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.MegabytesQuantityViewModel`

classe, UI. Token `0x02000176`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IQuantityViewModel`, `PaintStudio.ViewModel.__IMegabytesQuantityViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `get_QuantityValue` | getter | get_QuantityValue() : `string` | acessor da propriedade `QuantityValue` |
| 3 | `get_QuantityUnits` | getter | get_QuantityUnits() : `string` | acessor da propriedade `QuantityUnits` |
| 4 | `SetBytes` | metodo | SetBytes(`u8`) | finalidade DESCONHECIDO |

### Família `MenuCommand` (UI)

Item de menu que executa um comando.

#### `PaintStudio.ViewModel.__IMenuCommandPublicNonVirtuals`

interface, UI. Token `0x0200019e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |

#### `PaintStudio.ViewModel.__IMenuCommandFactory`

interface, UI. Token `0x0200019f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.MenuCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.MenuCommand`

classe, UI. Token `0x020001a0`. Estende `PaintStudio.ViewModel.RightClickMenuItemBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IMenuCommandPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 2 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 3 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `MenuGroup` (UI)

Grupo de itens de menu.

#### `PaintStudio.ViewModel.__IMenuGroupPublicNonVirtuals`

interface, UI. Token `0x020001a1`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_MenuItems` | getter | get_MenuItems() : `Windows.Foundation.Collections.IVector`1<class:1348>` | acessor da propriedade `MenuItems` |
| 2 | `set_MenuItems` | setter | set_MenuItems(`Windows.Foundation.Collections.IVector`1<class:1348>`) | acessor da propriedade `MenuItems` |
| 3 | `get_IsEnabled` | getter | get_IsEnabled() : `bool` | acessor da propriedade `IsEnabled` |
| 4 | `set_IsEnabled` | setter | set_IsEnabled(`bool`) | acessor da propriedade `IsEnabled` |
| 5 | `get_IsSubGroup` | getter | get_IsSubGroup() : `bool` | acessor da propriedade `IsSubGroup` |

#### `PaintStudio.ViewModel.__IMenuGroupFactory`

interface, UI. Token `0x020001a2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `bool`, `Windows.Foundation.Collections.IVector`1<class:1348>`) : `PaintStudio.ViewModel.MenuGroup` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.MenuGroup`

classe, UI. Token `0x020001a3`. Estende `PaintStudio.ViewModel.RightClickMenuItemBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IMenuGroupPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `bool`, `Windows.Foundation.Collections.IVector`1<class:1348>`) | construtor |
| 2 | `get_MenuItems` | getter | get_MenuItems() : `Windows.Foundation.Collections.IVector`1<class:1348>` | acessor da propriedade `MenuItems` |
| 3 | `set_MenuItems` | setter | set_MenuItems(`Windows.Foundation.Collections.IVector`1<class:1348>`) | acessor da propriedade `MenuItems` |
| 4 | `get_IsEnabled` | getter | get_IsEnabled() : `bool` | acessor da propriedade `IsEnabled` |
| 5 | `set_IsEnabled` | setter | set_IsEnabled(`bool`) | acessor da propriedade `IsEnabled` |
| 6 | `get_IsSubGroup` | getter | get_IsSubGroup() : `bool` | acessor da propriedade `IsSubGroup` |
| 7 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `MenuItem` (UI)

Item de menu.

#### `PaintStudio.ViewModel.__IMenuItemPublicNonVirtuals`

interface, UI. Token `0x020001a4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 3 | `get_SelectedTemplateName` | getter | get_SelectedTemplateName() : `string` | acessor da propriedade `SelectedTemplateName` |
| 4 | `get_ToolTip` | getter | get_ToolTip() : `string` | acessor da propriedade `ToolTip` |
| 5 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 6 | `get_ShouldCloseMenuOnSelected` | getter | get_ShouldCloseMenuOnSelected() : `bool` | acessor da propriedade `ShouldCloseMenuOnSelected` |

#### `PaintStudio.ViewModel.__IMenuItemFactory`

interface, UI. Token `0x020001a5`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`, `string`, `string`, `string`, `string`, `bool`) : `PaintStudio.ViewModel.MenuItem` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.MenuItem`

classe, UI. Token `0x020001a6`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IStringable`, `PaintStudio.ViewModel.IAccessKeyProvider`, `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IMenuItemPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`, `string`, `string`, `string`, `string`, `bool`) | construtor |
| 2 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 3 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 4 | `get_SelectedTemplateName` | getter | get_SelectedTemplateName() : `string` | acessor da propriedade `SelectedTemplateName` |
| 5 | `get_ToolTip` | getter | get_ToolTip() : `string` | acessor da propriedade `ToolTip` |
| 6 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 7 | `get_ShouldCloseMenuOnSelected` | getter | get_ShouldCloseMenuOnSelected() : `bool` | acessor da propriedade `ShouldCloseMenuOnSelected` |
| 8 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 9 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 10 | `get_AccessKey` | getter | get_AccessKey() : `string` | acessor da propriedade `AccessKey` |
| 11 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |
| 12 | `ToString` | metodo | ToString() : `string` | finalidade DESCONHECIDO |

### Família `MenuItemType` (UI)

Tipos de item de menu.

#### `PaintStudio.ViewModel.MenuItemType`

enumeração, UI. Token `0x02000159`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `MenuToggle` (UI)

Item de menu de liga e desliga.

#### `PaintStudio.ViewModel.__IMenuTogglePublicNonVirtuals`

interface, UI. Token `0x02000155`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CurrentValue` | getter | get_CurrentValue() : `bool` | acessor da propriedade `CurrentValue` |
| 2 | `set_CurrentValue` | setter | set_CurrentValue(`bool`) | acessor da propriedade `CurrentValue` |
| 3 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IMenuToggleProtectedNonVirtuals`

interface, UI. Token `0x02000156`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IMenuToggleFactory`

interface, UI. Token `0x02000157`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `bool`) : `PaintStudio.ViewModel.MenuToggle` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.MenuToggle`

classe, UI. Token `0x02000158`. Estende `PaintStudio.ViewModel.RightClickMenuItemBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IMenuTogglePublicNonVirtuals`, `PaintStudio.ViewModel.__IMenuToggleProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `bool`) | construtor |
| 2 | `get_CurrentValue` | getter | get_CurrentValue() : `bool` | acessor da propriedade `CurrentValue` |
| 3 | `set_CurrentValue` | setter | set_CurrentValue(`bool`) | acessor da propriedade `CurrentValue` |
| 4 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 5 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 6 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `MenuViewModel` (UI)

Menu principal.

#### `PaintStudio.ViewModel.IMenuViewModel`

interface, UI. Token `0x0200025a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FileMenuItems` | getter | get_FileMenuItems() : `Windows.Foundation.Collections.IVector`1<class:1688>` | acessor da propriedade `FileMenuItems` |
| 2 | `get_ShareMenuItems` | getter | get_ShareMenuItems() : `Windows.Foundation.Collections.IVector`1<class:1688>` | acessor da propriedade `ShareMenuItems` |
| 3 | `get_SettingsMenuItems` | getter | get_SettingsMenuItems() : `Windows.Foundation.Collections.IVector`1<class:1688>` | acessor da propriedade `SettingsMenuItems` |
| 4 | `get_SaveCategories` | getter | get_SaveCategories() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `SaveCategories` |
| 5 | `get_Open` | getter | get_Open() : `PaintStudio.ViewModel.IOpenViewModel` | acessor da propriedade `Open` |
| 6 | `get_Print` | getter | get_Print() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Print` |
| 7 | `get_Print3D` | getter | get_Print3D() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Print3D` |
| 8 | `get_PublishFromDiscover` | getter | get_PublishFromDiscover() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `PublishFromDiscover` |
| 9 | `get_HelpAndFeedbackPane` | getter | get_HelpAndFeedbackPane() : `PaintStudio.ViewModel.IHelpAndFeedbackViewModel` | acessor da propriedade `HelpAndFeedbackPane` |
| 10 | `get_IsCommunityEnabled` | getter | get_IsCommunityEnabled() : `bool` | acessor da propriedade `IsCommunityEnabled` |
| 11 | `get_CanSaveAs3DFormat` | getter | get_CanSaveAs3DFormat() : `bool` | acessor da propriedade `CanSaveAs3DFormat` |
| 12 | `get_CanSaveAs2DFormat` | getter | get_CanSaveAs2DFormat() : `bool` | acessor da propriedade `CanSaveAs2DFormat` |
| 13 | `get_RefreshMenuPane` | getter | get_RefreshMenuPane() : `bool` | acessor da propriedade `RefreshMenuPane` |
| 14 | `set_RefreshMenuPane` | setter | set_RefreshMenuPane(`bool`) | acessor da propriedade `RefreshMenuPane` |
| 15 | `get_IsMenuOpen` | getter | get_IsMenuOpen() : `bool` | acessor da propriedade `IsMenuOpen` |
| 16 | `set_IsMenuOpen` | setter | set_IsMenuOpen(`bool`) | acessor da propriedade `IsMenuOpen` |
| 17 | `get_ShouldOpenProjects` | getter | get_ShouldOpenProjects() : `bool` | acessor da propriedade `ShouldOpenProjects` |
| 18 | `set_ShouldOpenProjects` | setter | set_ShouldOpenProjects(`bool`) | acessor da propriedade `ShouldOpenProjects` |
| 19 | `get_DefaultFileMenuIndex` | getter | get_DefaultFileMenuIndex() : `i4` | acessor da propriedade `DefaultFileMenuIndex` |
| 20 | `set_DefaultFileMenuIndex` | setter | set_DefaultFileMenuIndex(`i4`) | acessor da propriedade `DefaultFileMenuIndex` |
| 21 | `get_CurrentFileOperationsIndex` | getter | get_CurrentFileOperationsIndex() : `i4` | acessor da propriedade `CurrentFileOperationsIndex` |
| 22 | `set_CurrentFileOperationsIndex` | setter | set_CurrentFileOperationsIndex(`i4`) | acessor da propriedade `CurrentFileOperationsIndex` |
| 23 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.__IMenuViewModelPublicNonVirtuals`

interface, UI. Token `0x0200025b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.MenuViewModel`

classe, UI. Token `0x0200025c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IMenuViewModel`, `PaintStudio.ViewModel.__IMenuViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_FileMenuItems` | getter | get_FileMenuItems() : `Windows.Foundation.Collections.IVector`1<class:1688>` | acessor da propriedade `FileMenuItems` |
| 2 | `get_ShareMenuItems` | getter | get_ShareMenuItems() : `Windows.Foundation.Collections.IVector`1<class:1688>` | acessor da propriedade `ShareMenuItems` |
| 3 | `get_SettingsMenuItems` | getter | get_SettingsMenuItems() : `Windows.Foundation.Collections.IVector`1<class:1688>` | acessor da propriedade `SettingsMenuItems` |
| 4 | `get_SaveCategories` | getter | get_SaveCategories() : `Windows.Foundation.Collections.IVector`1<object>` | acessor da propriedade `SaveCategories` |
| 5 | `get_Open` | getter | get_Open() : `PaintStudio.ViewModel.IOpenViewModel` | acessor da propriedade `Open` |
| 6 | `get_Print` | getter | get_Print() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Print` |
| 7 | `get_Print3D` | getter | get_Print3D() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `Print3D` |
| 8 | `get_PublishFromDiscover` | getter | get_PublishFromDiscover() : `PaintStudio.ViewModel.Commands.ButtonCommand` | acessor da propriedade `PublishFromDiscover` |
| 9 | `get_HelpAndFeedbackPane` | getter | get_HelpAndFeedbackPane() : `PaintStudio.ViewModel.IHelpAndFeedbackViewModel` | acessor da propriedade `HelpAndFeedbackPane` |
| 10 | `get_CanSaveAs3DFormat` | getter | get_CanSaveAs3DFormat() : `bool` | acessor da propriedade `CanSaveAs3DFormat` |
| 11 | `get_CanSaveAs2DFormat` | getter | get_CanSaveAs2DFormat() : `bool` | acessor da propriedade `CanSaveAs2DFormat` |
| 12 | `get_IsCommunityEnabled` | getter | get_IsCommunityEnabled() : `bool` | acessor da propriedade `IsCommunityEnabled` |
| 13 | `get_IsMenuOpen` | getter | get_IsMenuOpen() : `bool` | acessor da propriedade `IsMenuOpen` |
| 14 | `set_IsMenuOpen` | setter | set_IsMenuOpen(`bool`) | acessor da propriedade `IsMenuOpen` |
| 15 | `get_ShouldOpenProjects` | getter | get_ShouldOpenProjects() : `bool` | acessor da propriedade `ShouldOpenProjects` |
| 16 | `set_ShouldOpenProjects` | setter | set_ShouldOpenProjects(`bool`) | acessor da propriedade `ShouldOpenProjects` |
| 17 | `get_DefaultFileMenuIndex` | getter | get_DefaultFileMenuIndex() : `i4` | acessor da propriedade `DefaultFileMenuIndex` |
| 18 | `set_DefaultFileMenuIndex` | setter | set_DefaultFileMenuIndex(`i4`) | acessor da propriedade `DefaultFileMenuIndex` |
| 19 | `get_RefreshMenuPane` | getter | get_RefreshMenuPane() : `bool` | acessor da propriedade `RefreshMenuPane` |
| 20 | `set_RefreshMenuPane` | setter | set_RefreshMenuPane(`bool`) | acessor da propriedade `RefreshMenuPane` |
| 21 | `get_CurrentFileOperationsIndex` | getter | get_CurrentFileOperationsIndex() : `i4` | acessor da propriedade `CurrentFileOperationsIndex` |
| 22 | `set_CurrentFileOperationsIndex` | setter | set_CurrentFileOperationsIndex(`i4`) | acessor da propriedade `CurrentFileOperationsIndex` |
| 23 | `UpdateCloudConfigValues` | metodo | UpdateCloudConfigValues() | INFERIDO pelo nome: operação de atualização |
| 24 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `NotificationManager` (UI)

Fila de notificações.

#### `PaintStudio.ViewModel.INotificationManager`

interface, UI. Token `0x02000022`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `RequestNotificationPopup` | metodo | RequestNotificationPopup(`string`, `string`, `string`, `string`, `string`, `CommonUtils.SimpleEventHandler`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de pedido |

### Família `NotificationPopupViewModel` (UI)

Pop-up de notificação.

#### `PaintStudio.ViewModel.INotificationPopupViewModel`

interface, UI. Token `0x02000023`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_IsVisible` | getter | get_IsVisible() : `bool` | acessor da propriedade `IsVisible` |
| 2 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 3 | `get_NotificationHeader` | getter | get_NotificationHeader() : `string` | acessor da propriedade `NotificationHeader` |
| 4 | `get_NotificationBody` | getter | get_NotificationBody() : `string` | acessor da propriedade `NotificationBody` |
| 5 | `get_CustomButtonText` | getter | get_CustomButtonText() : `string` | acessor da propriedade `CustomButtonText` |
| 6 | `get_CustomCommand` | getter | get_CustomCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CustomCommand` |
| 7 | `get_CloseCommand` | getter | get_CloseCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CloseCommand` |

#### `PaintStudio.ViewModel.__INotificationPopupViewModelPublicNonVirtuals`

interface, UI. Token `0x02000024`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `GetCurrentNotificationID` | metodo | GetCurrentNotificationID() : `string` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.NotificationPopupViewModel`

classe, UI. Token `0x02000025`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.INotificationPopupViewModel`, `PaintStudio.ViewModel.INotificationManager`, `PaintStudio.ViewModel.__INotificationPopupViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `get_IsVisible` | getter | get_IsVisible() : `bool` | acessor da propriedade `IsVisible` |
| 3 | `get_IconKey` | getter | get_IconKey() : `string` | acessor da propriedade `IconKey` |
| 4 | `get_NotificationHeader` | getter | get_NotificationHeader() : `string` | acessor da propriedade `NotificationHeader` |
| 5 | `get_NotificationBody` | getter | get_NotificationBody() : `string` | acessor da propriedade `NotificationBody` |
| 6 | `get_CustomButtonText` | getter | get_CustomButtonText() : `string` | acessor da propriedade `CustomButtonText` |
| 7 | `get_CustomCommand` | getter | get_CustomCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CustomCommand` |
| 8 | `get_CloseCommand` | getter | get_CloseCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `CloseCommand` |
| 9 | `RequestNotificationPopup` | metodo | RequestNotificationPopup(`string`, `string`, `string`, `string`, `string`, `CommonUtils.SimpleEventHandler`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de pedido |
| 10 | `GetCurrentNotificationID` | metodo | GetCurrentNotificationID() : `string` | finalidade DESCONHECIDO |

### Família `OnActiveToolChangedHandler` (UI)

Delegado de ferramenta ativa alterada.

#### `PaintStudio.ViewModel.OnActiveToolChangedHandler`

delegado, UI. Token `0x020000f3`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de invocação |

### Família `OnProfileCreationCompleted` (UI)

Delegado de criação de perfil concluída, da comunidade.

#### `PaintStudio.ViewModel.OnProfileCreationCompleted`

delegado, UI. Token `0x0200016d`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`bool`) | INFERIDO pelo nome: operação de invocação |

### Família `OnSupportToolChangedHandler` (UI)

Delegado de ferramenta de suporte alterada.

#### `PaintStudio.ViewModel.OnSupportToolChangedHandler`

delegado, UI. Token `0x020000f4`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de invocação |

### Família `OpenProjectsHandler` (UI)

Delegado de abertura de projetos.

#### `PaintStudio.ViewModel.OpenProjectsHandler`

delegado, UI. Token `0x0200014d`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.PaintDeferral`) | INFERIDO pelo nome: operação de invocação |

### Família `OutputCentreContentType` (UI)

Tipos de conteúdo do centro de saída.

#### `PaintStudio.ViewModel.OutputCentreContentType`

enumeração, UI. Token `0x020001b5`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `PageNavigator` (UI)

Navegação entre páginas.

#### `PaintStudio.ViewModel.IPageNavigator`

interface, UI. Token `0x020001a8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `GoBack` | metodo | GoBack() | finalidade DESCONHECIDO |
| 2 | `NavigateToOutputCentrePreview` | metodo | NavigateToOutputCentrePreview(`object`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de navegação |
| 3 | `NavigateToOutputCentreAdjustAngleAndFraming` | metodo | NavigateToOutputCentreAdjustAngleAndFraming(`object`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de navegação |

### Família `PaintDeferral` (UI)

Família de tipos cujo nome é `PaintDeferral`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__IPaintDeferralPublicNonVirtuals`

interface, UI. Token `0x020001c8`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.PaintDeferral`

classe, UI. Token `0x020001c9`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.__IPaintDeferralPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `PaintSessionNameChangedDelegate` (UI)

Delegado de mudança de nome da sessão.

#### `PaintStudio.ViewModel.PaintSessionNameChangedDelegate`

delegado, UI. Token `0x02000245`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.PaintSessionViewModel`) | INFERIDO pelo nome: operação de invocação |

### Família `PointSelectionEventRequestedDelegate` (UI)

Família de tipos cujo nome é `PointSelectionEventRequestedDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.PointSelectionEventRequestedDelegate`

delegado, UI. Token `0x02000095`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.IManipulationViewModel`, `Windows.Foundation.Point`) | INFERIDO pelo nome: operação de invocação |

### Família `PopoutColorSelectorBlock` (UI)

Seletor de cor que abre fora da barra.

#### `PaintStudio.ViewModel.__IPopoutColorSelectorBlockPublicNonVirtuals`

interface, UI. Token `0x020001cd`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 2 | `set_ColorPalette` | setter | set_ColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `ColorPalette` |
| 3 | `get_OnCheckedCommand` | getter | get_OnCheckedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OnCheckedCommand` |
| 4 | `get_IsPopoutOpen` | getter | get_IsPopoutOpen() : `bool` | acessor da propriedade `IsPopoutOpen` |
| 5 | `set_IsPopoutOpen` | setter | set_IsPopoutOpen(`bool`) | acessor da propriedade `IsPopoutOpen` |
| 6 | `get_IsPopoutEnabled` | getter | get_IsPopoutEnabled() : `bool` | acessor da propriedade `IsPopoutEnabled` |
| 7 | `set_IsPopoutEnabled` | setter | set_IsPopoutEnabled(`bool`) | acessor da propriedade `IsPopoutEnabled` |
| 8 | `add_ColorValueChanged` | adder | add_ColorValueChanged(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_ColorValueChanged` | remover | remove_ColorValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IPopoutColorSelectorBlockProtectedNonVirtuals`

interface, UI. Token `0x020001ce`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IPopoutColorSelectorBlockFactory`

interface, UI. Token `0x020001cf`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.PopoutColorSelectorBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.PopoutColorSelectorBlock`

classe, UI. Token `0x020001d0`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IPopoutColorSelectorBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IPopoutColorSelectorBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.ISelectableColorPalette`, `CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_ColorPalette` | getter | get_ColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorPalette` |
| 6 | `set_ColorPalette` | setter | set_ColorPalette(`PaintStudio.ViewModel.ISelectableColorPalette`) | acessor da propriedade `ColorPalette` |
| 7 | `get_OnCheckedCommand` | getter | get_OnCheckedCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `OnCheckedCommand` |
| 8 | `get_IsPopoutOpen` | getter | get_IsPopoutOpen() : `bool` | acessor da propriedade `IsPopoutOpen` |
| 9 | `set_IsPopoutOpen` | setter | set_IsPopoutOpen(`bool`) | acessor da propriedade `IsPopoutOpen` |
| 10 | `get_IsPopoutEnabled` | getter | get_IsPopoutEnabled() : `bool` | acessor da propriedade `IsPopoutEnabled` |
| 11 | `set_IsPopoutEnabled` | setter | set_IsPopoutEnabled(`bool`) | acessor da propriedade `IsPopoutEnabled` |
| 12 | `add_ColorValueChanged` | adder | add_ColorValueChanged(`Windows.Foundation.EventHandler`1<class:740>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 13 | `remove_ColorValueChanged` | remover | remove_ColorValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ColorValueChanged`; quem o dispara é DESCONHECIDO |
| 14 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `QuantityViewModel` (UI)

Texto com uma quantidade e uma unidade.

#### `PaintStudio.ViewModel.IQuantityViewModel`

interface, UI. Token `0x02000173`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_QuantityValue` | getter | get_QuantityValue() : `string` | acessor da propriedade `QuantityValue` |
| 2 | `get_QuantityUnits` | getter | get_QuantityUnits() : `string` | acessor da propriedade `QuantityUnits` |

### Família `RadioButtonBlock` (UI)

Bloco de opções exclusivas.

#### `PaintStudio.ViewModel.__IRadioButtonBlockPublicNonVirtuals`

interface, UI. Token `0x0200024b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_BlockTooltip` | getter | get_BlockTooltip() : `string` | acessor da propriedade `BlockTooltip` |
| 2 | `get_CurrentValue` | getter | get_CurrentValue() : `bool` | acessor da propriedade `CurrentValue` |
| 3 | `set_CurrentValue` | setter | set_CurrentValue(`bool`) | acessor da propriedade `CurrentValue` |
| 4 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 5 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IRadioButtonBlockProtectedNonVirtuals`

interface, UI. Token `0x0200024c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IRadioButtonBlockFactory`

interface, UI. Token `0x0200024d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `bool`) : `PaintStudio.ViewModel.RadioButtonBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `bool`) : `PaintStudio.ViewModel.RadioButtonBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.RadioButtonBlock`

classe, UI. Token `0x0200024e`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IRadioButtonBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IRadioButtonBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `bool`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `bool`) | construtor |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 6 | `get_BlockTooltip` | getter | get_BlockTooltip() : `string` | acessor da propriedade `BlockTooltip` |
| 7 | `get_CurrentValue` | getter | get_CurrentValue() : `bool` | acessor da propriedade `CurrentValue` |
| 8 | `set_CurrentValue` | setter | set_CurrentValue(`bool`) | acessor da propriedade `CurrentValue` |
| 9 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 10 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

### Família `RedoOverrider` (UI)

Permite substituir o comportamento de refazer.

#### `PaintStudio.ViewModel.IRedoOverrider`

interface, UI. Token `0x02000101`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_HasCustomRedoChanged` | adder | add_HasCustomRedoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_HasCustomRedoChanged` | remover | remove_HasCustomRedoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomRedoChanged`; quem o dispara é DESCONHECIDO |
| 3 | `CustomRedo` | metodo | CustomRedo() : `bool` | finalidade DESCONHECIDO |
| 4 | `get_HasCustomRedoStep` | getter | get_HasCustomRedoStep() : `bool` | acessor da propriedade `HasCustomRedoStep` |

### Família `RightClickMenuItem` (UI)

Família de tipos cujo nome é `RightClickMenuItem`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.IRightClickMenuItem`

interface, UI. Token `0x02000151`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ItemID` | getter | get_ItemID() : `string` | acessor da propriedade `ItemID` |
| 2 | `get_IconGlyph` | getter | get_IconGlyph() : `string` | acessor da propriedade `IconGlyph` |
| 3 | `get_Text` | getter | get_Text() : `string` | acessor da propriedade `Text` |
| 4 | `get_ItemType` | getter | get_ItemType() : `PaintStudio.ViewModel.MenuItemType` | acessor da propriedade `ItemType` |

### Família `RightClickMenuItemBase` (UI)

Base dos itens do menu de contexto.

#### `PaintStudio.ViewModel.__IRightClickMenuItemBasePublicNonVirtuals`

interface, UI. Token `0x02000152`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IRightClickMenuItemBaseProtectedFactory`

interface, UI. Token `0x02000153`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.RightClickMenuItemBase`

classe, UI. Token `0x02000154`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IRightClickMenuItem`, `PaintStudio.ViewModel.__IRightClickMenuItemBasePublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_ItemType` | getter | get_ItemType() : `PaintStudio.ViewModel.MenuItemType` | acessor da propriedade `ItemType` |
| 2 | `get_ItemID` | getter | get_ItemID() : `string` | acessor da propriedade `ItemID` |
| 3 | `get_IconGlyph` | getter | get_IconGlyph() : `string` | acessor da propriedade `IconGlyph` |
| 4 | `get_Text` | getter | get_Text() : `string` | acessor da propriedade `Text` |
| 5 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `RightClickMenuViewModel` (UI)

Menu de contexto.

#### `PaintStudio.ViewModel.__IRightClickMenuViewModelPublicNonVirtuals`

interface, UI. Token `0x020001d6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_MenuItems` | getter | get_MenuItems() : `object` | acessor da propriedade `MenuItems` |

#### `PaintStudio.ViewModel.__IRightClickMenuViewModelFactory`

interface, UI. Token `0x020001d7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.ICameraViewModel`, `PaintStudio.ViewModel.ICanvasViewModel`, `PaintStudio.ViewModel.IClipboardViewModel`, `PaintStudio.ViewModel.ContextViewModel`, `Configuration.IManager`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.RightClickMenuViewModel` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.RightClickMenuViewModel`

classe, UI. Token `0x020001d8`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IRightClickMenuViewModelPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.ICameraViewModel`, `PaintStudio.ViewModel.ICanvasViewModel`, `PaintStudio.ViewModel.IClipboardViewModel`, `PaintStudio.ViewModel.ContextViewModel`, `Configuration.IManager`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 2 | `get_MenuItems` | getter | get_MenuItems() : `object` | acessor da propriedade `MenuItems` |

### Família `SelectAllOverrider` (UI)

Permite substituir o comportamento de selecionar tudo.

#### `PaintStudio.ViewModel.ISelectAllOverrider`

interface, UI. Token `0x02000221`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `SelectAll` | metodo | SelectAll() : `bool` | INFERIDO pelo nome: operação de seleção |

### Família `SelectModePropertiesChangedHandler` (UI)

Delegado de mudança das propriedades do modo de seleção.

#### `PaintStudio.ViewModel.SelectModePropertiesChangedHandler`

delegado, UI. Token `0x02000266`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`bool`) | INFERIDO pelo nome: operação de invocação |

### Família `SelectableInvokerViewModel` (UI)

View model que pode ser invocado a partir de uma seleção.

#### `PaintStudio.ViewModel.ISelectableInvokerViewModel`

interface, UI. Token `0x020000fa`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Invoke` | getter | get_Invoke() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Invoke` |
| 2 | `get_IsActive` | getter | get_IsActive() : `bool` | acessor da propriedade `IsActive` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 5 | `get_TooltipAutomationId` | getter | get_TooltipAutomationId() : `string` | acessor da propriedade `TooltipAutomationId` |
| 6 | `add_IsActiveChanged` | adder | add_IsActiveChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |
| 7 | `remove_IsActiveChanged` | remover | remove_IsActiveChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `IsActiveChanged`; quem o dispara é DESCONHECIDO |

### Família `SelectedMappingGroupChangedHandler` (UI)

Delegado de mudança do grupo de mapeamento ativo.

#### `PaintStudio.ViewModel.SelectedMappingGroupChangedHandler`

delegado, UI. Token `0x02000074`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke() | INFERIDO pelo nome: operação de invocação |

### Família `SelectedToolChangedDelegate` (UI)

Delegado de mudança de ferramenta ativa.

#### `PaintStudio.ViewModel.SelectedToolChangedDelegate`

delegado, UI. Token `0x020001dd`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de invocação |

### Família `SeparatorBlock` (UI)

Separador entre itens de um bloco.

#### `PaintStudio.ViewModel.__ISeparatorBlockPublicNonVirtuals`

interface, UI. Token `0x020001be`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ISeparatorBlockFactory`

interface, UI. Token `0x020001bf`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`) : `PaintStudio.ViewModel.SeparatorBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.SeparatorBlock`

classe, UI. Token `0x020001c0`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ISeparatorBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`) | construtor |
| 2 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 3 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 4 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |

### Família `SetEditModeDelegate` (UI)

Delegado de mudança de modo de edição.

#### `PaintStudio.ViewModel.SetEditModeDelegate`

delegado, UI. Token `0x02000246`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`bool`) | INFERIDO pelo nome: operação de invocação |

### Família `SizeMode` (UI)

Modos de dimensionamento.

#### `PaintStudio.ViewModel.SizeMode`

enumeração, UI. Token `0x0200008a`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `StaticSelectionSizeTextBlock` (UI)

Texto que mostra o tamanho da seleção.

#### `PaintStudio.ViewModel.__IStaticSelectionSizeTextBlockPublicNonVirtuals`

interface, UI. Token `0x020001ea`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_WidthString` | getter | get_WidthString() : `string` | acessor da propriedade `WidthString` |
| 2 | `set_WidthString` | setter | set_WidthString(`string`) | acessor da propriedade `WidthString` |
| 3 | `get_HeightString` | getter | get_HeightString() : `string` | acessor da propriedade `HeightString` |
| 4 | `set_HeightString` | setter | set_HeightString(`string`) | acessor da propriedade `HeightString` |

#### `PaintStudio.ViewModel.__IStaticSelectionSizeTextBlockFactory`

interface, UI. Token `0x020001eb`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`) : `PaintStudio.ViewModel.StaticSelectionSizeTextBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.StaticSelectionSizeTextBlock`

classe, UI. Token `0x020001ec`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IStaticSelectionSizeTextBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`) | construtor |
| 2 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 3 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 4 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 5 | `get_WidthString` | getter | get_WidthString() : `string` | acessor da propriedade `WidthString` |
| 6 | `set_WidthString` | setter | set_WidthString(`string`) | acessor da propriedade `WidthString` |
| 7 | `get_HeightString` | getter | get_HeightString() : `string` | acessor da propriedade `HeightString` |
| 8 | `set_HeightString` | setter | set_HeightString(`string`) | acessor da propriedade `HeightString` |

### Família `StickerOptionSelectedHandler` (UI)

Delegado de opção de sticker selecionada.

#### `PaintStudio.ViewModel.StickerOptionSelectedHandler`

delegado, UI. Token `0x0200011f`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.IStickerOption`) | INFERIDO pelo nome: operação de invocação |

### Família `StringFormat` (UI)

Formatação de texto.

#### `PaintStudio.ViewModel.StringFormat`

enumeração, UI. Token `0x0200022d`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `TextToolBlock` (UI)

Família de tipos cujo nome é `TextToolBlock`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__ITextToolBlockPublicNonVirtuals`

interface, UI. Token `0x02000267`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `UpdateProperties` | metodo | UpdateProperties() | INFERIDO pelo nome: operação de atualização |
| 2 | `get_FontStyles` | getter | get_FontStyles() : `Windows.Foundation.Collections.IVectorView`1<string>` | acessor da propriedade `FontStyles` |
| 3 | `set_FontStyles` | setter | set_FontStyles(`Windows.Foundation.Collections.IVectorView`1<string>`) | acessor da propriedade `FontStyles` |
| 4 | `get_PresetSizes` | getter | get_PresetSizes() : `Windows.Foundation.Collections.IVector`1<i4>` | acessor da propriedade `PresetSizes` |
| 5 | `set_PresetSizes` | setter | set_PresetSizes(`Windows.Foundation.Collections.IVector`1<i4>`) | acessor da propriedade `PresetSizes` |
| 6 | `get_FontFamily` | getter | get_FontFamily() : `string` | acessor da propriedade `FontFamily` |
| 7 | `set_FontFamily` | setter | set_FontFamily(`string`) | acessor da propriedade `FontFamily` |
| 8 | `get_FontSize` | getter | get_FontSize() : `i4` | acessor da propriedade `FontSize` |
| 9 | `set_FontSize` | setter | set_FontSize(`i4`) | acessor da propriedade `FontSize` |
| 10 | `get_IsBold` | getter | get_IsBold() : `bool` | acessor da propriedade `IsBold` |
| 11 | `set_IsBold` | setter | set_IsBold(`bool`) | acessor da propriedade `IsBold` |
| 12 | `get_IsItalic` | getter | get_IsItalic() : `bool` | acessor da propriedade `IsItalic` |
| 13 | `set_IsItalic` | setter | set_IsItalic(`bool`) | acessor da propriedade `IsItalic` |
| 14 | `get_IsUnderlined` | getter | get_IsUnderlined() : `bool` | acessor da propriedade `IsUnderlined` |
| 15 | `set_IsUnderlined` | setter | set_IsUnderlined(`bool`) | acessor da propriedade `IsUnderlined` |
| 16 | `get_IsStrikethrough` | getter | get_IsStrikethrough() : `bool` | acessor da propriedade `IsStrikethrough` |
| 17 | `set_IsStrikethrough` | setter | set_IsStrikethrough(`bool`) | acessor da propriedade `IsStrikethrough` |
| 18 | `get_LeftAligned` | getter | get_LeftAligned() : `bool` | acessor da propriedade `LeftAligned` |
| 19 | `set_LeftAligned` | setter | set_LeftAligned(`bool`) | acessor da propriedade `LeftAligned` |
| 20 | `get_CenterAligned` | getter | get_CenterAligned() : `bool` | acessor da propriedade `CenterAligned` |
| 21 | `set_CenterAligned` | setter | set_CenterAligned(`bool`) | acessor da propriedade `CenterAligned` |
| 22 | `get_RightAligned` | getter | get_RightAligned() : `bool` | acessor da propriedade `RightAligned` |
| 23 | `set_RightAligned` | setter | set_RightAligned(`bool`) | acessor da propriedade `RightAligned` |
| 24 | `get_HasBackground` | getter | get_HasBackground() : `bool` | acessor da propriedade `HasBackground` |
| 25 | `set_HasBackground` | setter | set_HasBackground(`bool`) | acessor da propriedade `HasBackground` |
| 26 | `get_ForegroundColorBrush` | getter | get_ForegroundColorBrush() : `Windows.UI.Xaml.Media.Brush` | acessor da propriedade `ForegroundColorBrush` |
| 27 | `get_BackgroundColorBrush` | getter | get_BackgroundColorBrush() : `Windows.UI.Xaml.Media.Brush` | acessor da propriedade `BackgroundColorBrush` |
| 28 | `get_TextColorPalette` | getter | get_TextColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `TextColorPalette` |
| 29 | `get_TextBackgroundColorPalette` | getter | get_TextBackgroundColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `TextBackgroundColorPalette` |
| 30 | `get_CanSetBackground` | getter | get_CanSetBackground() : `bool` | acessor da propriedade `CanSetBackground` |
| 31 | `set_CanSetBackground` | setter | set_CanSetBackground(`bool`) | acessor da propriedade `CanSetBackground` |
| 32 | `get_FlyoutEnabled` | getter | get_FlyoutEnabled() : `bool` | acessor da propriedade `FlyoutEnabled` |
| 33 | `get_CanApplyStyles` | getter | get_CanApplyStyles() : `bool` | acessor da propriedade `CanApplyStyles` |
| 34 | `get_InEditMode` | getter | get_InEditMode() : `bool` | acessor da propriedade `InEditMode` |
| 35 | `set_InEditMode` | setter | set_InEditMode(`bool`) | acessor da propriedade `InEditMode` |
| 36 | `get_StyleApplyBusy` | getter | get_StyleApplyBusy() : `bool` | acessor da propriedade `StyleApplyBusy` |
| 37 | `set_StyleApplyBusy` | setter | set_StyleApplyBusy(`bool`) | acessor da propriedade `StyleApplyBusy` |
| 38 | `get_CameraViewValid` | getter | get_CameraViewValid() : `bool` | acessor da propriedade `CameraViewValid` |
| 39 | `set_CameraViewValid` | setter | set_CameraViewValid(`bool`) | acessor da propriedade `CameraViewValid` |
| 40 | `get_SetLeftAligned` | getter | get_SetLeftAligned() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SetLeftAligned` |
| 41 | `get_SetCentreAligned` | getter | get_SetCentreAligned() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SetCentreAligned` |
| 42 | `get_SetRightAligned` | getter | get_SetRightAligned() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SetRightAligned` |
| 43 | `add_HasBackgroundChanged` | adder | add_HasBackgroundChanged(`PaintStudio.ViewModel.HasBackgroundChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasBackgroundChanged`; quem o dispara é DESCONHECIDO |
| 44 | `remove_HasBackgroundChanged` | remover | remove_HasBackgroundChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasBackgroundChanged`; quem o dispara é DESCONHECIDO |
| 45 | `add_SelectModePropertiesChanged` | adder | add_SelectModePropertiesChanged(`PaintStudio.ViewModel.SelectModePropertiesChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectModePropertiesChanged`; quem o dispara é DESCONHECIDO |
| 46 | `remove_SelectModePropertiesChanged` | remover | remove_SelectModePropertiesChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectModePropertiesChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__ITextToolBlockProtectedNonVirtuals`

interface, UI. Token `0x02000268`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ITextToolBlockFactory`

interface, UI. Token `0x02000269`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.Foundation.Collections.IVectorView`1<string>`, `Windows.Foundation.Collections.IVector`1<i4>`, `PaintStudio.ViewModel.TextFormat`, `PaintStudio.ViewModel.ISelectableColorPalette`, `PaintStudio.ViewModel.ISelectableColorPalette`, `bool`) : `PaintStudio.ViewModel.TextToolBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.TextToolBlock`

classe, UI. Token `0x0200026a`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.Foundation.IClosable`, `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ITextToolBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__ITextToolBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `Windows.Foundation.Collections.IVectorView`1<string>`, `Windows.Foundation.Collections.IVector`1<i4>`, `PaintStudio.ViewModel.TextFormat`, `PaintStudio.ViewModel.ISelectableColorPalette`, `PaintStudio.ViewModel.ISelectableColorPalette`, `bool`) | construtor |
| 2 | `UpdateProperties` | metodo | UpdateProperties() | INFERIDO pelo nome: operação de atualização |
| 3 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 4 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 5 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 6 | `get_FontStyles` | getter | get_FontStyles() : `Windows.Foundation.Collections.IVectorView`1<string>` | acessor da propriedade `FontStyles` |
| 7 | `set_FontStyles` | setter | set_FontStyles(`Windows.Foundation.Collections.IVectorView`1<string>`) | acessor da propriedade `FontStyles` |
| 8 | `get_PresetSizes` | getter | get_PresetSizes() : `Windows.Foundation.Collections.IVector`1<i4>` | acessor da propriedade `PresetSizes` |
| 9 | `set_PresetSizes` | setter | set_PresetSizes(`Windows.Foundation.Collections.IVector`1<i4>`) | acessor da propriedade `PresetSizes` |
| 10 | `get_FontFamily` | getter | get_FontFamily() : `string` | acessor da propriedade `FontFamily` |
| 11 | `set_FontFamily` | setter | set_FontFamily(`string`) | acessor da propriedade `FontFamily` |
| 12 | `get_FontSize` | getter | get_FontSize() : `i4` | acessor da propriedade `FontSize` |
| 13 | `set_FontSize` | setter | set_FontSize(`i4`) | acessor da propriedade `FontSize` |
| 14 | `get_IsBold` | getter | get_IsBold() : `bool` | acessor da propriedade `IsBold` |
| 15 | `set_IsBold` | setter | set_IsBold(`bool`) | acessor da propriedade `IsBold` |
| 16 | `get_IsItalic` | getter | get_IsItalic() : `bool` | acessor da propriedade `IsItalic` |
| 17 | `set_IsItalic` | setter | set_IsItalic(`bool`) | acessor da propriedade `IsItalic` |
| 18 | `get_IsUnderlined` | getter | get_IsUnderlined() : `bool` | acessor da propriedade `IsUnderlined` |
| 19 | `set_IsUnderlined` | setter | set_IsUnderlined(`bool`) | acessor da propriedade `IsUnderlined` |
| 20 | `get_IsStrikethrough` | getter | get_IsStrikethrough() : `bool` | acessor da propriedade `IsStrikethrough` |
| 21 | `set_IsStrikethrough` | setter | set_IsStrikethrough(`bool`) | acessor da propriedade `IsStrikethrough` |
| 22 | `get_LeftAligned` | getter | get_LeftAligned() : `bool` | acessor da propriedade `LeftAligned` |
| 23 | `set_LeftAligned` | setter | set_LeftAligned(`bool`) | acessor da propriedade `LeftAligned` |
| 24 | `get_CenterAligned` | getter | get_CenterAligned() : `bool` | acessor da propriedade `CenterAligned` |
| 25 | `set_CenterAligned` | setter | set_CenterAligned(`bool`) | acessor da propriedade `CenterAligned` |
| 26 | `get_RightAligned` | getter | get_RightAligned() : `bool` | acessor da propriedade `RightAligned` |
| 27 | `set_RightAligned` | setter | set_RightAligned(`bool`) | acessor da propriedade `RightAligned` |
| 28 | `get_HasBackground` | getter | get_HasBackground() : `bool` | acessor da propriedade `HasBackground` |
| 29 | `set_HasBackground` | setter | set_HasBackground(`bool`) | acessor da propriedade `HasBackground` |
| 30 | `get_ForegroundColorBrush` | getter | get_ForegroundColorBrush() : `Windows.UI.Xaml.Media.Brush` | acessor da propriedade `ForegroundColorBrush` |
| 31 | `get_BackgroundColorBrush` | getter | get_BackgroundColorBrush() : `Windows.UI.Xaml.Media.Brush` | acessor da propriedade `BackgroundColorBrush` |
| 32 | `get_TextColorPalette` | getter | get_TextColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `TextColorPalette` |
| 33 | `get_TextBackgroundColorPalette` | getter | get_TextBackgroundColorPalette() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `TextBackgroundColorPalette` |
| 34 | `get_CanSetBackground` | getter | get_CanSetBackground() : `bool` | acessor da propriedade `CanSetBackground` |
| 35 | `set_CanSetBackground` | setter | set_CanSetBackground(`bool`) | acessor da propriedade `CanSetBackground` |
| 36 | `get_FlyoutEnabled` | getter | get_FlyoutEnabled() : `bool` | acessor da propriedade `FlyoutEnabled` |
| 37 | `get_CanApplyStyles` | getter | get_CanApplyStyles() : `bool` | acessor da propriedade `CanApplyStyles` |
| 38 | `get_InEditMode` | getter | get_InEditMode() : `bool` | acessor da propriedade `InEditMode` |
| 39 | `set_InEditMode` | setter | set_InEditMode(`bool`) | acessor da propriedade `InEditMode` |
| 40 | `get_StyleApplyBusy` | getter | get_StyleApplyBusy() : `bool` | acessor da propriedade `StyleApplyBusy` |
| 41 | `set_StyleApplyBusy` | setter | set_StyleApplyBusy(`bool`) | acessor da propriedade `StyleApplyBusy` |
| 42 | `get_CameraViewValid` | getter | get_CameraViewValid() : `bool` | acessor da propriedade `CameraViewValid` |
| 43 | `set_CameraViewValid` | setter | set_CameraViewValid(`bool`) | acessor da propriedade `CameraViewValid` |
| 44 | `get_SetLeftAligned` | getter | get_SetLeftAligned() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SetLeftAligned` |
| 45 | `get_SetCentreAligned` | getter | get_SetCentreAligned() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SetCentreAligned` |
| 46 | `get_SetRightAligned` | getter | get_SetRightAligned() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `SetRightAligned` |
| 47 | `add_HasBackgroundChanged` | adder | add_HasBackgroundChanged(`PaintStudio.ViewModel.HasBackgroundChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasBackgroundChanged`; quem o dispara é DESCONHECIDO |
| 48 | `remove_HasBackgroundChanged` | remover | remove_HasBackgroundChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasBackgroundChanged`; quem o dispara é DESCONHECIDO |
| 49 | `add_SelectModePropertiesChanged` | adder | add_SelectModePropertiesChanged(`PaintStudio.ViewModel.SelectModePropertiesChangedHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectModePropertiesChanged`; quem o dispara é DESCONHECIDO |
| 50 | `remove_SelectModePropertiesChanged` | remover | remove_SelectModePropertiesChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectModePropertiesChanged`; quem o dispara é DESCONHECIDO |
| 51 | `Close` | metodo | Close() | INFERIDO pelo nome: operação de fecho |

### Família `TextUIBlock` (UI)

Bloco de texto.

#### `PaintStudio.ViewModel.__ITextUIBlockPublicNonVirtuals`

interface, UI. Token `0x02000129`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CurrentValue` | getter | get_CurrentValue() : `string` | acessor da propriedade `CurrentValue` |
| 2 | `set_CurrentValue` | setter | set_CurrentValue(`string`) | acessor da propriedade `CurrentValue` |
| 3 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<string>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__ITextUIBlockProtectedNonVirtuals`

interface, UI. Token `0x0200012a`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__ITextUIBlockFactory`

interface, UI. Token `0x0200012b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`) : `PaintStudio.ViewModel.TextUIBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`) : `PaintStudio.ViewModel.TextUIBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.TextUIBlock`

classe, UI. Token `0x0200012c`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ITextUIBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__ITextUIBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `string`) | construtor |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 6 | `get_CurrentValue` | getter | get_CurrentValue() : `string` | acessor da propriedade `CurrentValue` |
| 7 | `set_CurrentValue` | setter | set_CurrentValue(`string`) | acessor da propriedade `CurrentValue` |
| 8 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<string>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 9 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

### Família `ToggleBlock` (UI)

Bloco de liga e desliga.

#### `PaintStudio.ViewModel.__IToggleBlockPublicNonVirtuals`

interface, UI. Token `0x02000163`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 2 | `get_CurrentValue` | getter | get_CurrentValue() : `bool` | acessor da propriedade `CurrentValue` |
| 3 | `set_CurrentValue` | setter | set_CurrentValue(`bool`) | acessor da propriedade `CurrentValue` |
| 4 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 5 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IToggleBlockProtectedNonVirtuals`

interface, UI. Token `0x02000164`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IToggleBlockFactory`

interface, UI. Token `0x02000165`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `bool`) : `PaintStudio.ViewModel.ToggleBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `bool`) : `PaintStudio.ViewModel.ToggleBlock` | finalidade DESCONHECIDO |
| 3 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `bool`) : `PaintStudio.ViewModel.ToggleBlock` | finalidade DESCONHECIDO |
| 4 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `string`, `bool`) : `PaintStudio.ViewModel.ToggleBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ToggleBlock`

classe, UI. Token `0x02000166`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IToggleBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IToggleBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `string`, `bool`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `bool`) | construtor |
| 3 | `.ctor` | metodo | .ctor(`string`, `string`, `bool`) | construtor |
| 4 | `.ctor` | metodo | .ctor(`string`, `bool`) | construtor |
| 5 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 6 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 7 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 8 | `get_Description` | getter | get_Description() : `string` | acessor da propriedade `Description` |
| 9 | `get_CurrentValue` | getter | get_CurrentValue() : `bool` | acessor da propriedade `CurrentValue` |
| 10 | `set_CurrentValue` | setter | set_CurrentValue(`bool`) | acessor da propriedade `CurrentValue` |
| 11 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<bool>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 12 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

### Família `ToolBoxBlock` (UI)

Bloco concreto da barra de ferramentas.

#### `PaintStudio.ViewModel.IToolBoxBlock`

interface, UI. Token `0x02000065`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Tools` | getter | get_Tools() : `Windows.Foundation.Collections.IVector`1<class:400>` | acessor da propriedade `Tools` |
| 2 | `set_Tools` | setter | set_Tools(`Windows.Foundation.Collections.IVector`1<class:400>`) | acessor da propriedade `Tools` |
| 3 | `get_SelectedTool` | getter | get_SelectedTool() : `PaintStudio.ViewModel.ITool` | acessor da propriedade `SelectedTool` |
| 4 | `set_SelectedTool` | setter | set_SelectedTool(`PaintStudio.ViewModel.ITool`) | acessor da propriedade `SelectedTool` |
| 5 | `add_SelectedToolChanged` | adder | add_SelectedToolChanged(`Windows.Foundation.EventHandler`1<class:400>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 6 | `remove_SelectedToolChanged` | remover | remove_SelectedToolChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `SelectedToolChanged`; quem o dispara é DESCONHECIDO |
| 7 | `get_CompressedTooltip` | getter | get_CompressedTooltip() : `string` | acessor da propriedade `CompressedTooltip` |

#### `PaintStudio.ViewModel.__IToolBoxBlockPublicNonVirtuals`

interface, UI. Token `0x02000226`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_DoubleTapCommand` | getter | get_DoubleTapCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DoubleTapCommand` |

#### `PaintStudio.ViewModel.__IToolBoxBlockFactory`

interface, UI. Token `0x02000227`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.Foundation.Collections.IVector`1<class:400>`, `PaintStudio.ViewModel.ITool`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.ToolBoxBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:400>`, `PaintStudio.ViewModel.ITool`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.ToolBoxBlock` | finalidade DESCONHECIDO |
| 3 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:400>`, `PaintStudio.ViewModel.ITool`, `Windows.UI.Xaml.Input.ICommand`, `string`) : `PaintStudio.ViewModel.ToolBoxBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ToolBoxBlock`

classe, UI. Token `0x02000228`. Estende `PaintStudio.ViewModel.BaseToolBoxBlock`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.__IToolBoxBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:400>`, `PaintStudio.ViewModel.ITool`, `Windows.UI.Xaml.Input.ICommand`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Collections.IVector`1<class:400>`, `PaintStudio.ViewModel.ITool`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 3 | `.ctor` | metodo | .ctor(`string`, `Windows.Foundation.Collections.IVector`1<class:400>`, `PaintStudio.ViewModel.ITool`, `Windows.UI.Xaml.Input.ICommand`) | construtor |
| 4 | `get_DoubleTapCommand` | getter | get_DoubleTapCommand() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `DoubleTapCommand` |

### Família `ToolChangeRequestedDelegate` (UI)

Delegado de pedido de troca de ferramenta.

#### `PaintStudio.ViewModel.ToolChangeRequestedDelegate`

delegado, UI. Token `0x02000062`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.ITool`) | INFERIDO pelo nome: operação de invocação |

### Família `ToolType` (UI)

Tipos de ferramenta.

#### `PaintStudio.ViewModel.ToolType`

enumeração, UI. Token `0x0200006a`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `TriggerType` (UI)

Tipos de gatilho de uma opção.

#### `PaintStudio.ViewModel.TriggerType`

enumeração, UI. Token `0x0200005a`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `TwoLineSeparator` (UI)

Separador de duas linhas.

#### `PaintStudio.ViewModel.__ITwoLineSeparatorPublicNonVirtuals`

interface, UI. Token `0x0200022e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.TwoLineSeparator`

classe, UI. Token `0x0200022f`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__ITwoLineSeparatorPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 3 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 4 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |

### Família `UIBlock` (UI)

Contrato de um bloco de interface, a peça que a barra e os menus instanciam.

#### `PaintStudio.ViewModel.IUIBlock`

interface, UI. Token `0x02000012`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 2 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |

### Família `UIBlockProvider` (UI)

Fornece blocos de interface a pedido.

#### `PaintStudio.ViewModel.IUIBlockProvider`

interface, UI. Token `0x02000061`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Blocks` | getter | get_Blocks() : `Windows.Foundation.Collections.IObservableVector`1<class:72>` | acessor da propriedade `Blocks` |

### Família `UndoOverrider` (UI)

Permite substituir o comportamento de desfazer.

#### `PaintStudio.ViewModel.IUndoOverrider`

interface, UI. Token `0x02000100`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_HasCustomUndoChanged` | adder | add_HasCustomUndoChanged(`CommonUtils.SimpleEventHandlerBool`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_HasCustomUndoChanged` | remover | remove_HasCustomUndoChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasCustomUndoChanged`; quem o dispara é DESCONHECIDO |
| 3 | `CustomUndo` | metodo | CustomUndo() : `bool` | finalidade DESCONHECIDO |
| 4 | `get_HasCustomUndoStep` | getter | get_HasCustomUndoStep() : `bool` | acessor da propriedade `HasCustomUndoStep` |

### Família `UndoRedoOverrider` (UI)

Permite substituir desfazer e refazer ao mesmo tempo.

#### `PaintStudio.ViewModel.IUndoRedoOverrider`

interface, UI. Token `0x02000102`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUndoOverrider`, `PaintStudio.ViewModel.IRedoOverrider`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_HasIsInCustomUndoRedoModeChanged` | adder | add_HasIsInCustomUndoRedoModeChanged(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 2 | `remove_HasIsInCustomUndoRedoModeChanged` | remover | remove_HasIsInCustomUndoRedoModeChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HasIsInCustomUndoRedoModeChanged`; quem o dispara é DESCONHECIDO |
| 3 | `get_IsInCustomUndoRedoMode` | getter | get_IsInCustomUndoRedoMode() : `bool` | acessor da propriedade `IsInCustomUndoRedoMode` |

### Família `Units` (UI)

Unidades de medida.

#### `PaintStudio.ViewModel.Units`

enumeração, UI. Token `0x02000082`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `ValidatingSliderBlock` (UI)

Controlo deslizante que valida o valor.

#### `PaintStudio.ViewModel.__IValidatingSliderBlockPublicNonVirtuals`

interface, UI. Token `0x020001c1`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_NarratedTitle` | getter | get_NarratedTitle() : `string` | acessor da propriedade `NarratedTitle` |
| 2 | `get_SliderId` | getter | get_SliderId() : `string` | acessor da propriedade `SliderId` |
| 3 | `get_SliderDescription` | getter | get_SliderDescription() : `string` | acessor da propriedade `SliderDescription` |
| 4 | `get_ValidationAppendText` | getter | get_ValidationAppendText() : `string` | acessor da propriedade `ValidationAppendText` |
| 5 | `set_ValidationAppendText` | setter | set_ValidationAppendText(`string`) | acessor da propriedade `ValidationAppendText` |
| 6 | `get_ValidationPatternText` | getter | get_ValidationPatternText() : `string` | acessor da propriedade `ValidationPatternText` |
| 7 | `set_ValidationPatternText` | setter | set_ValidationPatternText(`string`) | acessor da propriedade `ValidationPatternText` |
| 8 | `get_ValidationRegex` | getter | get_ValidationRegex() : `string` | acessor da propriedade `ValidationRegex` |
| 9 | `set_ValidationRegex` | setter | set_ValidationRegex(`string`) | acessor da propriedade `ValidationRegex` |
| 10 | `get_Value` | getter | get_Value() : `i4` | acessor da propriedade `Value` |
| 11 | `set_Value` | setter | set_Value(`i4`) | acessor da propriedade `Value` |
| 12 | `get_MinValue` | getter | get_MinValue() : `i4` | acessor da propriedade `MinValue` |
| 13 | `set_MinValue` | setter | set_MinValue(`i4`) | acessor da propriedade `MinValue` |
| 14 | `get_MaxValue` | getter | get_MaxValue() : `i4` | acessor da propriedade `MaxValue` |
| 15 | `set_MaxValue` | setter | set_MaxValue(`i4`) | acessor da propriedade `MaxValue` |
| 16 | `get_IsTextBoxVisible` | getter | get_IsTextBoxVisible() : `bool` | acessor da propriedade `IsTextBoxVisible` |
| 17 | `UpdateBlockTitle` | metodo | UpdateBlockTitle(`string`) | INFERIDO pelo nome: operação de atualização |
| 18 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 19 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IValidatingSliderBlockProtectedNonVirtuals`

interface, UI. Token `0x020001c2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.__IValidatingSliderBlockFactory`

interface, UI. Token `0x020001c3`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `i4`, `i4`, `i4`) : `PaintStudio.ViewModel.ValidatingSliderBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `i4`, `i4`, `i4`, `string`) : `PaintStudio.ViewModel.ValidatingSliderBlock` | finalidade DESCONHECIDO |
| 3 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `string`, `i4`, `i4`, `i4`, `bool`) : `PaintStudio.ViewModel.ValidatingSliderBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ValidatingSliderBlock`

classe, UI. Token `0x020001c4`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IValidatingSliderBlockPublicNonVirtuals`, `PaintStudio.ViewModel.__IValidatingSliderBlockProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `string`, `i4`, `i4`, `i4`, `bool`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `i4`, `i4`, `i4`, `string`) | construtor |
| 3 | `.ctor` | metodo | .ctor(`CommonUtils.IDialogHelper`, `string`, `string`, `string`, `string`, `string`, `string`, `i4`, `i4`, `i4`) | construtor |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 6 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 7 | `get_NarratedTitle` | getter | get_NarratedTitle() : `string` | acessor da propriedade `NarratedTitle` |
| 8 | `get_SliderId` | getter | get_SliderId() : `string` | acessor da propriedade `SliderId` |
| 9 | `get_SliderDescription` | getter | get_SliderDescription() : `string` | acessor da propriedade `SliderDescription` |
| 10 | `get_ValidationAppendText` | getter | get_ValidationAppendText() : `string` | acessor da propriedade `ValidationAppendText` |
| 11 | `set_ValidationAppendText` | setter | set_ValidationAppendText(`string`) | acessor da propriedade `ValidationAppendText` |
| 12 | `get_ValidationPatternText` | getter | get_ValidationPatternText() : `string` | acessor da propriedade `ValidationPatternText` |
| 13 | `set_ValidationPatternText` | setter | set_ValidationPatternText(`string`) | acessor da propriedade `ValidationPatternText` |
| 14 | `get_ValidationRegex` | getter | get_ValidationRegex() : `string` | acessor da propriedade `ValidationRegex` |
| 15 | `set_ValidationRegex` | setter | set_ValidationRegex(`string`) | acessor da propriedade `ValidationRegex` |
| 16 | `get_Value` | getter | get_Value() : `i4` | acessor da propriedade `Value` |
| 17 | `set_Value` | setter | set_Value(`i4`) | acessor da propriedade `Value` |
| 18 | `get_MinValue` | getter | get_MinValue() : `i4` | acessor da propriedade `MinValue` |
| 19 | `set_MinValue` | setter | set_MinValue(`i4`) | acessor da propriedade `MinValue` |
| 20 | `get_MaxValue` | getter | get_MaxValue() : `i4` | acessor da propriedade `MaxValue` |
| 21 | `set_MaxValue` | setter | set_MaxValue(`i4`) | acessor da propriedade `MaxValue` |
| 22 | `get_IsTextBoxVisible` | getter | get_IsTextBoxVisible() : `bool` | acessor da propriedade `IsTextBoxVisible` |
| 23 | `UpdateBlockTitle` | metodo | UpdateBlockTitle(`string`) | INFERIDO pelo nome: operação de atualização |
| 24 | `add_CurrentValueChanged` | adder | add_CurrentValueChanged(`Windows.Foundation.EventHandler`1<i4>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |
| 25 | `remove_CurrentValueChanged` | remover | remove_CurrentValueChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CurrentValueChanged`; quem o dispara é DESCONHECIDO |

### Família `VideoUIBlock` (UI)

Bloco de vídeo.

#### `PaintStudio.ViewModel.__IVideoUIBlockPublicNonVirtuals`

interface, UI. Token `0x02000252`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Source` | getter | get_Source() : `Windows.Foundation.Uri` | acessor da propriedade `Source` |
| 2 | `set_Source` | setter | set_Source(`Windows.Foundation.Uri`) | acessor da propriedade `Source` |

#### `PaintStudio.ViewModel.__IVideoUIBlockFactory`

interface, UI. Token `0x02000253`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.Foundation.Uri`) : `PaintStudio.ViewModel.VideoUIBlock` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Uri`, `string`) : `PaintStudio.ViewModel.VideoUIBlock` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.VideoUIBlock`

classe, UI. Token `0x02000254`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IUIBlock`, `PaintStudio.ViewModel.__IVideoUIBlockPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Uri`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `Windows.Foundation.Uri`) | construtor |
| 3 | `get_BlockId` | getter | get_BlockId() : `string` | acessor da propriedade `BlockId` |
| 4 | `get_TemplatePrefix` | getter | get_TemplatePrefix() : `string` | acessor da propriedade `TemplatePrefix` |
| 5 | `get_BlockTitle` | getter | get_BlockTitle() : `string` | acessor da propriedade `BlockTitle` |
| 6 | `get_Source` | getter | get_Source() : `Windows.Foundation.Uri` | acessor da propriedade `Source` |
| 7 | `set_Source` | setter | set_Source(`Windows.Foundation.Uri`) | acessor da propriedade `Source` |

### Família `ViewModelLocator` (UI)

Registo que resolve um nome de view model para a instância correspondente.

#### `PaintStudio.ViewModel.IViewModelLocator`

interface, UI. Token `0x020000ad`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `PrepareConfig` | metodo | PrepareConfig() | finalidade DESCONHECIDO |
| 2 | `Initialise` | metodo | Initialise(`Windows.ApplicationModel.Activation.IActivatedEventArgs`, `PaintStudio.ViewModel.IPageNavigator`) : `PaintStudio.ViewModel.PaintDeferral` | finalidade DESCONHECIDO |
| 3 | `PostLaunchInitialise` | metodo | PostLaunchInitialise() | INFERIDO pelo nome: operação de poste |
| 4 | `get_Initialised` | getter | get_Initialised() : `bool` | acessor da propriedade `Initialised` |
| 5 | `get_DialMenuContextManager` | getter | get_DialMenuContextManager() : `PaintStudio.ViewModel.IDialMenuContextManager` | acessor da propriedade `DialMenuContextManager` |
| 6 | `get_OpenVM` | getter | get_OpenVM() : `PaintStudio.ViewModel.IOpenViewModel` | acessor da propriedade `OpenVM` |
| 7 | `get_CanvasVM` | getter | get_CanvasVM() : `PaintStudio.ViewModel.ICanvasViewModel` | acessor da propriedade `CanvasVM` |
| 8 | `get_CameraVM` | getter | get_CameraVM() : `PaintStudio.ViewModel.ICameraViewModel` | acessor da propriedade `CameraVM` |
| 9 | `get_RightClickMenuVM` | getter | get_RightClickMenuVM() : `PaintStudio.ViewModel.RightClickMenuViewModel` | acessor da propriedade `RightClickMenuVM` |
| 10 | `get_FilterVM` | getter | get_FilterVM() : `PaintStudio.ViewModel.IFilterViewModel` | acessor da propriedade `FilterVM` |
| 11 | `get_InteractorManagerVM` | getter | get_InteractorManagerVM() : `PaintStudio.ViewModel.IInteractorViewModel` | acessor da propriedade `InteractorManagerVM` |
| 12 | `get_ColorVM` | getter | get_ColorVM() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorVM` |
| 13 | `get_CastVM` | getter | get_CastVM() : `PaintStudio.ViewModel.ICastViewModel` | acessor da propriedade `CastVM` |
| 14 | `get_MenuVM` | getter | get_MenuVM() : `PaintStudio.ViewModel.IMenuViewModel` | acessor da propriedade `MenuVM` |
| 15 | `get_ToolsVM` | getter | get_ToolsVM() : `PaintStudio.ViewModel.IToolsViewModel` | acessor da propriedade `ToolsVM` |
| 16 | `get_ClipboardVM` | getter | get_ClipboardVM() : `PaintStudio.ViewModel.IClipboardViewModel` | acessor da propriedade `ClipboardVM` |
| 17 | `get_AppVM` | getter | get_AppVM() : `PaintStudio.ViewModel.IAppViewModel` | acessor da propriedade `AppVM` |
| 18 | `get_AboutVM` | getter | get_AboutVM() : `PaintStudio.ViewModel.IAboutViewModel` | acessor da propriedade `AboutVM` |
| 19 | `get_StartVM` | getter | get_StartVM() : `PaintStudio.ViewModel.IStartViewModel` | acessor da propriedade `StartVM` |
| 20 | `get_FileOpsHelper` | getter | get_FileOpsHelper() : `PaintStudio.ViewModel.IFileOperationsHelper` | acessor da propriedade `FileOpsHelper` |
| 21 | `get_LoadingVM` | getter | get_LoadingVM() : `PaintStudio.ViewModel.ILoadingViewModel` | acessor da propriedade `LoadingVM` |
| 22 | `get_NativePublishVM` | getter | get_NativePublishVM() : `PaintStudio.ViewModel.INativePublishViewModel` | acessor da propriedade `NativePublishVM` |
| 23 | `get_MeVM` | getter | get_MeVM() : `PaintStudio.ViewModel.IMeViewModel` | acessor da propriedade `MeVM` |
| 24 | `get_DebugMenuVM` | getter | get_DebugMenuVM() : `PaintStudio.ViewModel.DebugMenuViewModel` | acessor da propriedade `DebugMenuVM` |
| 25 | `get_LocalisationManager` | getter | get_LocalisationManager() : `CommonUtils.Localisation.ILocalisationManager` | acessor da propriedade `LocalisationManager` |
| 26 | `get_FocusAlerterVM` | getter | get_FocusAlerterVM() : `PaintStudio.ViewModel.FocusAlerter` | acessor da propriedade `FocusAlerterVM` |
| 27 | `get_LaunchArgumentManager` | getter | get_LaunchArgumentManager() : `PaintStudio.ViewModel.Helpers.ILaunchArgumentHandler` | acessor da propriedade `LaunchArgumentManager` |
| 28 | `get_ContextVM` | getter | get_ContextVM() : `PaintStudio.ViewModel.ContextViewModel` | acessor da propriedade `ContextVM` |
| 29 | `get_CommunityDiscoverVM` | getter | get_CommunityDiscoverVM() : `PaintStudio.ViewModel.ICommunityDiscoverViewModel` | acessor da propriedade `CommunityDiscoverVM` |
| 30 | `get_HelpVM` | getter | get_HelpVM() : `PaintStudio.ViewModel.IHelpViewModel` | acessor da propriedade `HelpVM` |
| 31 | `get_HsvColorPickerVM` | getter | get_HsvColorPickerVM() : `PaintStudio.ViewModel.IHsvColorPickerViewModel` | acessor da propriedade `HsvColorPickerVM` |
| 32 | `get_NotificationPopupVM` | getter | get_NotificationPopupVM() : `PaintStudio.ViewModel.INotificationPopupViewModel` | acessor da propriedade `NotificationPopupVM` |
| 33 | `get_QualitySettingsVM` | getter | get_QualitySettingsVM() : `PaintStudio.ViewModel.IQualitySettingsViewModel` | acessor da propriedade `QualitySettingsVM` |
| 34 | `get_KeyMappings` | getter | get_KeyMappings() : `Windows.Foundation.Collections.IObservableVector`1<class:340>` | acessor da propriedade `KeyMappings` |
| 35 | `get_GlobalTopBarVM` | getter | get_GlobalTopBarVM() : `PaintStudio.ViewModel.IGlobalTopBarViewModel` | acessor da propriedade `GlobalTopBarVM` |
| 36 | `get_AutomationDataVM` | getter | get_AutomationDataVM() : `PaintStudio.ViewModel.IAutomationDataViewModel` | acessor da propriedade `AutomationDataVM` |
| 37 | `get_OutputCentrePreview` | getter | get_OutputCentrePreview() : `PaintStudio.ViewModel.OutputCentrePreviewViewModel` | acessor da propriedade `OutputCentrePreview` |
| 38 | `get_OutputCentre3D` | getter | get_OutputCentre3D() : `PaintStudio.ViewModel.IOutputCentre3DViewModel` | acessor da propriedade `OutputCentre3D` |
| 39 | `get_ScreenAnnouncementHelper` | getter | get_ScreenAnnouncementHelper() : `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper` | acessor da propriedade `ScreenAnnouncementHelper` |
| 40 | `get_DialogHelp` | getter | get_DialogHelp() : `CommonUtils.IDialogHelper` | acessor da propriedade `DialogHelp` |
| 41 | `OnSuspend` | metodo | OnSuspend() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 42 | `PrepareForSuspendAsync` | metodo | PrepareForSuspendAsync(`bool`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 43 | `OnLaunched` | metodo | OnLaunched(`bool`, `Windows.ApplicationModel.Activation.ActivationKind`, `string`, `string`) | finalidade DESCONHECIDO |
| 44 | `OnAppActivatedChanged` | metodo | OnAppActivatedChanged(`Windows.UI.Core.CoreWindowActivationState`) | finalidade DESCONHECIDO |
| 45 | `OnAppWindowRestored` | metodo | OnAppWindowRestored() | finalidade DESCONHECIDO |
| 46 | `add_LaunchComplete` | adder | add_LaunchComplete(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `LaunchComplete`; quem o dispara é DESCONHECIDO |
| 47 | `remove_LaunchComplete` | remover | remove_LaunchComplete(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `LaunchComplete`; quem o dispara é DESCONHECIDO |
| 48 | `add_CanvasReady` | adder | add_CanvasReady(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanvasReady`; quem o dispara é DESCONHECIDO |
| 49 | `remove_CanvasReady` | remover | remove_CanvasReady(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanvasReady`; quem o dispara é DESCONHECIDO |

#### `PaintStudio.ViewModel.__IViewModelLocatorProtectedVirtuals`

interface, UI. Token `0x020000ae`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.ViewModelLocator`

classe, UI. Token `0x020000af`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IViewModelLocator`, `PaintStudio.ViewModel.__IViewModelLocatorProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor() | construtor |
| 2 | `PrepareConfig` | metodo | PrepareConfig() | finalidade DESCONHECIDO |
| 3 | `Initialise` | metodo | Initialise(`Windows.ApplicationModel.Activation.IActivatedEventArgs`, `PaintStudio.ViewModel.IPageNavigator`) : `PaintStudio.ViewModel.PaintDeferral` | finalidade DESCONHECIDO |
| 4 | `PostLaunchInitialise` | metodo | PostLaunchInitialise() | INFERIDO pelo nome: operação de poste |
| 5 | `get_Initialised` | getter | get_Initialised() : `bool` | acessor da propriedade `Initialised` |
| 6 | `get_DialMenuContextManager` | getter | get_DialMenuContextManager() : `PaintStudio.ViewModel.IDialMenuContextManager` | acessor da propriedade `DialMenuContextManager` |
| 7 | `get_OpenVM` | getter | get_OpenVM() : `PaintStudio.ViewModel.IOpenViewModel` | acessor da propriedade `OpenVM` |
| 8 | `get_CanvasVM` | getter | get_CanvasVM() : `PaintStudio.ViewModel.ICanvasViewModel` | acessor da propriedade `CanvasVM` |
| 9 | `get_CameraVM` | getter | get_CameraVM() : `PaintStudio.ViewModel.ICameraViewModel` | acessor da propriedade `CameraVM` |
| 10 | `get_RightClickMenuVM` | getter | get_RightClickMenuVM() : `PaintStudio.ViewModel.RightClickMenuViewModel` | acessor da propriedade `RightClickMenuVM` |
| 11 | `get_ColorVM` | getter | get_ColorVM() : `PaintStudio.ViewModel.ISelectableColorPalette` | acessor da propriedade `ColorVM` |
| 12 | `get_CastVM` | getter | get_CastVM() : `PaintStudio.ViewModel.ICastViewModel` | acessor da propriedade `CastVM` |
| 13 | `get_MenuVM` | getter | get_MenuVM() : `PaintStudio.ViewModel.IMenuViewModel` | acessor da propriedade `MenuVM` |
| 14 | `get_ToolsVM` | getter | get_ToolsVM() : `PaintStudio.ViewModel.IToolsViewModel` | acessor da propriedade `ToolsVM` |
| 15 | `get_ClipboardVM` | getter | get_ClipboardVM() : `PaintStudio.ViewModel.IClipboardViewModel` | acessor da propriedade `ClipboardVM` |
| 16 | `get_AppVM` | getter | get_AppVM() : `PaintStudio.ViewModel.IAppViewModel` | acessor da propriedade `AppVM` |
| 17 | `get_AboutVM` | getter | get_AboutVM() : `PaintStudio.ViewModel.IAboutViewModel` | acessor da propriedade `AboutVM` |
| 18 | `get_StartVM` | getter | get_StartVM() : `PaintStudio.ViewModel.IStartViewModel` | acessor da propriedade `StartVM` |
| 19 | `get_FileOpsHelper` | getter | get_FileOpsHelper() : `PaintStudio.ViewModel.IFileOperationsHelper` | acessor da propriedade `FileOpsHelper` |
| 20 | `get_LoadingVM` | getter | get_LoadingVM() : `PaintStudio.ViewModel.ILoadingViewModel` | acessor da propriedade `LoadingVM` |
| 21 | `get_MeVM` | getter | get_MeVM() : `PaintStudio.ViewModel.IMeViewModel` | acessor da propriedade `MeVM` |
| 22 | `get_NativePublishVM` | getter | get_NativePublishVM() : `PaintStudio.ViewModel.INativePublishViewModel` | acessor da propriedade `NativePublishVM` |
| 23 | `get_DebugMenuVM` | getter | get_DebugMenuVM() : `PaintStudio.ViewModel.DebugMenuViewModel` | acessor da propriedade `DebugMenuVM` |
| 24 | `get_LocalisationManager` | getter | get_LocalisationManager() : `CommonUtils.Localisation.ILocalisationManager` | acessor da propriedade `LocalisationManager` |
| 25 | `get_FocusAlerterVM` | getter | get_FocusAlerterVM() : `PaintStudio.ViewModel.FocusAlerter` | acessor da propriedade `FocusAlerterVM` |
| 26 | `get_LaunchArgumentManager` | getter | get_LaunchArgumentManager() : `PaintStudio.ViewModel.Helpers.ILaunchArgumentHandler` | acessor da propriedade `LaunchArgumentManager` |
| 27 | `get_ContextVM` | getter | get_ContextVM() : `PaintStudio.ViewModel.ContextViewModel` | acessor da propriedade `ContextVM` |
| 28 | `get_CommunityDiscoverVM` | getter | get_CommunityDiscoverVM() : `PaintStudio.ViewModel.ICommunityDiscoverViewModel` | acessor da propriedade `CommunityDiscoverVM` |
| 29 | `get_HelpVM` | getter | get_HelpVM() : `PaintStudio.ViewModel.IHelpViewModel` | acessor da propriedade `HelpVM` |
| 30 | `get_HsvColorPickerVM` | getter | get_HsvColorPickerVM() : `PaintStudio.ViewModel.IHsvColorPickerViewModel` | acessor da propriedade `HsvColorPickerVM` |
| 31 | `get_NotificationPopupVM` | getter | get_NotificationPopupVM() : `PaintStudio.ViewModel.INotificationPopupViewModel` | acessor da propriedade `NotificationPopupVM` |
| 32 | `get_KeyMappings` | getter | get_KeyMappings() : `Windows.Foundation.Collections.IObservableVector`1<class:340>` | acessor da propriedade `KeyMappings` |
| 33 | `get_QualitySettingsVM` | getter | get_QualitySettingsVM() : `PaintStudio.ViewModel.IQualitySettingsViewModel` | acessor da propriedade `QualitySettingsVM` |
| 34 | `get_FilterVM` | getter | get_FilterVM() : `PaintStudio.ViewModel.IFilterViewModel` | acessor da propriedade `FilterVM` |
| 35 | `get_InteractorManagerVM` | getter | get_InteractorManagerVM() : `PaintStudio.ViewModel.IInteractorViewModel` | acessor da propriedade `InteractorManagerVM` |
| 36 | `get_GlobalTopBarVM` | getter | get_GlobalTopBarVM() : `PaintStudio.ViewModel.IGlobalTopBarViewModel` | acessor da propriedade `GlobalTopBarVM` |
| 37 | `get_AutomationDataVM` | getter | get_AutomationDataVM() : `PaintStudio.ViewModel.IAutomationDataViewModel` | acessor da propriedade `AutomationDataVM` |
| 38 | `get_OutputCentrePreview` | getter | get_OutputCentrePreview() : `PaintStudio.ViewModel.OutputCentrePreviewViewModel` | acessor da propriedade `OutputCentrePreview` |
| 39 | `get_OutputCentre3D` | getter | get_OutputCentre3D() : `PaintStudio.ViewModel.IOutputCentre3DViewModel` | acessor da propriedade `OutputCentre3D` |
| 40 | `get_ScreenAnnouncementHelper` | getter | get_ScreenAnnouncementHelper() : `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper` | acessor da propriedade `ScreenAnnouncementHelper` |
| 41 | `get_DialogHelp` | getter | get_DialogHelp() : `CommonUtils.IDialogHelper` | acessor da propriedade `DialogHelp` |
| 42 | `OnSuspend` | metodo | OnSuspend() : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 43 | `PrepareForSuspendAsync` | metodo | PrepareForSuspendAsync(`bool`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 44 | `OnLaunched` | metodo | OnLaunched(`bool`, `Windows.ApplicationModel.Activation.ActivationKind`, `string`, `string`) | finalidade DESCONHECIDO |
| 45 | `OnAppWindowRestored` | metodo | OnAppWindowRestored() | finalidade DESCONHECIDO |
| 46 | `OnAppActivatedChanged` | metodo | OnAppActivatedChanged(`Windows.UI.Core.CoreWindowActivationState`) | finalidade DESCONHECIDO |
| 47 | `add_LaunchComplete` | adder | add_LaunchComplete(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `LaunchComplete`; quem o dispara é DESCONHECIDO |
| 48 | `remove_LaunchComplete` | remover | remove_LaunchComplete(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `LaunchComplete`; quem o dispara é DESCONHECIDO |
| 49 | `add_CanvasReady` | adder | add_CanvasReady(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanvasReady`; quem o dispara é DESCONHECIDO |
| 50 | `remove_CanvasReady` | remover | remove_CanvasReady(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanvasReady`; quem o dispara é DESCONHECIDO |

### Família `ViewerFilter` (UI)

Família de tipos cujo nome é `ViewerFilter`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.__IViewerFilterPublicNonVirtuals`

interface, UI. Token `0x020000e4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 2 | `set_Name` | setter | set_Name(`string`) | acessor da propriedade `Name` |
| 3 | `get_Hex` | getter | get_Hex() : `string` | acessor da propriedade `Hex` |
| 4 | `set_Hex` | setter | set_Hex(`string`) | acessor da propriedade `Hex` |
| 5 | `get_Thumbnail` | getter | get_Thumbnail() : `Windows.Foundation.Uri` | acessor da propriedade `Thumbnail` |
| 6 | `set_Thumbnail` | setter | set_Thumbnail(`Windows.Foundation.Uri`) | acessor da propriedade `Thumbnail` |
| 7 | `get_ConfigId` | getter | get_ConfigId() : `string` | acessor da propriedade `ConfigId` |
| 8 | `set_ConfigId` | setter | set_ConfigId(`string`) | acessor da propriedade `ConfigId` |

#### `PaintStudio.ViewModel.__IViewerFilterFactory`

interface, UI. Token `0x020000e5`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `Windows.Foundation.Uri`, `string`) : `PaintStudio.ViewModel.ViewerFilter` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.ViewerFilter`

classe, UI. Token `0x020000e6`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.IListItemAutomationPropertyProvider`, `PaintStudio.ViewModel.__IViewerFilterPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `Windows.Foundation.Uri`, `string`) | construtor |
| 2 | `get_Name` | getter | get_Name() : `string` | acessor da propriedade `Name` |
| 3 | `set_Name` | setter | set_Name(`string`) | acessor da propriedade `Name` |
| 4 | `get_Hex` | getter | get_Hex() : `string` | acessor da propriedade `Hex` |
| 5 | `set_Hex` | setter | set_Hex(`string`) | acessor da propriedade `Hex` |
| 6 | `get_Thumbnail` | getter | get_Thumbnail() : `Windows.Foundation.Uri` | acessor da propriedade `Thumbnail` |
| 7 | `set_Thumbnail` | setter | set_Thumbnail(`Windows.Foundation.Uri`) | acessor da propriedade `Thumbnail` |
| 8 | `get_ConfigId` | getter | get_ConfigId() : `string` | acessor da propriedade `ConfigId` |
| 9 | `set_ConfigId` | setter | set_ConfigId(`string`) | acessor da propriedade `ConfigId` |
| 10 | `get_AutomationName` | getter | get_AutomationName() : `string` | acessor da propriedade `AutomationName` |
| 11 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 12 | `get_ListItemEnabled` | getter | get_ListItemEnabled() : `bool` | acessor da propriedade `ListItemEnabled` |

### Família `WriteFileCallback` (UI)

Delegado de escrita de ficheiro.

#### `PaintStudio.ViewModel.WriteFileCallback`

delegado, UI. Token `0x02000042`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`Windows.Storage.StorageFile`, `u4`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `CommunityConfig` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityConfigPublicNonVirtuals` | interface | 12 |
| `PaintStudio.ViewModel.__ICommunityConfigStatics` | interface | 3 |
| `PaintStudio.ViewModel.CommunityConfig` | classe | 15 |

### Família `CommunityDiscoverViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.ICommunityDiscoverViewModel` | interface | 39 |
| `PaintStudio.ViewModel.__ICommunityDiscoverViewModelPublicNonVirtuals` | interface | 0 |
| `PaintStudio.ViewModel.CommunityDiscoverViewModel` | classe | 40 |

### Família `CommunityDiscoveryToolWrapper` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityDiscoveryToolWrapperPublicNonVirtuals` | interface | 1 |
| `PaintStudio.ViewModel.__ICommunityDiscoveryToolWrapperFactory` | interface | 1 |
| `PaintStudio.ViewModel.CommunityDiscoveryToolWrapper` | classe | 10 |

### Família `CommunityPublishFailurePanelViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityPublishFailurePanelViewModelPublicNonVirtuals` | interface | 1 |
| `PaintStudio.ViewModel.__ICommunityPublishFailurePanelViewModelFactory` | interface | 1 |
| `PaintStudio.ViewModel.CommunityPublishFailurePanelViewModel` | classe | 5 |

### Família `CommunityPublishFilterPanelViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityPublishFilterPanelViewModelPublicNonVirtuals` | interface | 3 |
| `PaintStudio.ViewModel.__ICommunityPublishFilterPanelViewModelFactory` | interface | 1 |
| `PaintStudio.ViewModel.CommunityPublishFilterPanelViewModel` | classe | 7 |

### Família `CommunityPublishLoadingViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityPublishLoadingViewModelPublicNonVirtuals` | interface | 0 |
| `PaintStudio.ViewModel.CommunityPublishLoadingViewModel` | classe | 4 |

### Família `CommunityPublishMetadataPanelViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityPublishMetadataPanelViewModelPublicNonVirtuals` | interface | 1 |
| `PaintStudio.ViewModel.__ICommunityPublishMetadataPanelViewModelFactory` | interface | 1 |
| `PaintStudio.ViewModel.CommunityPublishMetadataPanelViewModel` | classe | 15 |

### Família `CommunityPublishMetadataViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.ICommunityPublishMetadataViewModel` | interface | 10 |

### Família `CommunityPublishSuccessPanelViewModel` (fora de âmbito)


Community online. Fora de âmbito por decisão de projeto; `CommunityInterop` e
`OnlineMediaComponent` são assemblies da comunidade (EV-0045). Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__ICommunityPublishSuccessPanelViewModelPublicNonVirtuals` | interface | 3 |
| `PaintStudio.ViewModel.__ICommunityPublishSuccessPanelViewModelFactory` | interface | 1 |
| `PaintStudio.ViewModel.CommunityPublishSuccessPanelViewModel` | classe | 7 |

### Família `NativePublishViewModel` (fora de âmbito)


Publicação na community. Fora de âmbito por decisão de projeto (EV-0045).
Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.INativePublishViewModel` | interface | 22 |
| `PaintStudio.ViewModel.__INativePublishViewModelPublicNonVirtuals` | interface | 1 |
| `PaintStudio.ViewModel.__INativePublishViewModelProtectedVirtuals` | interface | 0 |
| `PaintStudio.ViewModel.NativePublishViewModel` | classe | 26 |

### Família `PublishSignInContinuation` (fora de âmbito)


Início de sessão para publicar. Fora de âmbito por decisão de projeto, e porque a
única referência de início de sessão do assembly é `MSASignIn.IMSASignInService` (EV-0046).
Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__IPublishSignInContinuationPublicNonVirtuals` | interface | 1 |
| `PaintStudio.ViewModel.__IPublishSignInContinuationFactory` | interface | 1 |
| `PaintStudio.ViewModel.PublishSignInContinuation` | classe | 2 |

### Família `PublishStateId` (fora de âmbito)


Publicação na community. Fora de âmbito por decisão de projeto (EV-0045).
Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.PublishStateId` | enumeracao | 9 |

### Família `PublishTool` (fora de âmbito)


Publicação na community. Fora de âmbito por decisão de projeto (EV-0045).
Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.__IPublishToolPublicNonVirtuals` | interface | 0 |
| `PaintStudio.ViewModel.__IPublishToolFactory` | interface | 1 |
| `PaintStudio.ViewModel.PublishTool` | classe | 4 |


## Namespace `PaintStudio.ViewModel.Commands`

### Família `ButtonCommand` (UI)

Família de tipos cujo nome é `ButtonCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__IButtonCommandPublicNonVirtuals`

interface, UI. Token `0x0200001b`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CheckCanExecute` | metodo | CheckCanExecute() | INFERIDO pelo nome: operação de verificação |
| 2 | `get_ButtonId` | getter | get_ButtonId() : `string` | acessor da propriedade `ButtonId` |
| 3 | `get_ButtonText` | getter | get_ButtonText() : `string` | acessor da propriedade `ButtonText` |
| 4 | `get_ButtonToolTip` | getter | get_ButtonToolTip() : `string` | acessor da propriedade `ButtonToolTip` |
| 5 | `get_TelemetryId` | getter | get_TelemetryId() : `string` | acessor da propriedade `TelemetryId` |

#### `PaintStudio.ViewModel.Commands.__IButtonCommandProtectedVirtuals`

interface, UI. Token `0x0200001c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__IButtonCommandFactory`

interface, UI. Token `0x0200001d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `bool`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 3 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 4 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`, `bool`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 5 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 6 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `PaintStudio.ViewModel.Commands.IdentifiableExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 7 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |
| 8 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `PaintStudio.ViewModel.Commands.IdentifiableExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) : `PaintStudio.ViewModel.Commands.ButtonCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.ButtonCommand`

classe, UI. Token `0x0200001e`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.Commands.__IButtonCommandPublicNonVirtuals`, `PaintStudio.ViewModel.Commands.__IButtonCommandProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `PaintStudio.ViewModel.Commands.IdentifiableExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) | construtor |
| 3 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.Commands.IdentifiableExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) | construtor |
| 4 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`) | construtor |
| 5 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`, `bool`) | construtor |
| 6 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `string`) | construtor |
| 7 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`, `bool`) | construtor |
| 8 | `.ctor` | metodo | .ctor(`string`, `string`, `PaintStudio.ViewModel.Commands.ExecuteDelegate`, `PaintStudio.ViewModel.Commands.CanExecuteDelegate`) | construtor |
| 9 | `add_CanExecuteChanged` | adder | add_CanExecuteChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 10 | `remove_CanExecuteChanged` | remover | remove_CanExecuteChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 11 | `CanExecute` | metodo | CanExecute(`object`) : `bool` | finalidade DESCONHECIDO |
| 12 | `Execute` | metodo | Execute(`object`) | finalidade DESCONHECIDO |
| 13 | `CheckCanExecute` | metodo | CheckCanExecute() | INFERIDO pelo nome: operação de verificação |
| 14 | `get_ButtonId` | getter | get_ButtonId() : `string` | acessor da propriedade `ButtonId` |
| 15 | `get_ButtonText` | getter | get_ButtonText() : `string` | acessor da propriedade `ButtonText` |
| 16 | `get_ButtonToolTip` | getter | get_ButtonToolTip() : `string` | acessor da propriedade `ButtonToolTip` |
| 17 | `get_TelemetryId` | getter | get_TelemetryId() : `string` | acessor da propriedade `TelemetryId` |

### Família `CanExecuteDelegate` (UI)

Família de tipos cujo nome é `CanExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.CanExecuteDelegate`

delegado, UI. Token `0x0200001a`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`object`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `ExecuteDelegate` (UI)

Família de tipos cujo nome é `ExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.ExecuteDelegate`

delegado, UI. Token `0x02000018`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`object`) | INFERIDO pelo nome: operação de invocação |

### Família `IdentifiableExecuteDelegate` (UI)

Família de tipos cujo nome é `IdentifiableExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.IdentifiableExecuteDelegate`

delegado, UI. Token `0x02000019`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`object`, `string`) | INFERIDO pelo nome: operação de invocação |

### Família `ManipulationCanExecuteDelegate` (UI)

Família de tipos cujo nome é `ManipulationCanExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.ManipulationCanExecuteDelegate`

delegado, UI. Token `0x02000231`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CommonUtils.ManipulationEventData`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `ManipulationCommand` (UI)

Família de tipos cujo nome é `ManipulationCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__IManipulationCommandProtectedVirtuals`

interface, UI. Token `0x02000232`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__IManipulationCommandFactory`

interface, UI. Token `0x02000233`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Commands.ManipulationExecuteDelegate`, `PaintStudio.ViewModel.Commands.ManipulationCanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.ManipulationCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.ManipulationCommand`

classe, UI. Token `0x02000234`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.Commands.__IManipulationCommandProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Commands.ManipulationExecuteDelegate`, `PaintStudio.ViewModel.Commands.ManipulationCanExecuteDelegate`) | construtor |
| 2 | `add_CanExecuteChanged` | adder | add_CanExecuteChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_CanExecuteChanged` | remover | remove_CanExecuteChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 4 | `CanExecute` | metodo | CanExecute(`object`) : `bool` | finalidade DESCONHECIDO |
| 5 | `Execute` | metodo | Execute(`object`) | finalidade DESCONHECIDO |

### Família `ManipulationExecuteDelegate` (UI)

Família de tipos cujo nome é `ManipulationExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.ManipulationExecuteDelegate`

delegado, UI. Token `0x02000230`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CommonUtils.ManipulationEventData`) | INFERIDO pelo nome: operação de invocação |

### Família `MarqueeSelectCanExecuteDelegate` (UI)

Família de tipos cujo nome é `MarqueeSelectCanExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.MarqueeSelectCanExecuteDelegate`

delegado, UI. Token `0x0200023b`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CommonUtils.MarqueeSelectionEventData`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `MarqueeSelectCommand` (UI)

Família de tipos cujo nome é `MarqueeSelectCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__IMarqueeSelectCommandProtectedVirtuals`

interface, UI. Token `0x0200023c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__IMarqueeSelectCommandFactory`

interface, UI. Token `0x0200023d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Commands.MarqueeSelectExecuteDelegate`, `PaintStudio.ViewModel.Commands.MarqueeSelectCanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.MarqueeSelectCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.MarqueeSelectCommand`

classe, UI. Token `0x0200023e`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.Commands.__IMarqueeSelectCommandProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Commands.MarqueeSelectExecuteDelegate`, `PaintStudio.ViewModel.Commands.MarqueeSelectCanExecuteDelegate`) | construtor |
| 2 | `add_CanExecuteChanged` | adder | add_CanExecuteChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_CanExecuteChanged` | remover | remove_CanExecuteChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 4 | `CanExecute` | metodo | CanExecute(`object`) : `bool` | finalidade DESCONHECIDO |
| 5 | `Execute` | metodo | Execute(`object`) | finalidade DESCONHECIDO |

### Família `MarqueeSelectExecuteDelegate` (UI)

Família de tipos cujo nome é `MarqueeSelectExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.MarqueeSelectExecuteDelegate`

delegado, UI. Token `0x0200023a`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CommonUtils.MarqueeSelectionEventData`) | INFERIDO pelo nome: operação de invocação |

### Família `PointSelectCanExecuteDelegate` (UI)

Família de tipos cujo nome é `PointSelectCanExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.PointSelectCanExecuteDelegate`

delegado, UI. Token `0x02000236`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CommonUtils.PointSelectionEventData`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `PointSelectCommand` (UI)

Família de tipos cujo nome é `PointSelectCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__IPointSelectCommandProtectedVirtuals`

interface, UI. Token `0x02000237`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__IPointSelectCommandFactory`

interface, UI. Token `0x02000238`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Commands.PointSelectExecuteDelegate`, `PaintStudio.ViewModel.Commands.PointSelectCanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.PointSelectCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.PointSelectCommand`

classe, UI. Token `0x02000239`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.Commands.__IPointSelectCommandProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Commands.PointSelectExecuteDelegate`, `PaintStudio.ViewModel.Commands.PointSelectCanExecuteDelegate`) | construtor |
| 2 | `add_CanExecuteChanged` | adder | add_CanExecuteChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 3 | `remove_CanExecuteChanged` | remover | remove_CanExecuteChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 4 | `CanExecute` | metodo | CanExecute(`object`) : `bool` | finalidade DESCONHECIDO |
| 5 | `Execute` | metodo | Execute(`object`) | finalidade DESCONHECIDO |

### Família `PointSelectExecuteDelegate` (UI)

Família de tipos cujo nome é `PointSelectExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.PointSelectExecuteDelegate`

delegado, UI. Token `0x02000235`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`CommonUtils.PointSelectionEventData`) | INFERIDO pelo nome: operação de invocação |

### Família `PointTestCommand` (UI)

Família de tipos cujo nome é `PointTestCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__IPointTestCommandPublicNonVirtuals`

interface, UI. Token `0x020001d2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_PointInvalidated` | adder | add_PointInvalidated(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointInvalidated`; quem o dispara é DESCONHECIDO |
| 2 | `remove_PointInvalidated` | remover | remove_PointInvalidated(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointInvalidated`; quem o dispara é DESCONHECIDO |
| 3 | `TestPoint` | metodo | TestPoint(`Windows.Foundation.Point`) : `bool` | finalidade DESCONHECIDO |
| 4 | `InvalidatePoint` | metodo | InvalidatePoint() | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.__IPointTestCommandProtectedNonVirtuals`

interface, UI. Token `0x020001d3`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__IPointTestCommandFactory`

interface, UI. Token `0x020001d4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Commands.PointTestDelegate`) : `PaintStudio.ViewModel.Commands.PointTestCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.PointTestCommand`

classe, UI. Token `0x020001d5`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Commands.__IPointTestCommandPublicNonVirtuals`, `PaintStudio.ViewModel.Commands.__IPointTestCommandProtectedNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Commands.PointTestDelegate`) | construtor |
| 2 | `add_PointInvalidated` | adder | add_PointInvalidated(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `PointInvalidated`; quem o dispara é DESCONHECIDO |
| 3 | `remove_PointInvalidated` | remover | remove_PointInvalidated(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `PointInvalidated`; quem o dispara é DESCONHECIDO |
| 4 | `TestPoint` | metodo | TestPoint(`Windows.Foundation.Point`) : `bool` | finalidade DESCONHECIDO |
| 5 | `InvalidatePoint` | metodo | InvalidatePoint() | finalidade DESCONHECIDO |

### Família `PointTestDelegate` (UI)

Família de tipos cujo nome é `PointTestDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.PointTestDelegate`

delegado, UI. Token `0x020001d1`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`Windows.Foundation.Point`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `ProjectionMatrixCommand` (UI)

Família de tipos cujo nome é `ProjectionMatrixCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__IProjectionMatrixCommandPublicNonVirtuals`

interface, UI. Token `0x02000026`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_CommandID` | getter | get_CommandID() : `string` | acessor da propriedade `CommandID` |
| 2 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 3 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 4 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 5 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 6 | `set_ProjectionMatrix` | setter | set_ProjectionMatrix(`Windows.UI.Xaml.Media.Media3D.Matrix3D`) | acessor da propriedade `ProjectionMatrix` |

#### `PaintStudio.ViewModel.Commands.__IProjectionMatrixCommandFactory`

interface, UI. Token `0x02000027`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`, `Windows.UI.Xaml.Media.Media3D.Matrix3D`) : `PaintStudio.ViewModel.Commands.ProjectionMatrixCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.ProjectionMatrixCommand`

classe, UI. Token `0x02000028`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Commands.__IProjectionMatrixCommandPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.UI.Xaml.Input.ICommand`, `Windows.UI.Xaml.Media.Media3D.Matrix3D`) | construtor |
| 2 | `get_CommandID` | getter | get_CommandID() : `string` | acessor da propriedade `CommandID` |
| 3 | `get_Tooltip` | getter | get_Tooltip() : `string` | acessor da propriedade `Tooltip` |
| 4 | `get_TooltipDescription` | getter | get_TooltipDescription() : `string` | acessor da propriedade `TooltipDescription` |
| 5 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 6 | `get_ProjectionMatrix` | getter | get_ProjectionMatrix() : `Windows.UI.Xaml.Media.Media3D.Matrix3D` | acessor da propriedade `ProjectionMatrix` |
| 7 | `set_ProjectionMatrix` | setter | set_ProjectionMatrix(`Windows.UI.Xaml.Media.Media3D.Matrix3D`) | acessor da propriedade `ProjectionMatrix` |

### Família `SimpleCommand` (UI)

Família de tipos cujo nome é `SimpleCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__ISimpleCommandPublicNonVirtuals`

interface, UI. Token `0x0200004c`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CheckCanExecute` | metodo | CheckCanExecute() | INFERIDO pelo nome: operação de verificação |

#### `PaintStudio.ViewModel.Commands.__ISimpleCommandProtectedVirtuals`

interface, UI. Token `0x0200004d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__ISimpleCommandFactory`

interface, UI. Token `0x0200004e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.SimpleEventHandler`) : `PaintStudio.ViewModel.Commands.SimpleCommand` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.SimpleEventHandler`, `PaintStudio.ViewModel.Commands.SimpleCommandCanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.SimpleCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.SimpleCommand`

classe, UI. Token `0x0200004f`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.Commands.__ISimpleCommandPublicNonVirtuals`, `PaintStudio.ViewModel.Commands.__ISimpleCommandProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.SimpleEventHandler`, `PaintStudio.ViewModel.Commands.SimpleCommandCanExecuteDelegate`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`CommonUtils.SimpleEventHandler`) | construtor |
| 3 | `add_CanExecuteChanged` | adder | add_CanExecuteChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_CanExecuteChanged` | remover | remove_CanExecuteChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 5 | `Execute` | metodo | Execute(`object`) | finalidade DESCONHECIDO |
| 6 | `CanExecute` | metodo | CanExecute(`object`) : `bool` | finalidade DESCONHECIDO |
| 7 | `CheckCanExecute` | metodo | CheckCanExecute() | INFERIDO pelo nome: operação de verificação |

### Família `SimpleCommandCanExecuteDelegate` (UI)

Família de tipos cujo nome é `SimpleCommandCanExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.SimpleCommandCanExecuteDelegate`

delegado, UI. Token `0x0200004b`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`object`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `SingleArgumentCommand` (UI)

Família de tipos cujo nome é `SingleArgumentCommand`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.__ISingleArgumentCommandPublicNonVirtuals`

interface, UI. Token `0x0200000d`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CheckCanExecute` | metodo | CheckCanExecute() | INFERIDO pelo nome: operação de verificação |

#### `PaintStudio.ViewModel.Commands.__ISingleArgumentCommandProtectedVirtuals`

interface, UI. Token `0x0200000e`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Commands.__ISingleArgumentCommandFactory`

interface, UI. Token `0x0200000f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Commands.SingleArgumentCommandExecuteDelegate`) : `PaintStudio.ViewModel.Commands.SingleArgumentCommand` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Commands.SingleArgumentCommandExecuteDelegate`, `PaintStudio.ViewModel.Commands.SingleArgumentCommandCanExecuteDelegate`) : `PaintStudio.ViewModel.Commands.SingleArgumentCommand` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Commands.SingleArgumentCommand`

classe, UI. Token `0x02000010`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `Windows.UI.Xaml.Input.ICommand`, `PaintStudio.ViewModel.Commands.__ISingleArgumentCommandPublicNonVirtuals`, `PaintStudio.ViewModel.Commands.__ISingleArgumentCommandProtectedVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Commands.SingleArgumentCommandExecuteDelegate`, `PaintStudio.ViewModel.Commands.SingleArgumentCommandCanExecuteDelegate`) | construtor |
| 2 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Commands.SingleArgumentCommandExecuteDelegate`) | construtor |
| 3 | `add_CanExecuteChanged` | adder | add_CanExecuteChanged(`Windows.Foundation.EventHandler`1<object>`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 4 | `remove_CanExecuteChanged` | remover | remove_CanExecuteChanged(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `CanExecuteChanged`; quem o dispara é DESCONHECIDO |
| 5 | `Execute` | metodo | Execute(`object`) | finalidade DESCONHECIDO |
| 6 | `CanExecute` | metodo | CanExecute(`object`) : `bool` | finalidade DESCONHECIDO |
| 7 | `CheckCanExecute` | metodo | CheckCanExecute() | INFERIDO pelo nome: operação de verificação |

### Família `SingleArgumentCommandCanExecuteDelegate` (UI)

Família de tipos cujo nome é `SingleArgumentCommandCanExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.SingleArgumentCommandCanExecuteDelegate`

delegado, UI. Token `0x0200000c`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`object`) : `bool` | INFERIDO pelo nome: operação de invocação |

### Família `SingleArgumentCommandExecuteDelegate` (UI)

Família de tipos cujo nome é `SingleArgumentCommandExecuteDelegate`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Commands.SingleArgumentCommandExecuteDelegate`

delegado, UI. Token `0x0200000b`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`object`) | INFERIDO pelo nome: operação de invocação |


## Namespace `PaintStudio.ViewModel.Helpers`

### Família `LaunchArgumentHandler` (núcleo)

Trata a ativação da aplicação por associação de ficheiro e por protocolo. Recebe `CoreEngine.ISessionManager` e `IAppStateTracker`, e `MSASignIn.IMSASignInService`, que o projeto deixa fora de âmbito.

#### `PaintStudio.ViewModel.Helpers.ILaunchArgumentHandler`

interface, núcleo. Token `0x02000046`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `HandleProtocolActivation` | metodo | HandleProtocolActivation(`Windows.Foundation.Uri`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 2 | `HandleFileAssociationActivation` | metodo | HandleFileAssociationActivation(`Windows.Storage.StorageFile`, `CommonUtils.OpenTriggerType`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 3 | `UpdateCommunityConfigValues` | metodo | UpdateCommunityConfigValues() | INFERIDO pelo nome: operação de atualização |

#### `PaintStudio.ViewModel.Helpers.__ILaunchArgumentHandlerPublicNonVirtuals`

interface, núcleo. Token `0x02000047`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Helpers.__ILaunchArgumentHandlerFactory`

interface, núcleo. Token `0x02000048`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.IImport3dObjectViewModel`, `MSASignIn.IMSASignInService`, `CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.ILoadingViewModel`, `CoreEngine.IAppStateTracker`, `Configuration.IManager`, `Configuration.IManager`, `CoreEngine.ISessionManager`) : `PaintStudio.ViewModel.Helpers.LaunchArgumentHandler` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.__ILaunchArgumentHandlerStatics`

interface, núcleo. Token `0x02000049`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `ParseVerb` | metodo | ParseVerb(`Windows.Foundation.Uri`) : `PaintStudio.ViewModel.Helpers.ActivationVerbType` | finalidade DESCONHECIDO |
| 2 | `ContainsParamType` | metodo | ContainsParamType(`Windows.Foundation.Uri`, `PaintStudio.ViewModel.Helpers.ActivationParamType`) : `bool` | finalidade DESCONHECIDO |
| 3 | `ParseParamType` | metodo | ParseParamType(`Windows.Foundation.Uri`, `PaintStudio.ViewModel.Helpers.ActivationParamType`) : `string` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.LaunchArgumentHandler`

classe, núcleo. Token `0x0200004a`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.ILaunchArgumentHandler`, `PaintStudio.ViewModel.Helpers.__ILaunchArgumentHandlerPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.IImport3dObjectViewModel`, `MSASignIn.IMSASignInService`, `CommonUtils.Localisation.ILocalisationManager`, `PaintStudio.ViewModel.IFileOperationsHelper`, `PaintStudio.ViewModel.ILoadingViewModel`, `CoreEngine.IAppStateTracker`, `Configuration.IManager`, `Configuration.IManager`, `CoreEngine.ISessionManager`) | construtor |
| 2 | `HandleProtocolActivation` | metodo | HandleProtocolActivation(`Windows.Foundation.Uri`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 3 | `HandleFileAssociationActivation` | metodo | HandleFileAssociationActivation(`Windows.Storage.StorageFile`, `CommonUtils.OpenTriggerType`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |
| 4 | `UpdateCommunityConfigValues` | metodo | UpdateCommunityConfigValues() | INFERIDO pelo nome: operação de atualização |
| 5 | `ParseVerb` | metodo | ParseVerb(`Windows.Foundation.Uri`) : `PaintStudio.ViewModel.Helpers.ActivationVerbType` | método estático |
| 6 | `ContainsParamType` | metodo | ContainsParamType(`Windows.Foundation.Uri`, `PaintStudio.ViewModel.Helpers.ActivationParamType`) : `bool` | método estático |
| 7 | `ParseParamType` | metodo | ParseParamType(`Windows.Foundation.Uri`, `PaintStudio.ViewModel.Helpers.ActivationParamType`) : `string` | método estático |

### Família `ActivationParamType` (UI)

Família de tipos cujo nome é `ActivationParamType`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Helpers.ActivationParamType`

enumeração, UI. Token `0x02000057`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `ActivationSourceType` (UI)

Família de tipos cujo nome é `ActivationSourceType`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Helpers.ActivationSourceType`

enumeração, UI. Token `0x02000058`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `ActivationVerbType` (UI)

Família de tipos cujo nome é `ActivationVerbType`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Helpers.ActivationVerbType`

enumeração, UI. Token `0x02000056`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `ColorUtils` (UI)

Conversões de cor.

#### `PaintStudio.ViewModel.Helpers.__IColorUtilsPublicNonVirtuals`

interface, UI. Token `0x020000b3`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Helpers.__IColorUtilsStatics`

interface, UI. Token `0x020000b4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `HSVToRGB` | metodo | HSVToRGB(`PaintStudio.ViewModel.Helpers.HSVColor`) : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 2 | `RGBToHSV` | metodo | RGBToHSV(`Windows.UI.Color`) : `PaintStudio.ViewModel.Helpers.HSVColor` | finalidade DESCONHECIDO |
| 3 | `HexStringToColor` | metodo | HexStringToColor(`string`) : `Windows.UI.Color` | finalidade DESCONHECIDO |
| 4 | `ColorToArgbHexString` | metodo | ColorToArgbHexString(`Windows.UI.Color`) : `string` | finalidade DESCONHECIDO |
| 5 | `ColorToRgbHexString` | metodo | ColorToRgbHexString(`Windows.UI.Color`) : `string` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.ColorUtils`

classe, UI. Token `0x020000b5`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IColorUtilsPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `HSVToRGB` | metodo | HSVToRGB(`PaintStudio.ViewModel.Helpers.HSVColor`) : `Windows.UI.Color` | método estático |
| 2 | `RGBToHSV` | metodo | RGBToHSV(`Windows.UI.Color`) : `PaintStudio.ViewModel.Helpers.HSVColor` | método estático |
| 3 | `HexStringToColor` | metodo | HexStringToColor(`string`) : `Windows.UI.Color` | método estático |
| 4 | `ColorToArgbHexString` | metodo | ColorToArgbHexString(`Windows.UI.Color`) : `string` | método estático |
| 5 | `ColorToRgbHexString` | metodo | ColorToRgbHexString(`Windows.UI.Color`) : `string` | método estático |
| 6 | `.ctor` | metodo | .ctor() | construtor |

### Família `DialogueBoxButton` (UI)

Família de tipos cujo nome é `DialogueBoxButton`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Helpers.__IDialogueBoxButtonPublicNonVirtuals`

interface, UI. Token `0x0200009f`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Text` | getter | get_Text() : `string` | acessor da propriedade `Text` |
| 2 | `set_Text` | setter | set_Text(`string`) | acessor da propriedade `Text` |
| 3 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 4 | `set_Command` | setter | set_Command(`Windows.UI.Xaml.Input.ICommand`) | acessor da propriedade `Command` |

#### `PaintStudio.ViewModel.Helpers.__IDialogueBoxButtonFactory`

interface, UI. Token `0x020000a0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `Windows.UI.Xaml.Input.ICommand`) : `PaintStudio.ViewModel.Helpers.DialogueBoxButton` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.DialogueBoxButton`

classe, UI. Token `0x020000a1`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IDialogueBoxButtonPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Text` | getter | get_Text() : `string` | acessor da propriedade `Text` |
| 2 | `set_Text` | setter | set_Text(`string`) | acessor da propriedade `Text` |
| 3 | `get_Command` | getter | get_Command() : `Windows.UI.Xaml.Input.ICommand` | acessor da propriedade `Command` |
| 4 | `set_Command` | setter | set_Command(`Windows.UI.Xaml.Input.ICommand`) | acessor da propriedade `Command` |
| 5 | `.ctor` | metodo | .ctor(`string`, `Windows.UI.Xaml.Input.ICommand`) | construtor |

### Família `DialogueBoxDetails` (UI)

Família de tipos cujo nome é `DialogueBoxDetails`. A finalidade exacta é DESCONHECIDO: os metadados
não descrevem o que os tipos fazem, apenas os seus membros.

#### `PaintStudio.ViewModel.Helpers.__IDialogueBoxDetailsPublicNonVirtuals`

interface, UI. Token `0x020000a2`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `set_Title` | setter | set_Title(`string`) | acessor da propriedade `Title` |
| 3 | `get_Message` | getter | get_Message() : `string` | acessor da propriedade `Message` |
| 4 | `set_Message` | setter | set_Message(`string`) | acessor da propriedade `Message` |
| 5 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 6 | `set_AutomationId` | setter | set_AutomationId(`string`) | acessor da propriedade `AutomationId` |
| 7 | `get_Commands` | getter | get_Commands() : `Windows.Foundation.Collections.IVector`1<class:644>` | acessor da propriedade `Commands` |
| 8 | `set_Commands` | setter | set_Commands(`Windows.Foundation.Collections.IVector`1<class:644>`) | acessor da propriedade `Commands` |
| 9 | `get_IsTextEntryBox` | getter | get_IsTextEntryBox() : `bool` | acessor da propriedade `IsTextEntryBox` |
| 10 | `set_IsTextEntryBox` | setter | set_IsTextEntryBox(`bool`) | acessor da propriedade `IsTextEntryBox` |
| 11 | `get_InitialTextEntry` | getter | get_InitialTextEntry() : `string` | acessor da propriedade `InitialTextEntry` |
| 12 | `set_InitialTextEntry` | setter | set_InitialTextEntry(`string`) | acessor da propriedade `InitialTextEntry` |
| 13 | `get_EscapeCommand` | getter | get_EscapeCommand() : `PaintStudio.ViewModel.Commands.SimpleCommand` | acessor da propriedade `EscapeCommand` |
| 14 | `set_EscapeCommand` | setter | set_EscapeCommand(`PaintStudio.ViewModel.Commands.SimpleCommand`) | acessor da propriedade `EscapeCommand` |

#### `PaintStudio.ViewModel.Helpers.__IDialogueBoxDetailsFactory`

interface, UI. Token `0x020000a3`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:644>`) : `PaintStudio.ViewModel.Helpers.DialogueBoxDetails` | finalidade DESCONHECIDO |
| 2 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.Helpers.DialogueBoxDetails`) : `PaintStudio.ViewModel.Helpers.DialogueBoxDetails` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.DialogueBoxDetails`

classe, UI. Token `0x020000a4`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IDialogueBoxDetailsPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Title` | getter | get_Title() : `string` | acessor da propriedade `Title` |
| 2 | `set_Title` | setter | set_Title(`string`) | acessor da propriedade `Title` |
| 3 | `get_Message` | getter | get_Message() : `string` | acessor da propriedade `Message` |
| 4 | `set_Message` | setter | set_Message(`string`) | acessor da propriedade `Message` |
| 5 | `get_AutomationId` | getter | get_AutomationId() : `string` | acessor da propriedade `AutomationId` |
| 6 | `set_AutomationId` | setter | set_AutomationId(`string`) | acessor da propriedade `AutomationId` |
| 7 | `get_Commands` | getter | get_Commands() : `Windows.Foundation.Collections.IVector`1<class:644>` | acessor da propriedade `Commands` |
| 8 | `set_Commands` | setter | set_Commands(`Windows.Foundation.Collections.IVector`1<class:644>`) | acessor da propriedade `Commands` |
| 9 | `get_IsTextEntryBox` | getter | get_IsTextEntryBox() : `bool` | acessor da propriedade `IsTextEntryBox` |
| 10 | `set_IsTextEntryBox` | setter | set_IsTextEntryBox(`bool`) | acessor da propriedade `IsTextEntryBox` |
| 11 | `get_InitialTextEntry` | getter | get_InitialTextEntry() : `string` | acessor da propriedade `InitialTextEntry` |
| 12 | `set_InitialTextEntry` | setter | set_InitialTextEntry(`string`) | acessor da propriedade `InitialTextEntry` |
| 13 | `get_EscapeCommand` | getter | get_EscapeCommand() : `PaintStudio.ViewModel.Commands.SimpleCommand` | acessor da propriedade `EscapeCommand` |
| 14 | `set_EscapeCommand` | setter | set_EscapeCommand(`PaintStudio.ViewModel.Commands.SimpleCommand`) | acessor da propriedade `EscapeCommand` |
| 15 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.Helpers.DialogueBoxDetails`) | construtor |
| 16 | `.ctor` | metodo | .ctor(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:644>`) | construtor |

### Família `DialogueManager` (UI)

Gestor da fila de diálogos.

#### `PaintStudio.ViewModel.Helpers.__IDialogueManagerPublicNonVirtuals`

interface, UI. Token `0x020000a6`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Helpers.__IDialogueManagerStatics`

interface, UI. Token `0x020000a7`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_ShowDialogueDelegate` | adder | add_ShowDialogueDelegate(`PaintStudio.ViewModel.Helpers.ShowDialogueBoxEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 2 | `remove_ShowDialogueDelegate` | remover | remove_ShowDialogueDelegate(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 3 | `add_HideDialogueDelegate` | adder | add_HideDialogueDelegate(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HideDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 4 | `remove_HideDialogueDelegate` | remover | remove_HideDialogueDelegate(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HideDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 5 | `CheckDialogues` | metodo | CheckDialogues() | INFERIDO pelo nome: operação de verificação |
| 6 | `HideCurrentDialogue` | metodo | HideCurrentDialogue() | INFERIDO pelo nome: operação de ocultação |
| 7 | `ShowDialogue` | metodo | ShowDialogue(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:644>`) | INFERIDO pelo nome: operação de mostração |
| 8 | `ShowDialogue` | metodo | ShowDialogue(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:644>`, `PaintStudio.ViewModel.Commands.SimpleCommand`) | INFERIDO pelo nome: operação de mostração |
| 9 | `ShowDialogue` | metodo | ShowDialogue(`PaintStudio.ViewModel.Helpers.DialogueBoxDetails`) | INFERIDO pelo nome: operação de mostração |
| 10 | `ShowErrorPopup` | metodo | ShowErrorPopup(`string`, `string`, `string`) | INFERIDO pelo nome: operação de mostração |
| 11 | `ShowErrorPopup` | metodo | ShowErrorPopup(`string`, `string`, `string`, `string`) | INFERIDO pelo nome: operação de mostração |
| 12 | `ShowErrorPopup` | metodo | ShowErrorPopup(`string`, `string`, `string`, `string`, `CommonUtils.SimpleEventHandler`) | INFERIDO pelo nome: operação de mostração |
| 13 | `get_DialogueOpen` | getter | get_DialogueOpen() : `bool` | acessor da propriedade `DialogueOpen` |

#### `PaintStudio.ViewModel.Helpers.DialogueManager`

classe, UI. Token `0x020000a8`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IDialogueManagerPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `add_ShowDialogueDelegate` | adder | add_ShowDialogueDelegate(`PaintStudio.ViewModel.Helpers.ShowDialogueBoxEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `ShowDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 2 | `remove_ShowDialogueDelegate` | remover | remove_ShowDialogueDelegate(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `ShowDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 3 | `add_HideDialogueDelegate` | adder | add_HideDialogueDelegate(`CommonUtils.SimpleEventHandler`) : `Windows.Foundation.EventRegistrationToken` | acessor do evento `HideDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 4 | `remove_HideDialogueDelegate` | remover | remove_HideDialogueDelegate(`Windows.Foundation.EventRegistrationToken`) | acessor do evento `HideDialogueDelegate`; quem o dispara é DESCONHECIDO |
| 5 | `CheckDialogues` | metodo | CheckDialogues() | método estático |
| 6 | `HideCurrentDialogue` | metodo | HideCurrentDialogue() | método estático |
| 7 | `ShowDialogue` | metodo | ShowDialogue(`PaintStudio.ViewModel.Helpers.DialogueBoxDetails`) | método estático |
| 8 | `ShowDialogue` | metodo | ShowDialogue(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:644>`, `PaintStudio.ViewModel.Commands.SimpleCommand`) | método estático |
| 9 | `ShowDialogue` | metodo | ShowDialogue(`string`, `string`, `string`, `Windows.Foundation.Collections.IVector`1<class:644>`) | método estático |
| 10 | `ShowErrorPopup` | metodo | ShowErrorPopup(`string`, `string`, `string`, `string`, `CommonUtils.SimpleEventHandler`) | método estático |
| 11 | `ShowErrorPopup` | metodo | ShowErrorPopup(`string`, `string`, `string`, `string`) | método estático |
| 12 | `ShowErrorPopup` | metodo | ShowErrorPopup(`string`, `string`, `string`) | método estático |
| 13 | `get_DialogueOpen` | getter | get_DialogueOpen() : `bool` | acessor da propriedade `DialogueOpen` |
| 14 | `.ctor` | metodo | .ctor() | construtor |

### Família `HSVColor` (UI)

Cor em matiz, saturação e valor.

#### `PaintStudio.ViewModel.Helpers.__IHSVColorPublicNonVirtuals`

interface, UI. Token `0x020000b0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_Hue` | getter | get_Hue() : `r8` | acessor da propriedade `Hue` |
| 2 | `set_Hue` | setter | set_Hue(`r8`) | acessor da propriedade `Hue` |
| 3 | `get_Saturation` | getter | get_Saturation() : `r8` | acessor da propriedade `Saturation` |
| 4 | `set_Saturation` | setter | set_Saturation(`r8`) | acessor da propriedade `Saturation` |
| 5 | `get_Value` | getter | get_Value() : `r8` | acessor da propriedade `Value` |
| 6 | `set_Value` | setter | set_Value(`r8`) | acessor da propriedade `Value` |

#### `PaintStudio.ViewModel.Helpers.__IHSVColorFactory`

interface, UI. Token `0x020000b1`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`r8`, `r8`, `r8`) : `PaintStudio.ViewModel.Helpers.HSVColor` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.HSVColor`

classe, UI. Token `0x020000b2`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IHSVColorPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`r8`, `r8`, `r8`) | construtor |
| 2 | `get_Hue` | getter | get_Hue() : `r8` | acessor da propriedade `Hue` |
| 3 | `set_Hue` | setter | set_Hue(`r8`) | acessor da propriedade `Hue` |
| 4 | `get_Saturation` | getter | get_Saturation() : `r8` | acessor da propriedade `Saturation` |
| 5 | `set_Saturation` | setter | set_Saturation(`r8`) | acessor da propriedade `Saturation` |
| 6 | `get_Value` | getter | get_Value() : `r8` | acessor da propriedade `Value` |
| 7 | `set_Value` | setter | set_Value(`r8`) | acessor da propriedade `Value` |

### Família `ScreenAnnouncementHelper` (UI)

Anúncios para leitores de ecrã. Não é interface: é o texto que o Windows lê em voz alta.

#### `PaintStudio.ViewModel.Helpers.__IScreenAnnouncementHelperPublicNonVirtuals`

interface, UI. Token `0x02000008`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `get_AnnouncementText` | getter | get_AnnouncementText() : `string` | acessor da propriedade `AnnouncementText` |
| 2 | `get_AnnouncementId` | getter | get_AnnouncementId() : `string` | acessor da propriedade `AnnouncementId` |
| 3 | `get_AnnouncementKind` | getter | get_AnnouncementKind() : `i4` | acessor da propriedade `AnnouncementKind` |
| 4 | `get_WaitForFocusToStabilize` | getter | get_WaitForFocusToStabilize() : `bool` | acessor da propriedade `WaitForFocusToStabilize` |

#### `PaintStudio.ViewModel.Helpers.__IScreenAnnouncementHelperFactory`

interface, UI. Token `0x02000009`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`CommonUtils.Localisation.ILocalisationManager`) : `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Helpers.ScreenAnnouncementHelper`

classe, UI. Token `0x0200000a`. Estende `PaintStudio.ViewModel.BindableBase`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IScreenAnnouncementHelperPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`CommonUtils.Localisation.ILocalisationManager`) | construtor |
| 2 | `get_AnnouncementText` | getter | get_AnnouncementText() : `string` | acessor da propriedade `AnnouncementText` |
| 3 | `get_AnnouncementId` | getter | get_AnnouncementId() : `string` | acessor da propriedade `AnnouncementId` |
| 4 | `get_AnnouncementKind` | getter | get_AnnouncementKind() : `i4` | acessor da propriedade `AnnouncementKind` |
| 5 | `get_WaitForFocusToStabilize` | getter | get_WaitForFocusToStabilize() : `bool` | acessor da propriedade `WaitForFocusToStabilize` |

### Família `ScreenAnnouncementId` (UI)

Identificadores dos anúncios de leitor de ecrã.

#### `PaintStudio.ViewModel.Helpers.ScreenAnnouncementId`

enumeração, UI. Token `0x02000011`. Estende `System.Enum`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Membro | Valor |
| --- | --- |

### Família `ShowDialogueBoxEventHandler` (UI)

Delegado de pedido de diálogo.

#### `PaintStudio.ViewModel.Helpers.ShowDialogueBoxEventHandler`

delegado, UI. Token `0x020000a5`. Estende `System.MulticastDelegate`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`object`, `native-int`) | construtor |
| 2 | `Invoke` | metodo | Invoke(`PaintStudio.ViewModel.Helpers.DialogueBoxDetails`) : `Windows.Foundation.IAsyncAction` | assíncrono, devolve `Windows.Foundation.IAsyncAction` |

### Família `UIBlockHelper` (UI)

Utilitários para blocos de interface, com métodos estáticos.

#### `PaintStudio.ViewModel.Helpers.__IUIBlockHelperPublicNonVirtuals`

interface, UI. Token `0x020001e4`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

Sem membros declarados.

#### `PaintStudio.ViewModel.Helpers.__IUIBlockHelperStatics`

interface, UI. Token `0x020001e5`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CompareAndUpdateUIBlockLists` | metodo | CompareAndUpdateUIBlockLists(`Windows.Foundation.Collections.IVector`1<class:72>`, `Windows.Foundation.Collections.IVector`1<class:72>`) | finalidade DESCONHECIDO |
| 2 | `AddOrUpdateUIBlocksFromIndex` | metodo | AddOrUpdateUIBlocksFromIndex(`i4`, `Windows.Foundation.Collections.IVector`1<class:72>`, `Windows.Foundation.Collections.IVector`1<class:72>`) | INFERIDO pelo nome: operação de adição |
| 3 | `InsertBlocksAtIndex` | metodo | InsertBlocksAtIndex(`u4`, `Windows.Foundation.Collections.IVector`1<class:72>`, `Windows.Foundation.Collections.IVector`1<class:72>`) | INFERIDO pelo nome: operação de inserção |

#### `PaintStudio.ViewModel.Helpers.UIBlockHelper`

classe, UI. Token `0x020001e6`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Helpers.__IUIBlockHelperPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CompareAndUpdateUIBlockLists` | metodo | CompareAndUpdateUIBlockLists(`Windows.Foundation.Collections.IVector`1<class:72>`, `Windows.Foundation.Collections.IVector`1<class:72>`) | método estático |
| 2 | `AddOrUpdateUIBlocksFromIndex` | metodo | AddOrUpdateUIBlocksFromIndex(`i4`, `Windows.Foundation.Collections.IVector`1<class:72>`, `Windows.Foundation.Collections.IVector`1<class:72>`) | método estático |
| 3 | `InsertBlocksAtIndex` | metodo | InsertBlocksAtIndex(`u4`, `Windows.Foundation.Collections.IVector`1<class:72>`, `Windows.Foundation.Collections.IVector`1<class:72>`) | método estático |
| 4 | `.ctor` | metodo | .ctor() | construtor |


## Namespace `PaintStudio.ViewModel.Mediators`

### Família `DialInputMediator` (UI)

Encaminha a entrada do dial para o contexto de menu.

#### `PaintStudio.ViewModel.Mediators.__IDialInputMediatorPublicNonVirtuals`

interface, UI. Token `0x02000131`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `OnSupportToolChanged` | metodo | OnSupportToolChanged(`PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Mediators.__IDialInputMediatorFactory`

interface, UI. Token `0x02000132`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.IDialMenuContextManager`) : `PaintStudio.ViewModel.Mediators.DialInputMediator` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Mediators.DialInputMediator`

classe, UI. Token `0x02000133`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Mediators.__IDialInputMediatorPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.IDialMenuContextManager`) | construtor |
| 2 | `OnSupportToolChanged` | metodo | OnSupportToolChanged(`PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |

### Família `ToolSelectionMediator` (UI)

Encaminha a seleção de ferramenta entre view models.

#### `PaintStudio.ViewModel.Mediators.__IToolSelectionMediatorPublicNonVirtuals`

interface, UI. Token `0x020001ef`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `OnActiveToolChanged` | metodo | OnActiveToolChanged(`PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |
| 2 | `OnSupportToolChanged` | metodo | OnSupportToolChanged(`PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Mediators.__IToolSelectionMediatorFactory`

interface, UI. Token `0x020001f0`. Sem classe base.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `CreateInstance` | metodo | CreateInstance(`PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.IInteractorViewModel`) : `PaintStudio.ViewModel.Mediators.ToolSelectionMediator` | finalidade DESCONHECIDO |

#### `PaintStudio.ViewModel.Mediators.ToolSelectionMediator`

classe, UI. Token `0x020001f1`. Estende `System.Object`.
Membros, tipos e ordem: `OBSERVADO` (EV-0031, EV-0035, EV-0041). Finalidade: `INFERIDO` pelo nome ou `DESCONHECIDO`, como diz a coluna «Observação».
Implementa `PaintStudio.ViewModel.Mediators.__IToolSelectionMediatorPublicNonVirtuals`.

| Ordem | Membro | Papel | Assinatura | Observação |
| --- | --- | --- | --- | --- |
| 1 | `.ctor` | metodo | .ctor(`PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.IInteractorViewModel`) | construtor |
| 2 | `OnActiveToolChanged` | metodo | OnActiveToolChanged(`PaintStudio.ViewModel.ITool`, `PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |
| 3 | `OnSupportToolChanged` | metodo | OnSupportToolChanged(`PaintStudio.ViewModel.ITool`) | finalidade DESCONHECIDO |


## Namespace `PaintStudio.ViewModel.Experimentation`

### Família `ExpExperimentationService` (fora de âmbito)


Experimentação. Fora de âmbito por decisão de projeto (EV-0047).
Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.Experimentation.__IExpExperimentationServicePublicNonVirtuals` | interface | 0 |
| `PaintStudio.ViewModel.Experimentation.__IExpExperimentationServiceStatics` | interface | 6 |
| `PaintStudio.ViewModel.Experimentation.ExpExperimentationService` | classe | 7 |

### Família `ExpFeatureKeys` (fora de âmbito)


Experimentação. Fora de âmbito por decisão de projeto (EV-0047).
Não se implementa. Os tipos são:

| Tipo | Natureza | Membros |
| --- | --- | --- |
| `PaintStudio.ViewModel.Experimentation.ExpFeatureKeys` | enumeracao | 3 |


## Tipos fora de âmbito, resumidos

Estes tipos ficam fora de âmbito porque pertencem a community online, publicação, início de
sessão ou experimentação. Nenhum se implementa. Os detalhes de cada tipo estão nas entradas
EV-0045, EV-0046 e EV-0047.

| Tipo | Motivo |
| --- | --- |
| `PaintStudio.ViewModel.__ICommunityConfigPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityConfigStatics` | comunidade online |
| `PaintStudio.ViewModel.CommunityConfig` | comunidade online |
| `PaintStudio.ViewModel.ICommunityDiscoverViewModel` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityDiscoverViewModelPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.CommunityDiscoverViewModel` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityDiscoveryToolWrapperPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityDiscoveryToolWrapperFactory` | comunidade online |
| `PaintStudio.ViewModel.CommunityDiscoveryToolWrapper` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishFailurePanelViewModelPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishFailurePanelViewModelFactory` | comunidade online |
| `PaintStudio.ViewModel.CommunityPublishFailurePanelViewModel` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishFilterPanelViewModelPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishFilterPanelViewModelFactory` | comunidade online |
| `PaintStudio.ViewModel.CommunityPublishFilterPanelViewModel` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishLoadingViewModelPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.CommunityPublishLoadingViewModel` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishMetadataPanelViewModelPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishMetadataPanelViewModelFactory` | comunidade online |
| `PaintStudio.ViewModel.CommunityPublishMetadataPanelViewModel` | comunidade online |
| `PaintStudio.ViewModel.ICommunityPublishMetadataViewModel` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishSuccessPanelViewModelPublicNonVirtuals` | comunidade online |
| `PaintStudio.ViewModel.__ICommunityPublishSuccessPanelViewModelFactory` | comunidade online |
| `PaintStudio.ViewModel.CommunityPublishSuccessPanelViewModel` | comunidade online |
| `PaintStudio.ViewModel.Experimentation.__IExpExperimentationServicePublicNonVirtuals` | serviço de community |
| `PaintStudio.ViewModel.Experimentation.__IExpExperimentationServiceStatics` | serviço de community |
| `PaintStudio.ViewModel.Experimentation.ExpExperimentationService` | experimentação |
| `PaintStudio.ViewModel.Experimentation.ExpFeatureKeys` | experimentação |
| `PaintStudio.ViewModel.INativePublishViewModel` | publicação na community |
| `PaintStudio.ViewModel.__INativePublishViewModelPublicNonVirtuals` | publicação na community |
| `PaintStudio.ViewModel.__INativePublishViewModelProtectedVirtuals` | publicação na community |
| `PaintStudio.ViewModel.NativePublishViewModel` | publicação na community |
| `PaintStudio.ViewModel.__IPublishSignInContinuationPublicNonVirtuals` | início de sessão para publicar |
| `PaintStudio.ViewModel.__IPublishSignInContinuationFactory` | início de sessão para publicar |
| `PaintStudio.ViewModel.PublishSignInContinuation` | início de sessão para publicar |
| `PaintStudio.ViewModel.PublishStateId` | publicação na community |
| `PaintStudio.ViewModel.__IPublishToolPublicNonVirtuals` | publicação na community |
| `PaintStudio.ViewModel.__IPublishToolFactory` | publicação na community |
| `PaintStudio.ViewModel.PublishTool` | publicação na community |

## Namespaces auxiliares

`PaintStudio.ViewModel.Commands`, `.Helpers` e `.Mediators` são os três namespaces de apoio
(EV-0049). `Commands` traz comandos e delegates de execução; `Helpers` traz cor, diálogos,
miniaturas de announcements e argumentos de ativação; `Mediators` tem dois tipos que
encaminham entrada do dial e seleção de ferramenta. Todos os tipos destes namespaces são
`UI`, exceto `LaunchArgumentHandler`, que é `núcleo` porque recebe `CoreEngine.ISessionManager`
(EV-0043, EV-0046).

## Pontos que ficam por saber

1. A finalidade exacta de cada método não é observável. Um `.winmd` só guarda a assinatura.
   Para saber o que cada método faz é preciso a fase 2, com análise nativa do
   `PaintStudio.ViewModel.dll` correspondente. Até lá, a finalidade é `DESCONHECIDO`.
2. Quem dispara cada evento é `DESCONHECIDO`. Os metadados dão o tipo do evento e os
   acessores `add_` e `remove_`, não o emissor. Ver EV-0039 e EV-0042.
3. Se um método assíncrono cancela ou propaga erro não é observável: só se vê o tipo devolvido.
4. As `WinMetadata` do pacote não foram abertas nesta fase, por instrução. As referências de
   plataforma listadas em EV-0044 podem esconder contratos cujo uso real é desconhecido.

## Critérios de aceitação

Verificar contra a fase 1 e, quando existir, contra a implementação.

1. A lista de tipos de `núcleo`, `UI` e fora de âmbito nesta spec cobre os 627 tipos do
   ficheiro, sem sobreposição. Teste: contagem por marca igual a 280, 308 e 39.
2. Para cada família de `núcleo`, existe código que implementa a classe e as interfaces
   públicas que a spec lista. Teste: cada tipo de `núcleo` com `CreateInstance` tem construtor
   público e os mesmos parâmetros.
3. Os tipos fora de âmbito não têm contraparte na implementação. Teste: nenhuma referência aos
   39 tipos de EV-0045, EV-0046 e EV-0047 no código de `src/`.
4. Nenhum tipo de fora de âmbito é importado. Teste: os contracts `Windows.*` de EV-0044 não são
   copiados e nenhuma app faz telemetria.
5. A ordem de declaração dos membros de cada interface implementada segue a ordem da spec,
   porque a vtable do Windows depende dela (EV-0041). Teste: a ordem dos acessores no código
   gerado bate com a coluna «Ordem» das tabelas.
6. Os eventos implementados assinam e desassinam corretamente. Teste: para cada evento
   subscrito, `remove_` é chamado com o token devolvido por `add_`.
7. Os métodos marcados assíncronos na spec são assíncronos na implementação e devolvem o mesmo
   tipo de resultado. Teste: para cada um dos 49 métodos de EV-0042, o valor devolvido.
8. A fronteira com o motor existe apenas para os tipos que a spec marca `núcleo` e que
   referenciam `CoreEngine` (EV-0043). Teste: nenhum tipo de UI recebe um serviço do motor.

