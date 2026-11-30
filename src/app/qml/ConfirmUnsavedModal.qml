import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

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

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        width: 420
        height: Math.max(180, unsavedContent.implicitHeight + 40)
        anchors.centerIn: parent
        color: "#F0F2F3"
        border.color: "#888888"
        border.width: 1
        radius: 6

        ColumnLayout {
            id: unsavedContent
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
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

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 8
                spacing: 12

                FluentButton {
                    id: btnConfirmSave
                    objectName: "btnConfirmSave"
                    text: "Guardar"
                    highlighted: true
                    onClicked: {
                        dialogConfirmUnsaved.close()
                        var saved = (canvasItem.currentFilePath !== "")
                            ? window.triggerSave()
                            : window.triggerSaveAs()
                        if (saved) {
                            window.executePendingAction()
                        } else if (!dialogConfirmFlatten.visible) {
                            window.pendingAction = ""
                            window.pendingOpenPath = ""
                        }
                    }
                }

                FluentButton {
                    id: btnConfirmDiscard
                    objectName: "btnConfirmDiscard"
                    text: "Não guardar"
                    onClicked: {
                        dialogConfirmUnsaved.close()
                        window.executePendingAction()
                    }
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnConfirmCancel
                    objectName: "btnConfirmCancel"
                    text: "Cancelar"
                    onClicked: {
                        window.pendingAction = ""
                        window.pendingOpenPath = ""
                        dialogConfirmUnsaved.close()
                    }
                }
            }
        }
    }
}
