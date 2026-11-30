import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: recoveryDialog
    objectName: "recoveryDialog"
    anchors.fill: parent
    color: theme.modalScrim
    visible: canvasItem.hasRecoverySession
    z: 230

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        id: recoveryCard
        objectName: "recoveryCard"
        anchors.centerIn: parent
        width: 450
        implicitHeight: Math.max(196, recoveryCol.implicitHeight + 44)
        height: implicitHeight
        color: theme.cardBg
        radius: 6
        border.color: theme.border
        border.width: 1

        ColumnLayout {
            id: recoveryCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 22
            spacing: 16

            Text {
                text: i18n.t("recovery.title")
                font.pixelSize: 16
                font.bold: true
                color: theme.textPrimary
            }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: i18n.t("recovery.body")
                font.pixelSize: 13
                color: theme.textSecondary
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 8
                spacing: 12

                FluentButton {
                    id: btnDiscardRecovery
                    objectName: "btnDiscardRecovery"
                    text: i18n.t("recovery.discard")
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: canvasItem.discardRecoverySession()
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnRestoreRecovery
                    objectName: "btnRestoreRecovery"
                    text: i18n.t("recovery.restore")
                    highlighted: true
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: {
                        if (canvasItem.restoreRecoverySession()) {
                            canvasItem.fitToWindow(workspace.width, workspace.height)
                        }
                    }
                }
            }
        }
    }
}
