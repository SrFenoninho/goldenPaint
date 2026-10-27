# Tarefa Ícones-01: Integração da biblioteca de ícones Phosphor via fonte TrueType

Tarefa do marco v0.1 para conferir acabamento gráfico coeso e independente ao `golden_paint`. Substitui caracteres unicode provisórios e botões em texto por ícones consistentes da família Phosphor Icons (licença MIT), integrados através de fonte TrueType (TTF) sem introduzir novos módulos de extensão do Qt.

## 1. Âmbito da tarefa

- **Inclusão do ficheiro de fonte TrueType e licenciamento:**
  - Inclusão da fonte TrueType `Phosphor.ttf` (ou versão regular / negrito) nos recursos embutidos da aplicação (`src/app/qml.qrc` ou pasta de recursos da interface).
  - Inclusão do ficheiro `LICENSE` da biblioteca Phosphor colocado diretamente ao lado do ficheiro de fonte.
  - Criação ou atualização do ficheiro `THIRD_PARTY` na raiz do repositório identificando o asset, o autor, a versão e a licença MIT.
  - Exclusão absoluta de qualquer fonte ou ícone da biblioteca Fluent Icons ou de marcas registadas da Microsoft.
- **Substituição de glifos textuais em toda a interface gráfica:**
  - Desfazer e refazer: substituição de `↺` e `↻` pelos ícones formais de seta circular.
  - Espelhamento e rotação: substituição de `⇄` e `⇅` por ícones de inversão horizontal e vertical.
  - Gestão de camadas: substituição de `▲` (subir), `▼` (descer), `⧉` (duplicar), `⤓` (fundir) e `🗑` (eliminar) pelos respetivos glifos da fonte Phosphor.
  - Controlo de ampliação: substituição de `+` e `-` por ícones de lupa ou incremento de zoom.
  - Botões de seleção e ferramentas de desenho: associação de ícones identificadores para cada uma das ferramentas.
- **Integração limpa sem módulos Qt adicionais:**
  - Carregamento da fonte realizado exclusivamente através do componente padrão `FontLoader` do QML (`source: "qrc:/assets/Phosphor.ttf"`).
  - Atribuição dos glifos através dos respetivos códigos Unicode definidos pelo mapa da fonte Phosphor.
  - Não são introduzidas dependências de bibliotecas de renderização vetorial nem plugins nativos adicionais.
- **Teste de cobertura de ícones:**
  - Implementação de um teste automatizado de interface que percorre recursivamente todos os botões (`Button`, `ToolButton`, seletores de ferramentas e controlos de camadas) e verifica se cada um possui um glifo válido e não nulo.

## 2. Casos limite obrigatórios

1. **Carregamento da fonte no arranque:** o `FontLoader` assegura que a fonte está disponível antes da primeira apresentação da interface, sem saltos visuais ou apresentação de caracteres desconhecidos (`□`).
2. **Dimensionamento em monitores de alta densidade (HiDPI):** os glifos escalam perfeitamente sem distorção nem desfoque por serem vetores TrueType nativos.
3. **Botão sem glifo:** caso um novo botão seja criado sem ícone definido, o teste de verificação de interface falha imediatamente apontando o identificador do botão omisso.

## 3. Critérios de aceitação testáveis

1. (T) O ficheiro de fonte TrueType do Phosphor está presente na árvore do projeto acompanhado do seu ficheiro `LICENSE` e referenciado em `THIRD_PARTY`.
2. (T) A interface QML utiliza a fonte via `FontLoader` sem qualquer dependência ou módulo C++ adicional do Qt.
3. (T) Todos os caracteres provisórios (`↺`, `↻`, `⇄`, `⇅`, `▲`, `▼`, `⧉`, `⤓`, `🗑`, `+`, `-`) foram integralmente substituídos por códigos da fonte Phosphor.
4. (T) Um teste automatizado em `tests/` percorre a hierarquia de botões de `Main.qml` e falha se algum botão apresentar ícone vazio ou inválido.

## 4. O que não faz parte desta tarefa

- Animações complexas de transição entre ícones.
- Modificação de ícones da bandeja de sistema do sistema operativo.
