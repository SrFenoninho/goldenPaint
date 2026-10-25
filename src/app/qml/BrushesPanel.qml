import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import GoldenPaint 1.0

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
