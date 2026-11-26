import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: recoveryDialog
    objectName: "recoveryDialog"
    anchors.fill: parent
    color: "#80000000"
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
        color: "#FFFFFF"
        radius: 6
        border.color: "#CCCCCC"
        border.width: 1

        ColumnLayout {
            id: recoveryCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 22
            spacing: 16

            Text {
                text: "Recuperar sessão anterior"
                font.pixelSize: 16
                font.bold: true
                color: "#222222"
            }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: "Foi encontrada uma gravação automática de uma sessão anterior. Pretende restaurar o projeto ou descartá-lo?"
                font.pixelSize: 13
                color: "#333333"
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 8
                spacing: 12

                FluentButton {
                    id: btnDiscardRecovery
                    objectName: "btnDiscardRecovery"
                    text: "Descartar"
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: canvasItem.discardRecoverySession()
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnRestoreRecovery
                    objectName: "btnRestoreRecovery"
                    text: "Restaurar sessão"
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
