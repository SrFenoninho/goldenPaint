# Plano de capturas de ecrã do Paint 3D (2D)

Este documento especifica o catálogo de capturas a recolher no Windows com a aplicação original Paint 3D. As capturas servem para documentar o layout, proporções, estados e comportamento visual da interface 2D.

> **Regra de protocolo clean-room:**
> As imagens capturadas são assets da Microsoft e **nunca entram no repositório git**. Ficam guardadas localmente em `$P3D_GOLDEN/capturas/` (fora do controlo de versões).
> O papel lead analisa essas imagens e escreve especificações em `specs/ui/*.md` em prosa e medidas (posicionamentos, espaçamentos, cores em hexadecimal, tamanhos de letra e fluxos de estado). O builder só consulta essas especificações escritas em prosa, nunca as imagens originais.

---

## 1. Configuração padronizada do ambiente

Para que todas as capturas mantenham proporções diretamente comparáveis:
- **Resolução de ecrã:** 1920 por 1080 píxeis.
- **Escala de DPI do Windows:** exatamente 100 % (sem ampliação de escala do sistema).
- **Tamanho da janela da aplicação:** maximizada a 1920 por 1080 píxeis, ou janela fixa de 1280 por 800 píxeis (indicar qual no registo; recomenda-se 1280 por 800 para interface compacta).
- **Tela de teste para traços de pincel:** largura de 1024 píxeis e altura de 768 píxeis, fundo branco (#FFFFFF).
- **Cor de referência para traços:** azul puro `#0000FF` (ou preto `#000000`), a 100 % de opacidade.

---

## 2. Lista de capturas da interface e painéis

Guardar como PNG de 24 ou 32 bits, sem perda.

| Ficheiro | Elemento a capturar | Descrição do estado |
| --- | --- | --- |
| `01-janela-inicial.png` | Janela completa | Janela recém-aberta com tela vazia branca e separador Pincéis ativo |
| `02-menu-arquivo.png` | Menu principal | Painel lateral esquerdo aberto exibindo Novo, Abrir, Inserir, Guardar |
| `03-dialogo-abrir.png` | Diálogo de ficheiro | Diálogo do sistema para escolha de ficheiro de imagem |
| `04-dialogo-guardar.png` | Diálogo de guardar | Ecrã de opções de gravação de imagem 2D |
| `05-painel-arte.png` | Painel de arte | Barra lateral direita exibindo a grelha de todos os pincéis |
| `06-paleta-cores.png` | Seletor de cores | Grelha de cores predefinidas e botão de adicionar cor personalizada |
| `07-seletor-cor-hsv.png` | Diálogo HSV | Caixa de seleção de cor com círculo cromático e deslizador de brilho |
| `08-painel-formas-2d.png` | Formas 2D | Separador de formas planas, linhas e curvas |
| `09-painel-stickers.png` | Adesivos | Separador com a galeria de stickers 2D e texturas |
| `10-painel-texto.png` | Painel de texto | Separador com comandos de tipografia (família, tamanho, estilos) |
| `11-painel-efeitos.png` | Efeitos | Separador com o disco de filtros e afinação de iluminação |
| `12-painel-tela.png` | Painel de tela | Separador de tela com opções de tamanho, transparência e rotação |
| `13-selecao-retangular.png` | Seleção de caixa | Área delimitada por retângulo e respetivo painel de ações |
| `14-selecao-livre.png` | Seleção por laço | Área delimitada por contorno irregular |
| `15-selecao-magica-etapa1.png` | Seleção mágica | Caixa inicial ao redor de uma figura antes do processamento |
| `16-selecao-magica-etapa2.png` | Seleção mágica | Recorte final com opções de Adicionar e Remover traço |
| `17-recorte-tela.png` | Recorte | Modo de recorte ativo com alças de ajuste nas bordas da tela |
| `18-historico-desfazer.png` | Histórico | Deslizador temporal de histórico expandido no cabeçalho |

---

## 3. Traço de teste padronizado por pincel

Para cada pincel, criar um documento novo de 1024 por 768 píxeis com fundo branco. Realizar em sequência vertical:
1. Linha reta horizontal de cerca de 400 píxeis da esquerda para a direita.
2. Rabisco contínuo em "S" com duas curvas suaves.
3. Repetir nas três espessuras nominais: Fina (deslizador a ~5 %), Média (~25 %) e Grossa (~60 %).
4. Usar a cor azul `#0000FF` a 100 % de opacidade.

| Ficheiro | Pincel testado | Observações |
| --- | --- | --- |
| `traco-01-marcador.png` | Caneta de marcador | Ponta achatada e semitransparência |
| `traco-02-caligrafia.png` | Caneta de caligrafia | Variação de largura conforme a direção |
| `traco-03-oleo.png` | Pincel a óleo | Textura de cerdas e relevo nos limites |
| `traco-04-aguarela.png` | Aguarela | Mancha com borda mais escura e dispersão |
| `traco-05-caneta-pixel.png` | Caneta de píxel | Traço serrilhado sem suavização |
| `traco-06-lapis.png` | Lápis de grafite | Textura granulada irregular |
| `traco-07-borracha.png` | Borracha | Apagar sobre retângulo previamente pintado |
| `traco-08-giz-cera.png` | Giz de cera | Cobertura cerosa rugosa com falhas |
| `traco-09-spray.png` | Aerógrafo / Spray | Dispersão de partículas radiais |
| `traco-10-balde.png` | Balde de tinta | Preenchimento de um quadrado fechado e de tela aberta |

---

## 4. Procedimento de recolha passo a passo

1. No Windows, aceder a **Definições > Sistema > Ecrã** e garantir que a escala está em **100 %**.
2. Abrir a aplicação **Paint 3D**.
3. Ajustar a janela para 1280 por 800 píxeis (ou maximizar em 1920 por 1080).
4. Utilizar a ferramenta de captura do Windows (**Win + Shift + S** ou **Alt + PrintScreen**) para capturar a janela sem perdas.
5. Gravar cada captura como ficheiro `.png` com o nome exato da tabela.
6. Copiar os ficheiros resultantes para a máquina de trabalho, na pasta `$P3D_GOLDEN/capturas/` (caminho: `/home/jonypeperony/Documentos/LinuxPaint3D/golden/capturas/`).
7. Confirmar com `git status` que nenhum ficheiro de imagem foi adicionado ao repositório.

---

## 5. Instruções para execução automatizada (IA do Windows)

Caso seja utilizado um assistente ou script de automação no Windows, fornecer a seguinte instrução:

```text
Por favor, abre a aplicação Paint 3D no Windows 10/11 com a escala do ecrã configurada para 100%.
Para cada item da lista abaixo, ativa o ecrã ou realiza o traço indicado e guarda uma captura de ecrã da janela em formato PNG sem compressão:

1. `01-janela-inicial.png`: Janela aberta com tela em branco.
2. `02-menu-arquivo.png`: Clicar no botão 'Menu' no canto superior esquerdo.
3. `05-painel-arte.png`: Clicar no ícone de pincéis na barra superior.
4. `06-paleta-cores.png`: Área inferior do painel lateral de cores.
5. `07-seletor-cor-hsv.png`: Clicar no botão '+' para adicionar cor personalizada.
6. `08-painel-formas-2d.png`: Clicar no ícone de formas 2D.
7. `09-painel-stickers.png`: Clicar no ícone de adesivos.
8. `10-painel-texto.png`: Clicar no ícone de texto.
9. `11-painel-efeitos.png`: Clicar no ícone de efeitos.
10. `12-painel-tela.png`: Clicar no ícone de tela.
11. `traco-01` a `traco-10`: Numa tela em branco de 1024x768, desenhar para cada um dos 10 pincéis uma linha reta horizontal e uma curva em S, nas espessuras fina, média e grossa com cor azul.

Guarda todos os ficheiros na pasta capturas com os respetivos nomes.
```
