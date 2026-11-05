import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: fileInsertModal
    objectName: "fileInsertModal"
    anchors.fill: parent
    color: "#80000000"
    visible: false
    z: 200

    property string insertMode: "insert"

    function openFor(mode) {
        insertMode = mode
        inputInsertPath.text = ""
        visible = true
    }

    function open() {
        openFor("insert")
    }

    function close() {
        visible = false
    }

    Rectangle {
        width: 460
        height: 185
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
                text: fileInsertModal.insertMode === "customSticker"
                      ? "Adicionar autocolante (PNG / JPG / SVG)"
                      : "Inserir imagem na tela (PNG / JPG / SVG)"
                font.bold: true
                font.pixelSize: 15
                color: "#222222"
            }

            TextField {
                id: inputInsertPath
                objectName: "inputInsertPath"
                Layout.fillWidth: true
                color: "#222222"
                background: Rectangle {
                    color: "#FFFFFF"
                    border.color: "#CCCCCC"
                    radius: 4
                }
                placeholderText: "Caminho do ficheiro PNG, JPG ou SVG"
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    id: btnInsertCancel
                    objectName: "btnInsertCancel"
                    text: "Cancelar"
                    onClicked: fileInsertModal.close()
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnInsertConfirm
                    objectName: "btnInsertConfirm"
                    text: "Inserir"
                    highlighted: true
                    onClicked: {
                        var ok = false
                        if (fileInsertModal.insertMode === "customSticker") {
                            ok = canvasItem.addCustomSticker(inputInsertPath.text)
                        } else {
                            ok = canvasItem.insertExternalImage(inputInsertPath.text)
                            if (ok) {
                                window.activeTab = 5
                            }
                        }
                        if (ok) {
                            fileInsertModal.close()
                            window.menuOpen = false
                        }
                    }
                }
            }
        }
    }
}
