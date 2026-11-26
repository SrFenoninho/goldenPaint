import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: dialogConfirmFlatten
    objectName: "dialogConfirmFlatten"
    anchors.fill: parent
    color: "#80000000"
    visible: false
    z: 210

    property string targetPath: ""

    function open() {
        visible = true
    }

    function close() {
        visible = false
    }

    Rectangle {
        anchors.centerIn: parent
        width: 440
        height: 180
        color: "#FFFFFF"
        radius: 6
        border.color: "#CCCCCC"
        border.width: 1

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 14

            Text {
                text: "Aviso de achatamento"
                font.pixelSize: 16
                font.bold: true
                color: "#222222"
            }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: "Guardar em formato PNG/JPG achata todas as camadas numa imagem simples. O ficheiro de trabalho não será alterado."
                font.pixelSize: 13
                color: "#555555"
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    id: btnCancelFlatten
                    objectName: "btnCancelFlatten"
                    text: "Cancelar"
                    onClicked: {
                        dialogConfirmFlatten.close()
                        window.pendingAction = ""
                    }
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnConfirmFlatten
                    objectName: "btnConfirmFlatten"
                    text: "Achatar e guardar"
                    highlighted: true
                    onClicked: {
                        dialogConfirmFlatten.close()
                        if (canvasItem.saveFile(dialogConfirmFlatten.targetPath)) {
                            fileSaveModal.close()
                            window.menuOpen = false
                            if (window.pendingAction !== "") {
                                window.executePendingAction()
                            }
                        }
                    }
                }
            }
        }
    }
}
