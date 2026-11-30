import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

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
        color: "#FFFFFF"
        radius: 6
        border.color: "#CCCCCC"
        border.width: 1

        ColumnLayout {
            id: flattenContent
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 22
            spacing: 16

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
                color: "#444444"
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 8
                spacing: 12

                FluentButton {
                    id: btnCancelFlatten
                    objectName: "btnCancelFlatten"
                    text: "Cancelar"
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
                    text: "Achatar e guardar"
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
