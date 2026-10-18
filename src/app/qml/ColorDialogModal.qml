import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    anchors.fill: parent
    color: "#80000000"
    visible: false

    signal colorAccepted(color selectedColor)
    signal canceled()

    property color initialColor: "#000000"
    property int rVal: 0
    property int gVal: 0
    property int bVal: 0
    property bool updatingFields: false

    function open(col) {
        initialColor = col
        updatingFields = true
        rVal = Math.round(col.r * 255)
        gVal = Math.round(col.g * 255)
        bVal = Math.round(col.b * 255)
        hexInput.text = col.name
        updatingFields = false
        visible = true
    }

    function close() {
        visible = false
        canceled()
    }

    function accept() {
        visible = false
        colorAccepted(Qt.rgba(rVal / 255.0, gVal / 255.0, bVal / 255.0, 1.0))
    }

    function updateFromRgb() {
        if (updatingFields) return
        updatingFields = true
        var col = Qt.rgba(rVal / 255.0, gVal / 255.0, bVal / 255.0, 1.0)
        hexInput.text = col.name
        updatingFields = false
    }

    function updateFromHex(hexStr) {
        if (updatingFields) return
        if (/^#[0-9A-Fa-f]{6}$/.test(hexStr)) {
            updatingFields = true
            var col = Qt.color(hexStr)
            rVal = Math.round(col.r * 255)
            gVal = Math.round(col.g * 255)
            bVal = Math.round(col.b * 255)
            updatingFields = false
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {}
    }

    Rectangle {
        id: dialogBox
        width: 480
        height: 380
        anchors.centerIn: parent
        color: "#ffffff"
        radius: 4
        border.color: "#cccccc"
        border.width: 1

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 16

            Text {
                text: "Editar cor"
                font.bold: true
                font.pixelSize: 18
                color: "#333333"
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 20

                Rectangle {
                    width: 100
                    height: 100
                    color: Qt.rgba(root.rVal / 255.0, root.gVal / 255.0, root.bVal / 255.0, 1.0)
                    border.color: "#888888"
                    border.width: 1
                }

                GridLayout {
                    columns: 2
                    rowSpacing: 8
                    columnSpacing: 12

                    Text { text: "Vermelho:" }
                    SpinBox {
                        id: spinR
                        from: 0
                        to: 255
                        value: root.rVal
                        onValueChanged: {
                            root.rVal = value
                            root.updateFromRgb()
                        }
                    }

                    Text { text: "Verde:" }
                    SpinBox {
                        id: spinG
                        from: 0
                        to: 255
                        value: root.gVal
                        onValueChanged: {
                            root.gVal = value
                            root.updateFromRgb()
                        }
                    }

                    Text { text: "Azul:" }
                    SpinBox {
                        id: spinB
                        from: 0
                        to: 255
                        value: root.bVal
                        onValueChanged: {
                            root.bVal = value
                            root.updateFromRgb()
                        }
                    }

                    Text { text: "Hexadecimal:" }
                    TextField {
                        id: hexInput
                        text: "#000000"
                        maximumLength: 7
                        onTextEdited: root.updateFromHex(text)
                    }
                }
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.alignment: Qt.AlignRight
                spacing: 12

                Button {
                    text: "Cancelar"
                    onClicked: root.close()
                }

                Button {
                    text: "OK"
                    highlighted: true
                    onClicked: root.accept()
                }
            }
        }
    }
}
