import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: dialogConfirmUnsaved
    objectName: "dialogConfirmUnsaved"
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
        width: 420
        height: 180
        anchors.centerIn: parent
        color: "#F0F2F3"
        border.color: "#888888"
        border.width: 1
        radius: 6

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 16

            Text {
                text: "Pretende guardar as alterações?"
                font.bold: true
                font.pixelSize: 15
                color: "#222222"
            }

            Text {
                text: "Existem alterações por guardar no documento atual."
                font.pixelSize: 13
                color: "#222222"
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    id: btnConfirmSave
                    objectName: "btnConfirmSave"
                    text: "Guardar"
                    highlighted: true
                    onClicked: {
                        dialogConfirmUnsaved.close()
                        var saved = (canvasItem.currentFilePath !== "")
                            ? canvasItem.saveFile(canvasItem.currentFilePath)
                            : window.triggerSaveAs()
                        if (saved) {
                            window.executePendingAction()
                        } else if (!dialogConfirmFlatten.visible) {
                            window.pendingAction = ""
                        }
                    }
                }

                Button {
                    id: btnConfirmDiscard
                    objectName: "btnConfirmDiscard"
                    text: "Não guardar"
                    onClicked: {
                        dialogConfirmUnsaved.close()
                        window.executePendingAction()
                    }
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnConfirmCancel
                    objectName: "btnConfirmCancel"
                    text: "Cancelar"
                    onClicked: {
                        window.pendingAction = ""
                        dialogConfirmUnsaved.close()
                    }
                }
            }
        }
    }
}
