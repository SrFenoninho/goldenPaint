import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: menuOverlay
    objectName: "menuOverlay"
    anchors.fill: parent
    color: "#80000000"
    visible: window.menuOpen
    z: 10

    MouseArea {
        anchors.fill: parent
        onClicked: window.menuOpen = false
    }

    Rectangle {
        id: menuPanel
        objectName: "menuPanel"
        width: 400
        height: parent.height
        color: "#363941"
        anchors.left: parent.left

        MouseArea {
            anchors.fill: parent
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 16

            RowLayout {
                Button {
                    id: btnMenuBack
                    objectName: "btnMenuBack"
                    text: "← Regressar"
                    onClicked: window.menuOpen = false
                }
                Item { Layout.fillWidth: true }
            }

            Text {
                text: "Menu principal"
                color: "#ffffff"
                font.bold: true
                font.pixelSize: 18
            }

            Button {
                id: btnMenuNew
                objectName: "btnMenuNew"
                text: "Novo"
                Layout.fillWidth: true
                onClicked: window.triggerNew()
            }

            Button {
                id: btnMenuOpen
                objectName: "btnMenuOpen"
                text: "Abrir"
                Layout.fillWidth: true
                onClicked: window.triggerOpen()
            }

            Button {
                id: btnMenuInsert
                objectName: "btnMenuInsert"
                text: "Inserir"
                Layout.fillWidth: true
                onClicked: fileInsertModal.openFor("insert")
            }

            Button {
                id: btnMenuSave
                objectName: "btnMenuSave"
                text: "Guardar"
                Layout.fillWidth: true
                onClicked: window.triggerSave()
            }

            Button {
                id: btnMenuSaveAs
                objectName: "btnMenuSaveAs"
                text: "Guardar como"
                Layout.fillWidth: true
                onClicked: window.triggerSaveAs()
            }

            Item { Layout.fillHeight: true }
        }
    }
}

// Diálogo de confirmação de alterações pendentes
