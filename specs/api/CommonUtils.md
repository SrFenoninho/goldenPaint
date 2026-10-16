# Especificação da superfície de API de CommonUtils.winmd

Fase 1, leitura da interface pública dos utilitários. Esta spec diz o que o ficheiro oferece ao motor e aos formatos, o que é apresentação, e o que fica de fora do projeto. Todas as afirmações apontam para uma entrada de `analysis/ledger-paintstudio.md` e estão marcadas `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`. As assinaturas completas, com atributos, tokens e valores de enumeração, estão em `analysis/api/CommonUtils.md`, que é dado bruto.

## Objectivo e âmbito

`CommonUtils.winmd` tem 38 400 bytes, 99 tipos, 400 métodos, 149 campos, 107 propriedades e um evento. A leitura de metadados é completa e sem problemas, e nenhum binário foi executado (EV-0080).

É o `.winmd` de `Utils.CX.dll`. Não referencia `CoreEngine`, `FreshPaint.Model.CX` nem `PaintStudio.ViewModel`, e depende apenas de três assemblies de plataforma e da biblioteca base (EV-0081). `OBSERVADO`. Daí se conclui que é uma camada de utilitários independente, que tanto a vista como o motor podem usar. `INFERIDO`, a partir de EV-0081.

A estrutura é repetitiva. Cada tipo com interface vem acompanhado de um ou dois contratos internos, um de instância e outro de membros estáticos quando os há, e da classe que os implementa. As interfaces internas repetem, por ordem inversa em alguns casos, as assinaturas da classe (EV-0083, EV-0084, EV-0085, EV-0086, EV-0087, EV-0088). `OBSERVADO`. São o contrato WinRT que a classe satisfaz; do ponto de vista do domínio, a classe é o tipo e as interfaces são a forma pública. `INFERIDO`.

## Como ler as marcas

- `núcleo`: serve o motor tridimensional, a entrada que o alimenta ou os formatos de ficheiro. A porta Linux precisa de uma coisa equivalente ou, nos casos de fachada, precisa de saber que pode substituí-la.
- `UI`: serve a camada de apresentação.
- `fora de âmbito`: é telemetria, modo de demonstração ou função de publicação, que `AGENTS.md` põe fora do projeto.

## Mapa completo de tipos e marcas

| Tipo | Marca | Motivo | Evidência |
| --- | --- | --- | --- |
| `ClipboardHelper` | `núcleo` | leitura da área de transferência, entra nos formatos | EV-0087 |
| `ApplicationSettingsContainer` | `núcleo` | definições persistentes de que o motor precisa | EV-0087 |
| `Crypto` | `núcleo` | soma de verificação de ficheiros | EV-0087 |
| `InUseFilesList`, `InUseFile` | `núcleo` | controlo de ficheiros abertos | EV-0087 |
| `Material`, `MaterialHelpers` | `núcleo` | material e cor do objeto tridimensional | EV-0085 |
| `PointerData`, `PointerEventData`, `PointerDeviceInfo` | `núcleo` | dados de ponteiro que alimentam a cena | EV-0083 |
| `PointerEventType`, `PointerButtonType`, `PointerTypeHelper`, `PointerButtonTypeConverter` | `núcleo` | classificação do tipo de ponteiro e de botão | EV-0083, EV-0082 |
| `ManipulationEventData` | `núcleo` | deslocação e rotação da cena | EV-0084 |
| `GestureEventData` | `núcleo` | escala, deslocamento e número de contactos | EV-0084 |
| `MarqueeSelectionEventData` | `núcleo` | retângulo de seleção | EV-0084 |
| `PointSelectionEventData` | `núcleo` | ponto selecionado | EV-0084 |
| `Text3dGlyphStateCX`, `Text3dGlyphRunCX`, `Text3dGlyphStateCollectionCX`, `Text3dGlyphEdgeTypeCX` | `núcleo` | descrição do texto tridimensional | EV-0086, EV-0082 |
| `RandomAccessSubStream` | `núcleo` | fluxo de leitura e escrita para os formatos | EV-0088 |
| `TileHelper` | `núcleo` | miniaturas que a aplicação guarda | EV-0088 |
| `SimpleEventHandler`, `SimpleEventHandlerBool` | `núcleo` | delegates simples de notificação | EV-0089 |
| `Util` | `núcleo` | utilitários mistos, alguns de interface | EV-0088 |
| `SelectionCapability`, `ObjectType`, `FlipType`, `FlipAxis`, `SmartSelectState`, `SelectionTool`, `SelectionType`, `OpenTriggerType`, `SaveTriggerType`, `ColorChangeTrigger`, `InputType` | `núcleo` | vocabulário de domínio | EV-0082 |
| `StringFormatHelpers` | `UI` | formatação de tamanhos e datas para a interface | EV-0088 |
| `AnchorType`, `CommandTriggerType`, `StartScreenChangeVisibilityReason`, `StartScreenVideoPlayReason`, `StartScreenVideoStopReason` | `UI` | posição de controlos e motivos de ecrã inicial | EV-0082 |
| `IDialogHelper` | `UI` | diálogos | EV-0089 |
| `DeviceLostHelperCX` | `UI` | perda de dispositivo gráfico | EV-0089 |
| `ILocalisationManager`, `ManagerFactory`, `LocalisationMode`, `StringsUpdatedHandler` | `UI` | localização | EV-0089, EV-0082 |
| `TelemetryLoggingHelpers` | `fora de âmbito` | telemetria | EV-0089 |
| `DemoModeHelper` | `fora de âmbito` | modo de demonstração | EV-0089 |
| `<Module>` e as 44 interfaces internas `__I…` | ver tabela abaixo | contratos gerados, sem decisão de desenho | EV-0081, EV-0083 a EV-0089 |

