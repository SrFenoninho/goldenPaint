import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

Flickable {
    id: brushesPanelLayout
    objectName: "brushesPanelLayout"
    anchors.fill: parent
    visible: window.activeTab === 0 && !window.showSelectionPanel && !canvasItem.cropActive
    contentWidth: width
    contentHeight: brushesContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    property alias btnToolMarker: btnMarker
    property alias btnToolCalligraphy: btnCalligraphy
    property alias btnToolOilBrush: btnOil
    property alias btnToolWatercolor: btnWater
    property alias btnToolPixelPen: btnPixel
    property alias btnToolGraphitePencil: btnPencil
    property alias btnToolEraser: btnErase
    property alias btnToolCrayon: btnWax
    property alias btnToolSprayCan: btnSpray
    property alias btnToolFill: btnBucket
    property alias btnToolBrush: btnMarker

    ColumnLayout {
        id: brushesContent
        x: 16
        y: 16
        width: Math.max(0, brushesPanelLayout.width - 32)
        spacing: 12

    Text {
        text: "Ferramentas de arte"
        font.bold: true
        font.pixelSize: 15
        color: "#222222"
    }

    component BrushToolTile : Rectangle {
        id: tile
        property url iconSource: ""
        property bool isActive: false
        property string toolTipText: ""
        signal activated()

        width: 48
        height: 48
        radius: 4
        color: isActive ? "#FFFFFF" : (tileMa.containsMouse ? "#E2E5E8" : "#ECEFF1")
        border.color: isActive ? "#0078D7" : "#CCCCCC"
        border.width: isActive ? 2 : 1

        Image {
            anchors.centerIn: parent
            width: 34
            height: 34
            source: tile.iconSource
            sourceSize.width: 68
            sourceSize.height: 68
            fillMode: Image.PreserveAspectFit
            smooth: true
            mipmap: true
        }

        MouseArea {
            id: tileMa
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: tile.activated()
        }
        ToolTip.visible: tileMa.containsMouse
        ToolTip.text: tile.toolTipText
        ToolTip.delay: 400
    }

    // Grelha de dez ferramentas (2 linhas horizontais de 5 colunas cada)
    Grid {
        id: toolsGrid
        objectName: "toolsGrid"
        columns: 5
        rowSpacing: 6
        columnSpacing: 6
        Layout.alignment: Qt.AlignHCenter

        BrushToolTile {
            id: btnMarker
            objectName: "btnToolMarker"
            iconSource: "qrc:/assets/icons/coloridos/tinteiro.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.MarkerTool || canvasItem.currentTool === GoldenCanvasItem.BrushTool
            toolTipText: "Caneta de marcador"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.MarkerTool
        }

        BrushToolTile {
            id: btnCalligraphy
            objectName: "btnToolCalligraphy"
            iconSource: "qrc:/assets/icons/coloridos/aparo.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.CalligraphyTool
            toolTipText: "Caneta de caligrafia"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.CalligraphyTool
        }

        BrushToolTile {
            id: btnOil
            objectName: "btnToolOilBrush"
            iconSource: "qrc:/assets/icons/coloridos/pincel-chato.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.OilBrushTool
            toolTipText: "Pincel a óleo"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.OilBrushTool
        }

        BrushToolTile {
            id: btnWater
            objectName: "btnToolWatercolor"
            iconSource: "qrc:/assets/icons/coloridos/pincel-redondo.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.WatercolorTool
            toolTipText: "Aguarela"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.WatercolorTool
        }

        BrushToolTile {
            id: btnPixel
            objectName: "btnToolPixelPen"
            iconSource: "qrc:/assets/icons/coloridos/ponta-fina.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.PixelPenTool
            toolTipText: "Caneta de píxel"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.PixelPenTool
        }

        BrushToolTile {
            id: btnPencil
            objectName: "btnToolGraphitePencil"
            iconSource: "qrc:/assets/icons/coloridos/lapis.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.GraphitePencilTool
            toolTipText: "Lápis de grafite"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.GraphitePencilTool
        }

        BrushToolTile {
            id: btnErase
            objectName: "btnToolEraser"
            iconSource: "qrc:/assets/icons/coloridos/borracha.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.EraserTool
            toolTipText: "Borracha"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.EraserTool
        }

        BrushToolTile {
            id: btnWax
            objectName: "btnToolCrayon"
            iconSource: "qrc:/assets/icons/coloridos/giz-de-cera.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.CrayonTool
            toolTipText: "Giz de cera"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.CrayonTool
        }

        BrushToolTile {
            id: btnSpray
            objectName: "btnToolSprayCan"
            iconSource: "qrc:/assets/icons/coloridos/spray.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.SprayCanTool
            toolTipText: "Aerógrafo"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.SprayCanTool
        }

        BrushToolTile {
            id: btnBucket
            objectName: "btnToolFill"
            iconSource: "qrc:/assets/icons/coloridos/balde-tinta.svg"
            isActive: canvasItem.currentTool === GoldenCanvasItem.FloodFillTool
            toolTipText: "Balde de preenchimento"
            onActivated: canvasItem.currentTool = GoldenCanvasItem.FloodFillTool
        }
    }

    // Controlos de afinação do traço
    ColumnLayout {
        Layout.fillWidth: true
        spacing: 8
        visible: canvasItem.currentTool !== GoldenCanvasItem.FloodFillTool && canvasItem.currentTool !== GoldenCanvasItem.EyeDropperTool

        // Deslizador de Espessura
        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "Espessura: " + (canvasItem.currentTool === GoldenCanvasItem.EraserTool ? canvasItem.eraserSize : canvasItem.brushSize) + " px"
                font.pixelSize: 13
                font.bold: true
                color: "#222222"
            }
        }

        FluentSlider {
            id: sliderSize
            objectName: "sliderSize"
            Layout.fillWidth: true
            from: 1
            to: 100
            stepSize: 1
            live: true

            function applyValue() {
                var v = Math.round(value)
                if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                    canvasItem.eraserSize = v
                } else {
                    canvasItem.brushSize = v
                }
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderSize
                property: "value"
                value: canvasItem.currentTool === GoldenCanvasItem.EraserTool ? canvasItem.eraserSize : canvasItem.brushSize
                when: !sliderSize.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }
        }

        // Deslizador de Opacidade (visível em ferramentas de pintura com cor)
        RowLayout {
            Layout.fillWidth: true
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
            Text {
                text: "Opacidade: " + canvasItem.brushOpacity + " %"
                font.pixelSize: 13
                font.bold: true
                color: "#222222"
            }
        }

        FluentSlider {
            id: sliderOpacity
            objectName: "sliderOpacity"
            Layout.fillWidth: true
            from: 0
            to: 100
            stepSize: 1
            live: true
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool

            function applyValue() {
                canvasItem.brushOpacity = Math.round(value)
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderOpacity
                property: "value"
                value: canvasItem.brushOpacity
                when: !sliderOpacity.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6
            visible: canvasItem.currentTool === GoldenCanvasItem.PixelPenTool || canvasItem.currentTool === GoldenCanvasItem.EraserTool

            Text {
                text: "Ponta:"
                font.pixelSize: 12
                font.bold: true
                color: "#222222"
            }

            FluentButton {
                id: btnTipSquare
                objectName: "btnTipSquare"
                text: "Quadrada"
                Layout.fillWidth: true
                Layout.preferredHeight: 30
                implicitHeight: 30
                font.pixelSize: 12
                font.bold: canvasItem.pixelSquareTip
                highlighted: canvasItem.pixelSquareTip
                onClicked: canvasItem.pixelSquareTip = true
            }

            FluentButton {
                id: btnTipCircle
                objectName: "btnTipCircle"
                text: "Circular"
                Layout.fillWidth: true
                Layout.preferredHeight: 30
                implicitHeight: 30
                font.pixelSize: 12
                font.bold: !canvasItem.pixelSquareTip
                highlighted: !canvasItem.pixelSquareTip
                onClicked: canvasItem.pixelSquareTip = false
            }
        }

        FluentCheckBox {
            id: cbPixelPerfect
            objectName: "cbPixelPerfect"
            text: "Traço Pixel-Perfect"
            visible: canvasItem.currentTool === GoldenCanvasItem.PixelPenTool
            checked: canvasItem.pixelPerfectStroke
            onToggled: canvasItem.pixelPerfectStroke = checked
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 8
        visible: canvasItem.currentTool === GoldenCanvasItem.FloodFillTool

        Text {
            text: "Tolerância: " + canvasItem.fillTolerance
            font.pixelSize: 13
            font.bold: true
            color: "#222222"
        }

        FluentSlider {
            id: sliderFillTolerance
            objectName: "sliderFillTolerance"
            Layout.fillWidth: true
            from: 0
            to: 255
            stepSize: 1
            live: true

            function applyValue() {
                canvasItem.fillTolerance = Math.round(value)
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderFillTolerance
                property: "value"
                value: canvasItem.fillTolerance
                when: !sliderFillTolerance.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }
        }

        FluentCheckBox {
            id: cbFillContiguous
            objectName: "cbFillContiguous"
            text: "Contíguo"
            checked: canvasItem.fillContiguous
            onToggled: canvasItem.fillContiguous = checked
        }
    }

    ColumnLayout {
        id: colorSection
        objectName: "colorSection"
        Layout.fillWidth: true
        spacing: 10
        visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool

        Text {
            text: "Cor ativa"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
        }

        RowLayout {
            spacing: 12

            Rectangle {
                id: activeColorDisplay
                objectName: "activeColorDisplay"
                Layout.preferredWidth: 44
                Layout.preferredHeight: 44
                width: 44
                height: 44
                color: canvasItem.activeColor
                border.color: activeColorMouseArea.containsMouse ? "#0067B8" : "#888888"
                border.width: activeColorMouseArea.containsMouse ? 3 : 2
                radius: 4

                MouseArea {
                    id: activeColorMouseArea
                    objectName: "activeColorMouseArea"
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    ToolTip.visible: containsMouse
                    ToolTip.text: "Alterar cor ativa"
                    onClicked: window.openColorDialogFor("active", canvasItem.activeColor, false)
                }
            }

            FluentButton {
                id: btnToolEyeDropper
                objectName: "btnToolEyeDropper"
                Layout.preferredWidth: 44
                Layout.preferredHeight: 44
                implicitWidth: 44
                implicitHeight: 44
                padding: 0
                text: "\ue568"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Conta-gotas"
                highlighted: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool
                onClicked: canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
            }
        }

        Text {
            text: "Paleta"
            font.pixelSize: 13
            color: "#222222"
        }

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
                    border.color: Qt.colorEqual(canvasItem.activeColor, modelData) ? "#0078d7" : "#aaaaaa"
                    border.width: Qt.colorEqual(canvasItem.activeColor, modelData) ? 3 : 1
                    radius: 0

                    MouseArea {
                        objectName: "paletteMouseArea_" + index
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: canvasItem.activeColor = modelData
                    }
                }
            }

            FluentButton {
                id: btnAddColor
                objectName: "btnAddColor"
                width: 44
                height: 44
                padding: 0
                text: "\ue3d4"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Adicionar cor personalizada"
                onClicked: window.openColorDialogFor("active", canvasItem.activeColor, true)
            }
        }
    }
    }
}
