import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: settingsDialog
    objectName: "settingsDialog"
    anchors.fill: parent
    color: "#80000000"
    visible: false
    z: 225

    readonly property var autoSaveIntervals: [0, 30, 60, 120, 300]
    readonly property var autoSaveLabels: ["Desativado", "30 segundos", "1 minuto", "2 minutos", "5 minutos"]

    function intervalIndexForSec(sec) {
        for (var i = 0; i < autoSaveIntervals.length; ++i) {
            if (autoSaveIntervals[i] === sec) return i
        }
        return sec <= 0 ? 0 : 2
    }

    function open() {
        inputDefaultWidth.text = canvasItem.defaultCanvasWidth.toString()
        inputDefaultHeight.text = canvasItem.defaultCanvasHeight.toString()
        switchDefaultTransparent.checked = canvasItem.defaultCanvasTransparent
        switchShowPixelGrid.checked = canvasItem.showPixelGridSetting
        comboAutoSaveInterval.currentIndex = intervalIndexForSec(canvasItem.autoSaveIntervalSec)
        visible = true
    }

    function close() {
        visible = false
    }

    function saveAndClose() {
        var w = parseInt(inputDefaultWidth.text)
        var h = parseInt(inputDefaultHeight.text)
        if (!isNaN(w)) canvasItem.defaultCanvasWidth = Math.max(16, Math.min(8192, w))
        if (!isNaN(h)) canvasItem.defaultCanvasHeight = Math.max(16, Math.min(8192, h))
        canvasItem.defaultCanvasTransparent = switchDefaultTransparent.checked
        canvasItem.showPixelGridSetting = switchShowPixelGrid.checked
        var idx = Math.max(0, Math.min(autoSaveIntervals.length - 1, comboAutoSaveInterval.currentIndex))
        canvasItem.autoSaveIntervalSec = autoSaveIntervals[idx]
        close()
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        id: settingsCard
        objectName: "settingsCard"
        anchors.centerIn: parent
        width: 460
        implicitHeight: Math.max(320, settingsCol.implicitHeight + 40)
        height: implicitHeight
        color: "#FFFFFF"
        radius: 6
        border.color: "#CCCCCC"
        border.width: 1

        ColumnLayout {
            id: settingsCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 20
            spacing: 14

            Text {
                text: "Definições"
                font.pixelSize: 16
                font.bold: true
                color: "#222222"
            }

            Text {
                text: "Dimensões padrão da nova tela"
                font.pixelSize: 13
                font.bold: true
                color: "#222222"
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: "Largura (px)"; font.pixelSize: 12; color: "#222222" }
                    TextField {
                        id: inputDefaultWidth
                        objectName: "inputDefaultWidth"
                        Layout.fillWidth: true
                        color: "#222222"
                        background: Rectangle { color: "#FFFFFF"; border.color: "#CCCCCC"; radius: 4 }
                        inputMethodHints: Qt.ImhDigitsOnly
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: "Altura (px)"; font.pixelSize: 12; color: "#222222" }
                    TextField {
                        id: inputDefaultHeight
                        objectName: "inputDefaultHeight"
                        Layout.fillWidth: true
                        color: "#222222"
                        background: Rectangle { color: "#FFFFFF"; border.color: "#CCCCCC"; radius: 4 }
                        inputMethodHints: Qt.ImhDigitsOnly
                    }
                }
            }

            FluentSwitch {
                id: switchDefaultTransparent
                objectName: "switchDefaultTransparent"
                text: "Nova tela transparente por defeito"
            }

            FluentSwitch {
                id: switchShowPixelGrid
                objectName: "switchShowPixelGrid"
                text: "Mostrar grelha de píxeis (zoom elevado)"
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 4
                Text { text: "Intervalo de gravação automática (auto-save)"; font.pixelSize: 12; color: "#222222" }
                ComboBox {
                    id: comboAutoSaveInterval
                    objectName: "comboAutoSaveInterval"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 34
                    model: settingsDialog.autoSaveLabels
                    contentItem: Text {
                        leftPadding: 8
                        text: comboAutoSaveInterval.displayText
                        font: comboAutoSaveInterval.font
                        color: "#222222"
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle { color: "#FFFFFF"; border.color: "#CCCCCC"; border.width: 1; radius: 4 }
                    popup: Popup {
                        y: comboAutoSaveInterval.height
                        width: comboAutoSaveInterval.width
                        implicitHeight: contentItem.implicitHeight + 2
                        padding: 1
                        contentItem: ListView {
                            clip: true
                            implicitHeight: contentHeight
                            model: comboAutoSaveInterval.popup.visible ? comboAutoSaveInterval.delegateModel : null
                            currentIndex: comboAutoSaveInterval.highlightedIndex
                        }
                        background: Rectangle { color: "#FFFFFF"; border.color: "#CCCCCC" }
                    }
                    delegate: ItemDelegate {
                        width: comboAutoSaveInterval.width
                        contentItem: Text {
                            text: modelData
                            color: highlighted ? "#FFFFFF" : "#222222"
                            font: comboAutoSaveInterval.font
                            verticalAlignment: Text.AlignVCenter
                        }
                        background: Rectangle { color: highlighted ? "#0067B8" : "transparent" }
                        highlighted: comboAutoSaveInterval.highlightedIndex === index
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 6
                spacing: 10

                FluentButton {
                    id: btnResetSettings
                    objectName: "btnResetSettings"
                    text: "Repor padrão"
                    leftPadding: 12
                    rightPadding: 12
                    onClicked: {
                        inputDefaultWidth.text = "800"
                        inputDefaultHeight.text = "600"
                        switchDefaultTransparent.checked = false
                        switchShowPixelGrid.checked = true
                        comboAutoSaveInterval.currentIndex = settingsDialog.intervalIndexForSec(60)
                    }
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnCancelSettings
                    objectName: "btnCancelSettings"
                    text: "Cancelar"
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: settingsDialog.close()
                }

                FluentButton {
                    id: btnSaveSettings
                    objectName: "btnSaveSettings"
                    text: "Guardar"
                    highlighted: true
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: settingsDialog.saveAndClose()
                }
            }
        }
    }
}
