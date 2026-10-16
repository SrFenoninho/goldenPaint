# Especificação da superfície de API de PaintStudio.winmd

Fase 1, leitura da interface pública da aplicação. Esta spec descreve o que a camada de vista do Paint 3D expõe ao resto do pacote e o que disso é comportamento de núcleo. Todas as afirmações apontam para uma entrada de `analysis/ledger-paintstudio.md` e estão marcadas `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`. A assinatura completa, com atributos e tokens, está em `analysis/api/PaintStudio.md`, que é dado bruto.

## Objectivo e âmbito

O ficheiro `PaintStudio.winmd` é a descrição de tipos WinRT da aplicação de vista. Tem 9 216 bytes, 17 tipos, 65 métodos, 12 propriedades, nenhum campo e nenhum evento. A leitura de metadados é completa e sem problemas, e nenhum binário foi executado (EV-0070).

Este ficheiro não contém comportamento de núcleo. Nenhum dos seus tipos fala de cena, modelo, material, malha, câmara, luz ou gravação. Todos os tipos com implementação derivam de uma classe do XAML do Windows, `Page` ou `ContentDialog` (EV-0073, EV-0075, EV-0076, EV-0077, EV-0078). `OBSERVADO`.

A conclusão de que o motor 3D está noutro assembly vem do facto de este ficheiro não ter uma única linha `TypeRef` para `CoreEngine`, `FreshPaint.Model.CX` ou `CommonUtils` (EV-0072). As únicas dependências externas declaradas são `Windows.Foundation.FoundationContract`, `Windows.Foundation.UniversalApiContract`, `mscorlib`, `PaintStudio.ViewModel` e `OnlineMediaComponent` (EV-0072). `INFERIDO`, a partir de EV-0072 e da lista completa de membros de EV-0070.

Consequência para a porta Linux: nada deste ficheiro tem de existir no núcleo. Tudo o que aqui está é camada de apresentação. `OBSERVADO`, pela classificação de todos os tipos feita mais abaixo.

## Como ler as marcas

Os nomes dos tipos externos aqui citados foram obtidos resolvendo os operandos codificados que a ferramenta entrega nas assinaturas contra as tabelas de tipos do mesmo ficheiro. Essa leitura foi comparada com a saída da ferramenta em todos os tipos, métodos e atributos, sem divergências (EV-0079). `OBSERVADO`.

Cada tipo leva uma marca:

- `UI`: é uma página, um diálogo ou um elemento de apresentação, ou o contrato que o gerador de apresentação produz para esse elemento.
- `núcleo`: contém comportamento que o motor ou os formatos precisam. Neste ficheiro não há nenhum.
- `fora de âmbito`: é artefacto do compilador ou pertence a funcionalidades fora do âmbito do projeto.

Nomes de tipo e de membro WinRT aparecem aqui como referência de interface, conforme `docs/clean-room.md` permite. Não se copia código nem se descreve fluxo decompilado.

## Mapa de tipos e marcas

