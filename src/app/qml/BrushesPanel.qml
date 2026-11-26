import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ColumnLayout {
    id: brushesPanelLayout
    objectName: "brushesPanelLayout"
    anchors.fill: parent
    anchors.margins: 18
    spacing: 12
    visible: window.activeTab === 0 && !canvasItem.hasSelection && !canvasItem.cropActive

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

    Text {
        text: "Ferramentas de arte"
        font.bold: true
        font.pixelSize: 15
        color: "#222222"
    }

    // Grelha de dez ferramentas (2 linhas horizontais de 5 colunas cada)
    Grid {
        id: toolsGrid
        objectName: "toolsGrid"
        columns: 5
        rowSpacing: 6
        columnSpacing: 6
        Layout.alignment: Qt.AlignHCenter

        // 1. Caneta de marcador
        Rectangle {
            id: btnMarker
            objectName: "btnToolMarker"
            width: 48; height: 48; radius: 4
            property string text: "\uec76"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.MarkerTool || canvasItem.currentTool === GoldenCanvasItem.BrushTool
            color: isActive ? "#FFFFFF" : (maMarker.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maMarker
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.MarkerTool
            }
            ToolTip.visible: maMarker.containsMouse
            ToolTip.text: "Caneta de marcador"
            ToolTip.delay: 400
        }

        // 2. Caneta de caligrafia
        Rectangle {
            id: btnCalligraphy
            objectName: "btnToolCalligraphy"
            width: 48; height: 48; radius: 4
            property string text: "\ue3ac"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.CalligraphyTool
            color: isActive ? "#FFFFFF" : (maCal.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maCal
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.CalligraphyTool
            }
            ToolTip.visible: maCal.containsMouse
            ToolTip.text: "Caneta de caligrafia"
            ToolTip.delay: 400
        }

        // 3. Pincel a óleo
        Rectangle {
            id: btnOil
            objectName: "btnToolOilBrush"
            width: 48; height: 48; radius: 4
            property string text: "\ue6f0"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.OilBrushTool
            color: isActive ? "#FFFFFF" : (maOil.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maOil
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.OilBrushTool
            }
            ToolTip.visible: maOil.containsMouse
            ToolTip.text: "Pincel a óleo"
            ToolTip.delay: 400
        }

        // 4. Aguarela
        Rectangle {
            id: btnWater
            objectName: "btnToolWatercolor"
            width: 48; height: 48; radius: 4
            property string text: "\ue210"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.WatercolorTool
            color: isActive ? "#FFFFFF" : (maWater.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maWater
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.WatercolorTool
            }
            ToolTip.visible: maWater.containsMouse
            ToolTip.text: "Aguarela"
            ToolTip.delay: 400
        }

        // 5. Caneta de píxel
        Rectangle {
            id: btnPixel
            objectName: "btnToolPixelPen"
            width: 48; height: 48; radius: 4
            property string text: "\ue3b2"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.PixelPenTool
            color: isActive ? "#FFFFFF" : (maPixel.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maPixel
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.PixelPenTool
            }
            ToolTip.visible: maPixel.containsMouse
            ToolTip.text: "Caneta de píxel"
            ToolTip.delay: 400
        }

        // 6. Lápis de grafite
        Rectangle {
            id: btnPencil
            objectName: "btnToolGraphitePencil"
            width: 48; height: 48; radius: 4
            property string text: "\ue3ae"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.GraphitePencilTool
            color: isActive ? "#FFFFFF" : (maPencil.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maPencil
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.GraphitePencilTool
            }
            ToolTip.visible: maPencil.containsMouse
            ToolTip.text: "Lápis de grafite"
            ToolTip.delay: 400
        }

        // 7. Borracha
        Rectangle {
            id: btnErase
            objectName: "btnToolEraser"
            width: 48; height: 48; radius: 4
            property string text: "\ue21e"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.EraserTool
            color: isActive ? "#FFFFFF" : (maErase.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maErase
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.EraserTool
            }
            ToolTip.visible: maErase.containsMouse
            ToolTip.text: "Borracha"
            ToolTip.delay: 400
        }

        // 8. Giz de cera
        Rectangle {
            id: btnWax
            objectName: "btnToolCrayon"
            width: 48; height: 48; radius: 4
            property string text: "\ue806"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.CrayonTool
            color: isActive ? "#FFFFFF" : (maWax.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maWax
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.CrayonTool
            }
            ToolTip.visible: maWax.containsMouse
            ToolTip.text: "Giz de cera"
            ToolTip.delay: 400
        }

        // 9. Aerógrafo
        Rectangle {
            id: btnSpray
            objectName: "btnToolSprayCan"
            width: 48; height: 48; radius: 4
            property string text: "\uec68"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.SprayCanTool
            color: isActive ? "#FFFFFF" : (maSpray.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maSpray
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.SprayCanTool
            }
            ToolTip.visible: maSpray.containsMouse
            ToolTip.text: "Aerógrafo"
            ToolTip.delay: 400
        }

        // 10. Balde de preenchimento
        Rectangle {
            id: btnBucket
            objectName: "btnToolFill"
            width: 48; height: 48; radius: 4
            property string text: "\ue392"
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.FloodFillTool
            color: isActive ? "#FFFFFF" : (maBucket.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Text {
                anchors.centerIn: parent
                text: parent.text
                font.family: phosphorFont.name
                font.pixelSize: 24
                color: "#222222"
            }

            MouseArea {
                id: maBucket
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.FloodFillTool
            }
            ToolTip.visible: maBucket.containsMouse
            ToolTip.text: "Balde de preenchimento"
            ToolTip.delay: 400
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

            Button {
                id: btnTipSquare
                objectName: "btnTipSquare"
                text: "Quadrada"
                Layout.fillWidth: true
                Layout.preferredHeight: 28
                implicitHeight: 28
                padding: 4
                highlighted: canvasItem.pixelSquareTip
                onClicked: canvasItem.pixelSquareTip = true

                background: Rectangle {
                    radius: 4
                    color: canvasItem.pixelSquareTip ? "#0078D7" : (btnTipSquare.hovered ? "#EAECEF" : "#FFFFFF")
                    border.color: canvasItem.pixelSquareTip ? "#0078D7" : "#CCCCCC"
                    border.width: 1
                }

                contentItem: Text {
                    text: btnTipSquare.text
                    font.pixelSize: 12
                    font.bold: canvasItem.pixelSquareTip
                    color: canvasItem.pixelSquareTip ? "#FFFFFF" : "#222222"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            Button {
                id: btnTipCircle
                objectName: "btnTipCircle"
                text: "Circular"
                Layout.fillWidth: true
                Layout.preferredHeight: 28
                implicitHeight: 28
                padding: 4
                highlighted: !canvasItem.pixelSquareTip
                onClicked: canvasItem.pixelSquareTip = false

                background: Rectangle {
                    radius: 4
                    color: !canvasItem.pixelSquareTip ? "#0078D7" : (btnTipCircle.hovered ? "#EAECEF" : "#FFFFFF")
                    border.color: !canvasItem.pixelSquareTip ? "#0078D7" : "#CCCCCC"
                    border.width: 1
                }

                contentItem: Text {
                    text: btnTipCircle.text
                    font.pixelSize: 12
                    font.bold: !canvasItem.pixelSquareTip
                    color: !canvasItem.pixelSquareTip ? "#FFFFFF" : "#222222"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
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

    // Área de cor (oculta na borracha)
    ColumnLayout {
        id: colorSection
        objectName: "colorSection"
        Layout.fillWidth: true
        spacing: 10

        Text {
            text: "Cor ativa"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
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
                border.color: activeColorMouseArea.containsMouse ? "#0078d7" : "#888888"
                border.width: activeColorMouseArea.containsMouse ? 3 : 2
                radius: 4
                visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool

                MouseArea {
                    id: activeColorMouseArea
                    objectName: "activeColorMouseArea"
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    ToolTip.visible: containsMouse
                    ToolTip.text: "Alterar cor ativa"
                    onClicked: window.colorDialog.open(canvasItem.activeColor, false)
                }
            }

            Button {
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

        // Matriz de 18 amostras quadradas em 3 linhas e 6 colunas (44x44 px, passo regular)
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
                        onClicked: canvasItem.activeColor = modelData
                    }
                }
            }

            Button {
                id: btnAddColor
                objectName: "btnAddColor"
                width: 44
                height: 44
                text: "\ue3d4"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Adicionar cor personalizável"
                onClicked: window.colorDialog.open(canvasItem.activeColor, true)
            }
        }
    }

    Item { Layout.fillHeight: true }
}
