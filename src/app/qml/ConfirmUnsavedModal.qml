import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: dialogConfirmUnsaved
    objectName: "dialogConfirmUnsaved"
    anchors.fill: parent
    color: theme.modalScrim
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
        color: theme.cardBg
        border.color: theme.border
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
                text: i18n.t("unsaved.title")
                font.bold: true
                font.pixelSize: 15
                color: theme.textPrimary
            }

            Text {
                text: i18n.t("unsaved.body")
                font.pixelSize: 13
                color: theme.textSecondary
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
                    text: i18n.t("common.save")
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
                    text: i18n.t("unsaved.dontSave")
                    onClicked: {
                        dialogConfirmUnsaved.close()
                        window.executePendingAction()
                    }
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnConfirmCancel
                    objectName: "btnConfirmCancel"
                    text: i18n.t("common.cancel")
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
