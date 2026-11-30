import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Flickable {
    id: canvasPanelLayout
    objectName: "canvasPanelLayout"
    anchors.fill: parent
    visible: (window.activeTab === 1 && !window.showSelectionPanel) || canvasItem.cropActive
    contentWidth: width
    contentHeight: canvasContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    property int activeUnitIndex: 0
    readonly property bool isPercent: activeUnitIndex === 1
    property double targetWidthPx: canvasItem.canvasWidth
    property double targetHeightPx: canvasItem.canvasHeight
    property string lastSyncedWidthText: ""
    property string lastSyncedHeightText: ""

    function parseNumeric(str) {
        var cleaned = String(str).trim().replace(",", ".")
        var v = parseFloat(cleaned)
        return isNaN(v) ? NaN : v
    }

    function formatPercent(pct) {
        var rounded = Math.round(pct * 100.0) / 100.0
        if (Math.abs(rounded - Math.round(rounded)) < 0.005) {
            return Math.round(rounded).toString()
        }
        return rounded.toFixed(2).replace(/\.?0+$/, "")
    }

    function writeFieldsFromTarget(percentMode) {
        var cw = Math.max(1, canvasItem.canvasWidth)
        var ch = Math.max(1, canvasItem.canvasHeight)
        var wStr = ""
        var hStr = ""
        if (percentMode) {
            wStr = formatPercent((targetWidthPx * 100.0) / cw)
            hStr = formatPercent((targetHeightPx * 100.0) / ch)
        } else {
            wStr = Math.max(1, Math.round(targetWidthPx)).toString()
            hStr = Math.max(1, Math.round(targetHeightPx)).toString()
        }
        lastSyncedWidthText = wStr
        lastSyncedHeightText = hStr
        inputCanvasWidth.text = wStr
        inputCanvasHeight.text = hStr
    }

    function capturePendingFromInputs(fromPercent) {
        var cw = Math.max(1, canvasItem.canvasWidth)
        var ch = Math.max(1, canvasItem.canvasHeight)
        if (inputCanvasWidth.text !== lastSyncedWidthText) {
            var wVal = parseNumeric(inputCanvasWidth.text)
            if (!isNaN(wVal) && wVal > 0) {
                targetWidthPx = fromPercent ? Math.max(1.0, (cw * wVal) / 100.0) : Math.max(1.0, Math.round(wVal))
                lastSyncedWidthText = inputCanvasWidth.text
            }
        }
        if (inputCanvasHeight.text !== lastSyncedHeightText) {
            var hVal = parseNumeric(inputCanvasHeight.text)
            if (!isNaN(hVal) && hVal > 0) {
                targetHeightPx = fromPercent ? Math.max(1.0, (ch * hVal) / 100.0) : Math.max(1.0, Math.round(hVal))
                lastSyncedHeightText = inputCanvasHeight.text
            }
        }
    }

    function syncDimensionInputs() {
        activeUnitIndex = comboResizeUnits.currentIndex
        targetWidthPx = Math.max(1, canvasItem.canvasWidth)
        targetHeightPx = Math.max(1, canvasItem.canvasHeight)
        writeFieldsFromTarget(activeUnitIndex === 1)
    }

    function applyCanvasResize() {
        var wRaw = parseNumeric(inputCanvasWidth.text)
        var hRaw = parseNumeric(inputCanvasHeight.text)
        if (isNaN(wRaw) || isNaN(hRaw) || wRaw <= 0 || hRaw <= 0) {
            return
        }
        var pctMode = (comboResizeUnits.currentIndex === 1)
        capturePendingFromInputs(pctMode)
        var targetW = Math.max(1, Math.round(targetWidthPx))
        var targetH = Math.max(1, Math.round(targetHeightPx))
        if (targetW === canvasItem.canvasWidth && targetH === canvasItem.canvasHeight) {
            writeFieldsFromTarget(pctMode)
            return
        }
        if (canvasItem.resizeOrResampleCanvas(targetW, targetH, cbResampleImage.checked)) {
            syncDimensionInputs()
        }
    }

    Component.onCompleted: syncDimensionInputs()

    Connections {
        target: canvasItem
        function onCanvasWidthChanged() {
            canvasPanelLayout.syncDimensionInputs()
        }
        function onCanvasHeightChanged() {
            canvasPanelLayout.syncDimensionInputs()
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

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 4

                Text {
                    text: "Enquadramento"
                    font.pixelSize: 12
                    color: "#222222"
                }

                ComboBox {
                    id: comboCropPreset
                    objectName: "comboCropPreset"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 36
                    model: ["Personalizado", "Original", "1:1 (Quadrado)", "4:3", "3:2", "16:9", "9:16", "2:3"]
                    currentIndex: canvasItem.cropAspectPreset
                    onActivated: function(idx) {
                        canvasItem.cropAspectPreset = idx
                    }
                    contentItem: Text {
                        leftPadding: 8
                        text: comboCropPreset.displayText
                        font: comboCropPreset.font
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
                        y: comboCropPreset.height
                        width: comboCropPreset.width
                        implicitHeight: Math.min(240, contentItem.implicitHeight)
                        padding: 1
                        contentItem: ListView {
                            clip: true
                            implicitHeight: contentHeight
                            model: comboCropPreset.popup.visible ? comboCropPreset.delegateModel : null
                            currentIndex: comboCropPreset.highlightedIndex
                            ScrollIndicator.vertical: ScrollIndicator { }
                        }
                        background: Rectangle {
                            color: "#FFFFFF"
                            border.color: "#CCCCCC"
                        }
                    }
                    delegate: ItemDelegate {
                        width: comboCropPreset.width
                        contentItem: Text {
                            text: modelData
                            color: highlighted ? "#FFFFFF" : "#222222"
                            font: comboCropPreset.font
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                        }
                        background: Rectangle {
                            color: highlighted ? "#0067B8" : "transparent"
                        }
                        highlighted: comboCropPreset.highlightedIndex === index
                    }
                }
            }

            FluentSwitch {
                id: switchCropLockAspect
                objectName: "switchCropLockAspect"
                text: "Bloquear proporção"
                checked: canvasItem.cropLockAspect
                onToggled: canvasItem.cropLockAspect = checked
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
                                canvasItem.setCropDimensions(w, canvasItem.cropRect.height, true)
                            }
                            text = canvasItem.cropRect.width.toString()
                            inputCropHeight.text = canvasItem.cropRect.height.toString()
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
                                canvasItem.setCropDimensions(canvasItem.cropRect.width, h, false)
                            }
                            inputCropWidth.text = canvasItem.cropRect.width.toString()
                            text = canvasItem.cropRect.height.toString()
                        }
                    }
                }
            }

            RowLayout {
                spacing: 8
                Layout.fillWidth: true

                function commitCropInputs() {
                    var w = parseInt(inputCropWidth.text)
                    var h = parseInt(inputCropHeight.text)
                    var curW = canvasItem.cropRect.width
                    var curH = canvasItem.cropRect.height
                    var wChanged = !isNaN(w) && w > 0 && w !== curW
                    var hChanged = !isNaN(h) && h > 0 && h !== curH
                    if (inputCropHeight.activeFocus && hChanged) {
                        canvasItem.setCropDimensions(wChanged ? w : curW, h, false)
                    } else if (wChanged) {
                        canvasItem.setCropDimensions(w, hChanged ? h : curH, true)
                    } else if (hChanged) {
                        canvasItem.setCropDimensions(curW, h, false)
                    }
                    inputCropWidth.text = canvasItem.cropRect.width.toString()
                    inputCropHeight.text = canvasItem.cropRect.height.toString()
                }

                FluentButton {
                    id: btnConfirmCrop
                    objectName: "btnConfirmCrop"
                    text: "Concluir"
                    highlighted: true
                    Layout.fillWidth: true
                    onClicked: {
                        parent.commitCropInputs()
                        canvasItem.applyCrop()
                    }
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
                onCurrentIndexChanged: {
                    var prevPercent = (canvasPanelLayout.activeUnitIndex === 1)
                    var nextPercent = (currentIndex === 1)
                    if (prevPercent === nextPercent) {
                        return
                    }
                    canvasPanelLayout.capturePendingFromInputs(prevPercent)
                    canvasPanelLayout.activeUnitIndex = currentIndex
                    canvasPanelLayout.writeFieldsFromTarget(nextPercent)
                }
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
                        inputMethodHints: canvasPanelLayout.isPercent ? Qt.ImhFormattedNumbersOnly : Qt.ImhDigitsOnly
                        function updateCoupledHeight() {
                            var val = canvasPanelLayout.parseNumeric(text)
                            if (isNaN(val) || val <= 0 || canvasItem.canvasWidth <= 0) {
                                return
                            }
                            var pctMode = (comboResizeUnits.currentIndex === 1)
                            canvasPanelLayout.activeUnitIndex = comboResizeUnits.currentIndex
                            if (pctMode) {
                                canvasPanelLayout.targetWidthPx = Math.max(1.0, (canvasItem.canvasWidth * val) / 100.0)
                                canvasPanelLayout.lastSyncedWidthText = text
                                if (cbLockRatio.checked) {
                                    canvasPanelLayout.targetHeightPx = Math.max(1.0, (canvasItem.canvasHeight * val) / 100.0)
                                    var hStr = canvasPanelLayout.formatPercent(val)
                                    canvasPanelLayout.lastSyncedHeightText = hStr
                                    inputCanvasHeight.text = hStr
                                }
                            } else {
                                var wPx = Math.max(1, Math.round(val))
                                canvasPanelLayout.targetWidthPx = wPx
                                canvasPanelLayout.lastSyncedWidthText = text
                                if (cbLockRatio.checked) {
                                    var ratio = canvasItem.canvasHeight / canvasItem.canvasWidth
                                    var hPx = Math.max(1, Math.round(wPx * ratio))
                                    canvasPanelLayout.targetHeightPx = hPx
                                    canvasPanelLayout.lastSyncedHeightText = hPx.toString()
                                    inputCanvasHeight.text = hPx.toString()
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
                        inputMethodHints: canvasPanelLayout.isPercent ? Qt.ImhFormattedNumbersOnly : Qt.ImhDigitsOnly
                        function updateCoupledWidth() {
                            var val = canvasPanelLayout.parseNumeric(text)
                            if (isNaN(val) || val <= 0 || canvasItem.canvasHeight <= 0) {
                                return
                            }
                            var pctMode = (comboResizeUnits.currentIndex === 1)
                            canvasPanelLayout.activeUnitIndex = comboResizeUnits.currentIndex
                            if (pctMode) {
                                canvasPanelLayout.targetHeightPx = Math.max(1.0, (canvasItem.canvasHeight * val) / 100.0)
                                canvasPanelLayout.lastSyncedHeightText = text
                                if (cbLockRatio.checked) {
                                    canvasPanelLayout.targetWidthPx = Math.max(1.0, (canvasItem.canvasWidth * val) / 100.0)
                                    var wStr = canvasPanelLayout.formatPercent(val)
                                    canvasPanelLayout.lastSyncedWidthText = wStr
                                    inputCanvasWidth.text = wStr
                                }
                            } else {
                                var hPx = Math.max(1, Math.round(val))
                                canvasPanelLayout.targetHeightPx = hPx
                                canvasPanelLayout.lastSyncedHeightText = text
                                if (cbLockRatio.checked) {
                                    var ratio = canvasItem.canvasWidth / canvasItem.canvasHeight
                                    var wPx = Math.max(1, Math.round(hPx * ratio))
                                    canvasPanelLayout.targetWidthPx = wPx
                                    canvasPanelLayout.lastSyncedWidthText = wPx.toString()
                                    inputCanvasWidth.text = wPx.toString()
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
                checked: window.canvasLockRatio
                onCheckedChanged: {
                    if (window.canvasLockRatio !== checked) {
                        window.canvasLockRatio = checked
                    }
                }
                onToggled: {
                    if (checked) {
                        inputCanvasWidth.updateCoupledHeight()
                    }
                }
            }

            FluentCheckBox {
                id: cbResampleImage
                objectName: "cbResampleImage"
                text: "Ajustar imagem à tela"
                checked: window.canvasResampleImage
                onCheckedChanged: {
                    if (window.canvasResampleImage !== checked) {
                        window.canvasResampleImage = checked
                    }
                }
            }

            FluentCheckBox {
                id: cbNearestNeighbor
                objectName: "cbNearestNeighbor"
                text: "Vizinho mais próximo (Pixel Art)"
                visible: cbResampleImage.checked
                checked: canvasItem.resampleNearestNeighbor
                onToggled: canvasItem.resampleNearestNeighbor = checked
            }

            ColumnLayout {
                id: anchorGridSection
                objectName: "anchorGridSection"
                Layout.fillWidth: true
                spacing: 6
                visible: !cbResampleImage.checked

                Text {
                    text: "Âncora"
                    font.pixelSize: 12
                    color: "#222222"
                }

                GridLayout {
                    id: canvasAnchorGrid
                    objectName: "canvasAnchorGrid"
                    columns: 3
                    columnSpacing: 4
                    rowSpacing: 4

                    Repeater {
                        model: [
                            { idx: 0, label: "↖", tip: "Superior esquerdo" },
                            { idx: 1, label: "↑", tip: "Superior centro" },
                            { idx: 2, label: "↗", tip: "Superior direito" },
                            { idx: 3, label: "←", tip: "Centro esquerdo" },
                            { idx: 4, label: "●", tip: "Centro" },
                            { idx: 5, label: "→", tip: "Centro direito" },
                            { idx: 6, label: "↙", tip: "Inferior esquerdo" },
                            { idx: 7, label: "↓", tip: "Inferior centro" },
                            { idx: 8, label: "↘", tip: "Inferior direito" }
                        ]

                        delegate: FluentButton {
                            objectName: "btnAnchor_" + modelData.idx
                            text: modelData.label
                            Layout.preferredWidth: 34
                            Layout.preferredHeight: 30
                            padding: 0
                            font.pixelSize: 13
                            highlighted: canvasItem.canvasResizeAnchor === modelData.idx
                            ToolTip.visible: hovered
                            ToolTip.text: modelData.tip
                            onClicked: canvasItem.canvasResizeAnchor = modelData.idx
                        }
                    }
                }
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
