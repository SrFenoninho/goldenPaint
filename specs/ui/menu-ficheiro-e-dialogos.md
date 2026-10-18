# Menu principal e diálogos de ficheiro

Especificação do painel de menu da aplicação e dos fluxos de abertura, gravação e exportação de documentos 2D.

## Finalidade

Definir o painel lateral esquerdo do menu principal, as suas entradas de operação sobre ficheiros e a integração com os diálogos nativos do sistema operativo.

## Marco

Marco M1 para Novo, Abrir, Guardar e Guardar como em formatos PNG e JPG; M2 para o formato de camadas OpenRaster (`.ora`).

## Proporções medidas

Referência: janela padrão de 1920 por 1026 píxeis.

1. **Painel de menu lateral esquerdo:**
   - Largura: 400 píxeis (20,83 % da largura da janela).
   - Altura: 1026 píxeis (100 % da altura da janela).
   - Posição horizontal: alinhado à margem esquerda (x=0 a x=400).
   - Cor de fundo: cinzento ardósia escuro `#363941`.
2. **Área residual à direita do menu:**
   - Largura: 1520 píxeis (79,17 % da largura da janela).
   - Apresenta a tela escurecida ou atenuada enquanto o menu está aberto.
3. **Submenu de Guardar como:**
   - Largura equivalente de 400 píxeis na coluna de navegação secundária.

## Componentes por ordem

1. **Botão de regresso:** ícone de seta no topo esquerdo para voltar à área de edição.
2. **Lista vertical de comandos principais:**
   - **Novo:** inicializa uma tela limpa com as dimensões por omissão.
   - **Abrir:** invoca o seletor de ficheiros para carregar imagem ou projeto.
   - **Inserir:** permite importar uma imagem para a camada ou tela ativa.
   - **Guardar:** grava as alterações no ficheiro atual sem abrir diálogo caso o ficheiro já tenha caminho associado.
   - **Guardar como:** abre a seleção de formato de destino.
   - **Imprimir:** encaminha o documento para a impressora do sistema (marcado para Depois).
   - **Definições:** preferências da aplicação.
3. **Opções de Guardar como (para o âmbito 2D):**
   - **Imagem 2D:** exportação direta em PNG ou JPG.
   - **Projeto de camadas:** gravação no formato OpenRaster (`.ora`).
   - Opções 3D (Modelos 3D) do original: marcadas como fora de âmbito.
4. **Diálogos de ficheiro:**
   - Utilização dos diálogos de sistema padrão da plataforma para seleção de pastas e nomes de ficheiro.

## Estados visíveis

- **Menu fechado:** a barra superior apresenta o botão "Menu" no canto esquerdo e a tela ocupa a vista normal.
- **Menu aberto:** o painel lateral esquerdo sobrepõe a tela, o botão de regresso fica visível no topo e os itens da lista mostram realce ao passar o ponteiro do rato.
- **Guardar como ativo:** apresenta os cartões de seleção de tipo de ficheiro (Imagem versus Projeto com camadas).

## Comportamento observado

- Clicar no botão "Menu" no cabeçalho abre imediatamente o painel à esquerda com animação suave de deslize.
- Clicar na seta de regresso ou fora do painel fecha o menu e repõe a tela no estado anterior.
- Escolher "Novo" quando existem alterações não gravadas solicita confirmação ao utilizador (Guardar, Não guardar, Cancelar).
- Escolher "Abrir" abre o diálogo nativo do sistema e carrega os pixéis no documento.

## A confirmar

- Comportamento de atalhos globais de teclado (Ctrl+N, Ctrl+O, Ctrl+S) quando o painel de menu se encontra aberto.

## Critérios de aceitação

1. (T) O painel de menu esquerdo ocupa 20,8 % da largura da janela, com tolerância de 1 %.
2. (T) A lista de comandos contém Novo, Abrir, Inserir, Guardar e Guardar como.
3. (T) O comando Novo repõe a tela com fundo branco e dimensões iniciais.
4. (T) O comando Abrir e Guardar invoca o diálogo de ficheiros da plataforma com os filtros PNG, JPG e ORA.
5. (M) A seleção de regresso fecha o painel de menu sem perda de edições na tela.
