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

    Shortcut {
        sequences: ["Ctrl+Z"]
        onActivated: canvasItem.undo()
    }

    Shortcut {
        sequences: ["Ctrl+Y", "Ctrl+Shift+Z"]
        onActivated: canvasItem.redo()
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

                ScrollView {
                    anchors.fill: parent
                    contentWidth: canvasContainer.width + 80
                    contentHeight: canvasContainer.height + 80

                    Item {
                        id: canvasContainer
                        width: canvasItem.width
                        height: canvasItem.height
                        anchors.centerIn: parent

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

                                cursorShape: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool ? Qt.CrossCursor : Qt.ArrowCursor

                                onPressed: function(mouse) {
                                    canvasItem.startStroke(Math.round(mouse.x), Math.round(mouse.y))
                                }

                                onPositionChanged: function(mouse) {
                                    if (mouse.buttons & Qt.LeftButton) {
                                        canvasItem.continueStroke(Math.round(mouse.x), Math.round(mouse.y))
                                    }
                                }

                                onReleased: function() {
                                    canvasItem.endStroke()
                                }
                            }
                        }
                    }
                }
            }

            // Painel lateral direito
            Rectangle {
                id: sidePanel
                Layout.preferredWidth: 320
                Layout.fillHeight: true
                color: "#F0F2F3"
                border.color: "#d0d0d0"
                border.width: 1

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 16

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

                        Flow {
                            Layout.fillWidth: true
                            spacing: 8

                            Repeater {
                                id: paletteRepeater
                                objectName: "paletteRepeater"
                                model: canvasItem.paletteColors

                                delegate: Rectangle {
                                    objectName: "paletteSwatch_" + index
                                    width: 26
                                    height: 26
                                    radius: 13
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

                            Button {
                                id: btnAddColor
                                objectName: "btnAddColor"
                                width: 32
                                height: 32
                                text: "+"
                                onClicked: colorDialog.open(canvasItem.activeColor)
                            }
                        }
                    }

                    Item { Layout.fillHeight: true }
                }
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
