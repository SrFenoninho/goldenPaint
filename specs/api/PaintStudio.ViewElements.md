# PaintStudio.ViewElements: superfície de API

Especificação da fase 1 para o assembly `PaintStudio.ViewElements`, o `.winmd` que declara os tipos de interface de utilizador do Paint 3D. Descreve o que a versão Linux tem de reproduzir, o que vira QML ou controlador, e o que fica de fora. Não escreve código.

Cada afirmação aponta para uma entrada de `analysis/ledger-viewelements.md` e está marcada OBSERVADO, INFERIDO ou DESCONHECIDO. O inventário completo, com todos os membros pela ordem de declaração, está em `analysis/api/PaintStudio.ViewElements.md`, que é dado bruto e não é lido pelo implementador.

## Âmbito

O ficheiro analisado é `PaintStudio.ViewElements.winmd`, sha256 `779327f80727069753625dbca2cf2d4269c25efe1f1298a44cae552f6a730838`, com 325632 bytes e metadados na versão `WindowsRuntime 1.4` (OBSERVADO, EV-0050). Declara 502 tipos, 4820 métodos, 2528 propriedades, 119 eventos e 96 campos (OBSERVADO, EV-0051). Os tipos distribuem-se por oito namespaces, com `PaintStudio.ViewElements.Controls` a concentrarem 343 deles (OBSERVADO, EV-0052).

A superfície é dominada por artefactos de projecção: 316 dos 502 tipos seguem o padrão de nome `__I<Nome><Variante>`, com os sufixos `PublicNonVirtuals`, `ProtectedNonVirtuals`, `Factory` e `Statics`. São as interfaces e as fabricas que o compilador gera a partir das classes Runtime declaradas, e não tipos escritos à mão (OBSERVADO na contagem, INFERIDO na atribuição a geração automática, EV-0053). Restam 185 tipos declarados, que são os que interessam ao port.

## Limite da evidência

O ficheiro não tem uma única instrução. Os 4820 métodos têm corpo ausente e RVA zero, e a heap de literais está vazia (OBSERVADO, EV-0056). Isto significa duas coisas. A primeira é que a forma observável dos tipos é completa e fiavel: nomes, bases, interfaces implementadas, assinaturas completas, propriedades, eventos e valores de enumeração estão todos no ficheiro. A segunda é que nenhuma regra de execução se lê aqui. Quando uma regra é precisa para o port e não sai da assinatura, é preciso ir buscar ao `PaintStudio.ViewElements.dll`, que não foi aberto nesta fase.

Os tipos das assinaturas chegam à ferramenta na forma de token codificado, e a sua resolução foi verificada: a descodificação independente de todas as 4820 assinaturas coincide com a da ferramenta, e as contagens das 19 tabelas de metadados batem entre as duas leituras (OBSERVADO, EV-0051 e EV-0054). Pode-se citar um tipo por nome com a certeza de que o nome é o certo.

## Como se lê a classificação

Cada tipo declarado recebe uma de três marcas.

`UI` significa que o tipo descreve apresentação. Um controlo que herda de `Control`, `ContentControl` ou `Grid`, um painel, um seletor de modelo, um gatilho de estado ou um par de acessibilidade entram aqui. A versão Linux reescreve isto em QML ou noutro controlador de interface, sem tentar reproduzir a estrutura de propriedades de dependência. Observa-se que 1222 das 2528 propriedades deste assembly são identificadores de propriedade de dependência expostos em estático, distribuídos por 204 tipos, e 33 tipos implementam `IClosable`, o que sugere gestão de recursos que só existe dentro do motor de interface (INFERIDO, EV-0059). Nada disso se traduz para Linux.

`núcleo` significa que o tipo modela comportamento que a aplicação Linux precisa de reproduzir, porque uma regra observável na assinatura depende dele. Cada tipo marcado `núcleo` tem justificação adiante, com a entrada de evidência que a sustenta.

`fora de âmbito` cobre os controlos de comunidade, de publicação na loja e de telemetria. Não se reimplementam, não se testam e não se especificam.

Os 316 tipos gerados herdam a marca do tipo que originou a projecção: quando o tipo declarado é `fora de âmbito`, os seus tipos `__I*` também são. São implementação de projecção e não se especificam.

## Inventário por namespace

| Namespace | núcleo | UI | fora de âmbito | gerados |
| --- | --- | --- | --- | --- |
| PaintStudio.ViewElements | 2 | 0 | 0 | 0 |
| PaintStudio.ViewElements.Automation | 0 | 6 | 0 | 13 |
| PaintStudio.ViewElements.Behaviors | 0 | 21 | 3 | 37 |
| PaintStudio.ViewElements.Controls | 63 | 47 | 11 | 222 |
| PaintStudio.ViewElements.Converters | 11 | 0 | 2 | 16 |
| PaintStudio.ViewElements.Helpers | 3 | 10 | 0 | 20 |
| PaintStudio.ViewElements.Triggers | 0 | 6 | 0 | 8 |
| **total** | 79 | 90 | 16 | 316 |

## Tabela por tipo

As colunas mostram o tipo, a sua natureza, a classe de que herda, a marca, o número de propriedades, o número de eventos e as interfaces escritas à mão que implementa. As interfaces geradas pela projecção ficam de fora desta coluna porque são consequência da classe e não escolha do autor. A base aparece abreviada: `V.` é `PaintStudio.ViewElements`.

