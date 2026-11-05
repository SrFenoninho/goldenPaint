import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: fileSaveModal
    objectName: "fileSaveModal"
    anchors.fill: parent
    color: "#80000000"
    visible: false
    z: 200

    function openWithDefault(defName) {
        inputSavePath.text = (defName && defName !== "") ? defName : (canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath : "projeto.ora")
        visible = true
    }

    function open() {
        openWithDefault(canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath : "projeto.ora")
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
                text: "Guardar ficheiro (*.ora, *.png, *.jpg)"
                font.bold: true
                font.pixelSize: 15
                color: "#222222"
            }

            TextField {
                id: inputSavePath
                objectName: "inputSavePath"
                Layout.fillWidth: true
                color: "#222222"
                background: Rectangle {
                    color: "#FFFFFF"
                    border.color: "#CCCCCC"
                    radius: 4
                }
                placeholderText: "Caminho do ficheiro (*.ora)"
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    id: btnSaveCancel
                    objectName: "btnSaveCancel"
                    text: "Cancelar"
                    onClicked: fileSaveModal.close()
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnSaveConfirm
                    objectName: "btnSaveConfirm"
                    text: "Guardar"
                    highlighted: true
                    onClicked: {
                        var p = inputSavePath.text.trim()
                        if (p === "") return
                        if (p.indexOf(".") === -1) {
                            p += ".ora"
                        }
                        if (canvasItem.layerCount > 1 && !p.toLowerCase().endsWith(".ora")) {
                            dialogConfirmFlatten.targetPath = p
                            dialogConfirmFlatten.open()
                        } else {
                            if (canvasItem.saveFile(p)) {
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
}