### Contratos gerados pelo compilador

O módulo tem 44 interfaces internas com nome da forma `__I` seguido da classe e de `PublicNonVirtuals`, `ProtectedVirtuals`, `Statics` ou `Factory`. `OBSERVADO`. Todas são internas, seladas e sem base. Não contêm decisão de desenho: repetem, por ordem de declaração quase sempre igual à da classe, os membros que a classe expõe. A marca de cada uma é a marca da classe a que pertence. `INFERIDO`, a partir de EV-0081, EV-0083, EV-0084, EV-0085, EV-0086, EV-0087, EV-0088 e EV-0089.

Duas interfaces são públicas e estão marcadas com o mesmo critério: `IApplicationSettingsContainer` pertence ao contentor de definições e é `núcleo` (EV-0087); `ITileHelper` pertence ao mosaico e é `núcleo` (EV-0088). `ILocalisationManager` e `IDialogHelper` são públicas mas são de interface (EV-0089).

| Contrato gerado | Membros | Marca | Classe a que pertence |
| --- | --- | --- | --- |
| `__IApplicationSettingsContainerPublicNonVirtuals` | 12 | `núcleo` | ApplicationSettingsContainer |
| `__IApplicationSettingsContainerStatics` | 1 | `núcleo` | ApplicationSettingsContainer (contrato de estáticos ou de fábrica) |
| `__IClipboardHelperPublicNonVirtuals` | 0 | `núcleo` | ClipboardHelper |
| `__IClipboardHelperStatics` | 1 | `núcleo` | ClipboardHelper (contrato de estáticos ou de fábrica) |
| `__ICryptoPublicNonVirtuals` | 0 | `núcleo` | Crypto |
| `__ICryptoStatics` | 2 | `núcleo` | Crypto (contrato de estáticos ou de fábrica) |
| `__IDemoModeHelperPublicNonVirtuals` | 0 | `fora de âmbito` | DemoModeHelper |
| `__IDemoModeHelperStatics` | 1 | `fora de âmbito` | DemoModeHelper (contrato de estáticos ou de fábrica) |
| `__IDeviceLostHelperCXPublicNonVirtuals` | 0 | `UI` | DeviceLostHelperCX |
| `__IDeviceLostHelperCXStatics` | 3 | `UI` | DeviceLostHelperCX (contrato de estáticos ou de fábrica) |
| `__IGestureEventDataPublicNonVirtuals` | 10 | `núcleo` | GestureEventData |
| `__IGestureEventDataFactory` | 2 | `núcleo` | GestureEventData (contrato de estáticos ou de fábrica) |
| `__IInUseFilePublicNonVirtuals` | 3 | `núcleo` | InUseFile |
| `__IInUseFilesListPublicNonVirtuals` | 1 | `núcleo` | InUseFilesList |
| `__IInUseFilesListStatics` | 1 | `núcleo` | InUseFilesList (contrato de estáticos ou de fábrica) |
| `__IManagerFactoryPublicNonVirtuals` | 0 | `UI` | ManagerFactory |
| `__IManagerFactoryStatics` | 1 | `UI` | ManagerFactory (contrato de estáticos ou de fábrica) |
| `__IManipulationEventDataPublicNonVirtuals` | 3 | `núcleo` | ManipulationEventData |
| `__IManipulationEventDataFactory` | 2 | `núcleo` | ManipulationEventData (contrato de estáticos ou de fábrica) |
| `__IMarqueeSelectionEventDataPublicNonVirtuals` | 1 | `núcleo` | MarqueeSelectionEventData |
| `__IMarqueeSelectionEventDataFactory` | 1 | `núcleo` | MarqueeSelectionEventData (contrato de estáticos ou de fábrica) |
| `__IMaterialHelpersPublicNonVirtuals` | 0 | `núcleo` | MaterialHelpers |
| `__IMaterialHelpersStatics` | 4 | `núcleo` | MaterialHelpers (contrato de estáticos ou de fábrica) |
| `__IPointerButtonTypeConverterPublicNonVirtuals` | 0 | `núcleo` | PointerButtonTypeConverter |
| `__IPointerButtonTypeConverterStatics` | 1 | `núcleo` | PointerButtonTypeConverter (contrato de estáticos ou de fábrica) |
| `__IPointerDataPublicNonVirtuals` | 22 | `núcleo` | PointerData |
| `__IPointerDataFactory` | 1 | `núcleo` | PointerData (contrato de estáticos ou de fábrica) |
| `__IPointerEventDataPublicNonVirtuals` | 29 | `núcleo` | PointerEventData |
| `__IPointerEventDataFactory` | 2 | `núcleo` | PointerEventData (contrato de estáticos ou de fábrica) |
| `__IPointerTypeHelperPublicNonVirtuals` | 0 | `núcleo` | PointerTypeHelper |
| `__IPointerTypeHelperStatics` | 2 | `núcleo` | PointerTypeHelper (contrato de estáticos ou de fábrica) |
| `__IUtilPublicNonVirtuals` | 0 | `núcleo` | Util |
| `__IUtilStatics` | 15 | `núcleo` | Util (contrato de estáticos ou de fábrica) |
| `__IPointSelectionEventDataPublicNonVirtuals` | 1 | `núcleo` | PointSelectionEventData |
| `__IPointSelectionEventDataFactory` | 1 | `núcleo` | PointSelectionEventData (contrato de estáticos ou de fábrica) |
| `__IRandomAccessSubStreamPublicNonVirtuals` | 0 | `núcleo` | RandomAccessSubStream |
| `__IStringFormatHelpersPublicNonVirtuals` | 0 | `UI` | StringFormatHelpers |
| `__IStringFormatHelpersStatics` | 3 | `UI` | StringFormatHelpers (contrato de estáticos ou de fábrica) |
| `__ITelemetryLoggingHelpersPublicNonVirtuals` | 0 | `fora de âmbito` | TelemetryLoggingHelpers |
| `__ITelemetryLoggingHelpersStatics` | 3 | `fora de âmbito` | TelemetryLoggingHelpers (contrato de estáticos ou de fábrica) |
| `__IText3dGlyphStateCXPublicNonVirtuals` | 25 | `núcleo` | Text3dGlyphStateCX |
| `__IText3dGlyphRunCXPublicNonVirtuals` | 4 | `núcleo` | Text3dGlyphRunCX |
| `__IText3dGlyphStateCollectionCXPublicNonVirtuals` | 6 | `núcleo` | Text3dGlyphStateCollectionCX |
| `__ITileHelperPublicNonVirtuals` | 0 | `núcleo` | TileHelper |

