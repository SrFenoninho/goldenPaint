import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ColumnLayout {
    id: canvasPanelLayout
    objectName: "canvasPanelLayout"
    anchors.fill: parent
    anchors.margins: 16
    spacing: 16
    visible: window.activeTab === 1 && !canvasItem.hasSelection

    Text {
        text: "Propriedades da tela"
        font.bold: true
        font.pixelSize: 15
        color: "#333333"
    }


    Text {
        text: "Redimensionar tela"
        font.bold: true
        font.pixelSize: 14
        color: "#333333"
    }

    RowLayout {
        spacing: 12

        ColumnLayout {
            spacing: 4
            Text { text: "Largura (px)"; font.pixelSize: 12 }
            TextField {
                id: inputCanvasWidth
                objectName: "inputCanvasWidth"
                Layout.preferredWidth: 100
                text: canvasItem.canvasWidth.toString()
                inputMethodHints: Qt.ImhDigitsOnly
                onEditingFinished: {
                    var val = parseInt(text)
                    if (cbLockRatio.checked && val > 0 && canvasItem.canvasWidth > 0) {
                        var ratio = canvasItem.canvasHeight / canvasItem.canvasWidth
                        inputCanvasHeight.text = Math.round(val * ratio).toString()
                    }
                }
            }
        }

        ColumnLayout {
            spacing: 4
            Text { text: "Altura (px)"; font.pixelSize: 12 }
            TextField {
                id: inputCanvasHeight
                objectName: "inputCanvasHeight"
                Layout.preferredWidth: 100
                text: canvasItem.canvasHeight.toString()
                inputMethodHints: Qt.ImhDigitsOnly
                onEditingFinished: {
                    var val = parseInt(text)
                    if (cbLockRatio.checked && val > 0 && canvasItem.canvasHeight > 0) {
                        var ratio = canvasItem.canvasWidth / canvasItem.canvasHeight
                        inputCanvasWidth.text = Math.round(val * ratio).toString()
                    }
                }
            }
        }
    }

    CheckBox {
        id: cbLockRatio
        objectName: "cbLockRatio"
        text: "Bloquear proporções"
    }

    Button {
        id: btnApplyCanvasResize
        objectName: "btnApplyCanvasResize"
        text: "Redimensionar"
        Layout.fillWidth: true
        onClicked: {
            var w = parseInt(inputCanvasWidth.text)
            var h = parseInt(inputCanvasHeight.text)
            if (!isNaN(w) && !isNaN(h)) {
                canvasItem.resizeCanvas(w, h)
            }
        }
    }


    Text {
        text: "Rodar e inverter"
        font.bold: true
        font.pixelSize: 14
        color: "#333333"
    }

    RowLayout {
        id: groupRotateFlip
        objectName: "groupRotateFlip"
        spacing: 8

        Button {
            id: btnRotateLeft
            objectName: "btnRotateLeft"
            Layout.preferredWidth: 40
            Layout.preferredHeight: 40
            text: "\ue038"
            font.family: phosphorFont.name
            font.pixelSize: 18
            ToolTip.visible: hovered
            ToolTip.text: "Rodar para a esquerda"
            onClicked: canvasItem.rotateCanvas90(false)
        }

        Button {
            id: btnRotateRight
            objectName: "btnRotateRight"
            Layout.preferredWidth: 40
            Layout.preferredHeight: 40
            text: "\ue036"
            font.family: phosphorFont.name
            font.pixelSize: 18
            ToolTip.visible: hovered
            ToolTip.text: "Rodar para a direita"
            onClicked: canvasItem.rotateCanvas90(true)
        }

        Button {
            id: btnFlipHorizontal
            objectName: "btnFlipHorizontal"
            Layout.preferredWidth: 40
            Layout.preferredHeight: 40
            text: "\ueb06"
            font.family: phosphorFont.name
            font.pixelSize: 18
            ToolTip.visible: hovered
            ToolTip.text: "Inverter horizontalmente"
            onClicked: canvasItem.flipCanvas(true)
        }

        Button {
            id: btnFlipVertical
            objectName: "btnFlipVertical"
            Layout.preferredWidth: 40
            Layout.preferredHeight: 40
            text: "\ueb04"
            font.family: phosphorFont.name
            font.pixelSize: 18
            ToolTip.visible: hovered
            ToolTip.text: "Inverter verticalmente"
            onClicked: canvasItem.flipCanvas(false)
        }
    }

    Item { Layout.fillHeight: true }
}

// Painel de camadas (Tab 2)
