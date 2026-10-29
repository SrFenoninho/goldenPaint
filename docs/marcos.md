# Marcos do golden_paint

Cada critério é testável por um teste automático (T) ou por uma verificação manual com passos fixos (M). Um valor que dependa do Paint 3D fica "a confirmar" até haver spec com EV ou captura em `docs/capturas.md`.

## M1. Tela e ferramentas básicas

1. (M) A aplicação abre uma janela com uma tela branca em Linux e em Windows, compilada pela integração contínua nos dois.
2. (T) Uma tela nova tem as dimensões por omissão. Valor: a confirmar.
3. (T) O zoom muda a escala de visualização sem alterar os pixéis do documento. Limites mínimo e máximo e passo: a confirmar.
4. (M) O deslocamento move a vista com a roda, com barras e com arrasto. O documento não muda.
5. (T) Um traço do pincel simples entre dois pontos pinta os pixéis do segmento com a cor e a espessura escolhidas, e não pinta fora da envolvente do traço.
6. (T) A borracha repõe os pixéis na cor de fundo da tela (a limpeza para transparente com alfa 0 transita para o M2 com as camadas).
7. (T) O balde preenche a região conexa de cor igual à do ponto clicado, com vizinhança e tolerância a confirmar, e não passa fronteiras de outra cor.
8. (T) O conta-gotas devolve a cor RGBA exata do pixel clicado e torna-a a cor ativa.
9. (T) Desfazer repõe o documento, byte a byte, no estado anterior a cada operação. Refazer volta ao estado seguinte. Uma operação nova limpa o refazer. Profundidade: a confirmar.
10. (T) Abrir e guardar PNG preserva os pixéis e a alfa em ida e volta.
11. (T) Guardar JPG produz um ficheiro que um descodificador externo abre com as mesmas dimensões. Abrir JPG dá as mesmas dimensões e cores dentro da tolerância de compressão.
12. (T) `libgolden` compila e passa os testes sem Qt instalado.

## M2. Camadas (Fechado)

Marco concluído e validado em 2026-10-25 com a etiqueta `m2`. Todos os critérios automatizados com 100 % de aprovação em compilações de depuração e de lançamento.