Os contratos `Statics` e `Factory` não têm linha `InterfaceImpl` própria: as operações estáticas e de fábrica ficam acessíveis pelo próprio tipo da classe. `OBSERVADO`, pela ausência de implementação explícita. A porta Linux não precisa de reproduzir esta separação entre instância e estáticos: o que interessa é que exista um ponto único de acesso, como já existe em qualquer classe com métodos estáticos.


### Dados de ponteiro

`PointerDeviceInfo` é um valor com doze campos, todos públicos: seis booleanos que dizem se o dispositivo tem pressão, inclinação nos dois eixos, torção, orientação e borracha, e seis números de precisão simples com o mesmo papel (EV-0083). `OBSERVADO`. Isto descreve o que um rato, um dedo, uma caneta ou um borracha são capazes de reportar. `INFERIDO`, a partir do par de booleanos e do valor correspondente.

`PointerEventType` tem cinco membros numerados de zero: pressed, moved, released, hover e multiponteiro em contacto. `PointerButtonType` tem três: primário, secundário e nenhum (EV-0082). `OBSERVADO`.

`PointerData` transporta o evento bruto de um ponteiro. A fábrica interna constrói o objeto a partir de seis valores: tipo de evento, tipo de botão, ponto, informação do dispositivo, tipo de dispositivo e marca de tempo. O objeto expõe onze propriedades, todas com leitura e escrita, incluindo uma lista de pontos intermédios do mesmo tipo e uma marca de quadro (EV-0083). `OBSERVADO`.

