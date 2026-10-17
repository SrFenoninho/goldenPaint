# Marcas de âmbito dos tipos

Cada tipo de `specs/` traz uma marca: `núcleo`, `UI` ou `fora de âmbito`. A marca decide se o builder implementa o tipo, se o reescreve em QML ou outro controlador, ou se não o implementa.

O critério é este, e é o mesmo nas cinco specs de API.

## `núcleo`

O tipo modela comportamento que a aplicação Linux precisa de reproduzir. Entra aqui o estado da cena, as ferramentas de pintura e de manipulação, a câmara orbital, a leitura e escrita de ficheiros, a exportação, o desfazer e o refazer, os tipos que atravessam a fronteira entre motor e interface, e os utilitários de que o núcleo depende.

O teste é se uma regra observável na assinatura depende do tipo. Uma classe que guarda estado que o motor consulta, ou que o utilizador altera e o motor reage, é `núcleo`. Uma classe que só existe para o gerador de apresentação funcionar não é.

## `UI`

O tipo descreve apresentação. Uma página, um painel, um botão, um selector, um gatilho, um conversor de valor, um par de acessibilidade e um `view model` que só serve para alimentar a apresentação entram aqui.

A versão Linux reescreve isto em QML ou noutro controlador. Não se tenta reproduzir a estrutura de propriedades de dependência, que é implementação do gerador de XAML, nem o número de propriedades que um controlo expõe.

Um `view model` com estado que o motor lê é `núcleo`. Um `view model` que só publica propriedades para a interface é `UI`. A marca segue aquilo que o tipo serve, não o namespace onde está.

## `fora de âmbito`

O tipo pertence a uma funcionalidade que a porta Linux não implementa. Entram aqui a telemetria, o início de sessão Microsoft, a comunidade online, os controlos de publicação na loja, a experimentação e a integração com a Store.

Não se reimplementam, não se testam e não se especificam em detalhe. A spec diz o que são e porquê ficam de fora, e chega.

Um tipo gerado pelo compilador herda a marca do tipo que originou a projeção. Quando o tipo declarado é `fora de âmbito`, os seus `__I*` também são.

## Marcas ambíguas

Uma marca que depende de interpretação escreve-se `INFERIDO` e cita as EVs que a sustentam. Se a assinatura não decide, pede-se evidência ao analista em vez de se marcar por posição na hierarquia.

Foi o que aconteceu com `Manipulator3dInteractor` e `LayoutLogger`, marcados `núcleo` por posição e forma, não por comportamento observado. A marca pode mudar quando houver evidência.

## Verificação

```bash
python3 tools/check_type_marks.py .
```

O script descobre o formato de cada spec, conta os tipos declarados e as marcas, e falha se as duas contagens divergirem. Hoje são 1336 tipos declarados e 1336 marcas, com zero em falta.