| Critério | Descrição | Estado | Teste de cobertura |
| --- | --- | --- | --- |
| 1 | Criar camada acima da ativa, transparente, teto de 1 GiB e limite de 64 camadas | Fechado (T) | `tests/test_layers.cpp` |
| 2 | Apagar remove camada ativa; documento mantém sempre pelo menos uma camada | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 3 | Reordenar altera ordem de composição e resultado composto | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 4 | Camada invisível não contribui para o resultado composto | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 5 | Opacidade multiplica canal alfa na composição (0 a 100 %) | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 6 | Seis modos de mistura suportados conformes com fórmulas de referência | Fechado (T) | `tests/test_layers.cpp` |
| 7 | Fundir camada com a inferior preserva resultado composto anterior | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 8 | Guardar e abrir .ora preserva atributos, píxeis e mimetype não comprimido | Fechado (T) | `tests/test_ora_io.cpp`, `tests/test_app_offscreen.cpp` |
| 9 | Validador independente Python valida conformidade formal e leitura externa | Fechado (T) | `tests/test_ora_cross.cpp`, `tests/test_ora_hostile.cpp`, `tools/ora_check.py`, `tools/ora_make.py` |
| 10 | Desfazer e refazer cobrem todas as operações de camada | Fechado (T) | `tests/test_undo.cpp`, `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 11 | Borracha apaga para transparente (alfa 0); primeira camada é branca e opaca | Fechado (T) | `tests/test_eraser.cpp`, `tests/test_layers.cpp` |
| 12 | Balde preenche camada ativa e conta-gotas recolhe da composição visível | Fechado (T) | `tests/test_flood_fill.cpp`, `tests/test_eyedropper.cpp` |
| 13 | Testes automatizados com macro CHECK e eventos reais, 100 % aprovados | Fechado (T) | 16 suítes em `tests/`, eventos reais em interface |
| 14 | Composição em cache atualiza incrementalmente por região | Fechado (T) | `tests/test_layers.cpp` |

Critérios em falta transferidos para M3: nenhum.

## M3. Aspeto e ferramentas do Paint 3D

O marco M3 divide-se em quatro sub-marcos ordenados por valor para o utilizador:

### M3a. Pincéis do original (Fundido sob etiqueta m3a)
1. (T) Implementação na `libgolden` dos oito tipos de pincel adicionais (Marcador, Caneta de caligrafia, Pincel a óleo, Aguarela, Caneta de píxel, Lápis de grafite, Giz de cera e Aerógrafo) com algoritmo aproximado aos ícones e definições visíveis de espessura e opacidade.
2. (T) Integração da grelha de 10 ferramentas de arte e parâmetros no painel QML com eventos reais.

Notas de validação e estado de M3a:
- ci-01: o YAML não foi validado (o PyYAML não estava instalado e o verifier só contou linhas), e os nomes dos pacotes e as opções do Qt no Windows não foram testados. Estado: "por verificar no GitHub".
- Bateria de 25 mutações: executada em árvore de trabalho isolada com o resumo final `Total: 25 | Mortas: 25 | Sobreviventes: 0 | Erros: 0`.
- Valores esperados: os testes que fixam píxeis do aerógrafo foram tirados da saída do código. Estado: a recalcular a partir da regra na tarefa m3a-fix.

### M3b. Seleção, recorte e tela (Fundido sob etiqueta m3b)
3. (T) Transformações da tela: rotação em 90 graus (horária e anti-horária), espelhamento horizontal/vertical e fundo transparente da tela (`m3b-01`), com histórico reversível.
4. (T) Ferramenta de seleção retangular: recorte, cópia, colagem, exclusão e translação de blocos de píxeis na camada ativa (`m3b-02`), com comandos granulares de anulação. (Laço livre diferido para fase posterior).
5. (T) Recorte interativo de tela com máscara envolvente e alças (`m3b-03`, reservado para depois da v0.1).

### Decisões de âmbito para a versão v0.1 (Concluída sob etiqueta v0.1)
A versão de lançamento v0.1 concentra o núcleo funcional essencial do editor 2D:
- Tarefas concluídas e verificadas na v0.1: `m3a-fix`, `m3b-01`, `m3b-02`, zoom (`zoom-01`), ícones (`icones-01`), motor de pincéis (`pinceis-01`), correções de integração (`v01-fix`) e ferramenta de texto 2D (`m3c-01`).
- Motor de pincéis: adoção da biblioteca `libmypaint` (licença ISC) com predefinições livres `mypaint-brushes` (licença CC0) ativas por omissão em `GoldenCanvasItem`. A engenharia reversa e reconstituição fiel dos shaders de depósito do Paint 3D fica diferida para afinação futura.
- Ícones de interface: adoção da biblioteca Phosphor Icons (licença MIT) integrada como fonte TrueType (TTF) em toda a barra superior e grelha de pincéis. Os ícones Fluent da Microsoft ficam permanentemente excluídos para assegurar independência limpa.

### M3c. Texto, formas 2D e autocolantes
6. (T) Inserção e rasterização de texto bidimensional na camada ativa, com seleção de fonte, tamanho, estilos (negrito, itálico, sublinhado), alinhamento e cor (`m3c-01`, concluído em `tests/test_text_tool.cpp`).
7. (T) Desenho de linhas (retas e curvas de 3/4 pontos) e figuras geométricas planas com opções de contorno e preenchimento.
8. (T) Aplicação de autocolantes e texturas 2D livres de direitos com manipulador de escala e rotação, e inserção de imagens externas.

### M3d. Efeitos e polimento
9. (T) Filtros cromáticos bidimensionais: grelha de 16 tonalidades predefinidas e deslizador de intensidade (0 a 100 %).
10. (M) Navegação completa por separadores superiores no cabeçalho e verificação estrita de ausência de assets da Microsoft.

## M4. Empacotamento

1. (M) Um Flatpak instala e abre a aplicação num sistema limpo.
2. (M) Um instalador Windows instala, abre e desinstala a aplicação.
3. (M) A licença do projeto está escolhida, com aconselhamento jurídico, e consta do repositório e dos pacotes.
4. (M) O repositório público só contém `specs/`, `src/`, `tests/`, `docs/` e `tools/`.
5. (T) A integração contínua produz os dois pacotes a partir de uma etiqueta.

## Depois

Funcionalidades novas, sem prazo. Cada uma entra com critérios próprios antes de ser implementada.