O que a marca de quadro serve é `DESCONHECIDO`. O nome sugere um número de sequência ou de quadro, mas o ficheiro não o diz e o valor não é produzido por nenhum membro deste ficheiro. `INFERIDO` apenas que é um inteiro sem sinal.

`PointerEventData` é a camada acima. Tem três construtores, um sem argumentos e dois que recebem um `PointerPoint`; um deles recebe também um booleano que decide se os pontos intermédios são incluídos. Expõe catorze propriedades, treze com leitura e escrita e a lista de pontos intermédios só de leitura, e implementa a interface de fecho (EV-0083). `OBSERVADO`.

Que este objeto exista para transportar um evento de ponteiro já convertido, com a opção de escolher se guarda o caminho completo do gesto, é `INFERIDO`, a partir das assinaturas dos construtores e do tipo dos parâmetros (EV-0083).

Há ainda dois conversores: um que recebe um ponto ou um tipo de dispositivo e devolve o tipo de entrada, e outro que recebe um índice de ponteiro e devolve o tipo de botão (EV-0083). `OBSERVADO`. A tabela de tipos de entrada tem oito membros, numerados de zero, do desconhecido até arrasto e largar (EV-0082). `OBSERVADO`. Que o índice seja o identificador de ponteiro do dispositivo é `INFERIDO`, a partir do nome do método.

### Eventos de entrada

`ManipulationEventData` guarda duas posições e um sinalizador. A fábrica interna cria o objeto a partir de um delta e de um acumulado, com uma variante que recebe também o booleano de eixo bloqueado. Os três métodos devolvem o delta, o acumulado e esse sinalizador (EV-0084). `OBSERVADO`. Um delta é a variação desde a última posição e um acumulado é a soma desde o início do gesto. `INFERIDO`, a partir dos nomes e dos tipos de retorno.

`MarqueeSelectionEventData` guarda um retângulo e devolve-o por um método. A fábrica interna cria o objeto a partir desse retângulo (EV-0084). `OBSERVADO`. É o retângulo de seleção por arrastamento. `INFERIDO`, a partir do nome do tipo.

`PointSelectionEventData` guarda um ponto e devolve-o por um método, criado pela fábrica interna a partir de um ponto (EV-0084). `OBSERVADO`.

`GestureEventData` é o mais rico. Tem duas fábricas, uma a partir de argumentos de manipulação tridimensional e outra a partir de argumentos de diferença de manipulação enrutada, ambas com um inteiro de número de ponteiros em contacto. Expõe cinco propriedades com leitura e escrita: ponto de foco da escala, fator de escala, escala acumulada, translação de deslocamento e número de ponteiros em contacto (EV-0084). `OBSERVADO`.

Duas fábricas para duas fontes diferentes de evento de manipulação, com o mesmo resultado, indicam que a aplicação normaliza as duas APIs de manipulação do framework num só objeto. `INFERIDO`, a partir de EV-0084. Que o fator de escala seja a razão entre a escala atual e a anterior e que a escala acumulada seja a razão desde o início é `INFERIDO`, a partir dos nomes; o ficheiro não dá a fórmula.

