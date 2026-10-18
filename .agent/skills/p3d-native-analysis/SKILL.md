---
name: p3d-native-analysis
description: Análise estática das DLLs nativas C++/CX do Paint 3D com o REA (Ghidra ou Hopper em Linux x64). Cobre ordem de análise, recuperação de classes por RTTI, ligação entre metadados WinRT e código, e registo de evidência. Usar nas fases 2 a 4.
compatibility: opencode
---

arquivada, só para o 3D; ver specs/arquivo/

# Análise nativa

## Preparação

1. Corre `npx -y rea-agents@latest doctor --json` e confirma o provider. O caminho previsto é Ghidra 12.1.4 com JDK 21 completo em Linux x64, com `GHIDRA_INSTALL_DIR` e `JAVA_HOME` definidos. Hopper em modo demo serve de alternativa.
2. `FreshPaint.Model.CX.dll` tem cerca de 21 MiB. O `opencode.json` já sobe `REA_GHIDRA_STARTUP_TIMEOUT_MS` para 900000. Aumenta mais se a abertura falhar por tempo.
3. Uma sessão do provider abre um binário. Fecha a sessão antes de passar ao seguinte.

## Ordem

`PaintStudio.View.exe`, `Utils.CX.dll`, `PaintStudio.ViewModel.dll`, `PaintStudio.ViewElements.dll`, `FreshPaint.Model.CX.dll`. Começa pelos pequenos para aprender convenções (fábricas, helpers, tratamento de erros) antes de entrar no motor.

## Método por pergunta

1. Formula a pergunta numa frase (ex.: "como se serializa a câmara orbital?").
2. Localiza por três vias: strings (extensões, chaves de formato, mensagens de erro), importações (Media Foundation, Cabinet, XmlLite, DWrite) e nomes RTTI.
3. Traça: do ponto encontrado, segue referências e chamadores até a função que implementa o comportamento.
4. Regista cada resultado em `analysis/ledger.md` com o modelo de `docs/evidence-template.md`. A saída bruta fica em `work/raw/EV-nnnn.txt`.
5. Só depois escreve a spec, em prosa, em `specs/`.

## Recuperar classes e ligar à API

- O RTTI do MSVC deixa nomes `.?AV...@@` para cada tipo polimórfico. A lista de nomes de `FreshPaint.Model.CX.dll` dá o esqueleto do motor. Agrupa por espaço de nomes (`Spectre::Engine`, `Spectre::Transcoder`, `PaintStudio::Persistence`, `Lift::Data`) e guarda o mapa em `analysis/classes.md`.
- Cada módulo exporta `DllGetActivationFactory`. Parte dele para chegar às classes ativáveis declaradas no manifesto.
- Para ligar um método de `specs/api/` à implementação, acha a vtable da classe e aplica a regra de vtable da skill `p3d-winrt-metadata`. Confirma pelo menos um método com pista independente (string, assinatura) antes de confiar nos restantes.

## Limites de uso

- Não peças a decompilação de um binário inteiro. Trabalha função a função, guiada por uma pergunta.
- Trata saída de decompilador como evidência. Nomes `FUN_`, `DAT_`, `local_` e `param_` são marcadores da ferramenta e não vão para as specs.
- Chamadas computadas não resolvidas ficam `DESCONHECIDO`.
- Se o resultado depende de um palpite, regista o palpite como `INFERIDO` com os `EV` de que depende, ou como `DESCONHECIDO`.

## Pistas por tema

- Formatos: `Spectre::Transcoder` e os transcoders `OBJ`, `FBX`, `3MF`, `STL`, `PLY`, `Texture`, `BXF`, `GLTF`, `GLB`.
- Projeto e persistência: `PaintStudio::Persistence`, `CoreEngine::Persistence`.
- Câmara: `PaintStudio::Camera`, `CoreEngine.Camera.OrbitView`.
- Vídeo: `VideoExport` e importações `MFPlat`, `MFReadWrite`.
- Rig: nomes de parâmetros de esqueleto (`LeftArmMaxExtensionAngle`, `RealisticShoulder`).
