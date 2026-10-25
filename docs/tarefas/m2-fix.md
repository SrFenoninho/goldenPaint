# Tarefa M2-fix: Robustez de gravação, portabilidade de testes e validação sanitizada

Tarefa de consolidação e correção do marco M2. Resolve lacunas de atomicidade na gravação do formato OpenRaster (`.ora`), remove pressupostos de caminhos fixos de sistema nos testes, elimina ferramentas com caminhos pessoais ou ordem invertida, e adiciona validação com sanitizadores de memória e comportamento indefinido.

## 1. Âmbito da tarefa

- **Gravação atómica real de ficheiros `.ora`:**
  - O método de gravação em `ImageIO` escreve primeiramente para um ficheiro temporário gerado no mesmo diretório do destino (com sufixo temporário único).
  - Concluída a escrita e fechado o arquivo ZIP, substitui o ficheiro de destino através de `std::filesystem::rename` (ou `QFile::rename`).
  - É expressamente proibido eliminar o ficheiro de destino antes do sucesso da substituição.
  - Se ocorrer qualquer erro durante a escrita ou no processo de substituição, o ficheiro de destino pré-existente permanece intacto.
- **Portabilidade e autonomia dos testes de ficheiros hostis (`test_ora_hostile`):**
  - Os ficheiros hostis de teste são gerados dinamicamente em tempo de execução numa pasta temporária isolada (`QTemporaryDir`), invocando o gerador em `tools/`.
  - Proibição absoluta de caminhos absolutos fixos como `/tmp`, `/usr/bin/python3` ou `/root`.
  - A deteção do interpretador Python é feita dinamicamente através de `QStandardPaths::findExecutable` procurando `python3` e `python`.
  - Caso nenhum interpretador Python esteja disponível no sistema, o teste salta a execução devolvendo o código de saída 77 e imprimindo mensagem explicativa na saída padrão.
- **Teste de pasta sem permissão de escrita:**
  - O teste cria uma pasta temporária dedicada, revoga as suas permissões de escrita em tempo de execução e tenta gravar um ficheiro `.ora`.
  - Se o utilizador em execução for `root` (UID 0 em sistemas Unix, onde a revogação de permissões não impede a escrita) ou se o sistema operativo for Windows, o teste salta com código 77.
- **Isolamento do teste de desempenho (`test_ora_perf`):**
  - O executável `test_ora_perf` é retirado da suíte de testes padrão por omissão no `CMakeLists.txt`.
  - É governado por uma opção de compilação `GOLDEN_PERF_TESTS` desativada por omissão (`OFF`).
  - O código de `test_ora_perf` não utiliza cabeçalhos exclusivos de POSIX sem as respetivas proteções de compilação condicional (`#ifdef`).
- **Alinhamento e limpeza dos scripts auxiliares em `tools/`:**
  - Os scripts `tools/ora_verify_read.py` e `tools/ora_verify_write.py` passam a respeitar a ordem oficial da especificação OpenRaster (o primeiro elemento de `<stack>` é o topo da pilha) citando a norma oficial (`https://openraster.org/baseline/layer-stack-spec.html`), ou são eliminados caso sejam redundantes com `tools/valida_openraster.py`.
  - O script `tools/run_mutations.py` é limpo de quaisquer caminhos pessoais de utilizador ou referências absolutas fora do repositório.
- **Validação com compilação sanitizada (`build-san`):**
  - Criação e validação de um terceiro diretório de compilação com sanitizadores de endereços e comportamento indefinido ativados (`-fsanitize=address,undefined -fno-omit-frame-pointer`).
  - Todos os testes unitários e de integração passam sem qualquer fuga de memória, acesso fora de limites ou comportamento indefinido.

## 2. Casos limite obrigatórios

1. **Destino com colisão impossível de renomear:** se o destino for um diretório existente com o mesmo nome, o processo de gravação falha sem corromper o diretório e limpa o ficheiro temporário gerado.
2. **Ambiente sem Python:** executar a suíte em ambiente minimalista sem Python instalado salta `test_ora_hostile` com código 77 sem acusar erro de compilação ou execução.
3. **Execução como superutilizador (root):** em contentores ou máquinas virtuais onde o teste corre como root, a tentativa de gravar em pasta restrita é detetada e o teste salta com código 77.
4. **Ficheiro temporário em partição idêntica:** o ficheiro temporário reside estritamente na mesma pasta ou volume do ficheiro final, garantindo atomicidade na chamada a `rename`.

## 3. Critérios de aceitação testáveis

1. (T) Um teste automatizado força a falha da etapa de substituição atómica e confirma que o ficheiro original anterior mantém o seu conteúdo byte a byte.
2. (T) O teste `test_ora_hostile` obtém o interpretador através de `QStandardPaths::findExecutable`, gera os ficheiros em `QTemporaryDir` e termina com sucesso ou código 77 se não houver Python.
3. (T) O teste de restrição de escrita cria pasta temporária, retira permissões, valida a rejeição de gravação e salta em ambientes root ou Windows.
4. (T) A compilação padrão não inclui `test_ora_perf` nos alvos de `ctest`, exceto quando `-DGOLDEN_PERF_TESTS=ON` for explicitamente fornecido.
5. (T) Os scripts em `tools/` não contêm caminhos pessoais e validam o ficheiro `stack.xml` considerando o primeiro elemento como camada superior.
6. (T) A totalidade dos testes é compilada e aprovada a 100 % em modo depuração (`build`), lançamento (`build-rel`) e com sanitizadores (`build-san` com `-fsanitize=address,undefined`).

## 4. O que não faz parte desta tarefa

- Sem alterações à lógica dos modos de mistura ou do motor de composição.
- Sem novas ferramentas de desenho ou elementos gráficos no painel de camadas.