### Material e cor

`Material` é um valor com dois números de precisão simples: metallicidade e suavidade (EV-0085). `OBSERVADO`. O significado dos intervalos não está nos metadados. `DESCONHECIDO`.

`MaterialHelpers` expõe quatro operações estáticas (EV-0085):

| Operação | Entradas | Saída | Marcação |
| --- | --- | --- | --- |
| criar material | metallicidade, suavidade | material | `OBSERVADO` |
| especular para material | cor difusa, cor especular | cor base, metallicidade e suavidade, por referência | `OBSERVADO` |
| material para cor especular | metallicidade, suavidade, cor base | cor especular | `OBSERVADO` |
| material para cor difusa | metallicidade, cor base | cor difusa | `OBSERVADO` |

O algoritmo, a curva e as constantes destas quatro conversões não estão nos metadados. `DESCONHECIDO`. O que se tentou: metadados deste ficheiro. Falta: análise nativa de `Utils.CX.dll`. Isto é material para uma spec de algoritmo, não para uma spec de interface.

### Texto tridimensional

O texto tridimensional é descrito por três tipos ligados entre si (EV-0086). `OBSERVADO`.

O estado de glifo tem doze propriedades com leitura e escrita: nome da letra, tamanho em inteiro, cor, três sinalizadores de estilo, profundidade de extrusão, profundidade de chanfro, tipo de aresta, e três retângulos que são a área de cliente, as coordenadas de cliente e o deslocamento local. Tem ainda um método `Compare` que recebe outro estado e devolve um booleano (EV-0086). `OBSERVADO`. Que a comparação sirva para detetar mudanças de estilo e evitar de reconstruir a geometria do glifo é `INFERIDO`, a partir da forma do método.

Um troço de glifo tem um estado e uma cadeia de caracteres (EV-0086). `OBSERVADO`. Uma coleção de estados tem texto enriquecido, um sinalizador de criação de texto tridimensional e uma lista de troços (EV-0086). `OBSERVADO`. A separação entre texto e lista de troços sugere que o texto é a forma serializada e a lista é a forma de trabalho. `INFERIDO`, a partir dos nomes `RtfText` e `Runs`.

O tipo de aresta tem quatro membros: linear, arredondada, bisel e suave, numerados de zero a três (EV-0082). `OBSERVADO`. O que distingue cada geometria é `DESCONHECIDO`.

### Formatos, persistência e transferências

`ClipboardHelper` tem uma única operação estática, sem parâmetros, que devolve uma vista de pacote de dados da área de transferência (EV-0087). `OBSERVADO`. É leitura. O ficheiro não declara nenhuma operação para escrever na área de transferência, o que significa que a escrita vive noutro sítio. `OBSERVADO` pela ausência, `INFERIDO` quanto à conclusão.

`Crypto` tem duas operações assíncronas: gerar uma soma de verificação a partir de um ficheiro, devolvendo uma cadeia, e comparar um ficheiro com uma soma já codificada, devolvendo um booleano (EV-0087). `OBSERVADO`. O algoritmo, o formato da soma e a codificação são `DESCONHECIDO`. O nome sugere uma função de dispersão com resumo de mensagem, mas o ficheiro não o confirma e não se deve assumir.

`InUseFilesList` tem uma propriedade estática de instância única e uma operação que recebe um ficheiro e devolve um identificador de ficheiro em uso (EV-0087). `OBSERVADO`. Esse identificador expõe o nome, um token, uma operação assíncrona que devolve o ficheiro e o fecho (EV-0087). `OBSERVADO`. A lista serve para saber que ficheiros estão abertos, para não os apagar ou para os fechar. `INFERIDO`, a partir do nome do tipo e da presença do fecho. O token é uma cadeia com `DESCONHECIDO` quanto ao formato.

`ApplicationSettingsContainer` tem uma fábrica de instância única e doze operações (EV-0087). `OBSERVADO`. A forma é a seguinte: ler um valor por chave ou por contentor e chave, devolver um contentor de definições pelo nome, escrever um valor por chave ou por contentor e chave, devolver todas as definições de uma vez, perguntar se um valor e se um contentor existem, e remover um valor ou um contentor. `OBSERVADO`. Os valores são objetos livres e o contentor devolvido é o do sistema operativo, o que significa que a porta Linux tem de escolher o seu próprio mecanismo e manter o mesmo contrato. `INFERIDO`, a partir dos tipos.

