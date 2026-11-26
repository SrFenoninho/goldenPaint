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
                    if (!canvasItem.shapeHasFill && !canvasItem.shapeIsOpen) {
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
            columns: 5
            columnSpacing: 6
            rowSpacing: 6
            Layout.fillWidth: true

            Repeater {
                model: [
                    { type: 0, glyph: "\ue6d2", tip: "Linha reta", obj: "btnShapeLine" },
                    { type: 1, glyph: "\uee64", tip: "Curva de 3 pontos", obj: "btnShapeQuadCurve" },
                    { type: 2, glyph: "\ueb00", tip: "Curva de 4 pontos", obj: "btnShapeCubicCurve" },
                    { type: 17, glyph: "\uea9a", tip: "Curva de 5 pontos", obj: "btnShapeFivePointCurve" },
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
                    { type: 4, glyph: "\ue3f0", tip: "Retângulo", obj: "btnShapeRect", custom: false },
                    { type: 5, glyph: "", tip: "Retângulo arredondado", obj: "btnShapeRoundRect", custom: true },
                    { type: 18, glyph: "", tip: "Cápsula", obj: "btnShapeCapsule", custom: true },
                    { type: 6, glyph: "\ue18a", tip: "Elipse / Círculo", obj: "btnShapeEllipse", custom: false },
                    { type: 7, glyph: "\ue4b0", tip: "Triângulo", obj: "btnShapeTriangle", custom: false },
                    { type: 20, glyph: "", tip: "Triângulo retângulo", obj: "btnShapeRightTriangle", custom: true },
                    { type: 19, glyph: "\ue1ec", tip: "Losango", obj: "btnShapeDiamond", custom: false },
                    { type: 8, glyph: "\uec7e", tip: "Pentágono", obj: "btnShapePentagon", custom: false },
                    { type: 9, glyph: "\ue2ae", tip: "Hexágono", obj: "btnShapeHexagon", custom: false },
                    { type: 22, glyph: "\ue6a4", tip: "Estrela 4 pontas", obj: "btnShapeFourPointStar", custom: false },
                    { type: 10, glyph: "\ue46a", tip: "Estrela 5 pontas", obj: "btnShapeStar", custom: false },
                    { type: 23, glyph: "", tip: "Estrela 6 pontas", obj: "btnShapeSixPointStar", custom: true },
                    { type: 11, glyph: "\ue06c", tip: "Seta direita", obj: "btnShapeArrowRight", custom: false },
                    { type: 12, glyph: "\ue058", tip: "Seta esquerda", obj: "btnShapeArrowLeft", custom: false },
                    { type: 13, glyph: "\ue08e", tip: "Seta cima", obj: "btnShapeArrowUp", custom: false },
                    { type: 14, glyph: "\ue03e", tip: "Seta baixo", obj: "btnShapeArrowDown", custom: false },
                    { type: 21, glyph: "\ue2de", tip: "Raio", obj: "btnShapeLightning", custom: false },
                    { type: 15, glyph: "\ue2a8", tip: "Coração", obj: "btnShapeHeart", custom: false },
                    { type: 16, glyph: "\ue168", tip: "Balão retangular", obj: "btnShapeSpeechBubble", custom: false },
                    { type: 24, glyph: "", tip: "Balão oval", obj: "btnShapeOvalSpeechBubble", custom: true },
                    { type: 25, glyph: "", tip: "Balão nuvem", obj: "btnShapeCloudSpeechBubble", custom: true }
                ]

                delegate: FluentButton {
                    id: shapeBtn
                    objectName: modelData.obj
                    text: modelData.custom ? modelData.tip : modelData.glyph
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
                            visible: modelData.type === 5 || modelData.type === 18
                            anchors.centerIn: parent
                            width: 18
                            height: modelData.type === 18 ? 11 : 14
                            radius: modelData.type === 18 ? 5.5 : 4
                            color: "transparent"
                            border.color: shapeBtn.highlighted ? "#FFFFFF" : "#222222"
                            border.width: 1.8
                        }

                        Canvas {
                            id: customShapeIcon
                            visible: modelData.type === 20 || modelData.type === 23 || modelData.type === 24 || modelData.type === 25
                            anchors.centerIn: parent
                            width: 20
                            height: 20
                            property color strokeCol: shapeBtn.highlighted ? "#FFFFFF" : "#222222"
                            onStrokeColChanged: requestPaint()
                            onVisibleChanged: if (visible) requestPaint()
                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.clearRect(0, 0, width, height)
                                ctx.strokeStyle = strokeCol
                                ctx.lineWidth = 1.6
                                ctx.lineJoin = "round"
                                ctx.lineCap = "round"
                                ctx.beginPath()
                                if (modelData.type === 20) {
                                    ctx.moveTo(4, 3)
                                    ctx.lineTo(17, 16)
                                    ctx.lineTo(4, 16)
                                    ctx.closePath()
                                } else if (modelData.type === 23) {
                                    var cx = 10, cy = 10
                                    for (var i = 0; i < 12; ++i) {
                                        var ang = -Math.PI * 0.5 + i * Math.PI / 6.0
                                        var r = (i % 2 === 0) ? 8.0 : 4.0
                                        var px = cx + r * Math.cos(ang)
                                        var py = cy + r * Math.sin(ang)
                                        if (i === 0) ctx.moveTo(px, py)
                                        else ctx.lineTo(px, py)
                                    }
                                    ctx.closePath()
                                } else if (modelData.type === 24) {
                                    var ocx = 10, ocy = 8.5, orx = 7.5, ory = 5.5
                                    var a0 = 102 * Math.PI / 180.0
                                    var a1 = -232 * Math.PI / 180.0
                                    for (var k = 0; k <= 24; ++k) {
                                        var t = k / 24.0
                                        var a = a0 + (a1 - a0) * t
                                        var ox = ocx + orx * Math.cos(a)
                                        var oy = ocy + ory * Math.sin(a)
                                        if (k === 0) ctx.moveTo(ox, oy)
                                        else ctx.lineTo(ox, oy)
                                    }
                                    ctx.lineTo(4.5, 17.5)
                                    ctx.closePath()
                                } else if (modelData.type === 25) {
                                    var ccx = 10, ccy = 8, crx = 7.2, cry = 5.0
                                    var lobes = 8
                                    var st = Math.PI * 2.0 / lobes
                                    ctx.moveTo(ccx + crx * 0.76, ccy)
                                    for (var lb = 0; lb < lobes; ++lb) {
                                        var la0 = lb * st
                                        var la1 = (lb + 1) * st
                                        ctx.bezierCurveTo(
                                            ccx + crx * 1.1 * Math.cos(la0 + 0.25 * st),
                                            ccy + cry * 1.1 * Math.sin(la0 + 0.25 * st),
                                            ccx + crx * 1.1 * Math.cos(la0 + 0.75 * st),
                                            ccy + cry * 1.1 * Math.sin(la0 + 0.75 * st),
                                            ccx + crx * 0.76 * Math.cos(la1),
                                            ccy + cry * 0.72 * Math.sin(la1))
                                    }
                                    ctx.closePath()
                                    ctx.moveTo(7.4, 15.6)
                                    ctx.arc(6.0, 15.6, 1.4, 0, Math.PI * 2)
                                    ctx.moveTo(4.6, 18.0)
                                    ctx.arc(3.8, 18.0, 0.8, 0, Math.PI * 2)
                                }
                                ctx.stroke()
                            }
                        }

                        Text {
                            visible: !modelData.custom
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
            enabled: !canvasItem.shapeIsOpen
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
                enabled: canvasItem.shapeHasFill && !canvasItem.shapeIsOpen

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
                                if (!canvasItem.shapeHasFill && !canvasItem.shapeIsOpen) {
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
            spacing: 6

            FluentButton {
                id: btnShapeFlipH
                objectName: "btnShapeFlipH"
                text: "\ued6a"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 34
                enabled: canvasItem.shapeBoxActive
                highlighted: canvasItem.shapeBoxActive && canvasItem.shapeFlipH
                ToolTip.visible: hovered
                ToolTip.text: "Inverter horizontalmente"
                onClicked: canvasItem.shapeFlipH = !canvasItem.shapeFlipH
            }

            FluentButton {
                id: btnShapeFlipV
                objectName: "btnShapeFlipV"
                text: "\ued6c"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 34
                enabled: canvasItem.shapeBoxActive
                highlighted: canvasItem.shapeBoxActive && canvasItem.shapeFlipV
                ToolTip.visible: hovered
                ToolTip.text: "Inverter verticalmente"
                onClicked: canvasItem.shapeFlipV = !canvasItem.shapeFlipV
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
