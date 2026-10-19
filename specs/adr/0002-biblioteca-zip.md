# ADR 0002: Escolha da biblioteca libzip para manipulacao de ficheiros OpenRaster (.ora)

## Estado

Aprovado.

## Contexto

O formato OpenRaster (`.ora`) baseia-se num contentor em formato ZIP. A sua especificacao formal exige que a primeira entrada do arquivo seja o ficheiro `mimetype`, contendo a cadeia `image/openraster`, gravado obrigatoriamente sem compressao (modo direto / stored), sem cabeçalho extra e com dimensao fixa, permitindo que ferramentas e identificadores de tipo MIME verifiquem a assinatura no deslocamento 30 do ficheiro sem descompressao.

A integracao arquitetural do projeto divide-se em:
1. `libgolden`: nucleo em C++20 puro, sem qualquer ligacao ao Qt.
2. Camada da aplicacao (`src/app/`): interface Qt 6 e coordenacao de ficheiros.

## Alternativas avaliadas

1. **zlib / zlib-ng:** Fornece apenas o algoritmo de compressao DEFLATE em blocos brutos de memoria, sem gestao de pastas, cabecalhos ou estrutura de contentores ZIP.
2. **minizip:** API em C com variantes divergentes e documentacao inconsistente.
3. **libarchive:** Vocacionada primariamente para fluxos continuos (streaming), sendo excessivamente pesada e complexa para garantir a gravacao estrita da entrada `mimetype` como primeiro membro nao comprimido.
4. **QZipWriter / QZipReader (Qt):** Encontram-se na API privada de GUI do Qt (`QtGui/private/qzipreader_p.h`), sujeitos a instabilidade entre versoes menores de Qt e violam a independencia do nucleo se integrados na persistencia.
5. **libzip:** Biblioteca padrao de referencia em C para manipulacao de arquivos ZIP. Permite definir explicitamente o metodo de armazenamento por ficheiro (`ZIP_CM_STORE`), controlar a ordem dos ficheiros arquivados, e esta presente nos repositorios de distribuicoes Linux e em gestores de pacotes Windows.

## Decisao

Adotar a **libzip** como dependencia de sistema para leitura e escrita de ficheiros `.ora`.

No Arch Linux, caso nao se encontre instalada:
```bash
sudo pacman -S libzip
```

No CMake, a biblioteca e detetada atraves de `find_package(libzip REQUIRED)` ou `pkg_check_modules(LIBZIP REQUIRED libzip)`.

## Consequencias

- A leitura e escrita do formato `.ora` segue rigorosamente a especificacao publica, garantindo que `mimetype` e o primeiro elemento sem compressao.
- A biblioteca e estavel, rapida e independente da infraestrutura grafica Qt.