O esquema de armazenamento e os nomes de chave são `DESCONHECIDO`. Não se copia o esquema do alvo: a porta define o seu e documenta a migração, se a houver.

### Integração com o sistema e utilitários

`TileHelper` implementa diretamente a interface pública do módulo, ao contrário de todos os outros utilitários. Tem cinco operações: atualizar o mosaico do sistema, acrescentar uma miniatura por endereço, remover uma miniatura por endereço, listar as miniaturas e devolver o máximo de miniaturas (EV-0088). `OBSERVADO`. A resposta a "quantas miniaturas cabem" é um inteiro, o que sugere um limite finito e não um campo constante: `INFERIDO`. O valor não está nos metadados. `DESCONHECIDO`.

O mosaico do sistema é uma integração com o sistema operativo e, no Paint 3D, mostra as últimas criações. `INFERIDO`, a partir do nome do tipo e da operação de atualização. A porta Linux não tem equivalente obrigatório. O que fica do tipo é a lista de miniaturas, que é conteúdo do utilizador.

`RandomAccessSubStream` é um invólucro de fluxo com posição e tamanho. Implementa as três interfaces de fluxo do Windows e a de fecho, sabe clonar-se, abrir fluxo de entrada e de saída a partir de uma posição, deslocar a posição, dizer se pode ler e escrever, ler e escrever de forma assíncrona e fechar (EV-0088). `OBSERVADO`. É a peça que permite ler e escrever uma secção de um ficheiro sem o abrir em modo de escrita. `INFERIDO`. Na porta Linux é um fluxo com posição sobre qualquer fluxo de ficheiro, sem mais.

`Util` é um saco de quinze operações estáticas (EV-0088). `OBSERVADO`. Entre elas, as que servem o núcleo são a conversão de um endereço de ficheiro para caminho, a leitura integral de um ficheiro em bytes, a informação do dispositivo a partir de um ponto de ponteiro e a verificação assíncrona da existência de um ficheiro. `INFERIDO`. As que servem a interface são a versão do pacote, a última mensagem de erro, a conversão de um resultado de erro em texto, a resolução do nome de idioma, o acréscimo de um elemento a um documento XML, o mapeamento de uma versão anterior para a atual, se o idioma atual é o inglês, o número de instâncias em execução com variante em cache e o despacho de um manejador para o fio de interface. `INFERIDO`.

A camada Linux deve ter utilitários com nomes próprios para o que serve o núcleo, e não deve reproduzir os que existem em qualquer biblioteca standard. Em particular, a leitura integral de um ficheiro, a conversão de endereço para caminho e a contagem de instâncias são coisas que a biblioteca standard resolve (EV-0088). `INFERIDO`.

`StringFormatHelpers` tem três operações: formatar uma contagem de bytes como texto, passar uma cadeia a minúsculas e formatar uma data com uma cadeia de formato e uma lista de cadeias de locale (EV-0088). `OBSERVADO`. As regras de formatação, em particular os limiares de unidade da contagem de bytes, são `DESCONHECIDO`. `StringFormatHelpers` é `UI`.

### Enumerações

O módulo tem dezassete enumerações, todas com membros numerados a partir de zero, por ordem de declaração (EV-0082). `OBSERVADO`. Os valores foram lidos da tabela de constantes do ficheiro.

