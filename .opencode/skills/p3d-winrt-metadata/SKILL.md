---
name: p3d-winrt-metadata
description: Extrai a superfície de API WinRT do Paint 3D a partir dos ficheiros .winmd (CoreEngine, PaintStudio, ViewModel, ViewElements) e usa-a como fronteira entre UI e motor. Usar na fase 1 e para mapear métodos de interface para a sua implementação nativa.
compatibility: opencode
---

# Metadados WinRT

Um `.winmd` é um assembly com metadados ECMA-335 e sem código. Descreve classes, interfaces, métodos, propriedades e eventos que a UI usa para falar com o motor. É a melhor descrição pública da arquitetura e dispensa decompilar.

## Passos

1. Confirma com o REA que consegue abrir um `.winmd` (análise estática de assemblies .NET). Se rejeitar o ficheiro, regista a falha e não inventes alternativa sem a nomear: diz qual ferramenta usaste e porquê.
2. Para cada `.winmd`, extrai namespaces, tipos, interfaces implementadas, métodos com parâmetros e tipos de retorno, propriedades, eventos, enumerações e construtores de fábrica.
3. Escreve `specs/api/<namespace>.md` com uma tabela por tipo. Ordem de trabalho: `CoreEngine.winmd`, `PaintStudio.ViewModel.winmd`, `PaintStudio.ViewElements.winmd`, `PaintStudio.winmd`.
4. Marca cada tipo como `núcleo` (precisa de existir no Linux), `UI` (vira QML ou controlador) ou `fora de âmbito`.
5. Guarda a ordem original de declaração dos métodos de cada interface. A skill `p3d-native-analysis` precisa dela.

## Regra de vtable

Existem dois layouts, e não um. Confirma os dois antes de os aplicar, e regista um `EV` para cada um.

**Interface WinRT projetada**, a que o consumidor recebe a partir do `.winmd`. Seis entradas herdadas por esta ordem: `QueryInterface`, `AddRef`, `Release`, `GetIids`, `GetRuntimeClassName`, `GetTrustLevel`. São as de `IInspectable`, que é `IUnknown` com mais três métodos. A seguir vêm os métodos pela ordem de declaração nos metadados. Propriedades geram `get_` e `put_`, e eventos geram `add_` e `remove_`, na posição em que foram declarados.

**Shim de ABI do C++/CX**, `.__abi_IUnknown@@`. Três entradas herdadas: `QueryInterface`, `AddRef`, `Release`. A seguir vêm os métodos declarados pela interface que assenta no shim. Não tem `GetIids`, `GetRuntimeClassName` nem `GetTrustLevel`.

Os dois coexistem na mesma classe, por herança múltipla. Uma classe tem uma vtable por base, e o deslocamento que o descritor de bases declara para cada base, o `mdisp`, é que diz qual vtable é qual, e não a ordem das bases.

A contagem de entradas não denuncia qual é. Uma vtable projetada sem métodos declarados tem seis entradas, e uma vtable do shim com três métodos declarados tem seis também. O sinal que fecha a conta: no layout do shim, as entradas 0, 1 e 2 resolvem para as mesmas funções que servem as três primeiras da vtable projetada da mesma classe, porque `QueryInterface`, `AddRef` e `Release` são uma só implementação por classe. No layout projetado, as entradas 3, 4 e 5 são funções diferentes das do shim.

Confirma sempre nos dois. Aplicar a regra das seis entradas a uma vtable do shim lê métodos declarados como se fossem os três de `IInspectable`, e a leitura sai errada a partir da terceira entrada.

## O que a spec de API deve dizer

- Para cada método: finalidade em uma frase, só quando observável. Sem finalidade conhecida, escreve `DESCONHECIDO`.
- Quais métodos são assíncronos e que tipo devolvem.
- Eventos e quem os dispara.
- Tipos que atravessam a fronteira (`ExportOptions`, `FileData`, `StickerFactoryOutput`) com todos os campos.

## Armadilhas

- Os `.winmd` listam contratos `Windows.*` que não pertencem ao Paint 3D (por exemplo `Windows.AI.MachineLearning.MachineLearningContract`). São referências de plataforma e não provam que a app usa essa API.
- Os nomes públicos servem de referência de interface. O builder escolhe os seus próprios nomes.
