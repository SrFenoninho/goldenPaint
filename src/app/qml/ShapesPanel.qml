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
        function onColorSampled(color) {
            if (shapesPanelRoot.waitingShapeEyeDropper) {
                shapesPanelRoot.waitingShapeEyeDropper = false
                if (shapesPanelRoot.editingFillColor) {
                    canvasItem.shapeFillColor = color
                    if (!canvasItem.shapeHasFill && !canvasItem.shapeIsOpen) {
                        canvasItem.shapeHasFill = true
                    }
                } else {
                    canvasItem.shapeStrokeColor = color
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
            text: i18n.t("shapes.linesTitle")
            font.bold: true
            font.pixelSize: 14
            color: theme.textPrimary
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
                    { type: 0, tipKey: "shapes.line", obj: "btnShapeLine" },
                    { type: 1, tipKey: "shapes.quadCurve", obj: "btnShapeQuadCurve" },
                    { type: 2, tipKey: "shapes.cubicCurve", obj: "btnShapeCubicCurve" },
                    { type: 17, tipKey: "shapes.fivePointCurve", obj: "btnShapeFivePointCurve" },
                    { type: 3, tipKey: "shapes.arrowLine", obj: "btnShapeArrowLine" }
                ]

                delegate: FluentButton {
                    id: lineBtn
                    objectName: modelData.obj
                    padding: 0
                    Layout.fillWidth: true
                    Layout.preferredHeight: 36
                    highlighted: canvasItem.currentTool === GoldenCanvasItem.ShapeTool && canvasItem.shapeType === modelData.type
                    ToolTip.visible: hovered
                    ToolTip.text: i18n.t(modelData.tipKey)
                    onClicked: {
                        canvasItem.shapeType = modelData.type
                        canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                    }

                    contentItem: Item {
                        ShapeIcon {
                            objectName: "shapeIcon_" + modelData.type
                            anchors.centerIn: parent
                            shapeType: modelData.type
                            strokeColor: lineBtn.highlighted ? theme.accentText : theme.textPrimary
                        }
                    }
                }
            }
        }

        Text {
            text: i18n.t("shapes.shapesTitle")
            font.bold: true
            font.pixelSize: 14
            color: theme.textPrimary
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
                    { type: 4, tipKey: "shapes.rect", obj: "btnShapeRect" },
                    { type: 5, tipKey: "shapes.roundRect", obj: "btnShapeRoundRect" },
                    { type: 18, tipKey: "shapes.capsule", obj: "btnShapeCapsule" },
                    { type: 6, tipKey: "shapes.ellipse", obj: "btnShapeEllipse" },
                    { type: 7, tipKey: "shapes.triangle", obj: "btnShapeTriangle" },
                    { type: 20, tipKey: "shapes.rightTriangle", obj: "btnShapeRightTriangle" },
                    { type: 19, tipKey: "shapes.diamond", obj: "btnShapeDiamond" },
                    { type: 8, tipKey: "shapes.pentagon", obj: "btnShapePentagon" },
                    { type: 9, tipKey: "shapes.hexagon", obj: "btnShapeHexagon" },
                    { type: 22, tipKey: "shapes.star4", obj: "btnShapeFourPointStar" },
                    { type: 10, tipKey: "shapes.star5", obj: "btnShapeStar" },
                    { type: 23, tipKey: "shapes.star6", obj: "btnShapeSixPointStar" },
                    { type: 11, tipKey: "shapes.arrowRight", obj: "btnShapeArrowRight" },
                    { type: 12, tipKey: "shapes.arrowLeft", obj: "btnShapeArrowLeft" },
                    { type: 13, tipKey: "shapes.arrowUp", obj: "btnShapeArrowUp" },
                    { type: 14, tipKey: "shapes.arrowDown", obj: "btnShapeArrowDown" },
                    { type: 21, tipKey: "shapes.lightning", obj: "btnShapeLightning" },
                    { type: 15, tipKey: "shapes.heart", obj: "btnShapeHeart" },
                    { type: 16, tipKey: "shapes.speechRect", obj: "btnShapeSpeechBubble" },
                    { type: 24, tipKey: "shapes.speechOval", obj: "btnShapeOvalSpeechBubble" },
                    { type: 25, tipKey: "shapes.speechCloud", obj: "btnShapeCloudSpeechBubble" }
                ]

                delegate: FluentButton {
                    id: shapeBtn
                    objectName: modelData.obj
                    padding: 0
                    Layout.fillWidth: true
                    Layout.preferredHeight: 34
                    highlighted: canvasItem.currentTool === GoldenCanvasItem.ShapeTool && canvasItem.shapeType === modelData.type
                    ToolTip.visible: hovered
                    ToolTip.text: i18n.t(modelData.tipKey)
                    onClicked: {
                        canvasItem.shapeType = modelData.type
                        canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                    }

                    contentItem: Item {
                        ShapeIcon {
                            objectName: "shapeIcon_" + modelData.type
                            anchors.centerIn: parent
                            shapeType: modelData.type
                            strokeColor: shapeBtn.highlighted ? theme.accentText : theme.textPrimary
                        }
                    }
                }
            }
        }

        FluentSwitch {
            id: switchShapeStroke
            objectName: "switchShapeStroke"
            text: i18n.t("shapes.solidStroke")
            checked: canvasItem.shapeHasStroke
            onToggled: canvasItem.shapeHasStroke = checked
        }

        FluentCheckBox {
            id: cbShapePixelPerfect
            objectName: "cbShapePixelPerfect"
            text: i18n.t("shapes.pixelPerfect")
            checked: canvasItem.shapePixelPerfect
            onToggled: canvasItem.shapePixelPerfect = checked
        }

        RowLayout {
            Layout.fillWidth: true
            Text { text: i18n.t("shapes.strokeWidth") + canvasItem.shapeStrokeWidth + " px"; color: theme.textPrimary; font.pixelSize: 12 }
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
            Text { text: i18n.t("shapes.strokeOpacity") + canvasItem.shapeStrokeOpacity + " %"; color: theme.textPrimary; font.pixelSize: 12 }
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
            text: i18n.t("shapes.solidFill")
            checked: canvasItem.shapeHasFill
            enabled: !canvasItem.shapeIsOpen
            onToggled: canvasItem.shapeHasFill = checked
        }

        RowLayout {
            Layout.fillWidth: true
            Text { text: i18n.t("shapes.fillOpacity") + canvasItem.shapeFillOpacity + " %"; color: theme.textPrimary; font.pixelSize: 12 }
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
                text: i18n.t("shapes.strokeTarget")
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
                border.color: theme.borderStrong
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
                text: i18n.t("shapes.fillTarget")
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
                border.color: theme.borderStrong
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
                text: i18n.t("common.customColor")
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
                ToolTip.text: i18n.t("common.eyedropperTip")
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
                    border.color: isSelected ? theme.accentBright : theme.borderStrong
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
                ToolTip.text: i18n.t("common.flipHTip")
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
                ToolTip.text: i18n.t("common.flipVTip")
                onClicked: canvasItem.shapeFlipV = !canvasItem.shapeFlipV
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            FluentButton {
                id: btnPanelShapeCancel
                objectName: "btnPanelShapeCancel"
                text: i18n.t("common.cancel")
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                enabled: canvasItem.shapeBoxActive
                onClicked: canvasItem.cancelActiveShape()
            }

            FluentButton {
                id: btnPanelShapeCommit
                objectName: "btnPanelShapeCommit"
                text: i18n.t("common.confirm")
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