| Enumeração | Membros | Valor |
| --- | --- | --- |
| `SelectionCapability` | treze capacidades e um membro de contagem | 0 a 12, contagem 13 |
| `InputType` | desconhecido, rato, caneta, toque, teclado, atalho, perda de foco, arrastar e largar | 0 a 7 |
| `AnchorType` | topo, topo à direita, direita, baixo à direita, baixo, baixo à esquerda, esquerda, topo à esquerda, centro | 0 a 8 |
| `PointerEventType` | pressed, moved, released, hover, multiponteiro em contacto | 0 a 4 |
| `PointerButtonType` | primário, secundário, nenhum | 0 a 2 |
| `ObjectType` | desconhecido, objeto 2D, objeto tridimensional, nenhum | 0 a 3 |
| `FlipType` | desconhecido, horizontal, vertical | 0 a 2 |
| `FlipAxis` | X, Y, Z | 0 a 2 |
| `SelectionTool` | caixa, ponto, tudo | 0 a 2 |
| `SelectionType` | simples, adicionar, remover | 0 a 2 |
| `SmartSelectState` | desconhecido, seleção inicial em curso, nada encontrado, seleção inicial, a adicionar, a remover, seleção alterada, falhou | 0 a 7 |
| `ColorChangeTrigger` | desconhecido, cor, material, eyedropper | 0 a 3 |
| `OpenTriggerType` | desconhecido, abrir com, menu, ecrã inicial, abrir com a aplicação ativa, abrir com a aplicação lançada | 0 a 5 |
| `SaveTriggerType` | desconhecido, guarda incremental ao suspender, guarda incremental em criação nova, guarda incremental ao carregar, guarda incremental ao gravar, guarda de criação, guarda de criação como, a mudar o estado de proteção | 0 a 7 |
| `CommandTriggerType` | desconhecido, barra superior, barra lateral | 0 a 2 |
| `Text3dGlyphEdgeTypeCX` | linear, arredondada, bisel, suave | 0 a 3 |
| `LocalisationMode` | normal, inglês, pseudo, bidirecional, identificador | 0 a 4 |

`SelectionCapability` merece nota: tem treze capacidades, e o membro de contagem vale 13 (EV-0082). `OBSERVADO`. As capacidades são, por ordem: tela 3D preenchível, primeira capacidade, objeto de tela 2D, objeto tridimensional, tela 2D, retângulo de pixéis, forma 2D, autocolante, forma de autocolante, linha, curva, seleção inteligente 2D, seleção inteligente 3D e seleção inteligente de autocolante. `OBSERVADO`. A enumeração descreve o que se pode selecionar num modelo, o que é o vocabulário central do editor. `INFERIDO`.

### Tipos fora do âmbito

`TelemetryLoggingHelpers` tem três operações estáticas que convertem cor em cadeia hexadecimal, retângulo em cadeia e cadeia em minúsculas. `OBSERVADO`. O nome do tipo e a função das operações indicam preparação de valores para registo. `INFERIDO`. Fica fora do âmbito, porque a porta Linux não envia telemetria.

`DemoModeHelper` tem uma operação estática sem parâmetros que devolve um booleano. `OBSERVADO`. O nome sugere um modo de demonstração para mostra do produto. `INFERIDO`, apenas do nome; o que o ativa é `DESCONHECIDO`. Fica fora do âmbito.

`DeviceLostHelperCX` tem duas operações homónimas que devolvem um booleano, uma das quais devolve também um código de resultado por referência, e uma operação que marca o dispositivo como perdido (EV-0089). `OBSERVADO`. Isto é recuperação de dispositivo gráfico e é `UI`: no Linux o equivalente é perder o contexto gráfico, e o núcleo tem de reagir a isso de forma nativa. `INFERIDO`.

`IDialogHelper` é a única interface pública de diálogo do módulo, com cinco operações: mostrar o diálogo de recursos externos, mostrar um diálogo com botões a partir de uma mensagem, um título, um identificador de automatização e uma lista de botões pedidos, mostrar um diálogo de valor fora de intervalo com três ou cinco cadeias, e mostrar um diálogo de valor inválido (EV-0089). `OBSERVADO`. É `UI`.

`ILocalisationManager` tem o modo atual, um definidor de modo, um avanço de modo, uma sobreposição de contexto predefinido, o código de idioma, obter cadeia, obter cadeia simples e um evento de cadeias atualizadas, com um delegate sem parâmetros (EV-0089). `OBSERVADO`. É `UI`. A camada Linux precisa de uma decisão própria sobre localização, que ainda não está tomada neste projeto.

## Critérios de aceitação

