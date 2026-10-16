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

Um ponteiro para interface WinRT aponta para uma vtable com seis entradas herdadas (`QueryInterface`, `AddRef`, `Release`, `GetIids`, `GetRuntimeClassName`, `GetTrustLevel`), seguidas dos métodos pela ordem de declaração nos metadados. Propriedades geram `get_` e `put_`, e eventos geram `add_` e `remove_`, na posição em que foram declarados. Confirma a regra numa interface pequena antes de a aplicar a outras, e regista o resultado como `EV`.

## O que a spec de API deve dizer

- Para cada método: finalidade em uma frase, só quando observável. Sem finalidade conhecida, escreve `DESCONHECIDO`.
- Quais métodos são assíncronos e que tipo devolvem.
- Eventos e quem os dispara.
- Tipos que atravessam a fronteira (`ExportOptions`, `FileData`, `StickerFactoryOutput`) com todos os campos.

## Armadilhas

- Os `.winmd` listam contratos `Windows.*` que não pertencem ao Paint 3D (por exemplo `Windows.AI.MachineLearning.MachineLearningContract`). São referências de plataforma e não provam que a app usa essa API.
- Os nomes públicos servem de referência de interface. O builder escolhe os seus próprios nomes.
