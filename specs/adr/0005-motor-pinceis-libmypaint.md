# ADR 0005: Adoção da biblioteca libmypaint como motor de traço e pincéis

## Estado

Aprovado.

## Contexto

A versão v0.1 do `golden_paint` requer suporte a oito tipos de pincel expressivos (Marcador, Caligrafia, Pincel a óleo, Aguarela, Caneta de píxel, Lápis de grafite, Giz de cera e Aerógrafo), além da borracha.
A reconstituição exata dos shaders de depósito de tinta (Deposit*) e do mapa de relevo tridimensional (`BrushBump64.png`) por engenharia reversa do código nativo (`FreshPaint.Model.CX.dll`) exige desmontagem profunda de bytecode DXBC e implementação de pipelines gráficos específicos, tarefa com horizonte longo que atrasaria a entrega da versão inicial.

A biblioteca `libmypaint` (o motor de pincéis desacoplado do MyPaint) é o padrão de código aberto adotado em editores gráficos como GIMP e MyPaint, oferecendo dinâmica de traço em curvas, controlo de pressão e simulação de secagem e dispersão.
As predefinições de pincel vêm do pacote livre `mypaint-brushes`, distribuído sob dedicação ao domínio público (Creative Commons Zero, CC0).

## Alternativas avaliadas

1. **Desenvolvimento interno em CPU (`libgolden`):** Algoritmos geométricos básicos de interpolação e dispersão (como o implementado na etapa preliminar M3a). Vantagem de ausência de dependências externas, mas desvantagem de exigir esforço contínuo para atingir a expressividade natural e a textura de pincéis artísticos.
2. **Engenharia reversa imediata dos shaders DXBC do Paint 3D:** Desmontagem via `vkd3d-compiler` e recriação em shaders Vulkan/OpenGL. Fica diferida como trabalho de afinação para fases futuras.
3. **libmypaint (ISC):** Biblioteca estável em C, madura e amplamente testada, que abstrai a física de pincéis e opera sobre superfícies de píxeis definidas pelo utilizador através de callbacks (`MyPaintSurface`).

## Confirmação de pacotes e licenças em fontes oficiais

As versões e licenças foram aferidas nos repositórios oficiais:

1. **Arch Linux:**
   - `libmypaint`: versão 1.6.1-2, licença ISC, repositório extra (URL: https://archlinux.org/packages/extra/x86_64/libmypaint/).
   - `json-c`: versão 0.19-1, licença MIT, repositório core (URL: https://archlinux.org/packages/core/x86_64/json-c/).
2. **Ubuntu 24.04 LTS (Noble Numbat):**
   - `json-c` (`libjson-c-dev`): versão 0.17-1build1, licença MIT, repositório main (URL: https://packages.ubuntu.com/noble/libjson-c-dev).
   - `libmypaint`: **DESCONHECIDO** nos repositórios nativos principais do Ubuntu 24.04 (esteve presente no Ubuntu 22.04 Jammy com a versão 1.6.0-1 em universe; no 24.04 carece de compilação via código-fonte, submódulo ou repositório PPA dedicado).
3. **vcpkg (Windows e multiplataforma):**
   - `libmypaint`: versão 1.6.1#3, licença ISC (URL: https://vcpkg.io/en/package/libmypaint).
   - `json-c`: versão 0.19-20260627#1, licença MIT (URL: https://vcpkg.io/en/package/json-c).

## Decisão

Adotar a **libmypaint** (licença ISC) com as predefinições de **mypaint-brushes** (licença CC0) como o motor padrão de desenho de pincéis para a versão v0.1.
A engenharia reversa dos shaders de depósito de tinta originais do Paint 3D permanece agendada para afinação posterior.

## Arquitetura de integração

1. **Superfície personalizada `MyPaintSurface`:**
   - A `libmypaint` atua através de uma estrutura `MyPaintSurface` que delega as operações de desenho e leitura de píxeis em memória.
   - Implementa-se um adaptador C sobre `golden::Canvas` que converte os passos de pintura em modificações diretas no buffer contíguo de píxeis RGBA32.
2. **Independência estrita da `libgolden`:**
   - A biblioteca `libgolden` continua em C++20 puro sem qualquer inclusão de cabeçalhos ou tipos do Qt.
   - A dependência em `libmypaint` e `json-c` é encapsulada na implementação da classe `Brush` ou de um módulo `MyPaintEngine`.
3. **Impacto na integração contínua (CI) e no Windows:**
   - No Windows, a instalação é realizada via `vcpkg install libmypaint json-c`.
   - Como a porta `libmypaint` no vcpkg declara dependências em `glib` e `json-c`, a configuração do CMake para Windows deve assegurar a inclusão dos diretórios de cabeçalhos e ficheiros `.lib` fornecidos pelo manifesto do vcpkg.
   - No Ubuntu, o fluxo de CI deve compilar a biblioteca a partir do código-fonte ou incluir um alvo com compilação estática dos ficheiros essenciais da `brushlib`.

## Consequências

- **Positivas:** Pincéis com qualidade profissional imediata, dinâmica de pressão e opacidade, vasta biblioteca de predefinições CC0 e separação limpa de arquitetura.
- **Negativas:** Dependência externa adicional que exige cuidados de empacotamento no Ubuntu 24.04 e no Windows via vcpkg.
