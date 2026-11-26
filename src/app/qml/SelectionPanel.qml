import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: selectionPanelLayout
    objectName: "selectionPanelLayout"
    anchors.fill: parent
    anchors.margins: 16
    spacing: 12
    visible: canvasItem.hasSelection && !canvasItem.cropActive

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
        Layout.preferredHeight: 38
        onClicked: canvasItem.cropToSelection()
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

    Item { Layout.fillHeight: true }
}