| Tipo | Marca | Papel | Evidência |
| --- | --- | --- | --- |
| `<Module>` | `fora de âmbito` | pseudo-tipo do módulo, sem membros | EV-0071 |
| `PaintStudio.View.MainPage` | `UI` | página principal | EV-0073, EV-0074 |
| `PaintStudio.View.__IMainPagePublicNonVirtuals` | `UI` | contrato gerado, membros públicos | EV-0073 |
| `PaintStudio.View.__IMainPageProtectedVirtuals` | `UI` | contrato gerado, membros protegidos | EV-0073, EV-0074 |
| `PaintStudio.MixedRealityMainPage` | `UI` | página do caminho de realidade aumentada | EV-0077 |
| `PaintStudio.__IMixedRealityMainPagePublicNonVirtuals` | `UI` | contrato gerado | EV-0077 |
| `PaintStudio.MixedRealityPopupPage` | `UI` | página de janela sobreposta no mesmo caminho | EV-0077 |
| `PaintStudio.__IMixedRealityPopupPagePublicNonVirtuals` | `UI` | contrato gerado | EV-0077 |
| `PaintStudio.TextEntryDialog` | `UI` | diálogo de entrada de texto | EV-0075 |
| `PaintStudio.__ITextEntryDialogPublicNonVirtuals` | `UI` | contrato gerado | EV-0075 |
| `PaintStudio.__ITextEntryDialogFactory` | `UI` | contrato gerado de construção | EV-0075 |
| `PaintStudio.View.OutputCentrePreview` | `UI` | página de pré-visualização | EV-0076 |
| `PaintStudio.View.__IOutputCentrePreviewPublicNonVirtuals` | `UI` | contrato gerado | EV-0076 |
| `PaintStudio.View.OutputCentre3D` | `UI` | página tridimensional | EV-0076 |
| `PaintStudio.View.__IOutputCentre3DPublicNonVirtuals` | `UI` | contrato gerado | EV-0076 |
| `PaintStudio.PaintStudio_View_XamlTypeInfo.XamlMetaDataProvider` | `UI` | infraestrutura de XAML gerada | EV-0078 |
| `PaintStudio.PaintStudio_View_XamlTypeInfo.__IXamlMetaDataProviderPublicNonVirtuals` | `UI` | contrato gerado | EV-0078 |

## Padrão comum a todas as páginas

Seis das sete classes com implementação repetem o mesmo grupo de quatro membros, sempre pela mesma ordem: `InitializeComponent`, `Connect`, `GetBindingConnector` e o construtor sem parâmetros (EV-0074, EV-0075, EV-0076, EV-0077). `OBSERVADO`.

`InitializeComponent` não recebe nada e não devolve nada. `Connect` recebe um identificador de ligação e um alvo, e `GetBindingConnector` recebe os mesmos dois valores e devolve um conector de componentes. As classes também implementam as interfaces de conector de componentes do XAML, com as duas versões que o framework define (EV-0073, EV-0074). `OBSERVADO`.

Isto é a superfície que o gerador de apresentação produz para uma página: o código que instância a árvore visual, o código que liga os eventos declarados no markup a código gerado e o código que permite ao markup resolver ligações de dados. `INFERIDO`, a partir de EV-0073 e EV-0074 e do facto de as duas interfaces de conector de componentes aparecerem como implementações das próprias páginas.

Para a porta Linux isto significa uma coisa só: existe uma página e existe código de apresentação associado. A forma como esse código é gerado é um problema da ferramenta de apresentação escolhida, não uma especificação de domínio. `INFERIDO`, a partir de EV-0074.

As classes geradas que descrevem os membros públicos e protegidos chamam-se `__I` seguido do nome da classe e de `PublicNonVirtuals` ou `ProtectedVirtuals`. São interfaces internas, seladas, sem base, que repetem os membros que a classe expõe (EV-0073, EV-0075, EV-0076, EV-0077). `OBSERVADO` para o padrão e para o conteúdo. Que a geração destes contratos exista para que os membros públicos e protegidos sejam alcançáveis a partir do markup é `INFERIDO`, a partir do padrão de nomes e de as classes os implementarem por `InterfaceImpl` e `MethodImpl` (EV-0074).

## PaintStudio.View.MainPage

A página principal deriva de `Page` e implementa as duas interfaces de conector de componentes, o contrato de membros públicos, o contrato de membros protegidos e a própria classe de base (EV-0073, EV-0074). `OBSERVADO`.

Além do grupo comum de quatro membros, a classe tem a substituição de medição e a de arranjo, que recebem um tamanho e devolvem um tamanho, e o acessor de leitura de `Observer` (EV-0074). `OBSERVADO`.

`Observer` é de leitura simples, sem acessor de escrita, e o seu tipo é uma interface de observador de eventos do assembly `OnlineMediaComponent` (EV-0074). Que a página receba eventos do componente de média online e os reencaminhe para quem estiver a observar é `INFERIDO`, a partir do nome do tipo e do facto de o membro ser uma referência de observador de eventos. O que a página faz com esses eventos é `DESCONHECIDO`: não há implementação neste ficheiro e não se analisou código nativo.