| Tipo | Natureza | Base | Marca | Propriedades | Eventos | Interfaces escritas à mão |
| --- | --- | --- | --- | --- | --- | --- |
| `IManipulationHelperUITransitionSignaller` | interface | - | **núcleo** | 0 | 2 | - |
| `IStateSerializable` | interface | - | **núcleo** | 0 | 0 | - |
| `AccessibilityCursorAutomationPeer` | classe | FrameworkElementAutomationPeer | **UI** | 3 | 0 | ITransformProvider |
| `ButtonExpandAutomationPeer` | classe | ButtonAutomationPeer | **UI** | 1 | 0 | IExpandCollapseProvider |
| `OrientedDragHandleAutomationPeer` | classe | FrameworkElementAutomationPeer | **UI** | 6 | 0 | IRangeValueProvider |
| `PanelAutomationPeer` | classe | FrameworkElementAutomationPeer | **UI** | 0 | 0 | - |
| `LoadingOverlayAutomationPeer` | classe | FrameworkElementAutomationPeer | **UI** | 6 | 0 | IWindowProvider |
| `ManipulatorRotationHandleAutomationPeer` | classe | FrameworkElementAutomationPeer | **UI** | 6 | 0 | IRangeValueProvider |
| `BindableThreeStateToggleBehaviour` | classe | DependencyObject | **UI** | 3 | 0 | IBehavior |
| `ContentToDataContextBehaviour` | classe | DependencyObject | **UI** | 1 | 0 | IClosable, IBehavior |
| `ScreenAnnouncementBehavior` | classe | DependencyObject | **UI** | 9 | 0 | IBehavior |
| `SelectorItemAccessKeyInvokerBehaviour` | classe | DependencyObject | **UI** | 1 | 0 | IClosable, IBehavior |
| `AnimateLineDashBehaviour` | classe | DependencyObject | **UI** | 1 | 0 | IBehavior |
| `ItemsControlAutomationPropertiesBehaviour` | classe | DependencyObject | **UI** | 1 | 0 | IClosable, IBehavior |
| `ComboBoxNegativeIndexProhibiter` | classe | DependencyObject | **UI** | 1 | 0 | IBehavior |
| `CommandOnPressedBehaviour` | classe | DependencyObject | **UI** | 5 | 0 | IBehavior |
| `OcclusionBehaviour` | classe | DependencyObject | **UI** | 15 | 0 | IClosable, IBehavior |
| `RadioButtonTelemetryBehaviour` | classe | DependencyObject | **fora de âmbito** | 1 | 0 | IBehavior |
| `TelemetryInputTypeBehaviour` | classe | DependencyObject | **fora de âmbito** | 1 | 0 | IClosable, IBehavior |
| `PopupPositioner` | classe | DependencyObject | **UI** | 7 | 0 | IBehavior |
| `PopupHorizontalPosition` | enumeração | Enum | **UI** | 0 | 0 | - |
| `PopupVerticalPosition` | enumeração | Enum | **UI** | 0 | 0 | - |
| `MediaElementEventsBehaviour` | classe | DependencyObject | **UI** | 9 | 0 | IBehavior |
| `PopUpSuperLightDismissBehavior` | classe | DependencyObject | **UI** | 3 | 0 | IBehavior |
| `RunCommandOnLoadedBehavior` | classe | DependencyObject | **UI** | 3 | 0 | IBehavior |
| `ScrollBarViewportBehaviour` | classe | DependencyObject | **UI** | 3 | 0 | IBehavior |
| `ToggleButtonTelemetryBehaviour` | classe | DependencyObject | **fora de âmbito** | 5 | 0 | IBehavior |
| `ToolTipData` | classe | DependencyObject | **UI** | 3 | 1 | INotifyPropertyChanged |
| `ToolTipBehaviour` | classe | DependencyObject | **UI** | 11 | 0 | IBehavior |
| `ChangeCursorBehaviour` | classe | DependencyObject | **UI** | 3 | 0 | IBehavior |
| `DragAndDropBehavior` | classe | DependencyObject | **UI** | 5 | 0 | IBehavior |
| `DragScrollBarBehaviour` | classe | DependencyObject | **UI** | 1 | 0 | IBehavior |
| `AccessibilityCursor` | classe | Control | **núcleo** | 4 | 0 | - |
| `HighFrequencyPointerEventHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `HighFrequencyGestureEventHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `HighFrequencyGesturingChangedEventHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `StowedPointerEvent` | classe | Object | **núcleo** | 2 | 0 | - |
| `HighFrequencyInputPanel` | classe | SwapChainPanel | **núcleo** | 7 | 32 | - |
| `StowedPointerEventType` | enumeração | Enum | **núcleo** | 0 | 0 | - |
| `PathPointAnchor` | classe | Control | **núcleo** | 12 | 0 | - |
| `AnchorPointAutomationPeer` | classe | FrameworkElementAutomationPeer | **UI** | 2 | 0 | ISelectionItemProvider |
| `ExpandingButton` | classe | Button | **UI** | 10 | 2 | - |
| `BaseInteractor` | classe | ContentControl | **núcleo** | 6 | 0 | - |
| `DataDrivenMenuFlyout` | classe | Control | **UI** | 10 | 0 | - |
| `InspectableMultiLineTextBlock` | classe | Control | **UI** | 6 | 0 | - |
| `CreationClock` | classe | Control | **UI** | 0 | 0 | - |
| `PaintFocusManager` | classe | ContentControl | **UI** | 2 | 0 | - |
| `RightClickMenuInteractor` | classe | BaseInteractor | **núcleo** | 4 | 0 | IClosable |
| `AxisLockedHandleDragHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `PointerPositionUpdatedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `OrientedDragHandle` | classe | Control | **núcleo** | 24 | 7 | IManipulationHelperUITransitionSignaller |
| `ProgressRing` | classe | Control | **UI** | 8 | 0 | - |
| `PathEditorInteractor` | classe | BaseInteractor | **núcleo** | 4 | 0 | IClosable |
| `ActionableToggleButton` | classe | ToggleButton | **UI** | 2 | 0 | - |
| `AlignedEllipse` | classe | Control | **UI** | 4 | 0 | IClosable |
| `AppShadeControl` | classe | Control | **UI** | 0 | 0 | - |
| `AnimationControl` | classe | FrameworkElement | **UI** | 4 | 0 | - |
| `AutomatedTestTelemetryControl` | classe | FrameworkElement | **fora de âmbito** | 18 | 0 | IStateSerializable |
| `AutomationOnlyControl` | classe | ContentControl | **UI** | 2 | 0 | - |
| `CameraInteractionHelpControl` | classe | Control | **UI** | 10 | 0 | IClosable |
| `ActionableCheckBox` | classe | CheckBox | **UI** | 2 | 0 | - |
| `ControlFocusWrapper` | classe | ContentControl | **UI** | 4 | 0 | IClosable |
| `FocusableVisual` | classe | Control | **UI** | 0 | 0 | - |
| `OverlayOpenChangedHandler` | delegado | MulticastDelegate | **UI** | 0 | 0 | - |
| `LoadingOverlay` | classe | ContentControl | **UI** | 23 | 1 | - |
| `RotationEventHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `ManipulatorRotationHandle` | classe | Control | **núcleo** | 28 | 5 | IManipulationHelperUITransitionSignaller |
| `PositioningPanel` | classe | Canvas | **UI** | 0 | 0 | - |
| `ResponsivePanelBase` | classe | ContentControl | **UI** | 8 | 1 | - |
| `TemplateResponsivePanel` | classe | ResponsivePanelBase | **UI** | 4 | 0 | - |
| `TileControl` | classe | ContentControl | **UI** | 4 | 0 | - |
| `ColorPaletteControl` | classe | GridView | **núcleo** | 22 | 0 | - |
| `BaseManipulatorInteractor` | classe | BaseInteractor | **núcleo** | 24 | 0 | - |
| `BaseManipulator2dInteractor` | classe | BaseManipulatorInteractor | **núcleo** | 21 | 0 | - |
| `ScaleEventHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `ManipulatorAnchor` | classe | Control | **núcleo** | 37 | 2 | - |
| `TranslationLock` | enumeração | Enum | **UI** | 0 | 0 | - |
| `BaseCanvasInteractor` | classe | BaseManipulator2dInteractor | **núcleo** | 18 | 0 | IClosable |
| `CanvasResizeInteractor` | classe | BaseCanvasInteractor | **núcleo** | 0 | 0 | IClosable, IStateSerializable |
| `ColorPipetteInteractor` | classe | BaseInteractor | **núcleo** | 8 | 0 | IClosable |
| `CommunityInteractionHelpControl` | classe | Control | **fora de âmbito** | 0 | 0 | IClosable |
| `CommunityPublish` | classe | Control | **fora de âmbito** | 0 | 0 | - |
| `NarratingPublishPanel` | classe | ContentControl | **fora de âmbito** | 0 | 0 | - |
| `CropManipulatorInteractor` | classe | BaseManipulator2dInteractor | **núcleo** | 24 | 0 | IStateSerializable |
| `DebugMenu` | classe | ContentControl | **UI** | 6 | 0 | - |
| `DialGestureController` | classe | ContentControl | **núcleo** | 12 | 0 | IClosable |
| `LightingControl` | classe | Control | **UI** | 2 | 0 | - |
| `MediaElementWithCaptions` | classe | Control | **UI** | 22 | 0 | - |
| `RadialDialControl` | classe | ItemsControl | **núcleo** | 6 | 0 | IClosable |
| `FilterControl` | classe | Control | **UI** | 4 | 0 | - |
| `FreeHandShapeInteractor` | classe | BaseInteractor | **núcleo** | 18 | 0 | IClosable |
| `GestureInteractor` | classe | BaseInteractor | **núcleo** | 16 | 0 | IClosable |
| `HelpOverlay` | classe | Control | **UI** | 16 | 0 | - |
| `ITrackedPointer` | interface | - | **núcleo** | 3 | 0 | - |
| `PointerTrackingState` | enumeração | Enum | **núcleo** | 0 | 0 | - |
| `IconBase` | classe | Control | **UI** | 2 | 0 | - |
| `Manipulator3dInteractor` | classe | BaseManipulatorInteractor | **núcleo** | 86 | 0 | IClosable, IStateSerializable |
| `ScaleChangedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `ScaleStartedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `ScaleFinishedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `Scale3dAnchor` | classe | Control | **núcleo** | 15 | 3 | - |
| `ManipulatorHandleType` | enumeração | Enum | **núcleo** | 0 | 0 | - |
| `MenuControl` | classe | ContentControl | **UI** | 14 | 0 | - |
| `FreeRotationStartedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `FreeRotationChangedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `FreeRotationHandle` | classe | Control | **núcleo** | 0 | 3 | - |
| `AnchorMovedHandler` | delegado | MulticastDelegate | **núcleo** | 0 | 0 | - |
| `LineManipulatorAnchor` | classe | Control | **núcleo** | 4 | 1 | - |
| `LineManipulatorInteractor` | classe | BaseInteractor | **núcleo** | 18 | 0 | IStateSerializable |
| `FreeRotationInteractor` | classe | BaseInteractor | **núcleo** | 12 | 0 | IClosable, IStateSerializable |
| `PublishOverlay` | classe | ContentControl | **fora de âmbito** | 8 | 0 | - |
| `PublishFailureControl` | classe | Control | **fora de âmbito** | 0 | 0 | - |
| `TagDisplayItem` | classe | Object | **UI** | 2 | 0 | IStringable |
| `PublishMetadataControl` | classe | Control | **fora de âmbito** | 16 | 0 | IClosable |
| `PublishCoachTip` | classe | Control | **fora de âmbito** | 0 | 0 | - |
| `PublishSuccessControl` | classe | Control | **fora de âmbito** | 2 | 0 | - |
| `PopupResponsivePanel` | classe | ResponsivePanelBase | **UI** | 24 | 0 | - |
| `PopupResponsivePanelHeaderButton` | classe | ToggleButton | **UI** | 4 | 0 | - |
| `ResponsiveSequenceGrid` | classe | Grid | **UI** | 0 | 0 | - |
| `SelectInteractor` | classe | BaseInteractor | **núcleo** | 30 | 0 | IClosable |
| `SignInControl` | classe | Button | **fora de âmbito** | 6 | 0 | - |
| `SmartSelectInteractor` | classe | BaseInteractor | **núcleo** | 10 | 0 | IClosable |
| `StretchToItemsPresenter` | classe | ContentControl | **UI** | 0 | 0 | - |
| `TitleBarControl` | classe | ContentControl | **UI** | 18 | 0 | - |
| `TrackedPointer` | classe | Object | **núcleo** | 3 | 0 | ITrackedPointer |
| `UIBlockWrapper` | classe | ContentControl | **UI** | 0 | 0 | - |
| `IconRadioButton` | classe | RadioButton | **UI** | 4 | 0 | - |
| `ImageResizeInteractor` | classe | BaseCanvasInteractor | **núcleo** | 0 | 0 | IClosable, IStateSerializable |
| `LegacyBaseSelectInteractor` | classe | BaseInteractor | **núcleo** | 18 | 0 | - |
| `CanvasControl` | classe | Control | **núcleo** | 0 | 0 | - |
| `ColorHueSlider` | classe | Slider | **núcleo** | 4 | 0 | - |
| `HsvColorPicker` | classe | Control | **núcleo** | 36 | 0 | - |
| `PaintDialog` | classe | ContentControl | **UI** | 8 | 0 | IClosable |
| `PointClickInteractor` | classe | BaseInteractor | **núcleo** | 0 | 0 | IClosable |
| `DimensionsChangedHandler` | delegado | MulticastDelegate | **UI** | 0 | 0 | - |
| `RenderTextBox` | classe | RichEditBox | **núcleo** | 36 | 3 | IStateSerializable |
| `ValidatingTextBox` | classe | TextBox | **núcleo** | 14 | 0 | - |
| `StretchFillCanvas` | classe | Canvas | **UI** | 0 | 0 | - |
| `ManipulatorInteractor` | classe | BaseManipulator2dInteractor | **núcleo** | 36 | 0 | IClosable, IStateSerializable |
| `TextInteractor` | classe | BaseManipulatorInteractor | **núcleo** | 68 | 0 | IClosable, IStateSerializable |
| `FrameCameraPanel` | classe | Grid | **núcleo** | 12 | 0 | IClosable |
| `InteractorManager` | classe | Control | **núcleo** | 4 | 0 | - |
| `DropShadowBorder` | classe | ContentControl | **UI** | 10 | 0 | - |
| `DrawToolInteractor` | classe | BaseInteractor | **núcleo** | 4 | 0 | IClosable |
| `BoxSelectInteractor` | classe | LegacyBaseSelectInteractor | **núcleo** | 22 | 0 | IClosable |
| `Toolbox` | classe | GridView | **UI** | 0 | 0 | IClosable |
| `ValueNarratingSlider` | classe | Slider | **fora de âmbito** | 2 | 0 | - |
| `WrapPanel` | classe | Panel | **UI** | 4 | 0 | - |
| `Icon` | classe | IconBase | **UI** | 0 | 0 | - |
| `Sidebar` | classe | ContentControl | **UI** | 10 | 0 | IStateSerializable |
| `IconButton` | classe | Button | **UI** | 16 | 0 | - |
| `ZoomControl` | classe | Control | **núcleo** | 28 | 0 | IStateSerializable |
| `ZoomInteractor` | classe | BaseInteractor | **núcleo** | 40 | 0 | IClosable |
| `HyphenPrependingConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `BoolToNegatedBoolConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `FlowDirectionToAngleConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `IconKeyPrefixConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `LocalisationConverter` | classe | FrameworkElement | **núcleo** | 0 | 0 | IValueConverter |
| `NullToVisibilityConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `PublishCompactIconSelector` | classe | Object | **fora de âmbito** | 5 | 0 | IValueConverter |
| `PublishCompactTooltipSelector` | classe | DependencyObject | **fora de âmbito** | 10 | 0 | IValueConverter |
| `ImageSourceToImageBrushConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `StringConcatConverter` | classe | FrameworkElement | **núcleo** | 4 | 0 | IValueConverter |
| `StringToFloatConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `StringToSliderThumbToolTipConverter` | classe | FrameworkElement | **núcleo** | 2 | 0 | IValueConverter |
| `StringToIntConverter` | classe | Object | **núcleo** | 0 | 0 | IValueConverter |
| `KeyboardHelpers` | classe | Object | **núcleo** | 0 | 0 | - |
| `LayoutLogger` | classe | Object | **núcleo** | 0 | 0 | - |
| `LayoutEvent` | enumeração | Enum | **núcleo** | 0 | 0 | - |
| `OutputCentreViewportTemplateSelector` | classe | DataTemplateSelector | **UI** | 0 | 0 | - |
| `BoolToFocusTrigger` | classe | DependencyObject | **UI** | 1 | 0 | - |
| `StyleBindingHelpers` | classe | Object | **UI** | 2 | 0 | - |
| `DialMenuTemplateSelector` | classe | DataTemplateSelector | **UI** | 0 | 0 | - |
| `FocusOnLoad` | classe | DependencyObject | **UI** | 1 | 0 | - |
| `GenericDataTemplateSelector` | classe | DataTemplateSelector | **UI** | 0 | 0 | - |
| `UIBlockDataTemplateSelector` | classe | DataTemplateSelector | **UI** | 0 | 0 | - |
| `RunStoryboardElement` | classe | FrameworkElement | **UI** | 6 | 0 | - |
| `KeyMappings` | classe | FrameworkElement | **UI** | 4 | 0 | IStateSerializable |
| `TextHelpers` | classe | Object | **UI** | 0 | 0 | - |
| `BooleanStateTrigger` | classe | StateTriggerBase | **UI** | 2 | 0 | - |
| `MultipleConditionStateTrigger` | classe | StateTriggerBase | **UI** | 4 | 0 | - |
| `FocusChangedTrigger` | classe | StateTriggerBase | **UI** | 4 | 0 | - |
| `FocusModeCondition` | enumeração | Enum | **UI** | 0 | 0 | - |
| `ValueChangedTrigger` | classe | StateTriggerBase | **UI** | 6 | 0 | - |
| `ValueChangedCondition` | enumeração | Enum | **UI** | 0 | 0 | - |

## Núcleo: o que a aplicação Linux tem de reproduzir

São 79 tipos. Cada grupo abaixo diz o que se observa, porque fica em núcleo e o que continua desconhecido.

### Entrada de alta frequência

`HighFrequencyInputPanel` é o painel que recebe ponteiro e o converte em gesto. Deriva de `SwapChainPanel` e é o único tipo do assembly com dois limiares de reconhecimento declarados: `DragDurationThresholdMs` e `DragDisplacementThreshold`, ambos em precisão dupla, mais uma propriedade de texto de diagnóstico e uma propriedade de cursor que está fora do sistema de dependência (OBSERVADO, EV-0063). Emite 32 eventos, dos quais 15 levam o prefixo `UiBound` (OBSERVADO, EV-0063). Os três delegados associados, `HighFrequencyPointerEventHandler`, `HighFrequencyGestureEventHandler` e `HighFrequencyGesturingChangedEventHandler`, são a forma exacta com que a aplicação é notificada, e por isso são núcleo (OBSERVADO, EV-0063).

`StowedPointerEvent` guarda um evento de ponteiro com o seu tipo em `StowedPointerEventType` e os seus dados em `PointerEventData`, por meio de um construtor que recebe os dois (OBSERVADO, EV-0063 e EV-0054). A enumeração tem três fases, `PointerDown` com valor 0, `PointerMove` com valor 1 e `PointerRelease` com valor 2 (OBSERVADO, EV-0061). É o registo intermédio entre o evento bruto e o gesto, e a ordem das fases é uma regra que o Linux tem de respeitar.

`AccessibilityCursor` é o modelo de cursor de acessibilidade. Deriva de `Control` e expõe as três bandeiras booleanas `IsPressed`, `IsDragging` e `FocusRequired`. Sobre elas há um punhado de operações de posição: `PointerPositionToCursorPosition` e `CursorPositionToPointerPosition` traduzem entre a coordenada do ponteiro e a do cursor, `MoveCursorToPosition` move para um ponto absoluto, `MoveCursorByDelta` move por deslocamento e `GetCurrentCursorPosition` devolve a posição actual. Recebe ainda entrada por teclado e por foco, com `OnKeyDown`, `OnKeyUp`, `OnGotFocus` e `OnLostFocus` (OBSERVADO, EV-0063). A tradução entre os dois espaços de coordenadas é regra pura, e é o que sustenta o modo de acessibilidade. É núcleo.

`TrackedPointer` e `ITrackedPointer` guardam uma posição de ponteiro, um identificador de quadro e um estado de seguimento; `PointerTrackingState` é a enumeração desse estado e não declara membros neste ficheiro (OBSERVADO, EV-0060). O contrato fica marcado núcleo porque o seguimento de ponteiro é comportamento; os valores do estado são DESCONHECIDO e estão listados nas lacunas.

### Hierarquia de interactors

Vinte e três tipos derivam de `BaseInteractor`, que por sua vez deriva de `ContentControl`. A cadeia tem quatro níveis: `BaseInteractor`, `BaseManipulatorInteractor`, `BaseManipulator2dInteractor`, `BaseCanvasInteractor`, e daí `CanvasResizeInteractor` e `ImageResizeInteractor` (OBSERVADO, EV-0059 e EV-0064). É a mesma cadeia para todo o repertório de ferramentas: recortar, pintar, mover, dimensionar, redimensionar, escrever, rodar, selecionar, medir com a pipeta e apagar à mão livre.

A base declara três propriedades de negócio: `InteractorOn`, que liga e desliga a ferramenta, `SelectedTool`, do tipo `PaintStudio.ViewModel.ITool`, e `ID`, do tipo `PaintStudio.ViewModel.InteractorType` (OBSERVADO, EV-0058). `InteractorManager` é o ponto de encontro: guarda `SelectedInteractorTypes` e `SelectedTool` e decide que interactor está activo (OBSERVADO, EV-0058).

O tipo mais pesado é `Manipulator3dInteractor`, com 86 propriedades e 43 identificadores de propriedade de dependência (OBSERVADO, EV-0058). Nele estão as regras de manipulação em três dimensões: rotações separadas `RollRotation`, `YawRotation` e `PitchRotation`, cada uma com o seu comando; `SuppressSnapping`, que desliga o encaixe; `ScaleCenterLock`, que fixa o centro do escalonamento; `SupportsNonUniformScale`; e quatro matrizes de projecção, `RollPlaneProjectionMatrix`, `YawPlaneProjectionMatrix`, `PitchPlaneProjectionMatrix` e `ProjectionMatrix` (OBSERVADO, EV-0064). O comando `PointTestCommand`, do tipo `PaintStudio.ViewModel.Commands.PointTestCommand`, diz que o interactor faz teste de ponto contra a cena (OBSERVADO, EV-0064). É o tipo que descreve a interacção 3D do Paint 3D e a versão Linux tem de ter equivalente.

`BaseManipulatorInteractor` acrescenta a área de manipulação como rectângulo, com largura, altura, origem e preenchimento, mais os limites mínimos de área (OBSERVADO, EV-0064). `BaseManipulator2dInteractor` acrescenta as componentes de rotação em X, Y e Z, o desvio de Z, o ângulo em graus e a indicação de que a ferramenta suporta rotação (OBSERVADO, EV-0064). `BaseCanvasInteractor` acrescenta a seleção de tela, a escala de zoom e as quatro margens de sugestão, superior, inferior, esquerda e direita (OBSERVADO, EV-0064). Esta pilha de três classes é núcleo porque define a geometria de trabalho com que o utilizador manipula o modelo.

`LineManipulatorInteractor` é o caso mais claro de regra de negócio no nome e no tipo: declara `LockTo45Degrees` como `bool`, mais `HorizontalFlipped` e `VerticalFlipped` para inverter o sentido do traço (OBSERVADO, EV-0064). O encaixe em passos de 45 graus é comportamento, não apresentação.

`SmartSelectInteractor` e `BoxSelectInteractor` ficam em núcleo por partilharem o mesmo contrato de estado com o resto da família e por implementarem `IStateSerializable` (OBSERVADO, EV-0059). `PathEditorInteractor` e a sua pega `PathPointAnchor`, com doze propriedades, entram em núcleo porque a edição de trajectórias depende do mesmo modelo de área e de âncora (OBSERVADO, EV-0064 e EV-0058). A enumeração `ManipulatorHandleType` nomeia os quatro modos de pega em três dimensões, `Yaw`, `Pitch`, `Roll` e `Depth`, mais `None` (OBSERVADO, EV-0061); é núcleo porque é o vocabulário com que a manipulação 3D se descreve a si própria.

### Pegas de manipulação

`ManipulatorRotationHandle` é a pega de rotação do anel de 3D. Declara 28 propriedades e cinco eventos, entre os quais `RotationStarted`, `RotationChanged` e `RotationFinished`, mais um par de eventos para mostrar e esconder a interface de ajuda à manipulação (OBSERVADO, EV-0065). A política de incrementos de teclado está declarada em três propriedades separadas: `KeyboardIncrementDegrees`, `ShiftKeyboardIncrementDegrees` e `FastKeyboardIncrementDegrees`, todas em precisão simples (OBSERVADO, EV-0065). `ShouldResetRotationOnComplete` indica se a pega volta à posição neutra no fim do gesto (OBSERVADO, EV-0058). A combinação de incremento base, incremento com a tecla de Shift premida e incremento rápido é uma regra que se decide no código e que se testa no port.

`ManipulatorAnchor` é a pega de canto e de bordo, com 37 propriedades: traduções X e Y, incremento de teclado, deslocamento da pega, inversão horizontal e vertical, flags de manter a proporção, inversão da âncora ao centro, cursor de passagem e o rectângulo de área de manipulação (OBSERVADO, EV-0065). Emite `ScaleStarted` e `ScaleFinished` (OBSERVADO, EV-0065). `Scale3dAnchor` é a variante em três dimensões e emite os três eventos `ScaleStarted`, `ScaleChanged` e `ScaleFinished`, cada um com o seu próprio delegado (OBSERVADO, EV-0065). `FreeRotationHandle` não declara propriedades e emite `FreeRotationStarted`, `FreeRotationChanged` e `FreeRotationFinished` (OBSERVADO, EV-0065). `LineManipulatorAnchor` tem incremento de teclado e o evento `AnchorMoved` (OBSERVADO, EV-0065). Todas ficam em núcleo: são as superfícies com que o utilizador agarra, move e roda o modelo, e todas têm política de incremento e de limites.

`OrientedDragHandle` implementa o contrato `IManipulationHelperUITransitionSignaller`, o mesmo que `ManipulatorRotationHandle`, e emite os mesmos eventos de transição da interface de ajuda mais três de arrasto incremental, arrasto acumulado e arrasto terminado (OBSERVADO, EV-0059 e EV-0065). O contrato da raiz, `IManipulationHelperUITransitionSignaller`, tem os dois eventos `ShowManipulationHelperUI` e `HideManipulationHelperUI` e está em núcleo porque define quando a interface de ajuda à manipulação entra e sai.

### O dial radial

`RadialDialControl` deriva de `ItemsControl` e implementa `IClosable` (OBSERVADO, EV-0066). Expõe três propriedades: `Bounds` em rectângulo, `DialRotation` em precisão simples e `CurrentContext` do tipo `PaintStudio.ViewModel.DialMenuContextData` (OBSERVADO, EV-0066). Anuncia `OnApplyTemplate`, `OnItemsChanged` e `Close`, tem oito implementações explícitas de interface e nenhum evento (OBSERVADO, EV-0066). É o mostrador circular que o Paint 3D usa para as operações contextuais de 3D.

`DialGestureController` é quem o alimenta. Expõe `RotationResolution` em precisão dupla, que é o número de passos por volta completa, os comandos `DialClicked` e `RotationDelta`, `Bounds`, e `ActiveItems` como vetor observável de contextos, mais `SelectedMenuItem` (OBSERVADO, EV-0066). `RotationResolution` é uma regra de comportamento observável: é o que converte um ângulo num valor de passo. O par `RadialDialControl` e `DialGestureController` é núcleo.

### Conversores

O namespace tem treze conversores. Sete declaram `Convert` e `ConvertBack` com a assinatura `(object, TypeName, object, string)` e treze implementam `IValueConverter` (OBSERVADO, EV-0067). Onze ficam em núcleo, dois ficam fora de âmbito por serem de publicação.

`StringConcatConverter` é o único com parâmetros de entrada visíveis: junta duas metades de texto com um separador configurável e tem uma chave `Flipped` que inverte a ordem (OBSERVADO, EV-0067 e EV-0058). Essa chave é uma regra, não estilo. `StringToSliderThumbToolTipConverter` também tem propriedades. `HyphenPrependingConverter`, `NullToVisibilityConverter`, `LocalisationConverter`, `StringToFloatConverter`, `StringToIntConverter`, `BoolToNegatedBoolConverter`, `FlowDirectionToAngleConverter`, `ImageSourceToImageBrushConverter` e `IconKeyPrefixConverter` são núcleo porque cada um decide como um valor se transforma noutro, e essa decisão aparece no ecrã e no ficheiro exportado. Seis deles não declaram membro nenhum neste ficheiro (OBSERVADO, EV-0067), pelo que a regra concreta é DESCONHECIDO e está nas lacunas.

### Cor

`HsvColorPicker` é o selector de cor. Expõe os quatro canais em inteiro, `Hue`, `Saturation`, `Red`, `Green` e `Blue`, mais `Value`, uma `Hex` textual, o estado actual e seleccionado, e sete comandos de confirmação, rejeição, gravação e cancelamento (OBSERVADO, EV-0058). A conversão de matiz, saturação e valor para vermelho, verde e azul e para texto hexadecimal é regra de negócio e por isso é núcleo; o algoritmo exato não se lê neste ficheiro.

`ColorHueSlider` é o cursor de matiz, `ColorPaletteControl` é a paleta com a opção de adicionar cor personalizada, e `ColorPipetteInteractor` é a ferramenta que recolhe a cor do ponto da tela. Os três têm dependência directa da mesma conversão e ficam em núcleo (OBSERVADO, EV-0058 e EV-0064).

### Texto

`ValidatingTextBox` expõe `ValidationRegex` como texto, `CompleteOnLostFocus` como `bool`, `AppendText` para acrescentar ao conteúdo existente e um diálogo de validação (OBSERVADO, EV-0058). A validação por expressão regular com fecho opcional ao perder o foco é comportamento, e o Linux precisa de a ter.

`TextInteractor` é o editor de texto no modelo 3D, com 68 propriedades. Entre elas estão o formato de texto seleccionado, a colagem com dados de texto enriquecido, a escolha da escala nativa, o redimensionamento automático da área de texto, a fonte por omissão e a marca de fonte não suportada, e a coleção de estados de glifos de texto tridimensional (OBSERVADO, EV-0058). `RenderTextBox` é a caixa de texto enriquecido que serve de superfície ao interactor e implementa o contrato de estado (OBSERVADO, EV-0059).

### Enquadramento e zoom

`FrameCameraPanel` expõe o rectângulo de enquadramento, o rectângulo da tela, a largura e a altura do enquadramento e a proporção alvo como dois inteiros, `AspectRatioWidth` e `AspectRatioHeight` (OBSERVADO, EV-0058). Deriva de `Grid` e implementa `IClosable` (OBSERVADO, EV-0059). Calcular o enquadramento que respeita a proporção alvo dentro de uma tela é regra de layout com efeito visível, portanto é núcleo, ainda que implementada em grelha.

`ZoomControl` declara 28 propriedades com o mínimo e o máximo de zoom, o foco do zoom como ponto, a vista seleccionada e as vistas seleccionáveis como vetor de texto, mais os comandos de repor, passo a passo, vista, captura e reposição da cena (OBSERVADO, EV-0058). `ZoomInteractor` tem 40 propriedades. Os dois ficam em núcleo porque o limite de zoom é regra.

### Superfície de desenho

`CanvasControl` deriva de `Control` e não declara nenhuma propriedade, nenhum evento e nenhum método, para além do construtor (OBSERVADO, EV-0052 e EV-0059). É o invólucro público da superfície de desenho sobre a qual trabalham `BaseCanvasInteractor` e os seus dois derivados. Fica em núcleo por posição, não por superfície observada: é o único tipo do assembly que representa a tela, e `InteractorManager` e a família de interactors dependem dela. O que faz a tela, com que resolução, com que cadeia de troca e com que escala é DESCONHECIDO a partir deste ficheiro.

### Instrumentação e teclas

`LayoutLogger` é um singleton com `GetInstance` e `LogEvent` (OBSERVADO, EV-0069). `LayoutEvent` tem 58 literais, quase todos pares de início e fim para a medição e a arrumação de cada elemento de interface, e um literal isolado `ResponsiveSequenceGrid_LayoutLoopDetected` com o valor 32 (OBSERVADO, EV-0061). A deteção de laço de layout é uma regra real: existe um guarda expressamente para ela. O par é núcleo, a instrumentação em si é de diagnóstico.

`KeyboardHelpers` expõe quatro consultas sobre `CoreWindow`: se a tecla de controlo, de Shift ou de Alt está premida, e se se está a deslocar em panorâmica ou a orbitar (OBSERVADO, EV-0069). A quarta consulta é a que interessa, porque decide se um gesto conta como deslocamento de câmara. É núcleo. `KeyMappings`, pelo contrário, é uma tabela de amarração de teclas em marcação e é UI.

### Contrato de estado

`IStateSerializable` tem um único método, `GetStateString`, que devolve texto (OBSERVADO, EV-0052 e EV-0054). Treze tipos o implementam: os quatro interactors de manipulação, o de texto, o de linha, o de rotação livre, o de recorte, o de seleção inteligente, o de redimensionamento, a caixa de texto de desenho, o painel lateral, a tabela de teclas, a tabela de cores e o controlo de telemetria de teste (OBSERVADO, EV-0059). Todos precisam de guardar o estado em ambas as direcções para desfazer. O formato da cadeia é DESCONHECIDO a partir deste ficheiro; a existência do contrato é que importa, e por isso é núcleo.

## UI: o que vira QML ou controlador

São 90 tipos declarados. Não se reimplementam; reescrevem-se.

Os controlos de apresentação são `AppShadeControl`, `AlignedEllipse`, `AnimationControl`, `AutomationOnlyControl`, `CameraInteractionHelpControl`, `ControlFocusWrapper`, `CreationClock`, `DataDrivenMenuFlyout`, `DebugMenu`, `FilterControl`, `FocusableVisual`, `HelpOverlay`, `InspectableMultiLineTextBlock`, `LightingControl`, `LoadingOverlay`, `MenuControl`, `PaintDialog`, `PaintFocusManager`, `PopupResponsivePanel`, `PositioningPanel`, `ProgressRing`, `ResponsivePanelBase`, `ResponsiveSequenceGrid`, `StretchFillCanvas`, `StretchToItemsPresenter`, `TemplateResponsivePanel`, `TileControl`, `TitleBarControl`, `Toolbox`, `UIBlockWrapper`, `WrapPanel` e os botões `ActionableCheckBox`, `ActionableToggleButton`, `ExpandingButton`, `IconButton`, `IconRadioButton` e `PopupResponsivePanelHeaderButton` (OBSERVADO, EV-0052 e EV-0058). Vários são contentores sem propriedades próprias, o que confirma o papel de estrutura.

A navegação e a barra lateral ficam em UI: `Sidebar` com o seu bloco de cores, título e modo compacto, e `Icon` a `IconBase` com chave de ícone (OBSERVADO, EV-0058).

Nenhum interactor fica em UI. Os vinte e três, incluindo `RightClickMenuInteractor`, `DrawToolInteractor`, `PointClickInteractor`, `FreeHandShapeInteractor`, `GestureInteractor`, `SelectInteractor`, `LegacyBaseSelectInteractor`, `PathEditorInteractor` e `ColorPipetteInteractor`, são núcleo, porque pertencem à mesma família e dependem das mesmas invariantes de área de manipulação, rotação e escala (OBSERVADO, EV-0064).

Os comportamentos de XAML são UI na totalidade: as 21 classes que implementam `IBehavior`, das quais três são de telemetria e ficam fora de âmbito. Entre as de UI contam-se `OcclusionBehaviour` com quinze propriedades, `PopupPositioner`, `DragAndDropBehavior`, `ToolTipBehaviour` com onze propriedades, `ScreenAnnouncementBehavior` e `MediaElementEventsBehaviour` (OBSERVADO, EV-0052 e EV-0059). Os seis gatilhos e condições do namespace `Triggers` são UI (OBSERVADO, EV-0052). Os quatro seletores de modelo e os auxiliares de foco são UI (OBSERVADO, EV-0052).

Os pares de acessibilidade são UI: `AccessibilityCursorAutomationPeer` que implementa `ITransformProvider`, `ButtonExpandAutomationPeer`, `OrientedDragHandleAutomationPeer` e `ManipulatorRotationHandleAutomationPeer` que implementam `IRangeValueProvider`, `PanelAutomationPeer`, `LoadingOverlayAutomationPeer` que implementa `IWindowProvider` e `AnchorPointAutomationPeer` que implementa `ISelectionItemProvider` (OBSERVADO, EV-0059). Numa aplicação Linux o papel acessível escreve-se em AT-SPI, não se porta o par WinRT.

`MediaElementWithCaptions` é UI. Tem 22 propriedades para a fonte das legendas, os comandos de reprodução e o estado de janela inteira, mas é reprodução de vídeo com legendas e reescreve-se com o que a plataforma oferecer (OBSERVADO, EV-0058). `TagDisplayItem` e `RunStoryboardElement` também são UI.

Quatro das cinco enumerações sem membros neste ficheiro, `PopupHorizontalPosition`, `PopupVerticalPosition`, `TranslationLock` e `ValueChangedCondition`, ficam em UI porque não têm valor observável nem comportamento associado (OBSERVADO, EV-0060). A quinta, `PointerTrackingState`, fica em núcleo porque pertence ao modelo de seguimento de ponteiro. `FocusModeCondition` com os literais `GotFocus` e `LostFocus` é UI (OBSERVADO, EV-0061).

## Fora de âmbito

Dezasseis tipos ficam fora de âmbito, mais os seus tipos gerados (OBSERVADO, EV-0068). São `CommunityPublish`, `CommunityInteractionHelpControl`, `PublishOverlay`, `PublishSuccessControl`, `PublishFailureControl`, `PublishMetadataControl`, `PublishCoachTip`, `NarratingPublishPanel`, `SignInControl`, `ValueNarratingSlider`, `AutomatedTestTelemetryControl`, `RadioButtonTelemetryBehaviour`, `TelemetryInputTypeBehaviour`, `ToggleButtonTelemetryBehaviour`, `PublishCompactIconSelector` e `PublishCompactTooltipSelector`.

O assembly referencia os assemblies de telemetria e de comunidade e o contrato da loja do Windows (OBSERVADO, EV-0055 e EV-0068). Nada disto se porta: o código novo não fala com serviços da Microsoft, não envia telemetria e não publica.

## Métodos assíncronos

Existem exactamente dois métodos assíncronos em todo o assembly, ambos em `HighFrequencyInputPanel` (OBSERVADO, EV-0062).

`EnableInput` devolve `Windows.Foundation.IAsyncAction`, ou seja, promete apenas que terminou, sem devolver valor. `TryDisableInputAsync` devolve `Windows.Foundation.IAsyncOperation` de booleano, ou seja, promete um resultado e não uma excepção. Nenhum outro método devolve ou recebe um tipo assíncrono (OBSERVADO, EV-0062).

O contrato observável é estreito: activar a entrada é assíncrono sem resultado, e desactivar a entrada é assíncrono com resultado booleano, o nome sugere que pode falhar sem excepção. A razão pela qual activar e desactivar precisam de ser assíncronos não se lê neste ficheiro; é plausível que involve troca da superfície de captura, mas isso é DESCONHECIDO e não se afirma aqui.

Quem chama e quando, é DESCONHECIDO. A superfície é assíncrona e isso é o que o Linux tem de respeitar na assinatura pública.

## Eventos

O assembly tem 119 linhas de evento em 24 tipos (OBSERVADO, EV-0051 e EV-0057). A semântica é simples e é a única coisa que se pode afirmar sobre eles: cada evento tem umadder e um removedor, e o par pertence ao tipo que o declara (OBSERVADO, EV-0057, INFERIDO para a atribuição ao declarante, que é a regra de projecção WinRT).

Os eventos agrupam-se assim.

`HighFrequencyInputPanel` tem 32. Quinze levam o prefixo `UiBound`, que indica a variante que o tema pode substituir, e dezassete não. A diferença entre os dois conjuntos é de superfície, não de comportamento observável neste ficheiro (OBSERVADO, EV-0063).

`ManipulatorRotationHandle` tem cinco, `RotationStarted`, `RotationChanged`, `RotationFinished`, `ShowManipulationHelperUI` e `HideManipulationHelperUI` (OBSERVADO, EV-0065). `ManipulatorAnchor` tem dois, `ScaleStarted` e `ScaleFinished`; `Scale3dAnchor` tem três, `ScaleStarted`, `ScaleChanged` e `ScaleFinished`; `FreeRotationHandle` tem três, `FreeRotationStarted`, `FreeRotationChanged` e `FreeRotationFinished`; `LineManipulatorAnchor` tem um, `AnchorMoved` (OBSERVADO, EV-0065). `LoadingOverlay` tem um, `OverlayOpenChanged`; `ExpandingButton` tem dois, `Collapsed` e `Expanded`; `ResponsivePanelBase` tem um, `DimensionsChanged`; `ToolTipData` tem um, `PropertyChanged` (OBSERVADO, EV-0057 e EV-0058).

Quem dispara cada evento, é DESCONHECIDO. Não há corpos neste ficheiro para dizer se o gesto de arrastar dispara o evento ou se quem o faz é o controlador. Para a especificação dos testes, o que é sólido é a existência do par, o nome do evento e o tipo do delegado, e nada mais.

## Regras de negócio observáveis

Estas são as regras que a assinatura declara e que o Linux tem de reproduzir. Nenhuma delas tem o algoritmo; todas têm o contrato.

O reconhecimento de arrasto em `HighFrequencyInputPanel` tem dois limiares independentes, um de duração em milissegundos e um de deslocamento, ambos em precisão dupla, e distingue a fase de arrasto iniciada das restantes (OBSERVADO, EV-0063).

O dial radial converte um ângulo num passo com uma resolução declarada em precisão dupla, e distingue o clique da rotação por dois comandos separados (OBSERVADO, EV-0066).

A pega de rotação aplica um incremento por passo de teclado e tem incrementos distintos para o passo normal, para a tecla de Shift premida e para o passo rápido, além de poder repor a rotação no fim do gesto (OBSERVADO, EV-0065 e EV-0058).

O interactor de linha pode encaixar em passos de 45 graus e pode inverter o sentido do traço em cada eixo (OBSERVADO, EV-0064).

O interactor 3D separa a rotação em três eixos, cada um com comando próprio, tem interruptor para desligar o encaixe, interruptor para fixar o centro do escalonamento, interruptor para permitir escala não uniforme e uma matriz de projecção por eixo mais a matriz geral (OBSERVADO, EV-0064).

A caixa de texto com validação aceita uma expressão regular, decide se completa ao perder o foco e admite acrescentar texto ao já existente (OBSERVADO, EV-0058).

O selector de cor expõe matiz, saturação e valor em inteiro, os três canais de cor em inteiro e uma representação hexadecimal, e tem comandos separados para aceitar, cancelar, guardar e rejeitar cor personalizada (OBSERVADO, EV-0058).

O enquadramento de câmara declara largura, altura e proporção alvo e o rectângulo da tela onde se aplica (OBSERVADO, EV-0058).

O painel de zoom declara mínimo, máximo e escala, e distingue a vista seleccionada das vistas seleccionáveis (OBSERVADO, EV-0058).

O registo de fase de ponteiro tem três valores ordenados, pressionar, mover e largar (OBSERVADO, EV-0061).

## Lacunas

O que segue ficou por saber e o que se tentou.

As regras de execução de todos os tipos estão por saber, porque o ficheiro não tem corpos de método. Tentou-se a leitura com o provider estático e com a leitura directa das tabelas, e ambas confirmam RVA zero nos 4820 métodos e heap de literais vazia (OBSERVADO, EV-0056). Falta abrir o `PaintStudio.ViewElements.dll`.

O algoritmo de conversão de cor de `HsvColorPicker` está por saber, apesar de o contrato estar exposto (EV-0058). O que se sabe é o contrato; o que falta é o arredondamento, o espaço de cor e o tratamento de alfa.

A regra concreta dos seis conversores que não declaram membros está por saber. Os tipos `BoolToNegatedBoolConverter`, `FlowDirectionToAngleConverter`, `IconKeyPrefixConverter`, `ImageSourceToImageBrushConverter`, `StringToSliderThumbToolTipConverter` e `StringToIntConverter` aparecem sem `Convert` nem com outro membro (OBSERVADO, EV-0067). A ausência é real porque as tabelas de método foram lidas por completo.

Os valores das cinco enumerações sem membros estão por saber: `PopupHorizontalPosition`, `PopupVerticalPosition`, `TranslationLock`, `PointerTrackingState` e `ValueChangedCondition` (OBSERVADO, EV-0060). O que se tentou foi contar campos, propriedades, eventos e métodos das cinco.

O formato da cadeia de `IStateSerializable` está por saber. Observa-se que existem treze implementações e um método `GetStateString` que devolve texto (EV-0059). Falta ver o que lá vai dentro.

Quem dispara cada evento está por saber. Observa-se o par de acessores e o tipo do delegado, e nada mais (EV-0057).

Os valores por omissão das propriedades de dependência estão por saber. As 2528 propriedades são identificadas mas não têm valor guardado no ficheiro; os valores vivem nas definições de propriedade da implementação.

Se os 33 tipos que implementam `IClosable` libertam recursos de GPU, de temporizadores ou de subscrições é DESCONHECIDO a partir da assinatura. Implementam o contrato; o que fazem ao fechar está no DLL de implementação.

## Critérios de aceitação

São testáveis a partir da superfície descrita, sem depender do código original.

1. A especificação da aplicação Linux declara, para cada um dos 79 tipos marcados `núcleo`, um equivalente em código próprio, e para cada um dos 90 marcados `UI` ou uma componente QML, um controlador ou uma nota de não portar. A lista de 185 tipos declarados e as contagens por namespace servem de lista de verificação.

2. Nenhum tipo marcado `fora de âmbito` aparece no código, nos testes, na folha de estilo nem na configuração. Os dezasseis nomes da secção anterior são a lista de verificação.

3. A superfície assíncrona reproduz os dois contratos observados: activação da entrada sem valor de retorno, desactivação da entrada com resultado booleano e sem excepção em caso de falha. Um teste verifica que a desactivação resolve para `false` sem lançar quando a entrada já estava desligada. O valor por omissão é escolha da implementação e fica registado no código.

4. A área de manipulação expõe largura, altura, origem e preenchimento, e recusa dimensões abaixo dos mínimos declarados. Um teste verifica que pedir uma área menor que o mínimo é ignorado e mantém o valor anterior.

5. O reconhecimento de arrasto tem dois limiares independentes e uma fase de arrasto iniciada separada das restantes. Um teste percorre quatro casos: só tempo acima do limiar sem deslocamento, só deslocamento acima do limiar sem tempo, os dois acima, e os dois abaixo. Só o terceiro produz arrasto iniciado.

6. A pega de rotação aplica três incrementos distintos de teclado e repõe a rotação no fim do gesto quando assim está configurado. Um teste verifica que um passo com a tecla de Shift aplica o incremento rápido e não o normal, e que depois de um gesto completo a rotação volta a zero na configuração de reposição.

7. O interactor de linha encaixa em passos de 45 graus quando a opção está ligada e não encaixa quando está desligada. Um teste verifica um ângulo de 40 graus, que dá 45 com a opção ligada e 40 sem ela.

8. O interactor 3D mantém rotação separada em três eixos e matriz de projecção por eixo. Um teste verifica que rodar no eixo de inclinação não altera os valores dos outros dois eixos.

9. O selector de cor converte matiz, saturação e valor para os três canais e para hexadecimal, e a ida e volta entre as duas representações não perde informação além da tolerância declarada. Um teste fixa a tolerância num valor único e documentado.

10. A caixa de texto com validação rejeita texto que não casa com a expressão regular, aceita texto que casa, e completa ao perder o foco apenas quando a opção está ligada. Três testes, um por comportamento.

11. O dial radial converte ângulo em passo com a resolução declarada e distingue clique de rotação. Um teste percorre a volta completa e confirma que o número de passos é igual à resolução em ambas as direcções.

12. O painel de zoom recusa valores fora do mínimo e do máximo declarados. Um teste confirma que o valor apresentado nunca sai do intervalo.

13. O enquadramento de câmara respeita a proporção alvo dentro do rectângulo da tela. Um teste com uma tela mais larga do que a proporção mostra a barra lateral; com a tela mais estreita, a barra superior.

14. O registo de fase de ponteiro só avança de pressionar para mover e de mover para largar. Um teste tenta reintroduzir `PointerDown` depois de `PointerRelease` e confirma que a sequência é rejeitada.

15. O novo código não abre ligações de rede para serviços da Microsoft, não escreve chaves de telemetria e não referencia os assemblies de comunidade ou de telemetria. Uma verificação automática sobre as dependências declaradas falha se alguma aparecer.

16. As regras de comportamento acima estão documentadas em prosa, com entradas e saídas e casos limite, e nenhuma contém pseudocódigo nem nomes gerados por ferramenta de análise.