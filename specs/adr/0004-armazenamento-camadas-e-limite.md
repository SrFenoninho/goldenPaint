# ADR 0004: Armazenamento contiguo por camada, analise de memoria e limite de camadas

## Estado

Aprovado.

## Contexto

Um editor com camadas necessita de gerir a memoria de pixeis de cada camada de modo a garantir desenho em tempo real sem latencia percetivel, mantendo a simplicidade da arquitetura e limites de memoria previsiveis.

## Alternativas avaliadas

1. **Mosaicos esparsos (tiling de 256 por 256 pixeis):**
   - Vantagem: economiza memoria em areas transparentes onde nada foi pintado.
   - Desvantagem: enorme complexidade no nucleo de desenho (pesquisa em tabelas hash de blocos, fragmentacao de segmentos e tracos continuos de pincel, recombinacao de margens e descontinuidade no historico de pixeis).

2. **Buffer contiguo por camada (matriz densa de largura por altura):**
   - Vantagem: acesso linear a memoria com maxima eficiencia de cache da CPU, simplificacao extrema de todas as ferramentas de desenho e composicao vetorial/SIMD trivial.
   - Desvantagem: aloca a totalidade da area mesmo em regioes vazias.

## Analise de memoria para dimensao maxima de 4000 por 4000 pixeis

- **Uma camada de 4000 por 4000:**
  - `4000 * 4000 = 16 000 000` pixeis.
  - Formato RGBA32 (4 bytes por pixel): `16 000 000 * 4 = 64 000 000` bytes (aprox. 61,04 MiB).
- **Cenario com 20 camadas ativas:**
  - `20 * 64 000 000 = 1 280 000 000` bytes (aprox. 1,192 GiB).
  - Acrescentando o buffer de saida da composicao composta final (64 MB), o total de memoria util ronda os **1,34 GB**.
- Em sistemas operativos modernos de 64 bits (com 4 GB a 16 GB de memoria principal), 1,3 GB e um consumo compativel e previsivel, tornando os mosaicos uma complexidade desnecessaria nesta fase (conforme principio YAGNI).

## Decisao

1. **Armazenamento:**
   - Cada camada e armazenada como um **buffer linear contiguo** de dimensoes iguais as do documento (`largura * altura * 4` bytes).
2. **Limite de camadas:**
   - Fixa-se o **limite maximo de 32 camadas** ativas por documento.
   - Para o tamanho padrao da tela (cerca de 800 por 600 pixeis, aprox. 1,9 MB por camada), 32 camadas ocupam apenas 60 MB.
   - No tamanho maximo de 4000 por 4000, 32 camadas representam um teto maximo previsivel de aproximadamente 2,05 GB.
   - A tentativa de criar mais de 32 camadas e rejeitada pela interface e pelo nucleo com mensagem informativa.

## Consequencias

- Desempenho maximo de desenho e composicao direta de memoria sem custos de indirecao.
- Previsibilidade no consumo de recursos sem fragmentacao de memoria.