As duas substituições de medição e arranjo são o mecanismo de medida e de posicionamento do XAML. Recebem o tamanho disponível e devolvem o tamanho ocupado. `OBSERVADO` para as assinaturas; `INFERIDO` para o papel, porque o nome dos métodos e os tipos coincidem com o contrato do framework.

## Páginas de realidade aumentada

`MixedRealityMainPage` e `MixedRealityPopupPage` derivam ambas de `Page` e só têm o grupo comum de quatro membros, sem mais nada (EV-0077). Não têm vista associada, não têm membros de navegação e não têm propriedades (EV-0077). `OBSERVADO`.

A única pista sobre a finalidade está nos nomes dos tipos. Que uma seja a página principal do caminho de realidade aumentada e a outra uma janela sobreposta é `INFERIDO` apenas do nome. `DESCONHECIDO` o que qualquer das duas mostra e que dados recebem. Para a porta Linux, e porque o alvo não tem dispositivo de realidade aumentada, estas duas páginas ficam sem equivalente planeado; se a reprodução for exigida, precisa de análise adicional. `INFERIDO`, a partir de EV-0077.

## PaintStudio.TextEntryDialog

O diálogo deriva de `ContentDialog` e implementa o contrato de membros públicos e o de conector de componentes (EV-0075). `OBSERVADO`.

O contrato de membros públicos tem quatro membros: três propriedades chamadas `PrimaryCommand`, `SecondaryCommand` e `TertiaryCommand`, cada uma com acessor de leitura e de escrita, do tipo de comando do XAML, e um método sem parâmetros que devolve uma operação assíncrona de resultado `ContentDialogResult` (EV-0075). `OBSERVADO`.

Existe ainda um contrato gerado de construção, com um método que recebe um `DialogueBoxDetails` do assembly `PaintStudio.ViewModel` e devolve o diálogo. O construtor da classe recebe o mesmo objeto (EV-0075). `OBSERVADO`.

Que o diálogo seja criado a partir de uma descrição de janela vinda da camada de vista, com até três comandos e um resultado que identifica o comando escolhido, é `INFERIDO`, a partir de EV-0075. `DESCONHECIDO`: que campos tem a descrição de janela, que validação se aplica ao texto introduzido, que valores pode ter o resultado e que acontece com o texto quando o utilizador cancela. Nada disto está nos metadados e os textos de interface não entram no projeto.

## PaintStudio.View.OutputCentrePreview e OutputCentre3D

As duas páginas derivam de `Page` e têm a mesma forma: grupo comum de quatro membros, uma propriedade `ViewModel` com leitura e escrita, e dois métodos de navegação que recebem um argumento de navegação, um para entrada e outro para saída (EV-0076). `OBSERVADO`.

A diferença entre elas é o tipo da propriedade `ViewModel`: o modelo de pré-visualização num caso, o modelo tridimensional no outro, ambos do assembly `PaintStudio.ViewModel` (EV-0076). `OBSERVADO`.

Que cada página esteja ligada ao seu modelo e receba os eventos de navegação da aplicação é `INFERIDO`, a partir das assinaturas dos membros de navegação e da forma da propriedade. `DESCONHECIDO` qual a diferença prática entre as duas páginas para além do modelo associado, que conteúdo mostram e quando é que cada uma é usada. O ficheiro não diz e isso exigiria a camada de vista.

Para a porta Linux a consequência é direta: uma página tem um ponto de ligação a um modelo e um par de pontos de entrada e saída de navegação. É isso que a camada de apresentação tem de reproduzir, com nomes e tipos próprios.

## Infraestrutura de XAML gerada

O ficheiro contém também o tipo de infraestrutura de XAML que a ferramenta gera para a aplicação, no espaço de nomes `PaintStudio_View_XamlTypeInfo` (EV-0078). A classe deriva de `System.Object` e implementa a interface de metadados de XAML do framework; a interface interna que a descreve está vazia (EV-0078). `OBSERVADO`.

Que este tipo seja infraestrutura gerada e não uma decisão de desenho é `INFERIDO`, a partir do nome do espaço de nomes e de a interface interna estar vazia.

