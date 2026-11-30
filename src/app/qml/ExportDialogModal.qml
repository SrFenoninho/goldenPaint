import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: exportDialog
    objectName: "exportDialog"
    anchors.fill: parent
    color: theme.modalScrim
    visible: false
    z: 220

    property int formatIndex: 0
    property int quality: 90
    property int exportWidth: 800
    property int exportHeight: 600
    property bool lockRatio: true
    property bool preserveTransparency: true
    property color bgColor: "#FFFFFF"
    property string previewUrl: ""
    property real estimatedBytes: 0
    property bool webpSupported: true
    property bool tiffSupported: true
    property bool syncingDims: false

    readonly property bool supportsQuality: formatIndex === 1 || formatIndex === 2
    readonly property bool supportsAlpha: formatIndex === 0 || formatIndex === 2 || formatIndex === 4
    readonly property bool effectiveAlpha: supportsAlpha && preserveTransparency
    readonly property bool formatSupported: formatIndex === 2 ? webpSupported : (formatIndex === 4 ? tiffSupported : true)

    function formatBytes(bytes) {
        if (!bytes || bytes <= 0) return "--"
        if (bytes < 1024) return Math.round(bytes) + " B"
        if (bytes < 1024 * 1024) return (bytes / 1024.0).toFixed(1) + " KB"
        return (bytes / (1024.0 * 1024.0)).toFixed(2) + " MB"
    }

    function refreshPreview() {
        if (!visible) return
        var info = canvasItem.prepareExportPreview(
            formatIndex, quality, exportWidth, exportHeight, effectiveAlpha, bgColor)
        previewUrl = info.previewUrl || ""
        estimatedBytes = info.estimatedBytes || 0
        webpSupported = info.webpSupported !== false
        tiffSupported = info.tiffSupported !== false
    }

    function open() {
        syncingDims = true
        formatIndex = 0
        quality = 90
        exportWidth = Math.max(1, canvasItem.canvasWidth)
        exportHeight = Math.max(1, canvasItem.canvasHeight)
        lockRatio = true
        preserveTransparency = canvasItem.canvasTransparent
        bgColor = "#FFFFFF"
        inputExportWidth.text = exportWidth.toString()
        inputExportHeight.text = exportHeight.toString()
        syncingDims = false
        visible = true
        refreshPreview()
    }

    function close() {
        visible = false
    }

    function performExport() {
        if (!formatSupported) return false
        var extList = [".png", ".jpg", ".webp", ".bmp", ".tiff"]
        var filters = [
            i18n.t("export.filterPng"),
            i18n.t("export.filterJpeg"),
            i18n.t("export.filterWebp"),
            i18n.t("export.filterBmp"),
            i18n.t("export.filterTiff")
        ]
        var base = i18n.t("export.defaultBase")
        if (canvasItem.currentFilePath !== "") {
            var leaf = canvasItem.currentFilePath.split(/[\\/]/).pop()
            var dotIdx = leaf.lastIndexOf(".")
            base = dotIdx > 0 ? leaf.substring(0, dotIdx) : leaf
        }
        var defName = base + extList[formatIndex]
        var target = canvasItem.getSaveFileNameNative(i18n.t("export.dialogTitle"), defName, filters[formatIndex])
        if (target && target !== "") {
            if (canvasItem.exportImage(target, formatIndex, quality, exportWidth, exportHeight, effectiveAlpha, bgColor)) {
                close()
                window.menuOpen = false
                return true
            }
        }
        return false
    }

    Timer {
        id: previewDebounce
        interval: 80
        repeat: false
        onTriggered: exportDialog.refreshPreview()
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        id: exportCard
        objectName: "exportCard"
        anchors.centerIn: parent
        width: 600
        implicitHeight: Math.max(380, exportMainCol.implicitHeight + 40)
        height: Math.min(parent.height - 40, implicitHeight)
        color: theme.cardBg
        radius: 6
        border.color: theme.border
        border.width: 1

        ColumnLayout {
            id: exportMainCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 20
            spacing: 14

            RowLayout {
                Layout.fillWidth: true
                Text {
                    text: i18n.t("export.title")
                    font.pixelSize: 16
                    font.bold: true
                    color: theme.textPrimary
                }
                Item { Layout.fillWidth: true }
                FluentButton {
                    id: btnCloseExportHeader
                    objectName: "btnCloseExportHeader"
                    text: "\ue4f6"
                    font.family: phosphorFont.name
                    font.pixelSize: 14
                    width: 28
                    height: 28
                    padding: 0
                    onClicked: exportDialog.close()
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 18

                ColumnLayout {
                    Layout.preferredWidth: 250
                    Layout.alignment: Qt.AlignTop
                    spacing: 8

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 190
                        color: theme.previewWellBg
                        border.color: theme.border
                        border.width: 1
                        radius: 4
                        clip: true

                        Image {
                            id: imgExportPreview
                            objectName: "imgExportPreview"
                            anchors.fill: parent
                            anchors.margins: 8
                            source: exportDialog.previewUrl
                            fillMode: Image.PreserveAspectFit
                            cache: false
                        }
                    }

                    Text {
                        id: lblExportEstimate
                        objectName: "lblExportEstimate"
                        text: exportDialog.exportWidth + " × " + exportDialog.exportHeight + " px  (" + exportDialog.formatBytes(exportDialog.estimatedBytes) + ")"
                        font.pixelSize: 12
                        color: theme.textSecondary
                        Layout.alignment: Qt.AlignHCenter
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4
                        Text { text: i18n.t("export.format"); font.pixelSize: 12; color: theme.textPrimary }
                        ComboBox {
                            id: comboExportFormat
                            objectName: "comboExportFormat"
                            Layout.fillWidth: true
                            Layout.preferredHeight: 34
                            model: ["PNG", "JPEG", "WebP", "BMP", "TIFF"]
                            currentIndex: exportDialog.formatIndex
                            onActivated: function(idx) {
                                exportDialog.formatIndex = idx
                                previewDebounce.restart()
                            }
                            contentItem: Text {
                                leftPadding: 8
                                rightPadding: 24
                                text: comboExportFormat.displayText
                                font: comboExportFormat.font
                                color: theme.textPrimary
                                verticalAlignment: Text.AlignVCenter
                            }
                            indicator: Text {
                                x: comboExportFormat.width - width - 10
                                y: (comboExportFormat.height - height) / 2
                                text: "\ue136"
                                font.family: phosphorFont.name
                                font.pixelSize: 13
                                color: theme.textSecondary
                            }
                            background: Rectangle {
                                color: theme.inputBg
                                border.color: theme.border
                                border.width: 1
                                radius: 4
                            }
                            popup: Popup {
                                y: comboExportFormat.height
                                width: comboExportFormat.width
                                implicitHeight: contentItem.implicitHeight + 2
                                padding: 1
                                contentItem: ListView {
                                    clip: true
                                    implicitHeight: contentHeight
                                    model: comboExportFormat.popup.visible ? comboExportFormat.delegateModel : null
                                    currentIndex: comboExportFormat.highlightedIndex
                                }
                                background: Rectangle { color: theme.cardBg; border.color: theme.border }
                            }
                            delegate: ItemDelegate {
                                width: comboExportFormat.width
                                contentItem: Text {
                                    text: modelData
                                    color: highlighted ? theme.accentText : theme.textPrimary
                                    font: comboExportFormat.font
                                    verticalAlignment: Text.AlignVCenter
                                }
                                background: Rectangle { color: highlighted ? theme.accent : "transparent" }
                                highlighted: comboExportFormat.highlightedIndex === index
                            }
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4
                        visible: exportDialog.supportsQuality

                        RowLayout {
                            Layout.fillWidth: true
                            Text { text: i18n.t("export.quality"); font.pixelSize: 12; color: theme.textPrimary }
                            Item { Layout.fillWidth: true }
                            Text { text: exportDialog.quality + " %"; font.pixelSize: 12; color: theme.textPrimary }
                        }

                        FluentSlider {
                            id: sliderExportQuality
                            objectName: "sliderExportQuality"
                            Layout.fillWidth: true
                            from: 1
                            to: 100
                            stepSize: 1
                            live: true
                            value: exportDialog.quality
                            onMoved: {
                                exportDialog.quality = Math.round(value)
                                previewDebounce.restart()
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 10

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 4
                            Text { text: i18n.t("common.widthPx"); font.pixelSize: 12; color: theme.textPrimary }
                            TextField {
                                id: inputExportWidth
                                objectName: "inputExportWidth"
                                Layout.fillWidth: true
                                color: theme.textPrimary
                                selectionColor: theme.accent
                                selectedTextColor: theme.accentText
                                background: Rectangle { color: theme.inputBg; border.color: inputExportWidth.activeFocus ? theme.accentBright : theme.border; border.width: 1; radius: 4 }
                                inputMethodHints: Qt.ImhDigitsOnly
                                onTextEdited: {
                                    if (exportDialog.syncingDims) return
                                    var w = parseInt(text)
                                    if (!isNaN(w) && w > 0) {
                                        var nw = Math.min(8192, w)
                                        exportDialog.exportWidth = nw
                                        if (exportDialog.lockRatio && canvasItem.canvasWidth > 0 && canvasItem.canvasHeight > 0) {
                                            exportDialog.syncingDims = true
                                            var nh = Math.max(1, Math.round(nw * canvasItem.canvasHeight / canvasItem.canvasWidth))
                                            if (nh > 8192) {
                                                nh = 8192
                                                nw = Math.max(1, Math.min(8192, Math.round(nh * canvasItem.canvasWidth / canvasItem.canvasHeight)))
                                                exportDialog.exportWidth = nw
                                                inputExportWidth.text = nw.toString()
                                            }
                                            exportDialog.exportHeight = nh
                                            inputExportHeight.text = nh.toString()
                                            exportDialog.syncingDims = false
                                        }
                                        previewDebounce.restart()
                                    }
                                }
                                onEditingFinished: {
                                    exportDialog.syncingDims = true
                                    text = exportDialog.exportWidth.toString()
                                    inputExportHeight.text = exportDialog.exportHeight.toString()
                                    exportDialog.syncingDims = false
                                }
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 4
                            Text { text: i18n.t("common.heightPx"); font.pixelSize: 12; color: theme.textPrimary }
                            TextField {
                                id: inputExportHeight
                                objectName: "inputExportHeight"
                                Layout.fillWidth: true
                                color: theme.textPrimary
                                selectionColor: theme.accent
                                selectedTextColor: theme.accentText
                                background: Rectangle { color: theme.inputBg; border.color: inputExportHeight.activeFocus ? theme.accentBright : theme.border; border.width: 1; radius: 4 }
                                inputMethodHints: Qt.ImhDigitsOnly
                                onTextEdited: {
                                    if (exportDialog.syncingDims) return
                                    var h = parseInt(text)
                                    if (!isNaN(h) && h > 0) {
                                        var nh = Math.min(8192, h)
                                        exportDialog.exportHeight = nh
                                        if (exportDialog.lockRatio && canvasItem.canvasHeight > 0 && canvasItem.canvasWidth > 0) {
                                            exportDialog.syncingDims = true
                                            var nw = Math.max(1, Math.round(nh * canvasItem.canvasWidth / canvasItem.canvasHeight))
                                            if (nw > 8192) {
                                                nw = 8192
                                                nh = Math.max(1, Math.min(8192, Math.round(nw * canvasItem.canvasHeight / canvasItem.canvasWidth)))
                                                exportDialog.exportHeight = nh
                                                inputExportHeight.text = nh.toString()
                                            }
                                            exportDialog.exportWidth = nw
                                            inputExportWidth.text = nw.toString()
                                            exportDialog.syncingDims = false
                                        }
                                        previewDebounce.restart()
                                    }
                                }
                                onEditingFinished: {
                                    exportDialog.syncingDims = true
                                    inputExportWidth.text = exportDialog.exportWidth.toString()
                                    text = exportDialog.exportHeight.toString()
                                    exportDialog.syncingDims = false
                                }
                            }
                        }
                    }

                    FluentCheckBox {
                        id: cbExportLockRatio
                        objectName: "cbExportLockRatio"
                        text: i18n.t("common.lockAspect")
                        checked: exportDialog.lockRatio
                        onToggled: {
                            exportDialog.lockRatio = checked
                            if (checked && canvasItem.canvasWidth > 0 && canvasItem.canvasHeight > 0) {
                                exportDialog.syncingDims = true
                                var nw = Math.max(1, Math.min(8192, exportDialog.exportWidth))
                                var nh = Math.max(1, Math.round(nw * canvasItem.canvasHeight / canvasItem.canvasWidth))
                                if (nh > 8192) {
                                    nh = 8192
                                    nw = Math.max(1, Math.min(8192, Math.round(nh * canvasItem.canvasWidth / canvasItem.canvasHeight)))
                                }
                                exportDialog.exportWidth = nw
                                exportDialog.exportHeight = nh
                                inputExportWidth.text = nw.toString()
                                inputExportHeight.text = nh.toString()
                                exportDialog.syncingDims = false
                                previewDebounce.restart()
                            }
                        }
                    }

                    FluentSwitch {
                        id: switchExportTransparency
                        objectName: "switchExportTransparency"
                        text: i18n.t("export.keepTransparency")
                        enabled: exportDialog.supportsAlpha
                        checked: exportDialog.effectiveAlpha
                        onToggled: {
                            exportDialog.preserveTransparency = checked
                            previewDebounce.restart()
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        visible: !exportDialog.effectiveAlpha

                        Text { text: i18n.t("export.bgColor"); font.pixelSize: 12; color: theme.textPrimary }
                        Rectangle {
                            id: exportBgSwatch
                            objectName: "exportBgSwatch"
                            width: 26
                            height: 26
                            radius: 3
                            color: exportDialog.bgColor
                            border.color: theme.borderStrong
                            border.width: 1

                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: window.openColorDialogFor("exportBg", exportDialog.bgColor, false)
                            }
                        }
                        FluentButton {
                            id: btnExportBgColor
                            objectName: "btnExportBgColor"
                            text: i18n.t("common.chooseColor")
                            Layout.fillWidth: true
                            Layout.preferredHeight: 30
                            font.pixelSize: 12
                            onClicked: window.openColorDialogFor("exportBg", exportDialog.bgColor, false)
                        }
                    }
                }
            }

            Text {
                id: lblExportUnsupportedFormat
                objectName: "lblExportUnsupportedFormat"
                Layout.fillWidth: true
                visible: !exportDialog.formatSupported
                text: i18n.t("export.unsupportedPrefix") + comboExportFormat.displayText + i18n.t("export.unsupportedSuffix")
                font.pixelSize: 12
                color: theme.dangerText
                wrapMode: Text.WordWrap
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 6
                spacing: 10

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnCancelExport
                    objectName: "btnCancelExport"
                    text: i18n.t("common.cancel")
                    leftPadding: 16
                    rightPadding: 16
                    onClicked: exportDialog.close()
                }

                FluentButton {
                    id: btnConfirmExport
                    objectName: "btnConfirmExport"
                    text: i18n.t("export.exportBtn")
                    highlighted: true
                    enabled: exportDialog.formatSupported
                    leftPadding: 16
                    rightPadding: 16
                    onClicked: exportDialog.performExport()
                }
            }
        }
    }
}
