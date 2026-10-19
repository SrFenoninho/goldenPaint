# ADR 0004: Armazenamento contíguo por camada, regra de teto de memória e limite de camadas

## Estado

Aprovado.

## Contexto

Um editor com camadas necessita de gerir a memória de píxeis de cada camada de modo a garantir desenho e composição em tempo real sem latência percetível, com previsibilidade estrita de consumo num sistema com 7,5 GiB de memória física total.

## Alternativas avaliadas

1. **Mosaicos esparsos (tiling de 256 por 256 píxeis):**
   - Vantagem: economiza memória em áreas não pintadas.
   - Desvantagem: elevada sobrecarga algorítmica no traçado contínuo do pincel, fragmentação e interpolação nas fronteiras dos blocos, e conversão morosa na exportação de imagens planas.
   - Decisão: reservado como otimização futura caso venham a ser suportadas telas gigantes (superiores a 4000 por 4000) em marcos posteriores.

2. **Buffer contíguo por camada (matriz densa de largura por altura):**
   - Vantagem: acesso sequencial à memória em linha com máxima eficiência da cache da CPU, vetorização direta do algoritmo de mistura, simplificação do motor de desenho e interoperabilidade natural com os ficheiros PNG do OpenRaster.
   - Razão da escolha para o Marco M2: proporciona máxima fluidez na edição interativa e simplicidade estrutural no núcleo `libgolden`, contendo o consumo através de um teto de memória rigoroso.

## Medição e regra de memória

- **Medição do píxel:**
  - Formato RGBA32 (4 bytes por píxel).
  - Tela de 4000 por 4000 píxeis: `4000 * 4000 * 4 = 64 000 000` bytes (64 MB decimais, 61,04 MiB binários) por camada.
  - A isto somam-se o buffer da composição visível (64 MB) e o orçamento do histórico de anulação (256 MB por omissão).
- **Regra de teto de memória das camadas:**
  - O total de memória alocada para os píxeis da totalidade das camadas do documento está limitado por omissão a **1 GiB** (`1 073 741 824` bytes), configurável pelo utilizador.
  - O número máximo de camadas admissível resulta dinamicamente das dimensões da tela:
    `limite_camadas = max(1, floor(teto_memoria / (largura * altura * 4)))`.
  - Fixa-se simultaneamente um **máximo absoluto de 64 camadas**, mesmo para telas de dimensões reduzidas onde o teto de 1 GiB permitiria centenas de camadas.

## Cenários de dimensionamento medidos

1. **Tela máxima de 4000 por 4000 píxeis:**
   - 1 camada: 64 000 000 bytes (~61,04 MiB).
   - 16 camadas: `16 * 64 000 000 = 1 024 000 000` bytes (~976,56 MiB), cabendo no teto de 1 GiB.
   - 17 camadas: `17 * 64 000 000 = 1 088 000 000` bytes (~1,013 GiB), excedendo o teto de 1 GiB.
2. **Tela padrão de 1920 por 1080 píxeis:**
   - 1 camada: `1920 * 1080 * 4 = 8 294 400` bytes (~7,91 MiB).
   - O teto de 1 GiB permitiria 129 camadas, operando aqui o **máximo absoluto de 64 camadas** (~506 MiB).
3. **Tela de 800 por 600 píxeis:**
   - 1 camada: `800 * 600 * 4 = 1 920 000` bytes (~1,83 MiB).
   - Limitada ao máximo absoluto de 64 camadas (~117 MiB).

## Casos limite obrigatórios

1. **Tela 4000 por 4000 no teto exato:** alocar e gerir 16 camadas é permitido e validado sem erro.
2. **Tela 4000 por 4000 no teto mais uma camada:** a tentativa de criar a 17.ª camada é rejeitada imediatamente antes de qualquer alocação de memória, com a mensagem clara "Limite de memória de camadas atingido (1 GiB)".
3. **Duplicar a última camada permitida:** quando a pilha atinge o limite dinâmico de memória ou o máximo absoluto de 64 camadas, a operação de duplicação é recusada sem alocar píxeis nem modificar a pilha.
4. **Abrir ficheiro .ora que declara camadas a mais:** se a leitura do manifesto `stack.xml` indicar um número de camadas cuja soma de memória excede o teto de 1 GiB, o processo de abertura aborta o carregamento com erro descritivo antes de alocar memória excessiva.
5. **Redimensionar a tela com camadas existentes:** se o novo tamanho multiplicado pelo número de camadas ativas ultrapassar o teto de 1 GiB, o redimensionamento é rejeitado, preservando intactos o tamanho da tela e as camadas em memória.

## Decisão

1. Adotar buffers lineares contíguos densos por camada no Marco M2.
2. Aplicar a regra de teto de memória de 1 GiB por omissão para as camadas, com máximo absoluto de 64 camadas.
3. Recusar antecipadamente qualquer operação que viole o teto sem alocação parcial de memória.

## Consequências

- Desempenho máximo e determinístico na renderização e na composição em tempo real.
- Consumo global do processo (camadas, composição, histórico e interface) rigidamente limitado e compatível com máquinas de 7,5 GiB.
