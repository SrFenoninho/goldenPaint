import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Flickable {
    id: canvasPanelLayout
    objectName: "canvasPanelLayout"
    anchors.fill: parent
    visible: (window.activeTab === 1 && !canvasItem.hasSelection) || canvasItem.cropActive
    contentWidth: width
    contentHeight: canvasContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    property bool isPercent: comboResizeUnits.currentIndex === 1

    function syncDimensionInputs() {
        if (isPercent) {
            inputCanvasWidth.text = "100"
            inputCanvasHeight.text = "100"
        } else {
            inputCanvasWidth.text = canvasItem.canvasWidth.toString()
            inputCanvasHeight.text = canvasItem.canvasHeight.toString()
        }
    }

    function applyCanvasResize() {
        var w = parseInt(inputCanvasWidth.text)
        var h = parseInt(inputCanvasHeight.text)
        if (!isNaN(w) && !isNaN(h) && w > 0 && h > 0) {
            var targetW = w
            var targetH = h
            if (canvasPanelLayout.isPercent) {
                targetW = Math.max(1, Math.round(canvasItem.canvasWidth * w / 100.0))
                targetH = Math.max(1, Math.round(canvasItem.canvasHeight * h / 100.0))
            }
            if (targetW === canvasItem.canvasWidth && targetH === canvasItem.canvasHeight) {
                return
            }
            if (canvasItem.resizeOrResampleCanvas(targetW, targetH, cbResampleImage.checked)) {
                canvasPanelLayout.syncDimensionInputs()
            }
        }
    }

    Connections {
        target: canvasItem
        function onCanvasWidthChanged() {
            if (!canvasPanelLayout.isPercent) {
                inputCanvasWidth.text = canvasItem.canvasWidth.toString()
            }
        }
        function onCanvasHeightChanged() {
            if (!canvasPanelLayout.isPercent) {
                inputCanvasHeight.text = canvasItem.canvasHeight.toString()
            }
        }
        function onCropChanged() {
            if (canvasItem.cropActive) {
                inputCropWidth.text = canvasItem.cropRect.width.toString()
                inputCropHeight.text = canvasItem.cropRect.height.toString()
            }
        }
    }

    ColumnLayout {
        id: canvasContent
        x: 16
        y: 16
        width: Math.max(0, canvasPanelLayout.width - 32)
        spacing: 12

    ColumnLayout {
        id: cropPanelSection
        objectName: "cropPanelSection"
        Layout.fillWidth: true
        spacing: 12
        visible: canvasItem.cropActive

        Text {
            text: "Recortar tela"
            font.bold: true
            font.pixelSize: 15
            color: "#222222"
        }

        RowLayout {
            spacing: 12
            Layout.fillWidth: true

            ColumnLayout {
                spacing: 4
                Text { text: "Largura (px)"; font.pixelSize: 12; color: "#222222" }
                TextField {
                    id: inputCropWidth
                    objectName: "inputCropWidth"
                    Layout.preferredWidth: 110
                    color: "#222222"
                    background: Rectangle {
                        color: "#FFFFFF"
                        border.color: "#CCCCCC"
                        radius: 4
                    }
                    text: canvasItem.cropRect.width.toString()
                    inputMethodHints: Qt.ImhDigitsOnly
                    onEditingFinished: {
                        var w = parseInt(text)
                        if (!isNaN(w) && w > 0) {
                            canvasItem.setCropRect(canvasItem.cropRect.x, canvasItem.cropRect.y, w, canvasItem.cropRect.height)
                        }
                        text = canvasItem.cropRect.width.toString()
                    }
                }
            }

            ColumnLayout {
                spacing: 4
                Text { text: "Altura (px)"; font.pixelSize: 12; color: "#222222" }
                TextField {
                    id: inputCropHeight
                    objectName: "inputCropHeight"
                    Layout.preferredWidth: 110
                    color: "#222222"
                    background: Rectangle {
                        color: "#FFFFFF"
                        border.color: "#CCCCCC"
                        radius: 4
                    }
                    text: canvasItem.cropRect.height.toString()
                    inputMethodHints: Qt.ImhDigitsOnly
                    onEditingFinished: {
                        var h = parseInt(text)
                        if (!isNaN(h) && h > 0) {
                            canvasItem.setCropRect(canvasItem.cropRect.x, canvasItem.cropRect.y, canvasItem.cropRect.width, h)
                        }
                        text = canvasItem.cropRect.height.toString()
                    }
                }
            }
        }

        RowLayout {
            spacing: 8
            Layout.fillWidth: true

            FluentButton {
                id: btnConfirmCrop
                objectName: "btnConfirmCrop"
                text: "Concluir"
                highlighted: true
                Layout.fillWidth: true
                onClicked: canvasItem.applyCrop()
            }

            FluentButton {
                id: btnCancelCrop
                objectName: "btnCancelCrop"
                text: "Cancelar"
                Layout.fillWidth: true
                onClicked: canvasItem.cancelCrop()
            }
        }
    }

    ColumnLayout {
        id: canvasPropertiesSection
        objectName: "canvasPropertiesSection"
        Layout.fillWidth: true
        spacing: 12
        visible: !canvasItem.cropActive

        Text {
            text: "Propriedades da tela"
            font.bold: true
            font.pixelSize: 15
            color: "#222222"
        }

        FluentSwitch {
            id: switchShowCanvas
            objectName: "switchShowCanvas"
            text: "Mostrar tela"
            checked: canvasItem.showCanvas
            onToggled: canvasItem.showCanvas = checked
        }

        FluentSwitch {
            id: switchTransparentCanvas
            objectName: "switchTransparentCanvas"
            text: "Tela transparente"
            checked: canvasItem.canvasTransparent
            onToggled: canvasItem.canvasTransparent = checked
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: "#E0E0E0"
        }

        Text {
            text: "Redimensionar tela"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
        }

        ComboBox {
            id: comboResizeUnits
            objectName: "comboResizeUnits"
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            model: ["Píxeis", "Percentagem"]
            currentIndex: 0
            onCurrentIndexChanged: canvasPanelLayout.syncDimensionInputs()
            contentItem: Text {
                leftPadding: 8
                text: comboResizeUnits.displayText
                font: comboResizeUnits.font
                color: "#222222"
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
            background: Rectangle {
                color: "#FFFFFF"
                border.color: "#CCCCCC"
                border.width: 1
                radius: 4
            }
            popup: Popup {
                y: comboResizeUnits.height
                width: comboResizeUnits.width
                implicitHeight: contentItem.implicitHeight
                padding: 1
                contentItem: ListView {
                    clip: true
                    implicitHeight: contentHeight
                    model: comboResizeUnits.popup.visible ? comboResizeUnits.delegateModel : null
                    currentIndex: comboResizeUnits.highlightedIndex
                    ScrollIndicator.vertical: ScrollIndicator { }
                }
                background: Rectangle {
                    color: "#FFFFFF"
                    border.color: "#CCCCCC"
                }
            }
            delegate: ItemDelegate {
                width: comboResizeUnits.width
                contentItem: Text {
                    text: modelData
                    color: highlighted ? "#FFFFFF" : "#222222"
                    font: comboResizeUnits.font
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: highlighted ? "#0067B8" : "transparent"
                }
                highlighted: comboResizeUnits.highlightedIndex === index
            }
        }

        RowLayout {
            spacing: 12

            ColumnLayout {
                spacing: 4
                Text {
                    text: canvasPanelLayout.isPercent ? "Largura (%)" : "Largura (px)"
                    font.pixelSize: 12
                    color: "#222222"
                }
                TextField {
                    id: inputCanvasWidth
                    objectName: "inputCanvasWidth"
                    Layout.preferredWidth: 110
                    color: "#222222"
                    background: Rectangle {
                        color: "#FFFFFF"
                        border.color: "#CCCCCC"
                        radius: 4
                    }
                    text: canvasItem.canvasWidth.toString()
                    inputMethodHints: Qt.ImhDigitsOnly
                    function updateCoupledHeight() {
                        var val = parseInt(text)
                        if (cbLockRatio.checked && !isNaN(val) && val > 0 && canvasItem.canvasWidth > 0) {
                            if (canvasPanelLayout.isPercent) {
                                inputCanvasHeight.text = val.toString()
                            } else {
                                var ratio = canvasItem.canvasHeight / canvasItem.canvasWidth
                                inputCanvasHeight.text = Math.max(1, Math.round(val * ratio)).toString()
                            }
                        }
                    }
                    onTextEdited: updateCoupledHeight()
                    onAccepted: {
                        updateCoupledHeight()
                        canvasPanelLayout.applyCanvasResize()
                    }
                }
            }

            ColumnLayout {
                spacing: 4
                Text {
                    text: canvasPanelLayout.isPercent ? "Altura (%)" : "Altura (px)"
                    font.pixelSize: 12
                    color: "#222222"
                }
                TextField {
                    id: inputCanvasHeight
                    objectName: "inputCanvasHeight"
                    Layout.preferredWidth: 110
                    color: "#222222"
                    background: Rectangle {
                        color: "#FFFFFF"
                        border.color: "#CCCCCC"
                        radius: 4
                    }
                    text: canvasItem.canvasHeight.toString()
                    inputMethodHints: Qt.ImhDigitsOnly
                    function updateCoupledWidth() {
                        var val = parseInt(text)
                        if (cbLockRatio.checked && !isNaN(val) && val > 0 && canvasItem.canvasHeight > 0) {
                            if (canvasPanelLayout.isPercent) {
                                inputCanvasWidth.text = val.toString()
                            } else {
                                var ratio = canvasItem.canvasWidth / canvasItem.canvasHeight
                                inputCanvasWidth.text = Math.max(1, Math.round(val * ratio)).toString()
                            }
                        }
                    }
                    onTextEdited: updateCoupledWidth()
                    onAccepted: {
                        updateCoupledWidth()
                        canvasPanelLayout.applyCanvasResize()
                    }
                }
            }
        }

        FluentCheckBox {
            id: cbLockRatio
            objectName: "cbLockRatio"
            text: "Manter proporções"
        }

        FluentCheckBox {
            id: cbResampleImage
            objectName: "cbResampleImage"
            text: "Ajustar imagem à tela"
        }

        FluentCheckBox {
            id: cbNearestNeighbor
            objectName: "cbNearestNeighbor"
            text: "Vizinho mais próximo (Pixel Art)"
            visible: cbResampleImage.checked
            checked: canvasItem.resampleNearestNeighbor
            onToggled: canvasItem.resampleNearestNeighbor = checked
        }

        FluentButton {
            id: btnApplyCanvasResize
            objectName: "btnApplyCanvasResize"
            text: "Redimensionar"
            Layout.fillWidth: true
            onClicked: canvasPanelLayout.applyCanvasResize()
        }

        FluentButton {
            id: btnStartCropFromCanvas
            objectName: "btnStartCropFromCanvas"
            text: "Recortar tela"
            Layout.fillWidth: true
            onClicked: canvasItem.beginCrop()
        }

        Text {
            text: "Rodar e inverter"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
        }

        RowLayout {
            id: groupRotateFlip
            objectName: "groupRotateFlip"
            spacing: 8

            FluentButton {
                id: btnRotateLeft
                objectName: "btnRotateLeft"
                Layout.preferredWidth: 40
                Layout.preferredHeight: 40
                padding: 0
                text: "\ue038"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Rodar para a esquerda"
                onClicked: canvasItem.rotateCanvas90(false)
            }

            FluentButton {
                id: btnRotateRight
                objectName: "btnRotateRight"
                Layout.preferredWidth: 40
                Layout.preferredHeight: 40
                padding: 0
                text: "\ue036"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Rodar para a direita"
                onClicked: canvasItem.rotateCanvas90(true)
            }

            FluentButton {
                id: btnFlipHorizontal
                objectName: "btnFlipHorizontal"
                Layout.preferredWidth: 40
                Layout.preferredHeight: 40
                padding: 0
                text: "\ued6a"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Inverter horizontalmente"
                onClicked: canvasItem.flipCanvas(true)
            }

            FluentButton {
                id: btnFlipVertical
                objectName: "btnFlipVertical"
                Layout.preferredWidth: 40
                Layout.preferredHeight: 40
                padding: 0
                text: "\ued6c"
                font.family: phosphorFont.name
                font.pixelSize: 18
                ToolTip.visible: hovered
                ToolTip.text: "Inverter verticalmente"
                onClicked: canvasItem.flipCanvas(false)
            }
        }
    }
    }
}
