import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: fileOpenModal
    objectName: "fileOpenModal"
    anchors.fill: parent
    color: "#80000000"
    visible: false
    z: 200

    function open() {
        visible = true
    }

    function close() {
        visible = false
    }

    Rectangle {
        width: 450
        height: 180
        anchors.centerIn: parent
        color: "#F0F2F3"
        border.color: "#888888"
        border.width: 1
        radius: 6

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 12

            Text {
                text: "Abrir ficheiro (PNG / JPG)"
                font.bold: true
                font.pixelSize: 15
                color: "#222222"
            }

            TextField {
                id: inputOpenPath
                objectName: "inputOpenPath"
                Layout.fillWidth: true
                color: "#222222"
                background: Rectangle {
                    color: "#FFFFFF"
                    border.color: "#CCCCCC"
                    radius: 4
                }
                placeholderText: "Caminho do ficheiro"
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    id: btnOpenCancel
                    objectName: "btnOpenCancel"
                    text: "Cancelar"
                    onClicked: fileOpenModal.close()
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnOpenConfirm
                    objectName: "btnOpenConfirm"
                    text: "Abrir"
                    highlighted: true
                    onClicked: {
                        if (canvasItem.openFile(inputOpenPath.text)) {
                            fileOpenModal.close()
                            window.menuOpen = false
                        }
                    }
                }
            }
        }
    }
}
