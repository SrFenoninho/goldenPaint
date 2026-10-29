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

    FontLoader {
        id: phosphorFont
        source: "qrc:/assets/Phosphor.ttf"
    }

    Shortcut {
        sequences: ["Ctrl+Z"]
        onActivated: canvasItem.undo()
    }

    Shortcut {
        sequences: ["Ctrl+Y", "Ctrl+Shift+Z"]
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
        onActivated: canvasItem.pasteSelection()
    }

    Shortcut {
        sequences: ["Delete", "Backspace"]
        enabled: !canvasItem.textBoxActive
        onActivated: canvasItem.deleteSelection()
    }

    Shortcut {
        sequences: ["Escape"]
        enabled: canvasItem.textBoxActive
        onActivated: canvasItem.cancelTextBox()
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
                        onClicked: {
                            if (canvasItem.textBoxActive) canvasItem.commitTextBox()
                            window.activeTab = 0
                            if (canvasItem.currentTool === GoldenCanvasItem.TextTool) {
                                canvasItem.currentTool = GoldenCanvasItem.MarkerTool
                            }
                        }
                    }
                    Button {
                        id: btnTabText
                        objectName: "btnTabText"
                        text: "Texto"
                        highlighted: window.activeTab === 3
                        onClicked: {
                            window.activeTab = 3
                            canvasItem.currentTool = GoldenCanvasItem.TextTool
                        }
                    }
                    Button {
                        id: btnTabCanvas
                        objectName: "btnTabCanvas"
                        text: "Tela"
                        highlighted: window.activeTab === 1
                        onClicked: {
                            if (canvasItem.textBoxActive) canvasItem.commitTextBox()
                            window.activeTab = 1
                        }
                    }
                    Button {
                        id: btnTabLayers
                        objectName: "btnTabLayers"
                        text: "Camadas"
                        highlighted: window.activeTab === 2
                        onClicked: {
                            if (canvasItem.textBoxActive) canvasItem.commitTextBox()
                            window.activeTab = 2
                        }
                    }
                    Button {
                        id: btnToolSelect
                        objectName: "btnToolSelect"
                        text: "\ue69a"
                        font.family: phosphorFont.name
                        font.pixelSize: 18
                        ToolTip.visible: hovered
                        ToolTip.text: "Selecionar"
                        highlighted: canvasItem.currentTool === GoldenCanvasItem.SelectTool
                        onClicked: canvasItem.currentTool = GoldenCanvasItem.SelectTool
                    }
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnUndo
                    objectName: "btnUndo"
                    text: "\ue038"
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    ToolTip.visible: hovered
                    ToolTip.text: "Anular (Ctrl+Z)"
                    enabled: canvasItem.canUndo
                    onClicked: canvasItem.undo()
                }

                Button {
                    id: btnRedo
                    objectName: "btnRedo"
                    text: "\ue036"
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    ToolTip.visible: hovered
                    ToolTip.text: "Refazer (Ctrl+Y)"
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
                    smooth: false
                    antialiasing: false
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
                        smooth: false
                        antialiasing: false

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
                                    canvasItem.startStroke(Math.floor(mouse.x), Math.floor(mouse.y))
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
                                    canvasItem.continueStroke(Math.floor(mouse.x), Math.floor(mouse.y))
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
                }

                // Indicador informativo de camada oculta modular
                HiddenLayerBanner {}

                // Controlos de visualizacao (zoom) modulares
                ZoomControls {}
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
                BrushesPanel {}
                TextPanel {}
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
        onColorAccepted: function(chosenColor) {
            canvasItem.activeColor = chosenColor
            canvasItem.addColorToPalette(chosenColor)
        }
    }
}
