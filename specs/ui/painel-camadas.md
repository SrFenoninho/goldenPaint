# Painel de camadas e composição

Especificação da interface de gestão de camadas e do indicador visual de transparência do golden_paint.

## Finalidade

Fornecer ao utilizador o controlo integral sobre a pilha de camadas do documento bidimensional: criação, organização, visibilidade, opacidade, modos de mistura, fusão e navegação, bem como a representação visual de áreas transparentes. O Paint 3D original não possui suporte a camadas; por conseguinte, este desenho é original do golden_paint, harmonizado com a identidade visual da aplicação.

## Marco

Marco M2 para a introdução da interface de camadas e indicador de transparência na tela.

## Proporções medidas

Referência: janela padrão de 1920 por 1080 píxeis.

1. **Painel lateral de camadas:**
   - Largura: 320 píxeis (16,67 % da largura da janela).
   - Altura: 100 % da área útil abaixo do cabeçalho superior.
   - Posicionamento: coluna lateral direita (acessível através do separador "Camadas" ou painel flutuante/acoplável).
   - Cor de fundo: cinzento suave `#F0F2F3`, com separador fino cinzento `#D0D3D4`.
2. **Lista de camadas:**
   - Ocupa a secção central do painel com rolamento vertical.
   - Altura de cada item de camada: 60 píxeis.
   - Miniatura da camada: quadrado de 48 por 48 píxeis centrado verticalmente no item, com bordadura subtil de 1 píxel e fundo axadrezado interior.
3. **Controlos superiores de propriedades da camada ativa:**
   - Altura total do bloco superior: cerca de 90 píxeis.
   - Caixa de seleção de modo de mistura com largura de 100 % da área útil interior.
   - Deslizador horizontal de opacidade com indicador numérico de 0 a 100 %.
4. **Barra inferior de ferramentas de camada:**
   - Altura: 50 píxeis no rodapé do painel.
   - Disposição em linha com botões quadrados de 36 por 36 píxeis:
     - Adicionar nova camada (+).
     - Subir camada ativa (seta acima).
     - Descer camada ativa (seta abaixo).
     - Duplicar camada ativa.
     - Fundir camada ativa com a imediatamente inferior.
     - Eliminar camada ativa (desativado quando existe apenas uma camada).

## Componentes por ordem

1. **Item de camada na lista:**
   - Apresenta da esquerda para a direita:
     - Botão de olho para alternar visibilidade (visível ou oculta).
     - Miniatura atualizada da camada.
     - Nome textual da camada (clique duplo ativa o modo de edição em linha para renomeação).
   - O clique no item torna-o a camada ativa de desenho e atualiza os controlos de propriedades.
   - A camada ativa é salientada com um fundo azul suave `#D8E6F3` e uma barra lateral de destaque.
2. **Padrão axadrezado de transparência na tela:**
   - Nas áreas onde o canal alfa da composição final é inferior a 255, a tela apresenta um padrão axadrezado de verificação regular, constituído por quadrados alternados de 16 por 16 píxeis entre branco `#FFFFFF` e cinzento neutro `#E4E6E8`.
3. **Regras operacionais:**
   - O documento dispõe sempre de pelo menos uma camada ativa. A tentativa de eliminar a única camada existente é impedida.
   - Criar uma nova camada coloca-a diretamente acima da camada ativa no momento.
   - Fundir uma camada combina os seus píxeis com a camada logo abaixo de acordo com o seu modo de mistura e opacidade, removendo a camada superior.
   - Todas as ferramentas de desenho atuam diretamente e em exclusivo sobre a camada ativa selecionada.
   - Se a camada ativa estiver escondida, as ferramentas não pintam, a tela exibe o cursor de proibido e a interface mostra a indicação curta "Camada oculta".
   - A primeira camada de um documento novo é branca e opaca. A borracha apaga sempre para transparente (canal alfa 0), em qualquer camada e qualquer posição.
   - A amostragem da composição pelo balde de preenchimento fica registada como funcionalidade para Depois.

## Estados visíveis

- **Camada única:** botão de eliminar camada desativado visualmente.
- **Camada oculta:** ícone de olho riscado ou atenuado, e miniatura semitransparente.
- **Camada ativa escondida:** cursor de proibido na tela e etiqueta informativa breve.
- **Renomeação ativa:** campo de texto de edição aberto com moldura de foco azul.

## Comportamento observado

- Clicar no botão (+) cria imediatamente uma camada vazia e transparente sobre a ativa.
- Clicar no olho oculta ou reexibe a camada na tela em tempo real.
- Arrastar o deslizador de opacidade modula a intensidade visual da camada composta.
- Tentar desenhar numa camada com visibilidade desligada não altera píxeis e sinaliza proibição.

## Critérios de aceitação

1. (T) O painel de camadas lista todas as camadas existentes pela ordem correta (topo da lista corresponde ao topo da pilha de composição).
2. (T) A alteração da visibilidade (olho) oculta imediatamente a camada correspondente na renderização da tela.
3. (T) O deslizador de opacidade modula o valor entre 0 % e 100 %, refletindo-se na composição visual.
4. (T) Clicar no botão de apagar quando há mais de uma camada remove a camada ativa e seleciona a adjacente.
5. (T) O botão de apagar fica desativado ou rejeita a operação quando existe apenas uma camada única.
6. (M) A tela apresenta o padrão de xadrez regular sob os traços translúcidos ou transparentes.
7. (M) O clique duplo sobre o nome da camada abre a edição de texto e premir Enter confirma o novo nome.
