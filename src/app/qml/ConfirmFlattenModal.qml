import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: dialogConfirmFlatten
    objectName: "dialogConfirmFlatten"
    anchors.fill: parent
    color: theme.modalScrim
    visible: false
    z: 210

    property string targetPath: ""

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
        id: flattenCard
        objectName: "flattenCard"
        anchors.centerIn: parent
        width: 440
        implicitHeight: Math.max(196, flattenContent.implicitHeight + 44)
        height: implicitHeight
        color: theme.cardBg
        radius: 6
        border.color: theme.border
        border.width: 1

        ColumnLayout {
            id: flattenContent
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 22
            spacing: 16

            Text {
                text: i18n.t("flatten.title")
                font.pixelSize: 16
                font.bold: true
                color: theme.textPrimary
            }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: i18n.t("flatten.body")
                font.pixelSize: 13
                color: theme.textSecondary
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 8
                spacing: 12

                FluentButton {
                    id: btnCancelFlatten
                    objectName: "btnCancelFlatten"
                    text: i18n.t("common.cancel")
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: {
                        dialogConfirmFlatten.close()
                        window.pendingAction = ""
                        window.pendingOpenPath = ""
                    }
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnConfirmFlatten
                    objectName: "btnConfirmFlatten"
                    text: i18n.t("flatten.confirm")
                    highlighted: true
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: {
                        dialogConfirmFlatten.close()
                        if (canvasItem.saveFile(dialogConfirmFlatten.targetPath)) {
                            window.menuOpen = false
                            if (window.pendingAction !== "") {
                                window.executePendingAction()
                            }
                        } else {
                            window.pendingAction = ""
                            window.pendingOpenPath = ""
                        }
                    }
                }
            }
        }
    }
}
