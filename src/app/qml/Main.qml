import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ApplicationWindow {
    id: window
    visible: true
    width: 1280
    height: 800
    minimumWidth: 1000
    title: "Golden Paint"
    color: "#363941"

    palette.window: "#F0F2F3"
    palette.windowText: "#222222"
    palette.base: "#FFFFFF"
    palette.text: "#222222"
    palette.button: "#FFFFFF"
    palette.buttonText: "#222222"
    palette.highlight: "#0078D7"
    palette.highlightedText: "#FFFFFF"

    property alias colorDialog: colorDialog
    property int activeTab: 0
    property bool menuOpen: false
    property bool historyBarOpen: false
    property bool spacePressed: false
    property bool forceClosing: false
    property string pendingAction: ""

    onClosing: function(close) {
        if (!window.forceClosing && canvasItem.isModified) {
            close.accepted = false
            pendingAction = "close"
            dialogConfirmUnsaved.open()
        }
    }

    readonly property bool isEditingText: canvasItem.textBoxActive ||
        window.menuOpen ||
        dialogConfirmUnsaved.visible ||
        fileOpenModal.visible ||
        fileInsertModal.visible ||
        fileSaveModal.visible ||
        dialogConfirmFlatten.visible ||
        colorDialog.visible ||
        (window.activeFocusItem !== null &&
         (window.activeFocusItem instanceof TextInput ||
          window.activeFocusItem instanceof TextField ||
          window.activeFocusItem instanceof TextEdit))

    FontLoader {
        id: phosphorFont
        source: "qrc:/assets/Phosphor.ttf"
    }

    Shortcut {
        sequences: ["Ctrl+Z"]
        context: Qt.ApplicationShortcut
        onActivated: canvasItem.undo()
    }

    Shortcut {
        sequences: ["Ctrl+Y", "Ctrl+Shift+Z"]
        context: Qt.ApplicationShortcut
        onActivated: canvasItem.redo()
    }

    Shortcut {
        sequences: ["Ctrl+C"]
        onActivated: canvasItem.copySelection()
    }

    Shortcut {
        sequences: ["Ctrl+X"]
        onActivated: canvasItem.cutSelection()
    }

    Shortcut {
        sequences: ["Ctrl+V"]
        onActivated: canvasItem.pasteSelection(workspace.width, workspace.height)
    }

    Shortcut {
        sequences: ["Delete", "Backspace"]
        context: Qt.ApplicationShortcut
        enabled: !canvasItem.textBoxActive
        onActivated: canvasItem.deleteSelection()
    }

    Shortcut {
        sequences: ["Escape"]
        enabled: canvasItem.textBoxActive || canvasItem.cropActive || canvasItem.shapeBoxActive || canvasItem.stickerBoxActive
        onActivated: {
            if (canvasItem.textBoxActive) {
                canvasItem.cancelTextBox()
            } else if (canvasItem.shapeBoxActive) {
                canvasItem.cancelActiveShape()
            } else if (canvasItem.stickerBoxActive) {
                canvasItem.cancelActiveSticker()
            } else if (canvasItem.cropActive) {
                canvasItem.cancelCrop()
            }
        }
    }

    Shortcut {
        sequences: ["Return", "Enter"]
        enabled: canvasItem.cropActive || canvasItem.shapeBoxActive || canvasItem.stickerBoxActive || canvasItem.hasFloatingSelection
        onActivated: {
            if (canvasItem.shapeBoxActive) {
                canvasItem.commitActiveShape()
            } else if (canvasItem.stickerBoxActive) {
                canvasItem.commitActiveSticker()
            } else if (canvasItem.cropActive) {
                canvasItem.applyCrop()
            } else if (canvasItem.hasFloatingSelection) {
                canvasItem.commitFloatingSelection()
            }
        }
    }



    Shortcut {
        sequences: ["Ctrl++", "Ctrl+="]
        onActivated: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["Ctrl+-"]
        onActivated: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["Ctrl+0", "Ctrl+1"]
        onActivated: canvasItem.resetView(workspace.width, workspace.height)
    }

    Shortcut {
        sequences: ["Ctrl+9"]
        onActivated: canvasItem.fitToWindow(workspace.width, workspace.height)
    }

    Shortcut {
        sequences: ["Ctrl+N"]
        onActivated: triggerNew()
    }

    Shortcut {
        sequences: ["Ctrl+O"]
        onActivated: triggerOpen()
    }

    Shortcut {
        sequences: ["Ctrl+S"]
        onActivated: triggerSave()
    }

    Shortcut {
        sequences: ["Ctrl+Shift+S"]
        onActivated: triggerSaveAs()
    }

    Shortcut {
        sequences: ["B"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.PixelPenTool
        }
    }

    Shortcut {
        sequences: ["E"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.EraserTool
        }
    }

    Shortcut {
        sequences: ["G"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.FloodFillTool
        }
    }

    Shortcut {
        sequences: ["I"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
        }
    }

    Shortcut {
        sequences: ["M"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.currentTool = GoldenCanvasItem.SelectTool
    }

    Shortcut {
        sequences: ["Q"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.currentTool = GoldenCanvasItem.LassoTool
    }

    Shortcut {
        sequences: ["["]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                canvasItem.eraserSize = Math.max(1, canvasItem.eraserSize - 1)
            } else {
                canvasItem.brushSize = Math.max(1, canvasItem.brushSize - 1)
            }
        }
    }

    Shortcut {
        sequences: ["]"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                canvasItem.eraserSize = Math.min(100, canvasItem.eraserSize + 1)
            } else {
                canvasItem.brushSize = Math.min(100, canvasItem.brushSize + 1)
            }
        }
    }

    Shortcut {
        sequences: ["Ctrl+A"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            canvasItem.setSelection(0, 0, canvasItem.canvasWidth, canvasItem.canvasHeight)
            canvasItem.currentTool = GoldenCanvasItem.SelectTool
        }
    }

    Shortcut {
        sequences: ["Ctrl+D"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.clearSelection()
    }

    Shortcut {
        sequences: ["V"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.currentTool = GoldenCanvasItem.SelectTool
    }

    Shortcut {
        sequences: ["T"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 3
            canvasItem.currentTool = GoldenCanvasItem.TextTool
        }
    }

    Shortcut {
        sequences: ["L"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 4
            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
        }
    }

    Shortcut {
        sequences: ["U"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 4
            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
        }
    }

    Shortcut {
        sequences: ["X"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            var cur = canvasItem.activeColor
            canvasItem.activeColor = (cur === "#000000" || cur == "#000000" ? "#ffffff" : "#000000")
        }
    }

    function triggerNew() {
        if (canvasItem.isModified) {
            pendingAction = "new"
            dialogConfirmUnsaved.open()
        } else {
            canvasItem.newDocument()
            menuOpen = false
        }
    }

    function triggerOpen() {
        if (canvasItem.isModified) {
            pendingAction = "open"
            dialogConfirmUnsaved.open()
        } else {
            var file = canvasItem.getOpenFileNameNative("Abrir",
                "Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Todos os ficheiros (*)")
            if (file && file !== "") {
                if (canvasItem.openFile(file)) {
                    canvasItem.fitToWindow(workspace.width, workspace.height)
                    menuOpen = false
                }
            }
        }
    }

    function triggerInsert() {
        var file = canvasItem.getOpenFileNameNative("Inserir imagem",
            "Imagens (*.png *.jpg *.jpeg *.bmp *.webp *.svg);;Todos os ficheiros (*)")
        if (file && file !== "") {
            if (canvasItem.insertImageAsSelection(file, workspace.width, workspace.height)) {
                menuOpen = false
            }
        }
    }

    function triggerSave() {
        if (canvasItem.currentFilePath !== "") {
            var ok = canvasItem.saveFile(canvasItem.currentFilePath)
            if (ok) {
                menuOpen = false
            }
            return ok
        }
        return triggerSaveAs()
    }

    function triggerSaveAs() {
        var defName = canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath : "projeto.ora"
        if (!defName.toLowerCase().endsWith(".ora")) {
            var dotIdx = defName.lastIndexOf(".")
            defName = (dotIdx > 0 ? defName.substring(0, dotIdx) : defName) + ".ora"
        }
        var file = canvasItem.getSaveFileNameNative("Guardar como projeto", defName,
            "OpenRaster (*.ora);;Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg)")
        if (file && file !== "") {
            if (canvasItem.layerCount > 1 && !file.toLowerCase().endsWith(".ora")) {
                dialogConfirmFlatten.targetPath = file
                dialogConfirmFlatten.open()
                return false
            }
            if (canvasItem.saveFile(file)) {
                menuOpen = false
                return true
            }
        }
        return false
    }

    function triggerSaveAsImage() {
        var baseName = "imagem.png"
        if (canvasItem.currentFilePath !== "") {
            var dotIdx = canvasItem.currentFilePath.lastIndexOf(".")
            baseName = (dotIdx > 0 ? canvasItem.currentFilePath.substring(0, dotIdx) : canvasItem.currentFilePath) + ".png"
        }
        var file = canvasItem.getSaveFileNameNative("Guardar como imagem", baseName,
            "Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg)")
        if (file && file !== "") {
            if (canvasItem.layerCount > 1 && !file.toLowerCase().endsWith(".ora")) {
                dialogConfirmFlatten.targetPath = file
                dialogConfirmFlatten.open()
            } else if (canvasItem.saveFile(file)) {
                menuOpen = false
            }
        }
    }

    function executePendingAction() {
        if (pendingAction === "new") {
            canvasItem.newDocument()
            menuOpen = false
        } else if (pendingAction === "open") {
            var file = canvasItem.getOpenFileNameNative("Abrir",
                "Todos os ficheiros suportados (*.ora *.png *.jpg *.jpeg *.bmp *.webp *.tiff);;OpenRaster (*.ora);;Imagens PNG (*.png);;Imagens JPEG (*.jpg *.jpeg);;Todos os ficheiros (*)")
            if (file && file !== "") {
                if (canvasItem.openFile(file)) {
                    canvasItem.fitToWindow(workspace.width, workspace.height)
                    menuOpen = false
                }
            }
        } else if (pendingAction === "close") {
            pendingAction = ""
            window.forceClosing = true
            window.close()
            return
        }
        pendingAction = ""
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Barra superior
        Rectangle {
            id: topBar
            objectName: "topBar"
            Layout.fillWidth: true
            Layout.preferredHeight: 64
            color: "#2B2B2B"

            component TopNavButton : Button {
                id: navBtn
                property string iconGlyph: ""
                implicitWidth: 74
                implicitHeight: 64
                padding: 0
                flat: true

                contentItem: Column {
                    id: navBtnContent
                    spacing: 2
                    anchors.centerIn: parent

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: navBtn.iconGlyph
                        font.family: phosphorFont.name
                        font.pixelSize: 22
                        font.bold: navBtn.highlighted
                        color: navBtn.highlighted ? "#FFFFFF" : "#D0D0D0"
                    }

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: navBtn.text
                        font.pixelSize: 10
                        font.bold: navBtn.highlighted
                        color: navBtn.highlighted ? "#FFFFFF" : "#D0D0D0"
                    }
                }

                background: Rectangle {
                    color: navBtn.hovered && !navBtn.highlighted ? "#3E4044" : "transparent"

                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.left: parent.left
                        anchors.right: parent.right
                        height: 3
                        color: "#0078D7"
                        visible: navBtn.highlighted
                    }
                }
            }

            component TopBarActionButton : Button {
                id: barActBtn
                implicitWidth: 38
                implicitHeight: 38
                padding: 0
                flat: true
                contentItem: Text {
                    text: barActBtn.text
                    font.family: phosphorFont.name
                    font.pixelSize: 20
                    font.bold: barActBtn.highlighted
                    color: barActBtn.enabled ? (barActBtn.highlighted ? "#0078D7" : "#FFFFFF") : "#666666"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: barActBtn.hovered && !barActBtn.highlighted ? "#3E4044" : "transparent"
                    radius: 4
                }
            }

            function prepareTabSwitch(keepText, keepShape, keepSticker) {
                if (!keepText && canvasItem.textBoxActive) canvasItem.commitTextBox()
                if (!keepShape && canvasItem.shapeBoxActive) canvasItem.commitActiveShape()
                if (!keepSticker && canvasItem.stickerBoxActive) canvasItem.commitActiveSticker()
                if (canvasItem.cropActive) canvasItem.cancelCrop()
                if (canvasItem.hasSelection) canvasItem.clearSelection()
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 12
                anchors.rightMargin: 12
                spacing: 6

                Button {
                    id: btnMenu
                    objectName: "btnMenu"
                    property string iconGlyph: "\ue2f0"
                    text: "Menu"
                    implicitWidth: 88
                    implicitHeight: 40
                    padding: 0
                    flat: true
                    highlighted: window.menuOpen
                    onClicked: window.menuOpen = !window.menuOpen

                    contentItem: Row {
                        spacing: 8
                        anchors.centerIn: parent
                        Text {
                            text: btnMenu.iconGlyph
                            font.family: phosphorFont.name
                            font.pixelSize: 18
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            text: btnMenu.text
                            font.pixelSize: 12
                            font.bold: true
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    background: Rectangle {
                        radius: 4
                        color: btnMenu.highlighted ? "#0072CE" : (btnMenu.hovered ? "#3E4044" : "transparent")
                    }
                }

                RowLayout {
                    id: topNavRow
                    objectName: "topNavRow"
                    spacing: 4

                    TopNavButton {
                        id: btnTabBrushes
                        objectName: "btnTabBrushes"
                        iconGlyph: "\ue6f0"
                        text: "Pincéis"
                        highlighted: window.activeTab === 0
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 0
                            if (canvasItem.currentTool === GoldenCanvasItem.TextTool ||
                                canvasItem.currentTool === GoldenCanvasItem.ShapeTool ||
                                canvasItem.currentTool === GoldenCanvasItem.StickerTool ||
                                canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
                                canvasItem.currentTool === GoldenCanvasItem.LassoTool) {
                                canvasItem.currentTool = GoldenCanvasItem.MarkerTool
                            }
                        }
                    }

                    TopNavButton {
                        id: btnTabShapes
                        objectName: "btnTabShapes"
                        iconGlyph: "\uec5e"
                        text: "Formas 2D"
                        highlighted: window.activeTab === 4
                        onClicked: {
                            topBar.prepareTabSwitch(false, true, false)
                            window.activeTab = 4
                            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                        }
                    }

                    TopNavButton {
                        id: btnTabStickers
                        objectName: "btnTabStickers"
                        iconGlyph: "\ue5ac"
                        text: "Autocolantes"
                        highlighted: window.activeTab === 5
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, true)
                            window.activeTab = 5
                            canvasItem.currentTool = GoldenCanvasItem.StickerTool
                        }
                    }

                    TopNavButton {
                        id: btnTabText
                        objectName: "btnTabText"
                        iconGlyph: "\ue48a"
                        text: "Texto"
                        highlighted: window.activeTab === 3
                        onClicked: {
                            topBar.prepareTabSwitch(true, false, false)
                            window.activeTab = 3
                            canvasItem.currentTool = GoldenCanvasItem.TextTool
                        }
                    }

                    TopNavButton {
                        id: btnTabEffects
                        objectName: "btnTabEffects"
                        iconGlyph: "\ue6b6"
                        text: "Efeitos"
                        highlighted: window.activeTab === 6
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 6
                        }
                    }

                    TopNavButton {
                        id: btnTabCanvas
                        objectName: "btnTabCanvas"
                        iconGlyph: "\ue626"
                        text: "Tela"
                        highlighted: window.activeTab === 1
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 1
                        }
                    }

                    TopNavButton {
                        id: btnTabLayers
                        objectName: "btnTabLayers"
                        iconGlyph: "\ue466"
                        text: "Camadas"
                        highlighted: window.activeTab === 2
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 2
                        }
                    }

                    Rectangle {
                        implicitWidth: 1
                        implicitHeight: 28
                        color: "#444444"
                        Layout.alignment: Qt.AlignVCenter
                        Layout.leftMargin: 4
                        Layout.rightMargin: 4
                    }

                    TopBarActionButton {
                        id: btnToolSelect
                        objectName: "btnToolSelect"
                        text: "\ue69a"
                        ToolTip.visible: hovered
                        ToolTip.text: "Selecionar"
                        highlighted: canvasItem.currentTool === GoldenCanvasItem.SelectTool
                        onClicked: canvasItem.currentTool = GoldenCanvasItem.SelectTool
                    }

                    TopBarActionButton {
                        id: btnToolLasso
                        objectName: "btnToolLasso"
                        text: "\uedc6"
                        ToolTip.visible: hovered
                        ToolTip.text: "Laço livre"
                        highlighted: canvasItem.currentTool === GoldenCanvasItem.LassoTool
                        onClicked: canvasItem.currentTool = GoldenCanvasItem.LassoTool
                    }

                    TopBarActionButton {
                        id: btnToolCrop
                        objectName: "btnToolCrop"
                        text: "\ue1d4"
                        ToolTip.visible: hovered
                        ToolTip.text: "Recortar"
                        highlighted: canvasItem.currentTool === GoldenCanvasItem.CropTool
                        onClicked: canvasItem.currentTool = GoldenCanvasItem.CropTool
                    }
                }

                Item { Layout.fillWidth: true }

                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 4

                    TopBarActionButton {
                        id: btnUndo
                        objectName: "btnUndo"
                        text: "\ue038"
                        ToolTip.visible: hovered
                        ToolTip.text: "Desfazer (Ctrl+Z)"
                        enabled: canvasItem.canUndo
                        onClicked: canvasItem.undo()
                    }

                    TopBarActionButton {
                        id: btnRedo
                        objectName: "btnRedo"
                        text: "\ue036"
                        ToolTip.visible: hovered
                        ToolTip.text: "Refazer (Ctrl+Y)"
                        enabled: canvasItem.canRedo
                        onClicked: canvasItem.redo()
                    }

                    TopBarActionButton {
                        id: btnHistory
                        objectName: "btnHistory"
                        text: "\ue19a"
                        ToolTip.visible: hovered
                        ToolTip.text: "Histórico"
                        highlighted: window.historyBarOpen
                        onClicked: window.historyBarOpen = !window.historyBarOpen
                    }
                }
            }
        }

        // Barra de histórico suspensa
        Rectangle {
            id: historyBar
            objectName: "historyBar"
            Layout.fillWidth: true
            height: 40
            color: "#2B2B2B"
            visible: window.historyBarOpen

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                spacing: 12

                Text {
                    text: "Histórico"
                    font.pixelSize: 12
                    font.bold: true
                    color: "#FFFFFF"
                }

                Slider {
                    id: sliderHistory
                    objectName: "sliderHistory"
                    Layout.fillWidth: true
                    from: 0
                    to: Math.max(1, canvasItem.historyCount)
                    stepSize: 1
                    live: true

                    function applyValue() {
                        canvasItem.goToHistoryIndex(Math.round(value))
                    }

                    onMoved: applyValue()
                    onValueChanged: {
                        if (pressed) {
                            applyValue()
                        }
                    }

                    Binding {
                        target: sliderHistory
                        property: "value"
                        value: canvasItem.historyIndex
                        when: !sliderHistory.pressed
                        restoreMode: Binding.RestoreBindingOrValue
                    }
                }

                Text {
                    text: canvasItem.historyIndex + " / " + canvasItem.historyCount
                    font.pixelSize: 11
                    color: "#D0D0D0"
                }

                TopBarActionButton {
                    id: btnCloseHistory
                    objectName: "btnCloseHistory"
                    implicitWidth: 32
                    implicitHeight: 32
                    text: "\ue5cd"
                    ToolTip.text: "Fechar"
                    onClicked: window.historyBarOpen = false
                }
            }
        }

        // Zona central e painel lateral
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // Área de trabalho central
            Rectangle {
                id: workspace
                objectName: "workspace"
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#B5B8B6"
                clip: true
                focus: true

                Keys.onPressed: function(event) {
                    if (event.key === Qt.Key_Space && !event.isAutoRepeat) {
                        window.spacePressed = true
                    } else if (event.key === Qt.Key_Shift && !event.isAutoRepeat) {
                        canvasItem.shiftPressed = true
                    }
                }
                Keys.onReleased: function(event) {
                    if (event.key === Qt.Key_Space && !event.isAutoRepeat) {
                        window.spacePressed = false
                    } else if (event.key === Qt.Key_Shift && !event.isAutoRepeat) {
                        canvasItem.shiftPressed = false
                    }
                }

                PinchHandler {
                    id: workspacePinchHandler
                    target: null
                    property real startZoom: 1.0
                    onActiveChanged: {
                        if (active) {
                            startZoom = canvasItem.zoom
                        }
                    }
                    onActiveScaleChanged: {
                        if (active) {
                            canvasItem.setZoomAnchored(startZoom * activeScale, centroid.position.x, centroid.position.y)
                        }
                    }
                }

                MouseArea {
                    id: workspacePanArea
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.MiddleButton
                    property point lastPos: Qt.point(0, 0)
                    property bool isPanning: false

                    cursorShape: isPanning ? Qt.ClosedHandCursor : (window.spacePressed ? Qt.OpenHandCursor : Qt.ArrowCursor)

                    onPressed: function(mouse) {
                        if (mouse.button === Qt.MiddleButton || window.spacePressed) {
                            isPanning = true
                            lastPos = Qt.point(mouse.x, mouse.y)
                        }
                    }

                    onPositionChanged: function(mouse) {
                        if (isPanning) {
                            var dx = mouse.x - lastPos.x
                            var dy = mouse.y - lastPos.y
                            lastPos = Qt.point(mouse.x, mouse.y)
                            canvasItem.panBy(dx, dy)
                        }
                    }

                    onReleased: function(mouse) {
                        if (isPanning) {
                            isPanning = false
                        }
                    }

                    onWheel: function(wheel) {
                        if (wheel.angleDelta.y !== 0) {
                            var factor = Math.pow(1.25, wheel.angleDelta.y / 120.0)
                            canvasItem.setZoomAnchored(canvasItem.zoom * factor, wheel.x, wheel.y)
                        }
                        wheel.accepted = true
                    }
                }

                Item {
                    id: canvasContainer
                    objectName: "canvasContainer"
                    visible: canvasItem.showCanvas
                    x: canvasItem.panX
                    y: canvasItem.panY
                    width: canvasItem.canvasWidth
                    height: canvasItem.canvasHeight
                    scale: canvasItem.zoom
                    smooth: false
                    antialiasing: false
                    transformOrigin: Item.TopLeft

                    // Sombra suave projetada da tela (efeito de folha suspensa do Paint 3D)
                    Rectangle {
                        anchors.fill: parent
                        anchors.leftMargin: 2
                        anchors.topMargin: 2
                        anchors.rightMargin: -4
                        anchors.bottomMargin: -4
                        color: "#25000000"
                        radius: 2
                    }

                    Rectangle {
                        anchors.fill: parent
                        color: canvasItem.canvasTransparent ? "transparent" : "white"
                        border.color: "#888888"
                        border.width: 1
                    }

                    GoldenCanvasItem {
                        id: canvasItem
                        objectName: "canvasItem"
                        anchors.fill: parent
                        viewportWidth: workspace.width
                        viewportHeight: workspace.height
                        smooth: false
                        antialiasing: false

                        MouseArea {
                            id: canvasMouseArea
                            objectName: "canvasMouseArea"
                            anchors.fill: parent
                            preventStealing: true
                            hoverEnabled: true
                            acceptedButtons: Qt.LeftButton | Qt.MiddleButton | Qt.RightButton

                            function isBrushLikeTool(t) {
                                return t === GoldenCanvasItem.BrushTool ||
                                       (t >= GoldenCanvasItem.MarkerTool && t <= GoldenCanvasItem.SprayCanTool)
                            }

                            cursorShape: {
                                if (window.spacePressed) return isPanning ? Qt.ClosedHandCursor : Qt.OpenHandCursor
                                if (canvasItem.activeLayerHidden) return Qt.ForbiddenCursor
                                if (canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool) return Qt.CrossCursor
                                return Qt.ArrowCursor
                            }

                            property point lastPanPos: Qt.point(0, 0)
                            property bool isPanning: false
                            property bool isRightErasing: false
                            property bool isLeftStroking: false

                            onPressed: function(mouse) {
                                if (mouse.button === Qt.MiddleButton || window.spacePressed) {
                                    isPanning = true
                                    lastPanPos = canvasMouseArea.mapToItem(workspace, mouse.x, mouse.y)
                                    return
                                }
                                if (mouse.button === Qt.RightButton) {
                                    if (isBrushLikeTool(canvasItem.currentTool) || canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                                        if (mouse.modifiers & Qt.ShiftModifier) {
                                            isRightErasing = false
                                            canvasItem.eraseLineFromLast(Math.floor(mouse.x), Math.floor(mouse.y))
                                        } else {
                                            isRightErasing = true
                                            canvasItem.startRightErase(Math.floor(mouse.x), Math.floor(mouse.y))
                                        }
                                    }
                                    return
                                }
                                if (mouse.button === Qt.LeftButton) {
                                    if (mouse.modifiers & Qt.AltModifier) {
                                        isLeftStroking = false
                                        canvasItem.quickEyedropper(Math.floor(mouse.x), Math.floor(mouse.y))
                                        return
                                    }
                                    if ((mouse.modifiers & Qt.ShiftModifier) && isBrushLikeTool(canvasItem.currentTool)) {
                                        isLeftStroking = false
                                        canvasItem.strokeLineFromLast(Math.floor(mouse.x), Math.floor(mouse.y))
                                        return
                                    }
                                    isLeftStroking = true
                                    canvasItem.startStroke(Math.floor(mouse.x), Math.floor(mouse.y))
                                }
                            }

                            onPositionChanged: function(mouse) {
                                canvasItem.shiftPressed = (mouse.modifiers & Qt.ShiftModifier) !== 0
                                canvasItem.updateHoverPixel(Math.floor(mouse.x), Math.floor(mouse.y))
                                if (isPanning) {
                                    var p = canvasMouseArea.mapToItem(workspace, mouse.x, mouse.y)
                                    var dx = p.x - lastPanPos.x
                                    var dy = p.y - lastPanPos.y
                                    lastPanPos = p
                                    canvasItem.panBy(dx, dy)
                                    return
                                }
                                if (isRightErasing && (mouse.buttons & Qt.RightButton)) {
                                    canvasItem.continueRightErase(Math.floor(mouse.x), Math.floor(mouse.y))
                                    return
                                }
                                if (isLeftStroking && (mouse.buttons & Qt.LeftButton)) {
                                    canvasItem.continueStroke(Math.floor(mouse.x), Math.floor(mouse.y))
                                }
                            }

                            onReleased: function(mouse) {
                                if (isPanning) {
                                    isPanning = false
                                    return
                                }
                                if (mouse.button === Qt.RightButton && isRightErasing) {
                                    isRightErasing = false
                                    canvasItem.endRightErase()
                                    return
                                }
                                if (mouse.button === Qt.LeftButton && isLeftStroking) {
                                    isLeftStroking = false
                                    canvasItem.endStroke()
                                }
                            }

                            onExited: canvasItem.clearHoverPixel()

                            onWheel: function(wheel) {
                                if (wheel.angleDelta.y !== 0) {
                                    var factor = Math.pow(1.25, wheel.angleDelta.y / 120.0)
                                    var p = canvasMouseArea.mapToItem(workspace, wheel.x, wheel.y)
                                    canvasItem.setZoomAnchored(canvasItem.zoom * factor, p.x, p.y)
                                }
                                wheel.accepted = true
                            }
                        }
                    }

                    Rectangle {
                        id: textBoxOverlay
                        objectName: "textBoxOverlay"
                        visible: canvasItem.textBoxActive
                        x: canvasItem.textBoxRect.x
                        y: canvasItem.textBoxRect.y
                        width: canvasItem.textBoxRect.width
                        height: canvasItem.textBoxRect.height
                        z: 5
                        color: canvasItem.textOpaqueBackground ? "#FFFFFF" : "transparent"

                        Canvas {
                            id: textBoxDashBorder
                            anchors.fill: parent
                            onWidthChanged: requestPaint()
                            onHeightChanged: requestPaint()
                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.clearRect(0, 0, width, height)
                                ctx.strokeStyle = "#0078D7"
                                ctx.lineWidth = 1
                                ctx.setLineDash([4, 3])
                                ctx.strokeRect(0.5, 0.5, Math.max(1, width - 1), Math.max(1, height - 1))
                            }
                        }

                        TextEdit {
                            id: textBoxInput
                            objectName: "textBoxInput"
                            anchors.fill: parent
                            anchors.margins: 4
                            font.family: canvasItem.textFontFamily
                            font.pointSize: canvasItem.textFontSize
                            font.bold: canvasItem.textBold
                            font.italic: canvasItem.textItalic
                            font.underline: canvasItem.textUnderline
                            font.strikeout: canvasItem.textStrike
                            horizontalAlignment: canvasItem.textAlignment === 1 ? TextEdit.AlignHCenter : (canvasItem.textAlignment === 2 ? TextEdit.AlignRight : TextEdit.AlignLeft)
                            wrapMode: TextEdit.Wrap
                            color: canvasItem.activeColor
                            selectByMouse: true
                            onTextChanged: {
                                if (canvasItem.textContent !== text) {
                                    canvasItem.textContent = text
                                }
                            }
                            Keys.onEscapePressed: canvasItem.cancelTextBox()

                            Connections {
                                target: canvasItem
                                function onTextBoxChanged() {
                                    if (canvasItem.textBoxActive) {
                                        if (textBoxInput.text !== canvasItem.textContent) {
                                            textBoxInput.text = canvasItem.textContent
                                        }
                                        textBoxInput.forceActiveFocus()
                                    } else {
                                        textBoxInput.text = ""
                                        textBoxInput.focus = false
                                        canvasItem.forceActiveFocus()
                                    }
                                }
                            }
                        }

                        Rectangle {
                            id: textBoxResizeHandle
                            objectName: "textBoxResizeHandle"
                            width: 10
                            height: 18
                            anchors.right: parent.right
                            anchors.rightMargin: -5
                            anchors.verticalCenter: parent.verticalCenter
                            color: "#0078D7"
                            border.color: "#FFFFFF"
                            border.width: 1

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                cursorShape: Qt.SizeHorCursor
                                property real dragStartX: 0
                                property int startW: 0

                                onPressed: function(mouse) {
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    dragStartX = p.x
                                    startW = canvasItem.textBoxRect.width
                                }

                                onPositionChanged: function(mouse) {
                                    if (pressed) {
                                        var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                        var newW = Math.max(24, Math.round(startW + (p.x - dragStartX)))
                                        canvasItem.resizeTextBox(newW, canvasItem.textBoxRect.height)
                                    }
                                }
                            }
                        }
                    }

                    Item {
                        id: cropOverlay
                        objectName: "cropOverlay"
                        visible: canvasItem.cropActive
                        anchors.fill: parent
                        z: 6

                        Rectangle {
                            id: cropMaskTop
                            objectName: "cropMaskTop"
                            x: 0
                            y: 0
                            width: parent.width
                            height: Math.max(0, canvasItem.cropRect.y)
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropMaskBottom
                            objectName: "cropMaskBottom"
                            x: 0
                            y: canvasItem.cropRect.y + canvasItem.cropRect.height
                            width: parent.width
                            height: Math.max(0, parent.height - (canvasItem.cropRect.y + canvasItem.cropRect.height))
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropMaskLeft
                            objectName: "cropMaskLeft"
                            x: 0
                            y: canvasItem.cropRect.y
                            width: Math.max(0, canvasItem.cropRect.x)
                            height: canvasItem.cropRect.height
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropMaskRight
                            objectName: "cropMaskRight"
                            x: canvasItem.cropRect.x + canvasItem.cropRect.width
                            y: canvasItem.cropRect.y
                            width: Math.max(0, parent.width - (canvasItem.cropRect.x + canvasItem.cropRect.width))
                            height: canvasItem.cropRect.height
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropFrame
                            objectName: "cropFrame"
                            x: canvasItem.cropRect.x
                            y: canvasItem.cropRect.y
                            width: canvasItem.cropRect.width
                            height: canvasItem.cropRect.height
                            color: "transparent"
                            border.color: "#0078D7"
                            border.width: 2

                            MouseArea {
                                id: cropMoveArea
                                objectName: "cropMoveArea"
                                anchors.fill: parent
                                anchors.margins: 6
                                preventStealing: true
                                cursorShape: Qt.SizeAllCursor
                                property real startMouseX: 0
                                property real startMouseY: 0
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    startMouseX = p.x
                                    startMouseY = p.y
                                    startRect = canvasItem.cropRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (pressed) {
                                        var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                        var dx = Math.round(p.x - startMouseX)
                                        var dy = Math.round(p.y - startMouseY)
                                        var nx = Math.max(0, Math.min(canvasItem.canvasWidth - startRect.width, startRect.x + dx))
                                        var ny = Math.max(0, Math.min(canvasItem.canvasHeight - startRect.height, startRect.y + dy))
                                        canvasItem.setCropRect(nx, ny, startRect.width, startRect.height)
                                    }
                                }
                            }

                            component CropHandle : Rectangle {
                                property int modeX: 0
                                property int modeY: 0
                                width: 10
                                height: 10
                                color: "#FFFFFF"
                                border.color: "#0078D7"
                                border.width: 2

                                MouseArea {
                                    anchors.fill: parent
                                    anchors.margins: -4
                                    preventStealing: true
                                    property rect startRect: Qt.rect(0, 0, 1, 1)

                                    onPressed: function(mouse) {
                                        startRect = canvasItem.cropRect
                                    }

                                    onPositionChanged: function(mouse) {
                                        if (!pressed) return
                                        var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                        var px = Math.round(p.x)
                                        var py = Math.round(p.y)
                                        var nx = startRect.x
                                        var ny = startRect.y
                                        var nw = startRect.width
                                        var nh = startRect.height

                                        if (parent.modeX === -1) {
                                            var rightEdge = startRect.x + startRect.width
                                            nx = Math.max(0, Math.min(rightEdge - 1, px))
                                            nw = rightEdge - nx
                                        } else if (parent.modeX === 1) {
                                            var newRight = Math.max(startRect.x + 1, Math.min(canvasItem.canvasWidth, px))
                                            nw = newRight - startRect.x
                                        }

                                        if (parent.modeY === -1) {
                                            var bottomEdge = startRect.y + startRect.height
                                            ny = Math.max(0, Math.min(bottomEdge - 1, py))
                                            nh = bottomEdge - ny
                                        } else if (parent.modeY === 1) {
                                            var newBottom = Math.max(startRect.y + 1, Math.min(canvasItem.canvasHeight, py))
                                            nh = newBottom - startRect.y
                                        }

                                        canvasItem.setCropRect(nx, ny, nw, nh)
                                    }
                                }
                            }

                            CropHandle {
                                id: cropHandleTL
                                objectName: "cropHandleTL"
                                modeX: -1; modeY: -1
                                anchors.left: parent.left; anchors.leftMargin: -5
                                anchors.top: parent.top; anchors.topMargin: -5
                            }
                            CropHandle {
                                id: cropHandleT
                                objectName: "cropHandleT"
                                modeX: 0; modeY: -1
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.top; anchors.topMargin: -5
                            }
                            CropHandle {
                                id: cropHandleTR
                                objectName: "cropHandleTR"
                                modeX: 1; modeY: -1
                                anchors.right: parent.right; anchors.rightMargin: -5
                                anchors.top: parent.top; anchors.topMargin: -5
                            }
                            CropHandle {
                                id: cropHandleR
                                objectName: "cropHandleR"
                                modeX: 1; modeY: 0
                                anchors.right: parent.right; anchors.rightMargin: -5
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            CropHandle {
                                id: cropHandleBR
                                objectName: "cropHandleBR"
                                modeX: 1; modeY: 1
                                anchors.right: parent.right; anchors.rightMargin: -5
                                anchors.bottom: parent.bottom; anchors.bottomMargin: -5
                            }
                            CropHandle {
                                id: cropHandleB
                                objectName: "cropHandleB"
                                modeX: 0; modeY: 1
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.bottom: parent.bottom; anchors.bottomMargin: -5
                            }
                            CropHandle {
                                id: cropHandleBL
                                objectName: "cropHandleBL"
                                modeX: -1; modeY: 1
                                anchors.left: parent.left; anchors.leftMargin: -5
                                anchors.bottom: parent.bottom; anchors.bottomMargin: -5
                            }
                            CropHandle {
                                id: cropHandleL
                                objectName: "cropHandleL"
                                modeX: -1; modeY: 0
                                anchors.left: parent.left; anchors.leftMargin: -5
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }

                    Item {
                        id: shapeBoxOverlay
                        objectName: "shapeBoxOverlay"
                        visible: canvasItem.shapeBoxActive
                        x: canvasItem.shapeBoxRect.x
                        y: canvasItem.shapeBoxRect.y
                        width: canvasItem.shapeBoxRect.width
                        height: canvasItem.shapeBoxRect.height
                        rotation: canvasItem.shapeRotation
                        transformOrigin: Item.Center
                        z: 6

                        Rectangle {
                            anchors.fill: parent
                            color: "transparent"
                            border.color: "#0078D7"
                            border.width: 1
                        }

                        MouseArea {
                            id: shapeMoveArea
                            objectName: "shapeMoveArea"
                            anchors.fill: parent
                            anchors.margins: 6
                            preventStealing: true
                            cursorShape: Qt.SizeAllCursor
                            property real startMouseX: 0
                            property real startMouseY: 0
                            property rect startRect: Qt.rect(0, 0, 1, 1)

                            onPressed: function(mouse) {
                                var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                startMouseX = p.x
                                startMouseY = p.y
                                startRect = canvasItem.shapeBoxRect
                            }

                            onPositionChanged: function(mouse) {
                                if (pressed) {
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    var dx = Math.round(p.x - startMouseX)
                                    var dy = Math.round(p.y - startMouseY)
                                    canvasItem.setShapeBoxRect(startRect.x + dx, startRect.y + dy, startRect.width, startRect.height)
                                }
                            }
                        }

                        component ShapeHandle : Rectangle {
                            property int modeX: 0
                            property int modeY: 0
                            width: 10
                            height: 10
                            color: "#FFFFFF"
                            border.color: "#0078D7"
                            border.width: 2

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    startRect = canvasItem.shapeBoxRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    var px = Math.round(p.x)
                                    var py = Math.round(p.y)
                                    var nx = startRect.x
                                    var ny = startRect.y
                                    var nw = startRect.width
                                    var nh = startRect.height

                                    if (parent.modeX === -1) {
                                        var rightEdge = startRect.x + startRect.width
                                        nx = Math.min(rightEdge - 4, px)
                                        nw = rightEdge - nx
                                    } else if (parent.modeX === 1) {
                                        nw = Math.max(4, px - startRect.x)
                                    }

                                    if (parent.modeY === -1) {
                                        var bottomEdge = startRect.y + startRect.height
                                        ny = Math.min(bottomEdge - 4, py)
                                        nh = bottomEdge - ny
                                    } else if (parent.modeY === 1) {
                                        nh = Math.max(4, py - startRect.y)
                                    }

                                    canvasItem.setShapeBoxRect(nx, ny, nw, nh)
                                }
                            }
                        }

                        ShapeHandle { objectName: "shapeHandleTL"; modeX: -1; modeY: -1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleT"; modeX: 0; modeY: -1; anchors.horizontalCenter: parent.horizontalCenter; anchors.top: parent.top; anchors.topMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleTR"; modeX: 1; modeY: -1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleR"; modeX: 1; modeY: 0; anchors.right: parent.right; anchors.rightMargin: -5; anchors.verticalCenter: parent.verticalCenter }
                        ShapeHandle { objectName: "shapeHandleBR"; modeX: 1; modeY: 1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleB"; modeX: 0; modeY: 1; anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleBL"; modeX: -1; modeY: 1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleL"; modeX: -1; modeY: 0; anchors.left: parent.left; anchors.leftMargin: -5; anchors.verticalCenter: parent.verticalCenter }

                        Rectangle {
                            width: 2
                            height: 18
                            color: "#0078D7"
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                        }

                        Rectangle {
                            id: shapeRotateHandle
                            objectName: "shapeRotateHandle"
                            width: 16
                            height: 16
                            radius: 8
                            color: "#0078D7"
                            border.color: "#FFFFFF"
                            border.width: 2
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 16

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                preventStealing: true
                                cursorShape: Qt.CrossCursor

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    var cx = canvasItem.shapeBoxRect.x + canvasItem.shapeBoxRect.width * 0.5
                                    var cy = canvasItem.shapeBoxRect.y + canvasItem.shapeBoxRect.height * 0.5
                                    var deg = Math.atan2(p.y - cy, p.x - cx) * 180.0 / Math.PI + 90.0
                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        deg = Math.round(deg / 15.0) * 15.0
                                    }
                                    canvasItem.shapeRotation = deg
                                }
                            }
                        }

                        Row {
                            spacing: 4
                            anchors.left: parent.right
                            anchors.leftMargin: 8
                            anchors.top: parent.top

                            Button {
                                id: btnShapeStamp
                                objectName: "btnShapeStamp"
                                text: "\uea48"
                                font.family: phosphorFont.name
                                font.pixelSize: 16
                                width: 32
                                height: 32
                                ToolTip.visible: hovered
                                ToolTip.text: "Carimbo"
                                onClicked: canvasItem.stampActiveShape()
                            }

                            Button {
                                id: btnShapeCommit
                                objectName: "btnShapeCommit"
                                text: "\ue182"
                                font.family: phosphorFont.name
                                font.pixelSize: 16
                                width: 32
                                height: 32
                                highlighted: true
                                ToolTip.visible: hovered
                                ToolTip.text: "Confirmar"
                                onClicked: canvasItem.commitActiveShape()
                            }
                        }
                    }

                    Item {
                        id: stickerBoxOverlay
                        objectName: "stickerBoxOverlay"
                        visible: canvasItem.stickerBoxActive
                        x: canvasItem.stickerBoxRect.x
                        y: canvasItem.stickerBoxRect.y
                        width: canvasItem.stickerBoxRect.width
                        height: canvasItem.stickerBoxRect.height
                        rotation: canvasItem.stickerRotation
                        transformOrigin: Item.Center
                        z: 6

                        Rectangle {
                            anchors.fill: parent
                            color: "transparent"
                            border.color: "#0078D7"
                            border.width: 1
                        }

                        MouseArea {
                            id: stickerMoveArea
                            objectName: "stickerMoveArea"
                            anchors.fill: parent
                            anchors.margins: 6
                            preventStealing: true
                            cursorShape: Qt.SizeAllCursor
                            property real startMouseX: 0
                            property real startMouseY: 0
                            property rect startRect: Qt.rect(0, 0, 1, 1)

                            onPressed: function(mouse) {
                                var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                startMouseX = p.x
                                startMouseY = p.y
                                startRect = canvasItem.stickerBoxRect
                            }

                            onPositionChanged: function(mouse) {
                                if (pressed) {
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    var dx = Math.round(p.x - startMouseX)
                                    var dy = Math.round(p.y - startMouseY)
                                    canvasItem.setStickerBoxRect(startRect.x + dx, startRect.y + dy, startRect.width, startRect.height)
                                }
                            }
                        }

                        component StickerCornerHandle : Rectangle {
                            property int modeX: 1
                            property int modeY: 1
                            width: 10
                            height: 10
                            color: "#FFFFFF"
                            border.color: "#0078D7"
                            border.width: 2

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    startRect = canvasItem.stickerBoxRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    var px = Math.round(p.x)
                                    var py = Math.round(p.y)
                                    var nx = startRect.x
                                    var ny = startRect.y
                                    var nw = startRect.width
                                    var nh = startRect.height

                                    if (parent.modeX === -1) {
                                        var rightEdge = startRect.x + startRect.width
                                        nx = Math.min(rightEdge - 4, px)
                                        nw = rightEdge - nx
                                    } else {
                                        nw = Math.max(4, px - startRect.x)
                                    }

                                    if (parent.modeY === -1) {
                                        var bottomEdge = startRect.y + startRect.height
                                        ny = Math.min(bottomEdge - 4, py)
                                        nh = bottomEdge - ny
                                    } else {
                                        nh = Math.max(4, py - startRect.y)
                                    }

                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        var ratio = startRect.height > 0 ? (startRect.width / startRect.height) : 1.0
                                        nh = Math.max(4, Math.round(nw / ratio))
                                        if (parent.modeY === -1) {
                                            ny = (startRect.y + startRect.height) - nh
                                        }
                                    }

                                    canvasItem.setStickerBoxRect(nx, ny, nw, nh)
                                }
                            }
                        }

                        StickerCornerHandle { objectName: "stickerHandleTL"; modeX: -1; modeY: -1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        StickerCornerHandle { objectName: "stickerHandleTR"; modeX: 1; modeY: -1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        StickerCornerHandle { objectName: "stickerHandleBR"; modeX: 1; modeY: 1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        StickerCornerHandle { objectName: "stickerHandleBL"; modeX: -1; modeY: 1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }

                        Rectangle {
                            width: 2
                            height: 18
                            color: "#0078D7"
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                        }

                        Rectangle {
                            id: stickerRotateHandle
                            objectName: "stickerRotateHandle"
                            width: 16
                            height: 16
                            radius: 8
                            color: "#0078D7"
                            border.color: "#FFFFFF"
                            border.width: 2
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 16

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                preventStealing: true
                                cursorShape: Qt.CrossCursor

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasContainer, mouse.x, mouse.y)
                                    var cx = canvasItem.stickerBoxRect.x + canvasItem.stickerBoxRect.width * 0.5
                                    var cy = canvasItem.stickerBoxRect.y + canvasItem.stickerBoxRect.height * 0.5
                                    var deg = Math.atan2(p.y - cy, p.x - cx) * 180.0 / Math.PI + 90.0
                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        deg = Math.round(deg / 15.0) * 15.0
                                    }
                                    canvasItem.stickerRotation = deg
                                }
                            }
                        }

                        Row {
                            spacing: 4
                            anchors.left: parent.right
                            anchors.leftMargin: 8
                            anchors.top: parent.top

                            Button {
                                id: btnStickerStamp
                                objectName: "btnStickerStamp"
                                text: "\uea48"
                                font.family: phosphorFont.name
                                font.pixelSize: 16
                                width: 32
                                height: 32
                                ToolTip.visible: hovered
                                ToolTip.text: "Carimbo"
                                onClicked: canvasItem.stampActiveSticker()
                            }

                            Button {
                                id: btnStickerCommit
                                objectName: "btnStickerCommit"
                                text: "\ue182"
                                font.family: phosphorFont.name
                                font.pixelSize: 16
                                width: 32
                                height: 32
                                highlighted: true
                                ToolTip.visible: hovered
                                ToolTip.text: "Confirmar"
                                onClicked: canvasItem.commitActiveSticker()
                            }
                        }
                    }
                }

                GoldenViewportOverlay {
                    id: viewportOverlay
                    objectName: "viewportOverlay"
                    anchors.fill: parent
                    z: 5
                    enabled: false
                    canvas: canvasItem
                }

                // Indicador informativo de camada oculta modular
                HiddenLayerBanner {}

                Rectangle {
                    id: bannerError
                    objectName: "bannerError"
                    visible: canvasItem.lastError !== ""
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: parent.top
                    anchors.topMargin: canvasItem.activeLayerHidden ? 52 : 12
                    color: "#C62828"
                    radius: 4
                    height: 36
                    width: Math.min(parent.width - 32, errorBannerRow.implicitWidth + 24)
                    z: 15

                    Timer {
                        id: errorDismissTimer
                        interval: 6000
                        repeat: false
                        onTriggered: canvasItem.clearError()
                    }

                    Connections {
                        target: canvasItem
                        function onLastErrorChanged() {
                            if (canvasItem.lastError !== "") {
                                errorDismissTimer.restart()
                            } else {
                                errorDismissTimer.stop()
                            }
                        }
                    }

                    RowLayout {
                        id: errorBannerRow
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 8
                        spacing: 10

                        Text {
                            id: labelErrorBanner
                            objectName: "labelErrorBanner"
                            text: canvasItem.lastError
                            color: "#FFFFFF"
                            font.bold: true
                            font.pixelSize: 13
                            elide: Text.ElideRight
                            Layout.maximumWidth: Math.max(120, workspace.width - 140)
                        }

                        Button {
                            id: btnDismissError
                            objectName: "btnDismissError"
                            text: "Fechar"
                            implicitHeight: 24
                            font.pixelSize: 11
                            onClicked: canvasItem.clearError()
                        }
                    }
                }

                // Controlos de visualizacao (zoom) modulares
                ZoomControls {}

                ScrollBar {
                    id: vScrollBar
                    objectName: "workspaceVScrollBar"
                    z: 10
                    hoverEnabled: true
                    active: true
                    orientation: Qt.Vertical
                    width: 12
                    policy: ScrollBar.AsNeeded
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: hScrollBar.visible ? 12 : 0
                    readonly property real scaledH: canvasItem.canvasHeight * canvasItem.zoom
                    readonly property real totalH: scaledH + workspace.height
                    visible: scaledH > workspace.height || Math.abs(canvasItem.panY - (workspace.height - scaledH) * 0.5) > 2
                    size: Math.min(1.0, workspace.height / Math.max(1.0, totalH))
                    onPositionChanged: {
                        if (pressed) {
                            canvasItem.panY = workspace.height * 0.5 - position * totalH
                        }
                    }
                    Binding {
                        target: vScrollBar
                        property: "position"
                        value: Math.max(0.0, Math.min(1.0 - vScrollBar.size, (workspace.height * 0.5 - canvasItem.panY) / Math.max(1.0, vScrollBar.totalH)))
                        when: !vScrollBar.pressed
                        restoreMode: Binding.RestoreBindingOrValue
                    }
                    background: Rectangle {
                        color: "#E0E0E0"
                    }
                    contentItem: Rectangle {
                        implicitWidth: 12
                        radius: 4
                        color: vScrollBar.pressed ? "#616161" : (vScrollBar.hovered ? "#757575" : "#9E9E9E")
                    }
                }

                ScrollBar {
                    id: hScrollBar
                    objectName: "workspaceHScrollBar"
                    z: 10
                    hoverEnabled: true
                    active: true
                    orientation: Qt.Horizontal
                    height: 12
                    policy: ScrollBar.AsNeeded
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.rightMargin: vScrollBar.visible ? 12 : 0
                    anchors.bottom: parent.bottom
                    readonly property real scaledW: canvasItem.canvasWidth * canvasItem.zoom
                    readonly property real totalW: scaledW + workspace.width
                    visible: scaledW > workspace.width || Math.abs(canvasItem.panX - (workspace.width - scaledW) * 0.5) > 2
                    size: Math.min(1.0, workspace.width / Math.max(1.0, totalW))
                    onPositionChanged: {
                        if (pressed) {
                            canvasItem.panX = workspace.width * 0.5 - position * totalW
                        }
                    }
                    Binding {
                        target: hScrollBar
                        property: "position"
                        value: Math.max(0.0, Math.min(1.0 - hScrollBar.size, (workspace.width * 0.5 - canvasItem.panX) / Math.max(1.0, hScrollBar.totalW)))
                        when: !hScrollBar.pressed
                        restoreMode: Binding.RestoreBindingOrValue
                    }
                    background: Rectangle {
                        color: "#E0E0E0"
                    }
                    contentItem: Rectangle {
                        implicitHeight: 12
                        radius: 4
                        color: hScrollBar.pressed ? "#616161" : (hScrollBar.hovered ? "#757575" : "#9E9E9E")
                    }
                }
            }

            // Painel lateral direito (17,2 % da largura total, 329 px medidos)
            Rectangle {
                id: sidePanel
                Layout.preferredWidth: 329
                Layout.fillHeight: true
                color: "#F0F2F3"
                border.color: "#D1D5DB"
                border.width: 1

                // Painel de pincéis e ferramentas de arte (Tab 0)
                BrushesPanel {}
                ShapesPanel {}
                StickersPanel {}
                TextPanel {}
                EffectsPanel {}
                CanvasPanel {}
                LayersPanel {}
                SelectionPanel {}
            }
        }
    }

    // Painel de menu lateral esquerdo modular
    MainMenuOverlay {}

    // Modais modulares do documento
    ConfirmUnsavedModal {
        id: dialogConfirmUnsaved
    }

    FileOpenModal {
        id: fileOpenModal
    }

    FileInsertModal {
        id: fileInsertModal
    }

    FileSaveModal {
        id: fileSaveModal
    }

    ConfirmFlattenModal {
        id: dialogConfirmFlatten
    }

    Connections {
        target: canvasItem
        function onCanvasWidthChanged() {
            if (typeof inputCanvasWidth !== "undefined") {
                inputCanvasWidth.text = canvasItem.canvasWidth.toString()
            }
        }
        function onCanvasHeightChanged() {
            if (typeof inputCanvasHeight !== "undefined") {
                inputCanvasHeight.text = canvasItem.canvasHeight.toString()
            }
        }
    }

    ColorDialogModal {
        id: colorDialog
        objectName: "colorDialog"
        anchors.fill: parent
        z: 1000
        onColorAccepted: function(chosenColor, addToPalette) {
            canvasItem.activeColor = chosenColor
            if (addToPalette) {
                canvasItem.addColorToPalette(chosenColor)
            }
        }
    }
}
