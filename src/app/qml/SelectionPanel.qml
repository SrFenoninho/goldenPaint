import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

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

    Button {
        id: btnCropSelection
        objectName: "btnCropSelection"
        text: "Recortar"
        Layout.fillWidth: true
        Layout.preferredHeight: 40
        onClicked: canvasItem.cropToSelection()
    }

    GridLayout {
        columns: 2
        columnSpacing: 8
        rowSpacing: 8
        Layout.fillWidth: true

        Button {
            id: btnCut
            objectName: "btnCut"
            text: "Cortar"
            Layout.fillWidth: true
            onClicked: canvasItem.cutSelection()
        }

        Button {
            id: btnCopy
            objectName: "btnCopy"
            text: "Copiar"
            Layout.fillWidth: true
            onClicked: canvasItem.copySelection()
        }

        Button {
            id: btnPaste
            objectName: "btnPaste"
            text: "Colar"
            Layout.fillWidth: true
            onClicked: canvasItem.pasteSelection(workspace.width, workspace.height)
        }

        Button {
            id: btnDelete
            objectName: "btnDelete"
            text: "Eliminar"
            Layout.fillWidth: true
            onClicked: canvasItem.deleteSelection()
        }
    }

    Item { Layout.fillHeight: true }
}
