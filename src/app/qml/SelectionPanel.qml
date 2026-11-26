import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Flickable {
    id: selectionPanelLayout
    objectName: "selectionPanelLayout"
    anchors.fill: parent
    visible: window.showSelectionPanel
    contentWidth: width
    contentHeight: selectionContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    ColumnLayout {
        id: selectionContent
        x: 16
        y: 16
        width: Math.max(0, selectionPanelLayout.width - 32)
        spacing: 12

        Text {
            text: "Seleção"
            font.bold: true
            font.pixelSize: 15
            color: "#222222"
        }

        FluentButton {
            id: btnCropSelection
            objectName: "btnCropSelection"
            text: "Recortar"
            highlighted: true
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            onClicked: canvasItem.cropToSelection()
        }

        FluentButton {
            id: btnMakeSticker
            objectName: "btnMakeSticker"
            text: "Criar autocolante"
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            onClicked: {
                if (canvasItem.createStickerFromSelection()) {
                    window.activeTab = 5
                }
            }
        }

        FluentButton {
            id: btnConfirmSelection
            objectName: "btnConfirmSelection"
            text: "Confirmar seleção"
            visible: canvasItem.hasFloatingSelection
            Layout.fillWidth: true
            Layout.preferredHeight: 34
            onClicked: canvasItem.commitFloatingSelection()
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: "#D8DCE0"
        }

        Text {
            text: "Rodar e inverter"
            font.bold: true
            font.pixelSize: 13
            color: "#222222"
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6

            FluentButton {
                id: btnSelRotLeft
                objectName: "btnSelRotLeft"
                text: "\ue038"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                ToolTip.visible: hovered
                ToolTip.text: "Rodar seleção 90° para a esquerda"
                onClicked: canvasItem.rotateSelection90(false)
            }

            FluentButton {
                id: btnSelRotRight
                objectName: "btnSelRotRight"
                text: "\ue036"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                ToolTip.visible: hovered
                ToolTip.text: "Rodar seleção 90° para a direita"
                onClicked: canvasItem.rotateSelection90(true)
            }

            FluentButton {
                id: btnSelFlipH
                objectName: "btnSelFlipH"
                text: "\ued6a"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                highlighted: canvasItem.selectionFlipH
                ToolTip.visible: hovered
                ToolTip.text: "Inverter seleção horizontalmente"
                onClicked: canvasItem.flipSelection(true)
            }

            FluentButton {
                id: btnSelFlipV
                objectName: "btnSelFlipV"
                text: "\ued6c"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                highlighted: canvasItem.selectionFlipV
                ToolTip.visible: hovered
                ToolTip.text: "Inverter seleção verticalmente"
                onClicked: canvasItem.flipSelection(false)
            }
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: "#D8DCE0"
        }

        GridLayout {
            columns: 2
            columnSpacing: 8
            rowSpacing: 8
            Layout.fillWidth: true

            FluentButton {
                id: btnCut
                objectName: "btnCut"
                text: "Cortar"
                Layout.fillWidth: true
                onClicked: canvasItem.cutSelection()
            }

            FluentButton {
                id: btnCopy
                objectName: "btnCopy"
                text: "Copiar"
                Layout.fillWidth: true
                onClicked: canvasItem.copySelection()
            }

            FluentButton {
                id: btnPaste
                objectName: "btnPaste"
                text: "Colar"
                Layout.fillWidth: true
                onClicked: canvasItem.pasteSelection(workspace.width, workspace.height)
            }

            FluentButton {
                id: btnDelete
                objectName: "btnDelete"
                text: "Eliminar"
                Layout.fillWidth: true
                onClicked: canvasItem.deleteSelection()
            }
        }
    }
}