1. O núcleo da porta Linux define os seus próprios tipos de dados de ponteiro, com os mesmos campos observados: capacidade e valor de pressão, inclinação nos dois eixos, torção, orientação e borracha. Testável: um teste constrói a estrutura com os doze campos e volta a lê-los.
2. O núcleo classifica cada evento de ponteiro num dos cinco tipos e num dos três tipos de botão, e distingue os tipos de entrada. Testável: uma tabela de testes cobre as oito entradas da enumeração de tipo de entrada e as cinco de tipo de evento.
3. O núcleo recebe deslocação, escala, seleção por caixa e seleção por ponto num único tipo de evento por operação, com as mesmas propriedades observadas. Testável: cada operação cria o objeto, preenche todas as propriedades e volta a lê-las.
4. O material é um valor de dois números e existe uma função que reconstrói material a partir de cor difusa e especular e as funções inversas. Testável: uma função é a inversa da outra com uma tolerância declarada; a curva exata continua por definir e o teste usa a tolerância, não igualdade.
5. O texto tridimensional é descrito por estado, troço e coleção, com as doze propriedades de estado observadas e um método de comparação. Testável: comparar um estado consigo próprio dá verdadeiro e alterar uma propriedade dá falso.
6. Existe um mecanismo de soma de verificação de ficheiro com duas operações, gerar e comparar, e o formato é documentado. Testável: gerar e comparar do mesmo ficheiro dá verdadeiro e de ficheiros diferentes dá falso. O algoritmo fica por escolher e a spec diz isso.
7. Existe um registo de definições com a mesma forma: leitura por chave ou por contentor e chave, escrita, pergunta de existência, remoção e leitura de todas as definições de uma vez. Testável: escrever, ler, perguntar, remover e ler tudo em conjunto devolve o estado esperado. O esquema de armazenamento é escolhido pela porta.
8. Existe um fluxo com posição e tamanho, capaz de clonar, de abrir fluxos de entrada e de saída a partir de uma posição, de deslocar a posição, de ler e de escrever. Testável: escrever em posição, deslocar, ler e comparar com os bytes escritos.
9. A lista de miniaturas tem um máximo finito e um conjunto de endereços. Testável: acrescentar além do máximo falha de forma previsível e a lista mantém a ordem de inserção.
10. A camada de apresentação tem a sua própria formatação de tamanhos e datas. Testável: formatar 0, 999, 1 000, 1 048 576 e um valor grande dá os rótulos esperados, com os limiares por definir e documentados no momento da implementação.
11. Não existe telemetria, modo de demonstração nem código de publicação na porta. Testável: a verificação de dependências não encontra nenhum dos três blocos, e não há ponto de envio de eventos para o exterior.
12. Nenhum tipo deste ficheiro é portado com o mesmo nome e com a mesma forma de WinRT. Testável: os tipos do núcleo têm nomes próprios e a verificação de dependências mostra que nenhum tipo de apresentação do Windows é importado pelo núcleo.
13. As capacidades de seleção são treze e estão definidas na porta com os mesmos nomes funcionais. Testável: uma contagem sobre a enumeração da porta devolve treze e a lista de nomes corresponde à da tabela acima.

## Perguntas em aberto

1. Que algoritmo e que formato tem a soma de verificação, e contra que é comparada? Tentado: metadados deste ficheiro. Falta: análise nativa.
2. Que esquema e que chaves usa o contentor de definições? Tentado: metadados deste ficheiro. Falta: o recurso de definições e análise nativa.
3. Qual é a curva de conversão entre cor difusa, cor especular, metallicidade e suavidade, e que intervalos admitem? Tentado: metadados deste ficheiro. Falta: análise nativa de `Utils.CX.dll`.
4. O que produz e para que serve a marca de quadro dos dados de ponteiro? Tentado: metadados deste ficheiro. Falta: a camada que consome os dados.
5. Como são calculados o fator de escala e a escala acumulada de um gesto? Tentado: metadados deste ficheiro. Falta: a camada de entrada.
6. Qual é o máximo de miniaturas do mosaico e quem o fixa? Tentado: metadados deste ficheiro. Falta: análise nativa e observação do sistema operativo.
7. Que operação de escrita na área de transferência existe e onde? Tentado: metadados deste ficheiro. Falta: outros assemblies do pacote.
8. O que ativa o modo de demonstração? Tentado: metadados deste ficheiro. Falta: análise nativa. Está fora do âmbito de qualquer modo.
9. Que regras de formatação usam os limiares de tamanho de ficheiro e o formato de data? Tentado: metadados deste ficheiro. Falta: análise nativa.