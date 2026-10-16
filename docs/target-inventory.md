# Inventário do alvo

Factos verificados em `input/D.zip` na preparação deste projeto. `/p3d-bootstrap` repete e amplia esta verificação com hashes. Tudo o que não está na secção de factos é hipótese.

## Factos

Pacote
- Identidade `Microsoft.MSPaint`, versão `6.2405.19017.0`, arquitetura x64, executável `PaintStudio.View.exe`, ponto de entrada `PaintStudio_View.App`.
- Plataforma `Windows.Desktop`, versão mínima 10.0.16299.0. Dependências: `Microsoft.UI.Xaml.2.0` e `Microsoft.VCLibs.140.00`.
- Capacidades declaradas: `confirmAppClose`, `enterpriseDataPolicy`, `internetClient`, `objects3D`, `picturesLibrary`.
- O zip contém o bundle com variantes ARM, Win32 e x64. A variante x64 já vem extraída em `PaintStudio.View_6.2405.19017.0_x64/`.

Binários (todos PE32+ x86-64, C++/CX, com `vccorlib140_app` no executável)

| Ficheiro | Bytes | Papel provável (hipótese) |
| --- | --- | --- |
| `FreshPaint.Model.CX.dll` | 22 063 104 | motor: cena, renderização, transcoders, persistência |
| `PaintStudio.ViewModel.dll` | 6 466 048 | view models e ferramentas |
| `PaintStudio.ViewElements.dll` | 5 468 160 | controlos XAML próprios |
| `PaintStudio.View.exe` | 2 754 560 | aplicação e páginas |
| `TelemetryUWP.dll` | 1 169 408 | telemetria (fora de âmbito) |
| `OnlineMediaComponent.dll` | 963 584 | conteúdo online (fora de âmbito) |
| `RuntimeConfiguration.dll`, `ConfigurationManager.dll` | 830 976 e 348 160 | configuração e experimentação |
| `Utils.CX.dll` | 599 552 | utilitários, HTTP |
| `CursorResourceBuilder.dll` | 465 408 | cursores |
| `MSASignIn.dll` | 377 344 | início de sessão Microsoft (fora de âmbito) |
| `CommunityInterop.dll` | 160 256 | comunidade online (fora de âmbito) |

Os doze servidores in-process declarados no manifesto são `CommunityInterop`, `ConfigurationManager`, `FreshPaint.Model.CX`, `MSASignIn`, `Microsoft.Apps.Stubs.Handoff`, `Microsoft.Xaml.Interactions`, `Microsoft.Xaml.Interactivity`, `OnlineMediaComponent`, `PaintStudio.ViewElements`, `PaintStudio.ViewModel`, `RuntimeConfiguration` e `Utils.CX`.

Metadados WinRT (`.winmd`, PE32 com metadados .NET)
- `CoreEngine.winmd` declara, entre outros, `CoreEngine.Camera.OrbitView`, `AnimationService`, `ExportOptions`, `ExportSessionFactory`, `ExportSceneResult`, `ModelCoreFactory`, `StickerFactoryOutput`, `TextTextureData`, `VideoExport`, `ClipboardBitmapData`, `SaveChoice`.
- `PaintStudio.winmd` declara `PaintStudio.View.MainPage`, `PaintStudio.View.OutputCentre3D`, `PaintStudio.TextEntryDialog`.
- As classes ativáveis de `PaintStudio.ViewModel` incluem `CanvasToolViewModel`, `SceneTool`, `FillClickTool`, `InteractorViewModel`, `VideoExportViewModel`, `StartViewModel`, `OutputCentreImageViewModel`, `PublishTool`, `FileOperationsHelper`, `UnitsHelper`.

Motor (`FreshPaint.Model.CX.dll`)
- 4 799 cadeias de tipo RTTI (`.?AV`), o que torna a recuperação de nomes de classes viável.
- Espaços de nomes C++ vistos nas cadeias: `Spectre::Engine`, `Spectre::Utils`, `Spectre::Transcoder`, `Spectre::Framework`, `PaintStudio::Persistence`, `PaintStudio::Camera`, `CoreEngine::Persistence`, `Lift::Data`, `Lift::Octex`, `Utils::Http`.
- Fábricas de transcoder presentes: `OBJ`, `FBX`, `3MF` (`Plugin3MF`), `STL`, `PLY`, `Texture`, `BXF`, `GLTF`, `GLB`.
- Extensões como strings: `.3mf .dds .fbx .gltf .jpg .mtl .obj .ply .png .stl .tif`.
- Esquemas JSON do glTF embebidos (`accessor.schema.json`, `material.schema.json` e outros).
- Importa `MFPlat` e `MFReadWrite` (Media Foundation), `Cabinet.dll`, `XmlLite` e `DWrite`.
- Nomes de parâmetros de esqueleto, como `LeftArmMaxExtensionAngle` e `RealisticShoulder`, indicam um rig de personagem.
- Exporta `DllGetActivationFactory`.

Assets
- Os ficheiros `Sticker_*.dxt` são DDS reais: magia `DDS `, 512 por 512, FourCC `DXT5`, sem mipmaps, 262 272 bytes (128 de cabeçalho mais 262 144 de dados). O campo reservado contém `NVTT` (NVIDIA Texture Tools).
- Existem `Assets/Dial/*.png`, ícones de ferramentas, vídeos de ajuda `.mp4`, fontes `PaintA.ttf`, `BhaiMDL2.2.52.ttf` e `Icons.ttf`, `CoreEngine/Data/BrushProfile/BrushBump64.png` e `Content/SaturationGradient.png`.
- Não há ficheiros `.onnx`, `.pb`, `.tflite`, `.cso`, `.hlsl`, `.json`, `.db` nem `.sqlite` no pacote. Shaders e dados de modelos, se existirem, estão dentro das DLLs.
- `resources.pri` (4,5 MB) contém as strings localizadas.

## Perguntas abertas

1. Formato `BXF`: o que é e quando é usado.
2. Formato de projeto nativo: extensão, contentor e relação com 3MF. Ver `SaveChoice`, `FileData` e `PaintStudio::Persistence`.
3. Magic Select (`SmartSelect`): algoritmo. O pacote não traz modelo de ML.
4. Doodle 3D (`FlatFreehand3D`, `RoundedFreehand3D`): conversão de traço em malha.
5. Unipulator: manipulação 3D, eixos, limites e atalhos.
6. Stickers: projeção sobre malha e saída de `StickerFactoryOutput`.
7. Rig de personagem e `AnimationService`.
8. Exportação de vídeo: pipeline e codec usados via Media Foundation.
9. Lighting, `Dial` e filtros: parâmetros e curvas.
10. Papel real de `Lift::Data` e `Lift::Octex`.
