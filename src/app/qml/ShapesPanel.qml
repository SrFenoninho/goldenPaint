import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

Flickable {
    id: shapesPanelRoot
    objectName: "shapesPanelLayout"
    anchors.fill: parent
    visible: window.activeTab === 4 && !window.showSelectionPanel && !canvasItem.cropActive
    contentWidth: width
    contentHeight: shapesContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    property bool editingFillColor: false
    property bool waitingShapeEyeDropper: false

    Connections {
        target: canvasItem
        function onActiveColorChanged() {
            if (shapesPanelRoot.waitingShapeEyeDropper) {
                shapesPanelRoot.waitingShapeEyeDropper = false
                if (shapesPanelRoot.editingFillColor) {
                    canvasItem.shapeFillColor = canvasItem.activeColor
                    if (!canvasItem.shapeHasFill && canvasItem.shapeType >= 4) {
                        canvasItem.shapeHasFill = true
                    }
                } else {
                    canvasItem.shapeStrokeColor = canvasItem.activeColor
                }
                if (canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool) {
                    canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                }
            }
        }
        function onCurrentToolChanged() {
            if (canvasItem.currentTool !== GoldenCanvasItem.EyeDropperTool) {
                shapesPanelRoot.waitingShapeEyeDropper = false
            }
        }
    }

    ColumnLayout {
        id: shapesContent
        x: 16
        y: 16
        width: Math.max(0, shapesPanelRoot.width - 32)
        spacing: 8

        Text {
            text: "Linhas e curvas"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
        }

        GridLayout {
            id: linesGrid
            objectName: "linesGrid"
            columns: 4
            columnSpacing: 6
            rowSpacing: 6
            Layout.fillWidth: true

            Repeater {
                model: [
                    { type: 0, glyph: "\ue6d2", tip: "Linha reta", obj: "btnShapeLine" },
                    { type: 1, glyph: "\uee64", tip: "Curva de 3 pontos", obj: "btnShapeQuadCurve" },
                    { type: 2, glyph: "\ueb00", tip: "Curva de 4 pontos", obj: "btnShapeCubicCurve" },
                    { type: 3, glyph: "\ue092", tip: "Linha com seta", obj: "btnShapeArrowLine" }
                ]

                delegate: FluentButton {
                    objectName: modelData.obj
                    text: modelData.glyph
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    padding: 0
                    Layout.fillWidth: true
                    Layout.preferredHeight: 36
                    highlighted: canvasItem.currentTool === GoldenCanvasItem.ShapeTool && canvasItem.shapeType === modelData.type
                    ToolTip.visible: hovered
                    ToolTip.text: modelData.tip
                    onClicked: {
                        canvasItem.shapeType = modelData.type
                        canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                    }
                }
            }
        }

        Text {
            text: "Formas bidimensionais"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
        }

        GridLayout {
            id: shapesGrid
            objectName: "shapesGrid"
            columns: 5
            columnSpacing: 6
            rowSpacing: 6
            Layout.fillWidth: true

            Repeater {
                model: [
                    { type: 4, glyph: "\ue3f0", tip: "Retângulo", obj: "btnShapeRect" },
                    { type: 5, glyph: "\ue3f0", tip: "Retângulo arredondado", obj: "btnShapeRoundRect" },
                    { type: 6, glyph: "\ue18a", tip: "Elipse / Círculo", obj: "btnShapeEllipse" },
                    { type: 7, glyph: "\ue4b0", tip: "Triângulo", obj: "btnShapeTriangle" },
                    { type: 8, glyph: "\uec7e", tip: "Pentágono", obj: "btnShapePentagon" },
                    { type: 9, glyph: "\ue2ae", tip: "Hexágono", obj: "btnShapeHexagon" },
                    { type: 10, glyph: "\ue46a", tip: "Estrela", obj: "btnShapeStar" },
                    { type: 11, glyph: "\ue06c", tip: "Seta direita", obj: "btnShapeArrowRight" },
                    { type: 12, glyph: "\ue058", tip: "Seta esquerda", obj: "btnShapeArrowLeft" },
                    { type: 13, glyph: "\ue08e", tip: "Seta cima", obj: "btnShapeArrowUp" },
                    { type: 14, glyph: "\ue03e", tip: "Seta baixo", obj: "btnShapeArrowDown" },
                    { type: 15, glyph: "\ue2a8", tip: "Coração", obj: "btnShapeHeart" },
                    { type: 16, glyph: "\ue168", tip: "Balão de fala", obj: "btnShapeSpeechBubble" }
                ]

                delegate: FluentButton {
                    id: shapeBtn
                    objectName: modelData.obj
                    text: modelData.type === 5 ? modelData.tip : modelData.glyph
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    padding: 0
                    Layout.fillWidth: true
                    Layout.preferredHeight: 34
                    highlighted: canvasItem.currentTool === GoldenCanvasItem.ShapeTool && canvasItem.shapeType === modelData.type
                    ToolTip.visible: hovered
                    ToolTip.text: modelData.tip
                    onClicked: {
                        canvasItem.shapeType = modelData.type
                        canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                    }

                    contentItem: Item {
                        Rectangle {
                            visible: modelData.type === 5
                            anchors.centerIn: parent
                            width: 18
                            height: 14
                            radius: 4
                            color: "transparent"
                            border.color: shapeBtn.highlighted ? "#FFFFFF" : "#222222"
                            border.width: 1.8
                        }

                        Text {
                            visible: modelData.type !== 5
                            anchors.centerIn: parent
                            text: modelData.glyph
                            font.family: phosphorFont.name
                            font.pixelSize: 18
                            color: shapeBtn.highlighted ? "#FFFFFF" : "#222222"
                        }
                    }
                }
            }
        }

        FluentSwitch {
            id: switchShapeStroke
            objectName: "switchShapeStroke"
            text: "Contorno sólido"
            checked: canvasItem.shapeHasStroke
            onToggled: canvasItem.shapeHasStroke = checked
        }

        FluentCheckBox {
            id: cbShapePixelPerfect
            objectName: "cbShapePixelPerfect"
            text: "Pixel-Perfect (sem suavização)"
            checked: canvasItem.shapePixelPerfect
            onToggled: canvasItem.shapePixelPerfect = checked
        }

        RowLayout {
            Layout.fillWidth: true
            Text { text: "Espessura: " + canvasItem.shapeStrokeWidth + " px"; color: "#222222"; font.pixelSize: 12 }
            FluentSlider {
                id: sliderShapeStrokeWidth
                objectName: "sliderShapeStrokeWidth"
                Layout.fillWidth: true
                from: 1
                to: 100
                stepSize: 1
                live: true
                enabled: canvasItem.shapeHasStroke

                function applyValue() {
                    canvasItem.shapeStrokeWidth = Math.round(value)
                }

                onMoved: applyValue()
                onValueChanged: {
                    if (pressed) {
                        applyValue()
                    }
                }

                Binding {
                    target: sliderShapeStrokeWidth
                    property: "value"
                    value: canvasItem.shapeStrokeWidth
                    when: !sliderShapeStrokeWidth.pressed
                    restoreMode: Binding.RestoreBindingOrValue
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Text { text: "Opac. contorno: " + canvasItem.shapeStrokeOpacity + " %"; color: "#222222"; font.pixelSize: 12 }
            FluentSlider {
                id: sliderShapeStrokeOpacity
                objectName: "sliderShapeStrokeOpacity"
                Layout.fillWidth: true
                from: 0
                to: 100
                stepSize: 1
                live: true
                enabled: canvasItem.shapeHasStroke

                function applyValue() {
                    canvasItem.shapeStrokeOpacity = Math.round(value)
                }

                onMoved: applyValue()
                onValueChanged: {
                    if (pressed) {
                        applyValue()
                    }
                }

                Binding {
                    target: sliderShapeStrokeOpacity
                    property: "value"
                    value: canvasItem.shapeStrokeOpacity
                    when: !sliderShapeStrokeOpacity.pressed
                    restoreMode: Binding.RestoreBindingOrValue
                }
            }
        }

        FluentSwitch {
            id: switchShapeFill
            objectName: "switchShapeFill"
            text: "Preenchimento sólido"
            checked: canvasItem.shapeHasFill
            enabled: canvasItem.shapeType >= 4
            onToggled: canvasItem.shapeHasFill = checked
        }

        RowLayout {
            Layout.fillWidth: true
            Text { text: "Opac. preench.: " + canvasItem.shapeFillOpacity + " %"; color: "#222222"; font.pixelSize: 12 }
            FluentSlider {
                id: sliderShapeFillOpacity
                objectName: "sliderShapeFillOpacity"
                Layout.fillWidth: true
                from: 0
                to: 100
                stepSize: 1
                live: true
                enabled: canvasItem.shapeHasFill && canvasItem.shapeType >= 4

                function applyValue() {
                    canvasItem.shapeFillOpacity = Math.round(value)
                }

                onMoved: applyValue()
                onValueChanged: {
                    if (pressed) {
                        applyValue()
                    }
                }

                Binding {
                    target: sliderShapeFillOpacity
                    property: "value"
                    value: canvasItem.shapeFillOpacity
                    when: !sliderShapeFillOpacity.pressed
                    restoreMode: Binding.RestoreBindingOrValue
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6

            FluentButton {
                id: btnTargetStrokeColor
                objectName: "btnTargetStrokeColor"
                text: "Contorno"
                Layout.fillWidth: true
                Layout.preferredHeight: 32
                highlighted: !shapesPanelRoot.editingFillColor
                onClicked: shapesPanelRoot.editingFillColor = false
            }

            Rectangle {
                width: 24
                height: 24
                radius: 3
                color: canvasItem.shapeStrokeColor
                border.color: "#555555"
                border.width: 1

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        shapesPanelRoot.editingFillColor = false
                        window.openColorDialogFor("shapeStroke", canvasItem.shapeStrokeColor, false)
                    }
                }
            }

            FluentButton {
                id: btnTargetFillColor
                objectName: "btnTargetFillColor"
                text: "Preencher"
                Layout.fillWidth: true
                Layout.preferredHeight: 32
                highlighted: shapesPanelRoot.editingFillColor
                onClicked: shapesPanelRoot.editingFillColor = true
            }

            Rectangle {
                width: 24
                height: 24
                radius: 3
                color: canvasItem.shapeFillColor
                border.color: "#555555"
                border.width: 1

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        shapesPanelRoot.editingFillColor = true
                        window.openColorDialogFor("shapeFill", canvasItem.shapeFillColor, false)
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6

            FluentButton {
                id: btnShapeCustomColor
                objectName: "btnShapeCustomColor"
                text: "Cor personalizada"
                Layout.fillWidth: true
                Layout.preferredHeight: 32
                font.pixelSize: 12
                onClicked: {
                    var target = shapesPanelRoot.editingFillColor ? "shapeFill" : "shapeStroke"
                    var currentCol = shapesPanelRoot.editingFillColor ? canvasItem.shapeFillColor : canvasItem.shapeStrokeColor
                    window.openColorDialogFor(target, currentCol, false)
                }
            }

            FluentButton {
                id: btnShapeEyeDropper
                objectName: "btnShapeEyeDropper"
                text: "\ue568"
                font.family: phosphorFont.name
                font.pixelSize: 16
                padding: 0
                Layout.preferredWidth: 36
                Layout.preferredHeight: 32
                highlighted: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool && shapesPanelRoot.waitingShapeEyeDropper
                ToolTip.visible: hovered
                ToolTip.text: "Conta-gotas"
                onClicked: {
                    shapesPanelRoot.waitingShapeEyeDropper = true
                    canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
                }
            }
        }

        GridLayout {
            id: shapeColorsGrid
            columns: 6
            columnSpacing: 5
            rowSpacing: 5
            Layout.fillWidth: true

            Repeater {
                model: canvasItem.paletteColors
                delegate: Rectangle {
                    objectName: "shapeSwatch_" + index
                    readonly property color targetColor: shapesPanelRoot.editingFillColor ? canvasItem.shapeFillColor : canvasItem.shapeStrokeColor
                    readonly property bool isSelected: Qt.colorEqual(targetColor, modelData)
                    width: 26
                    height: 26
                    radius: 2
                    color: modelData
                    border.color: isSelected ? "#0067B8" : "#666666"
                    border.width: isSelected ? 3 : 1

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            if (shapesPanelRoot.editingFillColor) {
                                canvasItem.shapeFillColor = modelData
                                if (!canvasItem.shapeHasFill && canvasItem.shapeType >= 4) {
                                    canvasItem.shapeHasFill = true
                                }
                            } else {
                                canvasItem.shapeStrokeColor = modelData
                            }
                        }
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            FluentButton {
                id: btnPanelShapeStamp
                objectName: "btnPanelShapeStamp"
                text: "Carimbo"
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                enabled: canvasItem.shapeBoxActive
                onClicked: canvasItem.stampActiveShape()
            }

            FluentButton {
                id: btnPanelShapeCommit
                objectName: "btnPanelShapeCommit"
                text: "Confirmar"
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                highlighted: true
                enabled: canvasItem.shapeBoxActive
                onClicked: canvasItem.commitActiveShape()
            }
        }
    }
}
