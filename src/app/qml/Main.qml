import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ApplicationWindow {
    id: window
    visible: true
    width: 1280
    height: 800
    title: "golden_paint"
    color: "#363941"

    property int activeTab: 0
    property bool menuOpen: false
    property string pendingAction: ""

    Shortcut {
        sequences: ["Ctrl+Z"]
        onActivated: canvasItem.undo()
    }

    Shortcut {
        sequences: ["Ctrl+Y", "Ctrl+Shift+Z"]
        onActivated: canvasItem.redo()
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
        sequences: ["Ctrl+0"]
        onActivated: canvasItem.resetView(workspace.width, workspace.height)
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
            fileOpenModal.open()
        }
    }

    function triggerSave() {
        if (canvasItem.currentFilePath !== "") {
            canvasItem.saveFile(canvasItem.currentFilePath)
            menuOpen = false
        } else {
            triggerSaveAs()
        }
    }

    function triggerSaveAs() {
        fileSaveModal.open()
    }

    function executePendingAction() {
        if (pendingAction === "new") {
            canvasItem.newDocument()
            menuOpen = false
        } else if (pendingAction === "open") {
            fileOpenModal.open()
        }
        pendingAction = ""
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Barra superior
        Rectangle {
            id: topBar
            Layout.fillWidth: true
            Layout.preferredHeight: 60
            color: "#363941"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                spacing: 12

                Button {
                    id: btnMenu
                    objectName: "btnMenu"
                    text: "Menu"
                    Layout.preferredWidth: 70
                    Layout.preferredHeight: 38
                    onClicked: window.menuOpen = !window.menuOpen
                }

                Text {
                    text: "golden_paint"
                    color: "#ffffff"
                    font.bold: true
                    font.pixelSize: 16
                }

                RowLayout {
                    spacing: 4
                    Button {
                        id: btnTabBrushes
                        objectName: "btnTabBrushes"
                        text: "Pincéis"
                        highlighted: window.activeTab === 0
                        onClicked: window.activeTab = 0
                    }
                    Button {
                        id: btnTabCanvas
                        objectName: "btnTabCanvas"
                        text: "Tela"
                        highlighted: window.activeTab === 1
                        onClicked: window.activeTab = 1
                    }
                    Button {
                        id: btnTabLayers
                        objectName: "btnTabLayers"
                        text: "Camadas"
                        highlighted: window.activeTab === 2
                        onClicked: window.activeTab = 2
                    }
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnUndo
                    objectName: "btnUndo"
                    text: "Anular (Ctrl+Z)"
                    enabled: canvasItem.canUndo
                    onClicked: canvasItem.undo()
                }

                Button {
                    id: btnRedo
                    objectName: "btnRedo"
                    text: "Refazer (Ctrl+Y)"
                    enabled: canvasItem.canRedo
                    onClicked: canvasItem.redo()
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
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#B5B8B6"
                clip: true

                MouseArea {
                    id: workspacePanArea
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.MiddleButton
                    property point lastPos: Qt.point(0, 0)
                    property bool isPanning: false

                    onPressed: function(mouse) {
                        if (mouse.button === Qt.MiddleButton) {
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
                        if (mouse.button === Qt.MiddleButton) {
                            isPanning = false
                        }
                    }

                    onWheel: function(wheel) {
                        if (wheel.modifiers & Qt.ControlModifier) {
                            var factor = wheel.angleDelta.y > 0 ? 1.25 : 0.8
                            canvasItem.setZoomAnchored(canvasItem.zoom * factor, wheel.x, wheel.y)
                        }
                    }
                }

                Item {
                    id: canvasContainer
                    x: canvasItem.panX
                    y: canvasItem.panY
                    width: canvasItem.canvasWidth
                    height: canvasItem.canvasHeight
                    scale: canvasItem.zoom
                    transformOrigin: Item.TopLeft

                    Rectangle {
                        anchors.fill: parent
                        color: "white"
                        border.color: "#888888"
                        border.width: 1
                    }

                    GoldenCanvasItem {
                        id: canvasItem
                        objectName: "canvasItem"
                        anchors.fill: parent

                        MouseArea {
                            id: canvasMouseArea
                            objectName: "canvasMouseArea"
                            anchors.fill: parent
                            preventStealing: true
                            acceptedButtons: Qt.LeftButton | Qt.MiddleButton

                            cursorShape: {
                                if (canvasItem.activeLayerHidden) return Qt.ForbiddenCursor
                                if (canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool) return Qt.CrossCursor
                                return Qt.ArrowCursor
                            }

                            property point lastPanPos: Qt.point(0, 0)
                            property bool isPanning: false

                            onPressed: function(mouse) {
                                if (mouse.button === Qt.MiddleButton) {
                                    isPanning = true
                                    lastPanPos = canvasMouseArea.mapToItem(workspace, mouse.x, mouse.y)
                                    return
                                }
                                if (mouse.button === Qt.LeftButton) {
                                    canvasItem.startStroke(Math.round(mouse.x), Math.round(mouse.y))
                                }
                            }

                            onPositionChanged: function(mouse) {
                                if (isPanning) {
                                    var p = canvasMouseArea.mapToItem(workspace, mouse.x, mouse.y)
                                    var dx = p.x - lastPanPos.x
                                    var dy = p.y - lastPanPos.y
                                    lastPanPos = p
                                    canvasItem.panBy(dx, dy)
                                    return
                                }
                                if (mouse.buttons & Qt.LeftButton) {
                                    canvasItem.continueStroke(Math.round(mouse.x), Math.round(mouse.y))
                                }
                            }

                            onReleased: function(mouse) {
                                if (mouse.button === Qt.MiddleButton) {
                                    isPanning = false
                                    return
                                }
                                if (mouse.button === Qt.LeftButton) {
                                    canvasItem.endStroke()
                                }
                            }

                            onWheel: function(wheel) {
                                if (wheel.modifiers & Qt.ControlModifier) {
                                    var factor = wheel.angleDelta.y > 0 ? 1.25 : 0.8
                                    var p = canvasMouseArea.mapToItem(workspace, wheel.x, wheel.y)
                                    canvasItem.setZoomAnchored(canvasItem.zoom * factor, p.x, p.y)
                                }
                            }
                        }
                    }
                }

                // Indicação informativa de camada oculta
                Rectangle {
                    id: bannerHiddenLayer
                    objectName: "bannerHiddenLayer"
                    visible: canvasItem.activeLayerHidden
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: parent.top
                    anchors.topMargin: 12
                    color: "#D9534F"
                    radius: 4
                    height: 32
                    width: labelHiddenLayer.implicitWidth + 24
                    z: 5

                    Text {
                        id: labelHiddenLayer
                        objectName: "labelHiddenLayer"
                        anchors.centerIn: parent
                        text: "Camada oculta"
                        color: "#FFFFFF"
                        font.bold: true
                        font.pixelSize: 13
                    }
                }

                // Controlos de visualização (zoom) no canto inferior direito
                Rectangle {
                    id: zoomControls
                    objectName: "zoomControls"
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.margins: 16
                    height: 38
                    radius: 4
                    color: "#E0E0E0"
                    border.color: "#B0B0B0"
                    border.width: 1

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 4
                        spacing: 8

                        Button {
                            id: btnZoomOut
                            objectName: "btnZoomOut"
                            text: "-"
                            Layout.preferredWidth: 28
                            Layout.fillHeight: true
                            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)
                        }

                        Slider {
                            id: sliderZoom
                            objectName: "sliderZoom"
                            Layout.preferredWidth: 120
                            from: 12.5
                            to: 800
                            value: canvasItem.zoom * 100
                            onMoved: canvasItem.setZoomAnchored(value / 100, workspace.width / 2, workspace.height / 2)
                        }

                        Button {
                            id: btnZoomIn
                            objectName: "btnZoomIn"
                            text: "+"
                            Layout.preferredWidth: 28
                            Layout.fillHeight: true
                            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)
                        }

                        Button {
                            id: btnZoomReset
                            objectName: "btnZoomReset"
                            text: Math.round(canvasItem.zoom * 100) + " %"
                            Layout.fillHeight: true
                            onClicked: canvasItem.resetView(workspace.width, workspace.height)
                        }
                    }
                }
            }

            // Painel lateral direito (17,2 % da largura total, 329 px medidos)
            Rectangle {
                id: sidePanel
                Layout.preferredWidth: 329
                Layout.fillHeight: true
                color: "#F0F2F3"
                border.color: "#d0d0d0"
                border.width: 1

                // Painel de pincéis e ferramentas de arte (Tab 0)
                ColumnLayout {
                    id: brushesPanelLayout
                    objectName: "brushesPanelLayout"
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 16
                    visible: window.activeTab === 0

                    Text {
                        text: "Ferramentas de arte"
                        font.bold: true
                        font.pixelSize: 15
                        color: "#333333"
                    }

                    // Grelha de ferramentas
                    GridLayout {
                        columns: 2
                        columnSpacing: 8
                        rowSpacing: 8
                        Layout.fillWidth: true

                        Button {
                            id: btnToolBrush
                            objectName: "btnToolBrush"
                            text: "Pincel"
                            Layout.fillWidth: true
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.BrushTool
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.BrushTool
                        }

                        Button {
                            id: btnToolEraser
                            objectName: "btnToolEraser"
                            text: "Borracha"
                            Layout.fillWidth: true
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.EraserTool
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.EraserTool
                        }

                        Button {
                            id: btnToolFill
                            objectName: "btnToolFill"
                            text: "Balde"
                            Layout.fillWidth: true
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.FloodFillTool
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.FloodFillTool
                        }

                        Button {
                            id: btnToolEyeDropper
                            objectName: "btnToolEyeDropper"
                            text: "Conta-gotas"
                            Layout.fillWidth: true
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
                        }
                    }

                    // Controlos de traço
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        visible: canvasItem.currentTool !== GoldenCanvasItem.FloodFillTool && canvasItem.currentTool !== GoldenCanvasItem.EyeDropperTool

                        Text {
                            text: "Espessura: " + (canvasItem.currentTool === GoldenCanvasItem.EraserTool ? canvasItem.eraserSize : canvasItem.brushSize) + " px"
                            font.pixelSize: 13
                        }

                        Slider {
                            id: sliderSize
                            Layout.fillWidth: true
                            from: 1
                            to: 100
                            value: canvasItem.currentTool === GoldenCanvasItem.EraserTool ? canvasItem.eraserSize : canvasItem.brushSize
                            onMoved: {
                                if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                                    canvasItem.eraserSize = Math.round(value)
                                } else {
                                    canvasItem.brushSize = Math.round(value)
                                }
                            }
                        }

                        Text {
                            text: "Opacidade: " + canvasItem.brushOpacity + " %"
                            font.pixelSize: 13
                            visible: canvasItem.currentTool === GoldenCanvasItem.BrushTool
                        }

                        Slider {
                            id: sliderOpacity
                            Layout.fillWidth: true
                            from: 0
                            to: 100
                            value: canvasItem.brushOpacity
                            visible: canvasItem.currentTool === GoldenCanvasItem.BrushTool
                            onMoved: canvasItem.brushOpacity = Math.round(value)
                        }
                    }

                    // Área de cor (oculta na borracha)
                    ColumnLayout {
                        id: colorSection
                        Layout.fillWidth: true
                        spacing: 12
                        visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool

                        Text {
                            text: "Cor ativa"
                            font.bold: true
                            font.pixelSize: 14
                        }

                        RowLayout {
                            spacing: 12

                            Rectangle {
                                id: activeColorDisplay
                                objectName: "activeColorDisplay"
                                width: 44
                                height: 44
                                color: canvasItem.activeColor
                                border.color: "#888888"
                                border.width: 2
                                radius: 4
                            }

                            Button {
                                text: "Pipeta"
                                highlighted: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool
                                onClicked: canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
                            }
                        }

                        Text {
                            text: "Paleta"
                            font.pixelSize: 13
                        }

                        // Matriz de 18 amostras quadradas em 3 linhas e 6 colunas (44x44 px, passo de 45 px)
                        Grid {
                            id: paletteGrid
                            objectName: "paletteGrid"
                            columns: 6
                            columnSpacing: 1
                            rowSpacing: 1

                            Repeater {
                                id: paletteRepeater
                                objectName: "paletteRepeater"
                                model: canvasItem.paletteColors

                                delegate: Rectangle {
                                    objectName: "paletteSwatch_" + index
                                    width: 44
                                    height: 44
                                    color: modelData
                                    border.color: canvasItem.activeColor === modelData ? "#0078d7" : "#aaaaaa"
                                    border.width: canvasItem.activeColor === modelData ? 3 : 1

                                    MouseArea {
                                        objectName: "paletteMouseArea_" + index
                                        anchors.fill: parent
                                        onClicked: canvasItem.activeColor = modelData
                                    }
                                }
                            }
                        }

                        Button {
                            id: btnAddColor
                            objectName: "btnAddColor"
                            width: 44
                            height: 44
                            text: "+"
                            onClicked: colorDialog.open(canvasItem.activeColor)
                        }
                    }

                    Item { Layout.fillHeight: true }
                }

                // Painel de tela (Tab 1)
                ColumnLayout {
                    id: canvasPanelLayout
                    objectName: "canvasPanelLayout"
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 16
                    visible: window.activeTab === 1

                    Text {
                        text: "Propriedades da tela"
                        font.bold: true
                        font.pixelSize: 15
                        color: "#333333"
                    }

                    CheckBox {
                        id: cbTransparentCanvas
                        objectName: "cbTransparentCanvas"
                        text: "Tela transparente"
                    }

                    Text {
                        text: "Redimensionar tela"
                        font.bold: true
                        font.pixelSize: 14
                        color: "#333333"
                    }

                    RowLayout {
                        spacing: 12

                        ColumnLayout {
                            spacing: 4
                            Text { text: "Largura (px)"; font.pixelSize: 12 }
                            TextField {
                                id: inputCanvasWidth
                                objectName: "inputCanvasWidth"
                                Layout.preferredWidth: 100
                                text: canvasItem.canvasWidth.toString()
                                inputMethodHints: Qt.ImhDigitsOnly
                                onEditingFinished: {
                                    var val = parseInt(text)
                                    if (cbLockRatio.checked && val > 0 && canvasItem.canvasWidth > 0) {
                                        var ratio = canvasItem.canvasHeight / canvasItem.canvasWidth
                                        inputCanvasHeight.text = Math.round(val * ratio).toString()
                                    }
                                }
                            }
                        }

                        ColumnLayout {
                            spacing: 4
                            Text { text: "Altura (px)"; font.pixelSize: 12 }
                            TextField {
                                id: inputCanvasHeight
                                objectName: "inputCanvasHeight"
                                Layout.preferredWidth: 100
                                text: canvasItem.canvasHeight.toString()
                                inputMethodHints: Qt.ImhDigitsOnly
                                onEditingFinished: {
                                    var val = parseInt(text)
                                    if (cbLockRatio.checked && val > 0 && canvasItem.canvasHeight > 0) {
                                        var ratio = canvasItem.canvasWidth / canvasItem.canvasHeight
                                        inputCanvasWidth.text = Math.round(val * ratio).toString()
                                    }
                                }
                            }
                        }
                    }

                    CheckBox {
                        id: cbLockRatio
                        objectName: "cbLockRatio"
                        text: "Bloquear proporções"
                    }

                    Button {
                        id: btnApplyCanvasResize
                        objectName: "btnApplyCanvasResize"
                        text: "Redimensionar"
                        Layout.fillWidth: true
                        onClicked: {
                            var w = parseInt(inputCanvasWidth.text)
                            var h = parseInt(inputCanvasHeight.text)
                            if (!isNaN(w) && !isNaN(h)) {
                                canvasItem.resizeCanvas(w, h)
                            }
                        }
                    }

                    Item { Layout.fillHeight: true }
                }

                // Painel de camadas (Tab 2)
                ColumnLayout {
                    id: layersPanelLayout
                    objectName: "layersPanelLayout"
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 10
                    visible: window.activeTab === 2

                    Text {
                        text: "Camadas"
                        font.bold: true
                        font.pixelSize: 15
                        color: "#333333"
                    }

                    // Bloco superior de propriedades da camada ativa
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 6

                        Text {
                            text: "Modo de mistura"
                            font.pixelSize: 12
                            color: "#555555"
                        }

                        ComboBox {
                            id: layerBlendModeCombo
                            objectName: "layerBlendModeCombo"
                            Layout.fillWidth: true
                            model: ["Normal", "Multiplicar", "Ecrã", "Sobrepor", "Escurecer", "Clarear"]
                            currentIndex: canvasItem.activeLayerBlendMode
                            onActivated: function(index) {
                                canvasItem.activeLayerBlendMode = index
                            }
                        }

                        Text {
                            text: "Opacidade: " + Math.round(layerOpacitySlider.value) + " %"
                            font.pixelSize: 12
                            color: "#555555"
                        }

                        Slider {
                            id: layerOpacitySlider
                            objectName: "layerOpacitySlider"
                            Layout.fillWidth: true
                            from: 0
                            to: 100
                            stepSize: 1
                            value: canvasItem.activeLayerOpacity
                            onMoved: {
                                canvasItem.activeLayerOpacity = Math.round(value)
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: "#D0D3D4"
                    }

                    // Lista de camadas com rolamento vertical
                    ListView {
                        id: layersListView
                        objectName: "layersListView"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 4
                        model: canvasItem.layersList

                        delegate: Rectangle {
                            id: layerDelegateItem
                            objectName: "layerItem_" + modelData.index
                            width: layersListView.width
                            height: 60
                            radius: 4
                            color: modelData.isActive ? "#D8E6F3" : "#FFFFFF"
                            border.color: modelData.isActive ? "#0078D7" : "#E0E0E0"
                            border.width: 1

                            property bool isEditingName: false

                            // Barra lateral de destaque da camada ativa
                            Rectangle {
                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.bottom: parent.bottom
                                width: 4
                                radius: 2
                                color: "#0078D7"
                                visible: modelData.isActive
                            }

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 8
                                anchors.rightMargin: 8
                                spacing: 8

                                // Botão de visibilidade (olho)
                                Button {
                                    id: btnLayerVisibility
                                    objectName: "btnLayerVisibility"
                                    Layout.preferredWidth: 32
                                    Layout.preferredHeight: 32
                                    text: modelData.visible ? "👁" : "Ø"
                                    font.pixelSize: 14
                                    onClicked: {
                                        canvasItem.toggleLayerVisibility(modelData.index)
                                    }
                                }

                                // Miniatura de 48 por 48 com bordadura de 1 px e fundo axadrezado
                                Rectangle {
                                    Layout.preferredWidth: 48
                                    Layout.preferredHeight: 48
                                    border.color: "#D0D3D4"
                                    border.width: 1
                                    clip: true

                                    Image {
                                        anchors.fill: parent
                                        source: modelData.thumbnailUrl
                                        fillMode: Image.PreserveAspectFit
                                        opacity: modelData.visible ? 1.0 : 0.4
                                        cache: false
                                    }
                                }

                                // Nome da camada com edição em linha por duplo clique
                                Item {
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true

                                    Text {
                                        id: layerNameLabel
                                        objectName: "layerNameLabel"
                                        anchors.fill: parent
                                        verticalAlignment: Text.AlignVCenter
                                        text: modelData.name
                                        font.pixelSize: 13
                                        font.bold: modelData.isActive
                                        color: modelData.visible ? "#222222" : "#888888"
                                        elide: Text.ElideRight
                                        visible: !layerDelegateItem.isEditingName
                                    }

                                    TextField {
                                        id: layerNameInput
                                        objectName: "layerNameInput"
                                        anchors.fill: parent
                                        anchors.margins: 4
                                        verticalAlignment: TextInput.AlignVCenter
                                        text: modelData.name
                                        visible: layerDelegateItem.isEditingName
                                        focus: layerDelegateItem.isEditingName

                                        function cancelRename() {
                                            if (!layerDelegateItem.isEditingName) return
                                            layerNameInput.text = modelData.name
                                            layerDelegateItem.isEditingName = false
                                        }

                                        function commitRename() {
                                            if (!layerDelegateItem.isEditingName) return
                                            var trimmed = text.trim()
                                            if (trimmed.length > 0 && trimmed !== modelData.name) {
                                                canvasItem.renameLayer(modelData.index, trimmed)
                                            } else {
                                                layerNameInput.text = modelData.name
                                            }
                                            layerDelegateItem.isEditingName = false
                                        }

                                        Keys.onEscapePressed: function(event) {
                                            cancelRename()
                                            event.accepted = true
                                        }
                                        Keys.onReturnPressed: function(event) {
                                            commitRename()
                                            event.accepted = true
                                        }
                                        Keys.onEnterPressed: function(event) {
                                            commitRename()
                                            event.accepted = true
                                        }
                                        onAccepted: {
                                            commitRename()
                                        }
                                        onActiveFocusChanged: {
                                            if (!activeFocus && layerDelegateItem.isEditingName) {
                                                commitRename()
                                            }
                                        }
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        enabled: !layerDelegateItem.isEditingName
                                        onClicked: {
                                            canvasItem.selectLayer(modelData.index)
                                        }
                                        onDoubleClicked: {
                                            layerDelegateItem.isEditingName = true
                                            layerNameInput.text = modelData.name
                                            layerNameInput.forceActiveFocus()
                                            layerNameInput.selectAll()
                                        }
                                    }
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: "#D0D3D4"
                    }

                    // Barra inferior de ferramentas de camada (50 px)
                    RowLayout {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 50
                        spacing: 6

                        Button {
                            id: btnAddLayer
                            objectName: "btnAddLayer"
                            Layout.preferredWidth: 38
                            Layout.preferredHeight: 36
                            text: "+"
                            font.bold: true
                            font.pixelSize: 16
                            onClicked: canvasItem.addLayer()
                        }

                        Button {
                            id: btnMoveLayerUp
                            objectName: "btnMoveLayerUp"
                            Layout.preferredWidth: 38
                            Layout.preferredHeight: 36
                            text: "▲"
                            font.pixelSize: 12
                            onClicked: canvasItem.moveActiveLayerUp()
                        }

                        Button {
                            id: btnMoveLayerDown
                            objectName: "btnMoveLayerDown"
                            Layout.preferredWidth: 38
                            Layout.preferredHeight: 36
                            text: "▼"
                            font.pixelSize: 12
                            onClicked: canvasItem.moveActiveLayerDown()
                        }

                        Button {
                            id: btnDuplicateLayer
                            objectName: "btnDuplicateLayer"
                            Layout.preferredWidth: 38
                            Layout.preferredHeight: 36
                            text: "⧉"
                            font.pixelSize: 14
                            onClicked: canvasItem.duplicateActiveLayer()
                        }

                        Button {
                            id: btnMergeLayerDown
                            objectName: "btnMergeLayerDown"
                            Layout.preferredWidth: 38
                            Layout.preferredHeight: 36
                            text: "⤓"
                            font.pixelSize: 14
                            onClicked: canvasItem.mergeActiveDown()
                        }

                        Button {
                            id: btnDeleteLayer
                            objectName: "btnDeleteLayer"
                            Layout.preferredWidth: 38
                            Layout.preferredHeight: 36
                            text: "🗑"
                            font.pixelSize: 14
                            enabled: canvasItem.layerCount > 1
                            onClicked: canvasItem.removeActiveLayer()
                        }
                    }
                }
            }
        }
    }

    // Painel de menu lateral esquerdo (20,8 % da largura da janela, 400 px)
    Rectangle {
        id: menuOverlay
        objectName: "menuOverlay"
        anchors.fill: parent
        color: "#80000000"
        visible: window.menuOpen
        z: 10

        MouseArea {
            anchors.fill: parent
            onClicked: window.menuOpen = false
        }

        Rectangle {
            id: menuPanel
            objectName: "menuPanel"
            width: 400
            height: parent.height
            color: "#363941"
            anchors.left: parent.left

            MouseArea {
                anchors.fill: parent
            }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16

                RowLayout {
                    Button {
                        id: btnMenuBack
                        objectName: "btnMenuBack"
                        text: "← Regressar"
                        onClicked: window.menuOpen = false
                    }
                    Item { Layout.fillWidth: true }
                }

                Text {
                    text: "Menu principal"
                    color: "#ffffff"
                    font.bold: true
                    font.pixelSize: 18
                }

                Button {
                    id: btnMenuNew
                    objectName: "btnMenuNew"
                    text: "Novo"
                    Layout.fillWidth: true
                    onClicked: window.triggerNew()
                }

                Button {
                    id: btnMenuOpen
                    objectName: "btnMenuOpen"
                    text: "Abrir"
                    Layout.fillWidth: true
                    onClicked: window.triggerOpen()
                }

                Button {
                    id: btnMenuInsert
                    objectName: "btnMenuInsert"
                    text: "Inserir"
                    Layout.fillWidth: true
                }

                Button {
                    id: btnMenuSave
                    objectName: "btnMenuSave"
                    text: "Guardar"
                    Layout.fillWidth: true
                    onClicked: window.triggerSave()
                }

                Button {
                    id: btnMenuSaveAs
                    objectName: "btnMenuSaveAs"
                    text: "Guardar como"
                    Layout.fillWidth: true
                    onClicked: window.triggerSaveAs()
                }

                Item { Layout.fillHeight: true }
            }
        }
    }

    // Diálogo de confirmação de alterações pendentes
    Rectangle {
        id: dialogConfirmUnsaved
        objectName: "dialogConfirmUnsaved"
        anchors.fill: parent
        color: "#80000000"
        visible: false
        z: 20

        function open() {
            visible = true
        }

        function close() {
            visible = false
        }

        Rectangle {
            width: 420
            height: 180
            anchors.centerIn: parent
            color: "#F0F2F3"
            border.color: "#888888"
            border.width: 1
            radius: 6

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16

                Text {
                    text: "Pretende guardar as alterações?"
                    font.bold: true
                    font.pixelSize: 15
                    color: "#333333"
                }

                Text {
                    text: "Existem alterações por guardar no documento atual."
                    font.pixelSize: 13
                    color: "#666666"
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }

                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Button {
                        id: btnConfirmSave
                        objectName: "btnConfirmSave"
                        text: "Guardar"
                        highlighted: true
                        onClicked: {
                            dialogConfirmUnsaved.close()
                            if (canvasItem.currentFilePath !== "") {
                                canvasItem.saveFile(canvasItem.currentFilePath)
                                window.executePendingAction()
                            } else {
                                fileSaveModal.open()
                            }
                        }
                    }

                    Button {
                        id: btnConfirmDiscard
                        objectName: "btnConfirmDiscard"
                        text: "Não guardar"
                        onClicked: {
                            dialogConfirmUnsaved.close()
                            window.executePendingAction()
                        }
                    }

                    Item { Layout.fillWidth: true }

                    Button {
                        id: btnConfirmCancel
                        objectName: "btnConfirmCancel"
                        text: "Cancelar"
                        onClicked: {
                            window.pendingAction = ""
                            dialogConfirmUnsaved.close()
                        }
                    }
                }
            }
        }
    }

    // Modal de abertura de ficheiro
    Rectangle {
        id: fileOpenModal
        objectName: "fileOpenModal"
        anchors.fill: parent
        color: "#80000000"
        visible: false
        z: 20

        function open() {
            visible = true
        }

        function close() {
            visible = false
        }

        Rectangle {
            width: 450
            height: 180
            anchors.centerIn: parent
            color: "#F0F2F3"
            border.color: "#888888"
            border.width: 1
            radius: 6

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 12

                Text {
                    text: "Abrir ficheiro (PNG / JPG)"
                    font.bold: true
                    font.pixelSize: 15
                    color: "#333333"
                }

                TextField {
                    id: inputOpenPath
                    objectName: "inputOpenPath"
                    Layout.fillWidth: true
                    placeholderText: "Caminho do ficheiro"
                }

                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Button {
                        id: btnOpenCancel
                        objectName: "btnOpenCancel"
                        text: "Cancelar"
                        onClicked: fileOpenModal.close()
                    }

                    Item { Layout.fillWidth: true }

                    Button {
                        id: btnOpenConfirm
                        objectName: "btnOpenConfirm"
                        text: "Abrir"
                        highlighted: true
                        onClicked: {
                            if (canvasItem.openFile(inputOpenPath.text)) {
                                fileOpenModal.close()
                                window.menuOpen = false
                            }
                        }
                    }
                }
            }
        }
    }

    // Modal de gravação de ficheiro
    Rectangle {
        id: fileSaveModal
        objectName: "fileSaveModal"
        anchors.fill: parent
        color: "#80000000"
        visible: false
        z: 20

        function open() {
            inputSavePath.text = canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath : "projeto.ora"
            visible = true
        }

        function close() {
            visible = false
        }

        Rectangle {
            width: 450
            height: 180
            anchors.centerIn: parent
            color: "#F0F2F3"
            border.color: "#888888"
            border.width: 1
            radius: 6

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 12

                Text {
                    text: "Guardar ficheiro (*.ora, *.png, *.jpg)"
                    font.bold: true
                    font.pixelSize: 15
                    color: "#333333"
                }

                TextField {
                    id: inputSavePath
                    objectName: "inputSavePath"
                    Layout.fillWidth: true
                    placeholderText: "Caminho do ficheiro (*.ora)"
                }

                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Button {
                        id: btnSaveCancel
                        objectName: "btnSaveCancel"
                        text: "Cancelar"
                        onClicked: fileSaveModal.close()
                    }

                    Item { Layout.fillWidth: true }

                    Button {
                        id: btnSaveConfirm
                        objectName: "btnSaveConfirm"
                        text: "Guardar"
                        highlighted: true
                        onClicked: {
                            var p = inputSavePath.text.trim()
                            if (p === "") return
                            if (p.indexOf(".") === -1) {
                                p += ".ora"
                            }
                            if (canvasItem.layerCount > 1 && !p.toLowerCase().endsWith(".ora")) {
                                dialogConfirmFlatten.targetPath = p
                                dialogConfirmFlatten.open()
                            } else {
                                if (canvasItem.saveFile(p)) {
                                    fileSaveModal.close()
                                    window.menuOpen = false
                                    if (window.pendingAction !== "") {
                                        window.executePendingAction()
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // Diálogo de confirmação de achatamento ao gravar PNG/JPG com várias camadas
    Rectangle {
        id: dialogConfirmFlatten
        objectName: "dialogConfirmFlatten"
        anchors.fill: parent
        color: "#80000000"
        visible: false
        z: 25

        property string targetPath: ""

        function open() {
            visible = true
        }

        function close() {
            visible = false
        }

        Rectangle {
            anchors.centerIn: parent
            width: 440
            height: 180
            color: "#FFFFFF"
            radius: 6
            border.color: "#CCCCCC"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 14

                Text {
                    text: "Aviso de achatamento"
                    font.pixelSize: 16
                    font.bold: true
                    color: "#222222"
                }

                Text {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: "Guardar em formato PNG/JPG achata todas as camadas numa imagem simples. O ficheiro de trabalho não será alterado."
                    font.pixelSize: 13
                    color: "#555555"
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Button {
                        id: btnCancelFlatten
                        objectName: "btnCancelFlatten"
                        text: "Cancelar"
                        onClicked: {
                            dialogConfirmFlatten.close()
                        }
                    }

                    Item { Layout.fillWidth: true }

                    Button {
                        id: btnConfirmFlatten
                        objectName: "btnConfirmFlatten"
                        text: "Achatar e guardar"
                        highlighted: true
                        onClicked: {
                            dialogConfirmFlatten.close()
                            if (canvasItem.saveFile(dialogConfirmFlatten.targetPath)) {
                                fileSaveModal.close()
                                window.menuOpen = false
                                if (window.pendingAction !== "") {
                                    window.executePendingAction()
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Connections {
        target: canvasItem
        function onCanvasWidthChanged() {
            inputCanvasWidth.text = canvasItem.canvasWidth.toString()
        }
        function onCanvasHeightChanged() {
            inputCanvasHeight.text = canvasItem.canvasHeight.toString()
        }
    }

    ColorDialogModal {
        id: colorDialog
        objectName: "colorDialog"
        onColorAccepted: function(chosenColor) {
            canvasItem.activeColor = chosenColor
            canvasItem.addColorToPalette(chosenColor)
        }
    }
}
