# golden_paint

Editor de imagem 2D com camadas, de código aberto, para Linux e Windows. Recria a tela 2D do Paint 3D com código novo: as mesmas ferramentas, o mesmo comportamento, o mesmo layout e as mesmas proporções, medidos no original por engenharia reversa e por observação. Depois disso, acrescenta funcionalidades que o Paint 3D não tinha.

Não se copia código, ícones, fontes, stickers nem textos da Microsoft. Esses são próprios ou de licença aberta.

## O que muda face ao Paint 3D

- **Camadas.** O Paint 3D não as tem. O golden_paint trata o documento como uma pilha de camadas raster em buffers contíguos (com mosaicos de 256 píxeis reservados só para se forem precisos mais tarde, em telas gigantes). Cada camada tem visibilidade, opacidade, modo de mistura e ordem.
- **Sem 3D.** Só a tela 2D.

## Fora de âmbito

- O 3D: cena, malhas, GLB, 3MF, manipulador, doodle 3D, texto 3D, iluminação. Talvez no futuro, com decisão registada.
- Ler ou escrever projetos do Paint 3D e o ficheiro `.paint`.
- Serviços online da Microsoft, início de sessão e telemetria.
- A marca "Paint 3D" no nome, logótipo ou textos do produto.

## Tecnologia

C++20, Qt 6 com QML, CMake. O núcleo (`libgolden`, namespace `golden`) não depende do Qt. Linux e Windows desde o início, com compilação nos dois em integração contínua.

## Documento

Formato nativo OpenRaster (`.ora`), com a especificação confirmada antes de escrever o escritor. Exportação: PNG, JPG e `.ora`.

## Engenharia reversa

O produto manda. Cada funcionalidade gera uma pergunta pequena ao analista, só sobre o que é específico do Paint 3D: constantes, algoritmos, limites, ordem e agrupamento das ferramentas. O resto vem de especificações públicas e da observação do comportamento. A interface vem de capturas de ecrã feitas no Windows pela responsável do projeto.

## Marcos

- **M1.** Janela, tela, zoom e deslocamento, pincel simples, borracha, balde, conta-gotas, desfazer e refazer, abrir e guardar PNG e JPG.
- **M2.** Camadas: criar, apagar, ordenar, visibilidade, opacidade, modos de mistura, fundir, guardar e abrir `.ora`.
- **M3.** Aspeto e ferramentas do Paint 3D: pincéis do original (fidelidade visual inicial aproximada, a afinar), seleção, recorte e redimensionar tela, texto, stickers 2D com assets próprios, efeitos, interface ao estilo do original.
- **M4.** Empacotamento: Flatpak e instalador Windows, licença, publicação.
- **Depois.** Funcionalidades novas, sem prazo.

Os critérios de aceitação de cada marco estão em `docs/marcos.md`.

## Publicação

O repositório público contém `specs/`, `src/`, `tests/`, `docs/` e `tools/`. Nunca `analysis/`, `work/`, `input/` nem `tests/golden/`.