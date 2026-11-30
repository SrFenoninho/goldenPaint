import QtQuick

QtObject {
    id: root
    objectName: "appI18n"
    property string lang: "en"

    readonly property var en: ({
        "app.untitled": "Untitled",
        "app.menu": "Menu",
        "tab.brushes": "Brushes",
        "tab.shapes": "2D Shapes",
        "tab.stickers": "Stickers",
        "tab.text": "Text",
        "tab.effects": "Effects",
        "tab.canvas": "Canvas",
        "tab.layers": "Layers",

        "topbar.pasteTip": "Paste (Ctrl+V)",
        "topbar.undoTip": "Undo (Ctrl+Z)",
        "topbar.history": "History",
        "topbar.redoTip": "Redo (Ctrl+Y)",
        "topbar.pauseHistory": "Pause playback",
        "topbar.playHistory": "Play history",
        "topbar.close": "Close",

        "subbar.select": "Select",
        "subbar.selectTip": "Rectangular selection (M)",
        "subbar.lasso": "Lasso",
        "subbar.lassoTip": "Freehand lasso selection (Q)",
        "subbar.crop": "Crop",
        "subbar.cropTip": "Crop canvas (C)",
        "subbar.showPanelTip": "Show side panel (Tab)",
        "subbar.hidePanelTip": "Hide side panel (Tab)",

        "zoom.outTip": "Zoom out (-)",
        "zoom.inTip": "Zoom in (+)",
        "zoom.fitTip": "Fit to window (Ctrl+0)",
        "zoom.resetTip": "Reset zoom to 100 % (1)",

        "status.layerPrefix": "Layer: ",
        "banner.hiddenLayer": "Hidden layer",

        "common.cancel": "Cancel",
        "common.confirm": "Confirm",
        "common.done": "Done",
        "common.save": "Save",
        "common.ok": "OK",
        "common.close": "Close",
        "common.reset": "Reset",
        "common.apply": "Apply",
        "common.stamp": "Stamp",
        "common.clear": "Clear",
        "common.chooseColor": "Choose color",
        "common.customColor": "Custom color",
        "common.addCustomColorTip": "Add custom color",
        "common.eyedropperTip": "Eyedropper (I)",
        "common.widthPx": "Width (px)",
        "common.heightPx": "Height (px)",
        "common.widthPct": "Width (%)",
        "common.heightPct": "Height (%)",
        "common.lockAspect": "Keep proportions",
        "common.rotateLeftTip": "Rotate 90° left",
        "common.rotateRightTip": "Rotate 90° right",
        "common.flipHTip": "Flip horizontally (Shift+H)",
        "common.flipVTip": "Flip vertically (Shift+V)",

        "brushes.title": "Art tools",
        "brushes.marker": "Marker",
        "brushes.calligraphy": "Calligraphy pen",
        "brushes.oil": "Oil brush",
        "brushes.watercolor": "Watercolor",
        "brushes.pixelPen": "Pixel pen (B)",
        "brushes.pencil": "Graphite pencil",
        "brushes.eraser": "Eraser (E)",
        "brushes.crayon": "Crayon",
        "brushes.spray": "Spray can",
        "brushes.fill": "Fill bucket (G)",
        "brushes.thickness": "Thickness: ",
        "brushes.opacity": "Opacity: ",
        "brushes.tip": "Tip:",
        "brushes.tipSquare": "Square",
        "brushes.tipCircle": "Round",
        "brushes.pixelPerfect": "Pixel-Perfect stroke",
        "brushes.tolerance": "Tolerance: ",
        "brushes.contiguous": "Contiguous",
        "brushes.activeColor": "Active color",
        "brushes.changeActiveColorTip": "Change active color",
        "brushes.palette": "Palette",

        "canvas.cropTitle": "Crop canvas",
        "canvas.framing": "Aspect ratio",
        "canvas.lockCropRatio": "Lock aspect ratio",
        "canvas.propsTitle": "Canvas properties",
        "canvas.showCanvas": "Show canvas",
        "canvas.transparentCanvas": "Transparent canvas",
        "canvas.resizeTitle": "Resize canvas",
        "canvas.resampleImage": "Resize image with canvas",
        "canvas.nearestNeighbor": "Nearest-Neighbor (Pixel Art)",
        "canvas.anchor": "Anchor",
        "canvas.anchorTL": "Top left",
        "canvas.anchorT": "Top center",
        "canvas.anchorTR": "Top right",
        "canvas.anchorL": "Center left",
        "canvas.anchorC": "Center",
        "canvas.anchorR": "Center right",
        "canvas.anchorBL": "Bottom left",
        "canvas.anchorB": "Bottom center",
        "canvas.anchorBR": "Bottom right",
        "canvas.resizeBtn": "Resize",
        "canvas.cropBtn": "Crop canvas",
        "canvas.rotateFlipTitle": "Rotate and flip",

        "layers.title": "Layers",
        "layers.blendMode": "Blend mode",
        "layers.opacity": "Opacity: ",
        "layers.hideTip": "Hide layer",
        "layers.showTip": "Show layer",
        "layers.addTip": "New layer (Shift+N)",
        "layers.upTip": "Move layer up",
        "layers.downTip": "Move layer down",
        "layers.dupTip": "Duplicate layer",
        "layers.mergeTip": "Merge down",
        "layers.deleteTip": "Delete layer",

        "selection.title": "Selection",
        "selection.crop": "Crop",
        "selection.makeSticker": "Make sticker",
        "selection.confirm": "Confirm selection",
        "selection.rotateFlipTitle": "Rotate and flip",
        "selection.rotLeftTip": "Rotate selection 90° left",
        "selection.rotRightTip": "Rotate selection 90° right",
        "selection.flipHTip": "Flip selection horizontally (Shift+H)",
        "selection.flipVTip": "Flip selection vertically (Shift+V)",
        "selection.cut": "Cut",
        "selection.copy": "Copy",
        "selection.paste": "Paste",
        "selection.delete": "Delete",

        "shapes.linesTitle": "Lines and curves",
        "shapes.line": "Straight line (L)",
        "shapes.quadCurve": "3-point curve",
        "shapes.cubicCurve": "4-point curve",
        "shapes.fivePointCurve": "5-point curve",
        "shapes.arrowLine": "Arrow line",
        "shapes.shapesTitle": "2D shapes",
        "shapes.rect": "Rectangle (U)",
        "shapes.roundRect": "Rounded rectangle",
        "shapes.capsule": "Capsule",
        "shapes.ellipse": "Ellipse / Circle (Shift+U)",
        "shapes.triangle": "Triangle",
        "shapes.rightTriangle": "Right triangle",
        "shapes.diamond": "Diamond",
        "shapes.pentagon": "Pentagon",
        "shapes.hexagon": "Hexagon",
        "shapes.star4": "4-point star",
        "shapes.star5": "5-point star",
        "shapes.star6": "6-point star",
        "shapes.arrowRight": "Right arrow",
        "shapes.arrowLeft": "Left arrow",
        "shapes.arrowUp": "Up arrow",
        "shapes.arrowDown": "Down arrow",
        "shapes.lightning": "Lightning",
        "shapes.heart": "Heart",
        "shapes.speechRect": "Rectangular speech bubble",
        "shapes.speechOval": "Oval speech bubble",
        "shapes.speechCloud": "Cloud speech bubble",
        "shapes.solidStroke": "Solid outline",
        "shapes.pixelPerfect": "Pixel-Perfect (no smoothing)",
        "shapes.strokeWidth": "Thickness: ",
        "shapes.strokeOpacity": "Outline opac.: ",
        "shapes.solidFill": "Solid fill",
        "shapes.fillOpacity": "Fill opac.: ",
        "shapes.strokeTarget": "Outline",
        "shapes.fillTarget": "Fill",

        "stickers.catStickers": "Stickers",
        "stickers.catTextures": "Textures",
        "stickers.catCustom": "Custom",
        "stickers.addBtn": "Add sticker",
        "stickers.addDialogTitle": "Add sticker",
        "stickers.addDialogFilter": "Images (*.svg *.png *.jpg *.jpeg *.bmp *.webp);;All files (*)",
        "stickers.emptyCustom": "No custom stickers added yet.\nUse the button above to import PNG, JPG, or SVG images.",
        "stickers.deleteTip": "Delete sticker",
        "stickers.opacity": "Opacity",

        "text.title": "2D Text",
        "text.fontFamily": "Font family",
        "text.fontSize": "Size (pt)",
        "text.style": "Style",
        "text.alignment": "Alignment",
        "text.opaqueBg": "Opaque box background",
        "text.bgColor": "Background color",
        "text.textColor": "Text color",

        "effects.title": "Effects and color filters",
        "effects.intensity": "Intensity",

        "menu.back": "Back",
        "menu.new": "New",
        "menu.open": "Open",
        "menu.insert": "Insert",
        "menu.save": "Save",
        "menu.saveAs": "Save as",
        "menu.export": "Export image...",
        "menu.print": "Print",
        "menu.settings": "Settings",
        "menu.saveCopyTitle": "Save as a copy",
        "menu.saveCopySub": "Choose a file format",
        "menu.imageTile": "Image",
        "menu.exportTile": "Export...",
        "menu.saveProjectTitle": "Save as a Golden Paint project",
        "menu.saveProjectSub": "You can continue editing layers later",
        "menu.projectTile": "Project (.ora)",
        "menu.recentFiles": "Recent files",

        "color.title": "Edit color",
        "color.current": "Current",
        "color.new": "New",
        "color.red": "Red:",
        "color.green": "Green:",
        "color.blue": "Blue:",
        "color.hex": "Hex:",
        "color.addToPalette": "Add to palette",

        "export.title": "Export image",
        "export.format": "Format",
        "export.quality": "Quality",
        "export.keepTransparency": "Keep transparency",
        "export.bgColor": "Background color",
        "export.unsupportedPrefix": "Format ",
        "export.unsupportedSuffix": " is unavailable on this system.",
        "export.exportBtn": "Export...",
        "export.dialogTitle": "Export image",
        "export.defaultBase": "image",
        "export.filterPng": "PNG Images (*.png)",
        "export.filterJpeg": "JPEG Images (*.jpg *.jpeg)",
        "export.filterWebp": "WebP Images (*.webp)",
        "export.filterBmp": "BMP Images (*.bmp)",
        "export.filterTiff": "TIFF Images (*.tiff *.tif)",

        "settings.title": "Settings",
        "settings.quickTitle": "Language and theme",
        "settings.languageLabel": "Language",
        "settings.themeLabel": "Theme",
        "settings.themeLight": "Light",
        "settings.themeDark": "Dark",
        "settings.defaultCanvasTitle": "Default new canvas dimensions",
        "settings.defaultTransparent": "Transparent new canvas by default",
        "settings.showPixelGrid": "Show pixel grid (high zoom)",
        "settings.autoSaveInterval": "Auto-save interval",
        "settings.resetDefaults": "Reset defaults",

        "unsaved.title": "Save changes?",
        "unsaved.body": "There are unsaved changes in the current document.",
        "unsaved.dontSave": "Don't save",

        "flatten.title": "Flatten layers warning",
        "flatten.body": "Saving as PNG/JPG flattens all layers into a single image. Your current workspace will not be modified.",
        "flatten.confirm": "Flatten and save",

        "recovery.title": "Recover previous session",
        "recovery.body": "An auto-saved snapshot from a previous session was found. Would you like to restore the project or discard it?",
        "recovery.discard": "Discard",
        "recovery.restore": "Restore session",

        "welcome.title": "Welcome to Golden Paint",
        "welcome.subtitle": "Choose your preferred interface language. You can change it anytime in Settings.",
        "welcome.enSub": "Default",
        "welcome.ptSub": "Português Europeu",
        "welcome.continue": "Continue",

        "dialog.openTitle": "Open",
        "dialog.openFilter": "All supported files (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif);;OpenRaster (*.ora);;PNG Images (*.png);;JPEG Images (*.jpg *.jpeg);;BMP Images (*.bmp);;WebP Images (*.webp);;TIFF Images (*.tiff *.tif);;All files (*)",
        "dialog.insertTitle": "Insert image",
        "dialog.insertFilter": "Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif *.svg);;All files (*)",
        "dialog.saveProjectTitle": "Save as project",
        "dialog.saveProjectDefault": "project.ora",
        "dialog.saveProjectFilter": "OpenRaster (*.ora);;All supported files (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif)",
        "dialog.saveImageTitle": "Save as image",
        "dialog.saveImageDefault": "image.png",
        "dialog.saveImageFilter": "PNG Images (*.png);;JPEG Images (*.jpg *.jpeg);;BMP Images (*.bmp);;WebP Images (*.webp);;TIFF Images (*.tiff *.tif)"
    })

    readonly property var pt: ({
        "app.untitled": "Sem título",
        "app.menu": "Menu",
        "tab.brushes": "Pincéis",
        "tab.shapes": "Formas 2D",
        "tab.stickers": "Autocolantes",
        "tab.text": "Texto",
        "tab.effects": "Efeitos",
        "tab.canvas": "Tela",
        "tab.layers": "Camadas",

        "topbar.pasteTip": "Colar (Ctrl+V)",
        "topbar.undoTip": "Desfazer (Ctrl+Z)",
        "topbar.history": "Histórico",
        "topbar.redoTip": "Refazer (Ctrl+Y)",
        "topbar.pauseHistory": "Pausar reprodução",
        "topbar.playHistory": "Reproduzir histórico",
        "topbar.close": "Fechar",

        "subbar.select": "Selecionar",
        "subbar.selectTip": "Selecionar área retangular (M)",
        "subbar.lasso": "Laço",
        "subbar.lassoTip": "Seleção livre em laço (Q)",
        "subbar.crop": "Recortar",
        "subbar.cropTip": "Recortar tela (C)",
        "subbar.showPanelTip": "Mostrar painel lateral (Tab)",
        "subbar.hidePanelTip": "Ocultar painel lateral (Tab)",

        "zoom.outTip": "Reduzir zoom (-)",
        "zoom.inTip": "Aumentar zoom (+)",
        "zoom.fitTip": "Ajustar à janela (Ctrl+0)",
        "zoom.resetTip": "Repor zoom a 100 % (1)",

        "status.layerPrefix": "Camada: ",
        "banner.hiddenLayer": "Camada oculta",

        "common.cancel": "Cancelar",
        "common.confirm": "Confirmar",
        "common.done": "Concluir",
        "common.save": "Guardar",
        "common.ok": "OK",
        "common.close": "Fechar",
        "common.reset": "Repor",
        "common.apply": "Aplicar",
        "common.stamp": "Carimbo",
        "common.clear": "Limpar",
        "common.chooseColor": "Escolher cor",
        "common.customColor": "Cor personalizada",
        "common.addCustomColorTip": "Adicionar cor personalizada",
        "common.eyedropperTip": "Conta-gotas (I)",
        "common.widthPx": "Largura (px)",
        "common.heightPx": "Altura (px)",
        "common.widthPct": "Largura (%)",
        "common.heightPct": "Altura (%)",
        "common.lockAspect": "Manter proporções",
        "common.rotateLeftTip": "Rodar 90° para a esquerda",
        "common.rotateRightTip": "Rodar 90° para a direita",
        "common.flipHTip": "Inverter horizontalmente (Shift+H)",
        "common.flipVTip": "Inverter verticalmente (Shift+V)",

        "brushes.title": "Ferramentas de arte",
        "brushes.marker": "Caneta de marcador",
        "brushes.calligraphy": "Caneta de caligrafia",
        "brushes.oil": "Pincel a óleo",
        "brushes.watercolor": "Aguarela",
        "brushes.pixelPen": "Caneta de píxel (B)",
        "brushes.pencil": "Lápis de grafite",
        "brushes.eraser": "Borracha (E)",
        "brushes.crayon": "Giz de cera",
        "brushes.spray": "Aerógrafo",
        "brushes.fill": "Balde de preenchimento (G)",
        "brushes.thickness": "Espessura: ",
        "brushes.opacity": "Opacidade: ",
        "brushes.tip": "Ponta:",
        "brushes.tipSquare": "Quadrada",
        "brushes.tipCircle": "Circular",
        "brushes.pixelPerfect": "Traço Pixel-Perfect",
        "brushes.tolerance": "Tolerância: ",
        "brushes.contiguous": "Contíguo",
        "brushes.activeColor": "Cor ativa",
        "brushes.changeActiveColorTip": "Alterar cor ativa",
        "brushes.palette": "Paleta",

        "canvas.cropTitle": "Recortar tela",
        "canvas.framing": "Enquadramento",
        "canvas.lockCropRatio": "Bloquear proporção",
        "canvas.propsTitle": "Propriedades da tela",
        "canvas.showCanvas": "Mostrar tela",
        "canvas.transparentCanvas": "Tela transparente",
        "canvas.resizeTitle": "Redimensionar tela",
        "canvas.resampleImage": "Ajustar imagem à tela",
        "canvas.nearestNeighbor": "Vizinho mais próximo (Pixel Art)",
        "canvas.anchor": "Âncora",
        "canvas.anchorTL": "Superior esquerdo",
        "canvas.anchorT": "Superior centro",
        "canvas.anchorTR": "Superior direito",
        "canvas.anchorL": "Centro esquerdo",
        "canvas.anchorC": "Centro",
        "canvas.anchorR": "Centro direito",
        "canvas.anchorBL": "Inferior esquerdo",
        "canvas.anchorB": "Inferior centro",
        "canvas.anchorBR": "Inferior direito",
        "canvas.resizeBtn": "Redimensionar",
        "canvas.cropBtn": "Recortar tela",
        "canvas.rotateFlipTitle": "Rodar e inverter",

        "layers.title": "Camadas",
        "layers.blendMode": "Modo de mistura",
        "layers.opacity": "Opacidade: ",
        "layers.hideTip": "Ocultar camada",
        "layers.showTip": "Mostrar camada",
        "layers.addTip": "Nova camada (Shift+N)",
        "layers.upTip": "Subir camada",
        "layers.downTip": "Descer camada",
        "layers.dupTip": "Duplicar camada",
        "layers.mergeTip": "Fundir com camada abaixo",
        "layers.deleteTip": "Eliminar camada",

        "selection.title": "Seleção",
        "selection.crop": "Recortar",
        "selection.makeSticker": "Criar autocolante",
        "selection.confirm": "Confirmar seleção",
        "selection.rotateFlipTitle": "Rodar e inverter",
        "selection.rotLeftTip": "Rodar seleção 90° para a esquerda",
        "selection.rotRightTip": "Rodar seleção 90° para a direita",
        "selection.flipHTip": "Inverter seleção horizontalmente (Shift+H)",
        "selection.flipVTip": "Inverter seleção verticalmente (Shift+V)",
        "selection.cut": "Cortar",
        "selection.copy": "Copiar",
        "selection.paste": "Colar",
        "selection.delete": "Eliminar",

        "shapes.linesTitle": "Linhas e curvas",
        "shapes.line": "Linha reta (L)",
        "shapes.quadCurve": "Curva de 3 pontos",
        "shapes.cubicCurve": "Curva de 4 pontos",
        "shapes.fivePointCurve": "Curva de 5 pontos",
        "shapes.arrowLine": "Linha com seta",
        "shapes.shapesTitle": "Formas bidimensionais",
        "shapes.rect": "Retângulo (U)",
        "shapes.roundRect": "Retângulo arredondado",
        "shapes.capsule": "Cápsula",
        "shapes.ellipse": "Elipse / Círculo (Shift+U)",
        "shapes.triangle": "Triângulo",
        "shapes.rightTriangle": "Triângulo retângulo",
        "shapes.diamond": "Losango",
        "shapes.pentagon": "Pentágono",
        "shapes.hexagon": "Hexágono",
        "shapes.star4": "Estrela de 4 pontas",
        "shapes.star5": "Estrela de 5 pontas",
        "shapes.star6": "Estrela de 6 pontas",
        "shapes.arrowRight": "Seta direita",
        "shapes.arrowLeft": "Seta esquerda",
        "shapes.arrowUp": "Seta cima",
        "shapes.arrowDown": "Seta baixo",
        "shapes.lightning": "Raio",
        "shapes.heart": "Coração",
        "shapes.speechRect": "Balão retangular",
        "shapes.speechOval": "Balão oval",
        "shapes.speechCloud": "Balão nuvem",
        "shapes.solidStroke": "Contorno sólido",
        "shapes.pixelPerfect": "Pixel-Perfect (sem suavização)",
        "shapes.strokeWidth": "Espessura: ",
        "shapes.strokeOpacity": "Opac. contorno: ",
        "shapes.solidFill": "Preenchimento sólido",
        "shapes.fillOpacity": "Opac. preench.: ",
        "shapes.strokeTarget": "Contorno",
        "shapes.fillTarget": "Preencher",

        "stickers.catStickers": "Autocolantes",
        "stickers.catTextures": "Texturas",
        "stickers.catCustom": "Próprios",
        "stickers.addBtn": "Adicionar autocolante",
        "stickers.addDialogTitle": "Adicionar autocolante",
        "stickers.addDialogFilter": "Imagens (*.svg *.png *.jpg *.jpeg *.bmp *.webp);;Todos os ficheiros (*)",
        "stickers.emptyCustom": "Nenhum autocolante próprio adicionado.\nUtilize o botão acima para importar imagens PNG, JPG ou SVG.",
        "stickers.deleteTip": "Eliminar autocolante",
        "stickers.opacity": "Opacidade",

        "text.title": "Texto 2D",
        "text.fontFamily": "Tipo de letra",
        "text.fontSize": "Tamanho (pt)",
        "text.style": "Estilo",
        "text.alignment": "Alinhamento",
        "text.opaqueBg": "Fundo opaco da caixa",
        "text.bgColor": "Cor de fundo",
        "text.textColor": "Cor do texto",

        "effects.title": "Efeitos e filtros de cor",
        "effects.intensity": "Intensidade",

        "menu.back": "Anterior",
        "menu.new": "Novo",
        "menu.open": "Abrir",
        "menu.insert": "Inserir",
        "menu.save": "Guardar",
        "menu.saveAs": "Guardar como",
        "menu.export": "Exportar imagem...",
        "menu.print": "Imprimir",
        "menu.settings": "Definições",
        "menu.saveCopyTitle": "Guardar como cópia",
        "menu.saveCopySub": "Escolher um formato de ficheiro",
        "menu.imageTile": "Imagem",
        "menu.exportTile": "Exportar...",
        "menu.saveProjectTitle": "Guardar como projeto do Golden Paint",
        "menu.saveProjectSub": "Poderá editar este projeto com camadas mais tarde",
        "menu.projectTile": "Projeto (.ora)",
        "menu.recentFiles": "Ficheiros recentes",

        "color.title": "Editar cor",
        "color.current": "Atual",
        "color.new": "Nova",
        "color.red": "Vermelho:",
        "color.green": "Verde:",
        "color.blue": "Azul:",
        "color.hex": "Hexadecimal:",
        "color.addToPalette": "Adicionar à paleta",

        "export.title": "Exportar imagem",
        "export.format": "Formato",
        "export.quality": "Qualidade",
        "export.keepTransparency": "Manter transparência",
        "export.bgColor": "Cor de fundo",
        "export.unsupportedPrefix": "O formato ",
        "export.unsupportedSuffix": " está indisponível neste sistema.",
        "export.exportBtn": "Exportar...",
        "export.dialogTitle": "Exportar imagem",
        "export.defaultBase": "imagem",
        "export.filterPng": "Imagens PNG (*.png)",
        "export.filterJpeg": "Imagens JPEG (*.jpg *.jpeg)",
        "export.filterWebp": "Imagens WebP (*.webp)",
        "export.filterBmp": "Imagens BMP (*.bmp)",
        "export.filterTiff": "Imagens TIFF (*.tiff *.tif)",

        "settings.title": "Definições",
        "settings.quickTitle": "Idioma e tema",
        "settings.languageLabel": "Idioma",
        "settings.themeLabel": "Tema",
        "settings.themeLight": "Claro",
        "settings.themeDark": "Escuro",
        "settings.defaultCanvasTitle": "Dimensões predefinidas da nova tela",
        "settings.defaultTransparent": "Nova tela transparente por predefinição",
        "settings.showPixelGrid": "Mostrar grelha de píxeis (zoom elevado)",
        "settings.autoSaveInterval": "Intervalo de gravação automática",
        "settings.resetDefaults": "Repor predefinições",

        "unsaved.title": "Pretende guardar as alterações?",
        "unsaved.body": "Existem alterações por guardar no documento atual.",
        "unsaved.dontSave": "Não guardar",

        "flatten.title": "Aviso de achatamento",
        "flatten.body": "Guardar em formato PNG/JPG achata todas as camadas numa imagem simples. O ficheiro de trabalho não será alterado.",
        "flatten.confirm": "Achatar e guardar",

        "recovery.title": "Recuperar sessão anterior",
        "recovery.body": "Foi encontrada uma gravação automática de uma sessão anterior. Pretende restaurar o projeto ou descartá-lo?",
        "recovery.discard": "Descartar",
        "recovery.restore": "Restaurar sessão",

        "welcome.title": "Bem-vindo ao Golden Paint",
        "welcome.subtitle": "Escolha o idioma da interface. Pode alterá-lo a qualquer momento nas Definições.",
        "welcome.enSub": "Predefinido",
        "welcome.ptSub": "Português (Portugal)",
        "welcome.continue": "Continuar",

        "dialog.openTitle": "Abrir",
        "dialog.openFilter": "Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Imagens BMP (*.bmp);;Imagens WebP (*.webp);;Imagens TIFF (*.tiff *.tif);;Todos os ficheiros (*)",
        "dialog.insertTitle": "Inserir imagem",
        "dialog.insertFilter": "Imagens (*.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif *.svg);;Todos os ficheiros (*)",
        "dialog.saveProjectTitle": "Guardar como projeto",
        "dialog.saveProjectDefault": "projeto.ora",
        "dialog.saveProjectFilter": "OpenRaster (*.ora);;Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff *.tif)",
        "dialog.saveImageTitle": "Guardar como imagem",
        "dialog.saveImageDefault": "imagem.png",
        "dialog.saveImageFilter": "Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Imagens BMP (*.bmp);;Imagens WebP (*.webp);;Imagens TIFF (*.tiff *.tif)"
    })

    readonly property var effectNamesEn: [
        "Normal", "Warm", "Cool", "Sepia", "Monochrome", "High Contrast",
        "Vivid Saturation", "Pastel", "Vintage", "Mist", "Night", "Amber",
        "Emerald", "Cyan", "Magenta", "Invert"
    ]
    readonly property var effectNamesPt: [
        "Normal", "Quente", "Frio", "Sépia", "Monocromático", "Alto Contraste",
        "Saturação Viva", "Pastel", "Vintage", "Névoa", "Noturno", "Âmbar",
        "Esmeralda", "Ciano", "Magenta", "Inversão"
    ]

    readonly property var stickerNamesEn: [
        "Star", "Heart", "Sun", "Cloud", "Rainbow", "Flower",
        "Flame", "Rocket", "Idea", "Music", "Smile", "Sunglasses"
    ]
    readonly property var stickerNamesPt: [
        "Estrela", "Coração", "Sol", "Nuvem", "Arco-íris", "Flor",
        "Chama", "Foguetão", "Ideia", "Música", "Sorriso", "Óculos de sol"
    ]

    readonly property var textureNamesEn: ["Wood", "Stone", "Fabric", "Paper", "Grid", "Dots"]
    readonly property var textureNamesPt: ["Madeira", "Pedra", "Tecido", "Papel", "Grelha", "Pontilhado"]

    readonly property var blendModesModel: lang === "pt"
        ? ["Normal", "Multiplicar", "Ecrã", "Sobrepor", "Escurecer", "Clarear", "Diferença"]
        : ["Normal", "Multiply", "Screen", "Overlay", "Darken", "Lighten", "Difference"]

    readonly property var cropPresetsModel: lang === "pt"
        ? ["Personalizado", "Original", "1:1 (Quadrado)", "4:3", "3:2", "16:9", "9:16", "2:3"]
        : ["Custom", "Original", "1:1 (Square)", "4:3", "3:2", "16:9", "9:16", "2:3"]

    readonly property var resizeUnitsModel: lang === "pt"
        ? ["Píxeis", "Percentagem"]
        : ["Pixels", "Percentage"]

    readonly property var autoSaveLabelsModel: lang === "pt"
        ? ["Desativado", "30 segundos", "1 minuto", "2 minutos", "5 minutos"]
        : ["Off", "30 seconds", "1 minute", "2 minutes", "5 minutes"]

    function t(key) {
        var dict = (root.lang === "pt") ? root.pt : root.en
        if (dict[key] !== undefined) return dict[key]
        if (root.en[key] !== undefined) return root.en[key]
        return key
    }

    function effectName(index) {
        var arr = (root.lang === "pt") ? root.effectNamesPt : root.effectNamesEn
        return (index >= 0 && index < arr.length) ? arr[index] : arr[0]
    }

    function stickerName(category, index, fallbackName) {
        if (category === 0) {
            var s = (root.lang === "pt") ? root.stickerNamesPt : root.stickerNamesEn
            if (index >= 0 && index < s.length) return s[index]
        } else if (category === 1) {
            var tx = (root.lang === "pt") ? root.textureNamesPt : root.textureNamesEn
            if (index >= 0 && index < tx.length) return tx[index]
        }
        if (root.lang === "pt") {
            if (fallbackName === "Custom") return "Personalizado"
            if (fallbackName && fallbackName.indexOf("Sticker ") === 0) {
                return "Autocolante " + fallbackName.substring(8)
            }
        }
        return fallbackName || ""
    }

    function displayLayerName(rawName) {
        var s = String(rawName || "")
        if (root.lang === "pt") {
            if (s === "Background") return "Fundo"
            if (s === "Layer") return "Camada"
            if (s === "Composite") return "Composição"
            if (/^Layer \d+/.test(s)) s = "Camada" + s.substring(5)
            else if (s.indexOf("Background ") === 0) s = "Fundo" + s.substring(10)
            s = s.replace(/ \(copy\)/g, " (cópia)")
        } else {
            if (s === "Fundo") return "Background"
            if (s === "Camada") return "Layer"
            if (s === "Composição") return "Composite"
            if (/^Camada \d+/.test(s)) s = "Layer" + s.substring(6)
            else if (s.indexOf("Fundo ") === 0) s = "Background" + s.substring(5)
            s = s.replace(/ \(cópia\)/g, " (copy)")
        }
        return s
    }
}