A REA não decifrou as assinaturas dos quatro membros da classe. `DESCONHECIDO`. O que se tentou: leitura de metadados com o provider estático, que resolve as assinaturas dos outros 61 métodos deste ficheiro e não resolve estes quatro. Fica por confirmar se são as quatro operações da interface de metadados de XAML, o que só se confirma com um leitor de assemblies diferente ou com análise nativa. Para a porta Linux o tipo não se traduz: cada ferramenta de apresentação gera o seu próprio.

## Comportamento de núcleo

Nenhum. Todos os dezassete tipos são camada de apresentação ou artefacto do compilador, como mostra a tabela de marcas. `OBSERVADO`, com a ressalva de que a ausência de comportamento de núcleo neste ficheiro é uma afirmação sobre este ficheiro e não sobre o pacote.

Duas coisas fazem fronteira com o núcleo e devem ser tratadas como contrato de entrada, não como código a portar: a propriedade `Observer` da página principal, que é o ponto onde a aplicação recebe eventos de um componente de média, e a propriedade `ViewModel` das páginas de saída, que é o ponto onde a apresentação entrega e recebe o estado de uma página (EV-0074, EV-0076). `INFERIDO`.

## Critérios de aceitação

1. O núcleo da porta Linux não referencia nenhum destes tipos. Testável: a verificação de dependências mostra que o módulo de núcleo não importa tipos de página, de diálogo ou de infraestrutura de XAML.
2. Existe uma página principal com os quatro pontos de extensão que a aplicação precisa: construção da árvore de apresentação, ligação de eventos declarados no markup, ciclo de vida de navegação e um ponto de observação de eventos de média. Testável: uma página de teste constrói, liga eventos, recebe entrada e saída de navegação e recebe um evento de média através do ponto de observação.
3. Existe um diálogo de entrada de texto que aceita no máximo três comandos e devolve qual foi escolhido. Testável: abrir o diálogo, escrever texto, escolher cada um dos três comandos e confirmar que o resultado distingue os três casos e o caso de cancelamento.
4. O diálogo de entrada de texto é criado a partir de uma descrição de janela, não de uma cadeia de texto solta, e a descrição pertence à camada de vista. Testável: o construtor do diálogo recebe um objeto de descrição e nenhuma cadeia de interface é passada diretamente.
5. As páginas de saída expõem o seu modelo com leitura e escrita e recebem entrada e saída de navegação. Testável: criar cada página devolve um modelo não nulo, trocar o modelo propaga a troca à apresentação, e invocar entrada e saída de navegação entrega o modelo ao elemento de apresentação.
6. A porta Linux não reproduz as páginas de realidade aumentada sem justificação escrita. Testável: não existe página de realidade aumentada no código, ou existe com uma nota que remete para a análise que a justifica.
7. Nenhuma página contém texto de interface vindo do alvo. Testável: a verificação das cadeias de texto encontra apenas cadeias escritas no projeto. (Referência de teste: os textos de interface do alvo não entram no repositório, por `docs/clean-room.md`.)

## Perguntas em aberto

1. Que eventos e que estado entrega o tipo de observador do componente de média, e o que a página principal faz com eles? Tentado: metadados de `PaintStudio.winmd`. Falta: metadados de `OnlineMediaComponent.winmd` e análise nativa.
2. Quais são os campos da descrição de janela que constrói o diálogo de entrada de texto? Tentado: metadados deste ficheiro. Falta: metadados de `PaintStudio.ViewModel` em detalhe ou análise nativa.
3. O que distingue na prática a página de pré-visualização da página tridimensional? Tentado: metadados deste ficheiro. Falta: a camada de vista.
4. Quais são as assinaturas dos quatro membros da infraestrutura de XAML? Tentado: provider estático do REA. Falta: outro leitor de assemblies ou análise nativa.
5. O que mostram as páginas de realidade aumentada e que condições de entrada têm? Tentado: metadados deste ficheiro. Falta: análise nativa e observação em execução, que está fora dos limites deste projeto.