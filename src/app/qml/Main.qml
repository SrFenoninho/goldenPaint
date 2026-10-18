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

                            cursorShape: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool ? Qt.CrossCursor : Qt.ArrowCursor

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
