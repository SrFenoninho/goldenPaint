# golden_paint

Editor de imagem e cenas 3D de código aberto para Linux e Windows. Recria o Paint 3D com código novo: as mesmas ferramentas e o mesmo fluxo de trabalho, medidos no original por engenharia reversa e por observação do comportamento, sem copiar código, assets nem texto da Microsoft.

## O que muda face ao Paint 3D

- **Camadas.** O Paint 3D não as tem. O golden_paint trata o documento como uma pilha de camadas: raster (mosaicos de 256 pixéis, como no original) e cena 3D. Cada camada tem visibilidade, opacidade, modo de mistura e ordem.
- **O 3D mantém-se.**

## Fora de âmbito

- Ler ou escrever projetos do Paint 3D. Pode haver leitura de estrutura mais tarde, só se for pedida.
- Serviços online da Microsoft, início de sessão e telemetria.
- A marca "Paint 3D" no nome, logótipo ou textos do produto.

## Tecnologia

C++20, Qt 6 (QML e Qt Quick 3D), CMake. O núcleo (`libgolden`, namespace `golden`) não depende do Qt. Linux e Windows desde o início, com compilação nos dois em integração contínua.

## Documento

Formato nativo OpenRaster (`.ora`) com a cena 3D em GLB dentro do zip (confirmar a especificação). Exportação: PNG, JPG, GLB e 3MF. FBX depende de uma decisão registada.

## Engenharia reversa

O produto manda. Cada funcionalidade gera uma pergunta pequena ao analista, só sobre o que é específico do Paint 3D: constantes, algoritmos e limites. O resto vem de especificações públicas e da observação do comportamento. A interface vem de capturas de ecrã feitas no Windows pela responsável do projeto.

## Marcos

- **M1.** Janela, tela 2D, pincel básico, borracha, balde, conta-gotas, desfazer e refazer, abrir e guardar PNG e JPG.
- **M2.** Camadas: criar, apagar, ordenar, visibilidade, opacidade, modos de mistura, fundir, guardar e abrir em `.ora`.
- **M3.** Ferramentas 2D do Paint 3D: pincéis do original, seleção, Magic Select, texto, stickers 2D, efeitos. Interface ao estilo do original, com assets próprios.
- **M4.** Cena 3D como camada: importar e exportar GLB e 3MF, câmara orbital, formas, manipulador, stickers 3D, doodle 3D, texto 3D, iluminação.
- **M5.** Empacotamento: Flatpak e instalador Windows, licença, publicação.

## Publicação

O repositório público contém `specs/`, `src/`, `tests/`, `docs/` e `tools/`. Nunca `analysis/`, `work/`, `input/` nem `tests/golden/`.