import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    anchors.fill: parent
    color: "#80000000"
    visible: false
    z: 1000

    signal colorAccepted(color selectedColor, bool addToPalette)
    signal canceled()

    property color initialColor: "#000000"
    property bool addToPalette: false
    property int rVal: 0
    property int gVal: 0
    property int bVal: 0
    property real hueVal: 0.0
    property real satVal: 0.0
    property real valVal: 0.0
    property bool updatingFields: false

    function open(col, addPalette) {
        root.addToPalette = (addPalette === true)
        if (typeof cbAddToPalette !== "undefined") {
            cbAddToPalette.checked = root.addToPalette
        }
        var c = col ? Qt.color(col) : Qt.color("#000000")
        root.initialColor = c
        root.updatingFields = true
        root.rVal = Math.max(0, Math.min(255, Math.round(c.r * 255)))
        root.gVal = Math.max(0, Math.min(255, Math.round(c.g * 255)))
        root.bVal = Math.max(0, Math.min(255, Math.round(c.b * 255)))
        syncHsvFromRgb()
        hexInput.text = toHexStr(root.rVal, root.gVal, root.bVal)
        root.updatingFields = false
        root.visible = true
    }

    function openWithColor(col) {
        open(col, false)
    }

    function close() {
        root.visible = false
        root.canceled()
    }

    function accept() {
        root.visible = false
        var shouldAdd = (typeof cbAddToPalette !== "undefined") ? cbAddToPalette.checked : root.addToPalette
        root.colorAccepted(Qt.rgba(root.rVal / 255.0, root.gVal / 255.0, root.bVal / 255.0, 1.0), shouldAdd)
    }

    function toHexStr(r, g, b) {
        var toHex = function(v) {
            var s = Math.max(0, Math.min(255, Math.round(v))).toString(16);
            return s.length < 2 ? "0" + s : s;
        };
        return "#" + toHex(r) + toHex(g) + toHex(b);
    }

    function syncHsvFromRgb() {
        var col = Qt.rgba(root.rVal / 255.0, root.gVal / 255.0, root.bVal / 255.0, 1.0)
        if (col.hsvHue >= 0) {
            root.hueVal = col.hsvHue * 360.0
        }
        root.satVal = col.hsvSaturation
        root.valVal = col.hsvValue
    }

    function updateFromHsv() {
        if (root.updatingFields) return
        root.updatingFields = true
        var col = Qt.hsva(root.hueVal / 360.0, root.satVal, root.valVal, 1.0)
        root.rVal = Math.round(col.r * 255)
        root.gVal = Math.round(col.g * 255)
        root.bVal = Math.round(col.b * 255)
        hexInput.text = toHexStr(root.rVal, root.gVal, root.bVal)
        root.updatingFields = false
    }

    function updateFromRgb() {
        if (root.updatingFields) return
        root.updatingFields = true
        hexInput.text = toHexStr(root.rVal, root.gVal, root.bVal)
        syncHsvFromRgb()
        root.updatingFields = false
    }

    function updateFromHex(hexStr) {
        if (root.updatingFields) return
        var s = (hexStr || "").toString().trim()
        if (s.length > 0 && s.indexOf("#") !== 0) {
            s = "#" + s
        }
        if (/^#[0-9A-Fa-f]{6}$/.test(s)) {
            root.updatingFields = true
            var col = Qt.color(s)
            root.rVal = Math.round(col.r * 255)
            root.gVal = Math.round(col.g * 255)
            root.bVal = Math.round(col.b * 255)
            syncHsvFromRgb()
            hexInput.text = s
            root.updatingFields = false
        } else {
            root.updatingFields = true
            hexInput.text = toHexStr(root.rVal, root.gVal, root.bVal)
            root.updatingFields = false
        }
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onClicked: {}
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        id: dialogBox
        objectName: "colorDialogBox"
        width: 720
        height: 520
        anchors.centerIn: parent
        color: "#ffffff"
        radius: 6
        border.color: "#cccccc"
        border.width: 1

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 24
            spacing: 20

            Text {
                text: "Editar cor"
                font.bold: true
                font.pixelSize: 18
                color: "#222222"
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 24

                RowLayout {
                    Layout.fillHeight: true
                    Layout.preferredWidth: 372
                    Layout.minimumWidth: 372
                    Layout.maximumWidth: 372
                    spacing: 16

                    Rectangle {
                        id: satValBox
                        objectName: "satValBox"
                        Layout.preferredWidth: 320
                        Layout.preferredHeight: 320
                        Layout.minimumWidth: 320
                        Layout.maximumWidth: 320
                        width: 320
                        height: 320
                        color: Qt.hsva(root.hueVal / 360.0, 1.0, 1.0, 1.0)
                        border.color: "#aaaaaa"
                        border.width: 1
                        clip: true

                        Rectangle {
                            anchors.fill: parent
                            gradient: Gradient {
                                orientation: Gradient.Horizontal
                                GradientStop { position: 0.0; color: "#ffffff" }
                                GradientStop { position: 1.0; color: "transparent" }
                            }
                        }

                        Rectangle {
                            anchors.fill: parent
                            gradient: Gradient {
                                orientation: Gradient.Vertical
                                GradientStop { position: 0.0; color: "transparent" }
                                GradientStop { position: 1.0; color: "#000000" }
                            }
                        }

                        Rectangle {
                            width: 14
                            height: 14
                            radius: 7
                            x: Math.max(0, Math.min(parent.width - width, root.satVal * parent.width - 7))
                            y: Math.max(0, Math.min(parent.height - height, (1.0 - root.valVal) * parent.height - 7))
                            color: "transparent"
                            border.color: root.valVal > 0.5 ? "#000000" : "#ffffff"
                            border.width: 2
                        }

                        MouseArea {
                            anchors.fill: parent
                            function setSatVal(mx, my) {
                                var s = Math.max(0.0, Math.min(1.0, mx / parent.width))
                                var v = Math.max(0.0, Math.min(1.0, 1.0 - (my / parent.height)))
                                root.satVal = s
                                root.valVal = v
                                root.updateFromHsv()
                            }
                            onPressed: function(mouse) { setSatVal(mouse.x, mouse.y) }
                            onPositionChanged: function(mouse) {
                                if (mouse.buttons & Qt.LeftButton) setSatVal(mouse.x, mouse.y)
                            }
                        }
                    }

                    Rectangle {
                        id: hueBar
                        objectName: "hueBar"
                        Layout.preferredWidth: 36
                        Layout.preferredHeight: 320
                        Layout.minimumWidth: 36
                        Layout.maximumWidth: 36
                        width: 36
                        height: 320
                        border.color: "#aaaaaa"
                        border.width: 1

                        gradient: Gradient {
                            orientation: Gradient.Vertical
                            GradientStop { position: 0.00; color: "#ff0000" }
                            GradientStop { position: 0.17; color: "#ffff00" }
                            GradientStop { position: 0.33; color: "#00ff00" }
                            GradientStop { position: 0.50; color: "#00ffff" }
                            GradientStop { position: 0.67; color: "#0000ff" }
                            GradientStop { position: 0.83; color: "#ff00ff" }
                            GradientStop { position: 1.00; color: "#ff0000" }
                        }

                        Rectangle {
                            width: parent.width + 4
                            height: 6
                            anchors.horizontalCenter: parent.horizontalCenter
                            y: Math.max(0, Math.min(parent.height - height, (root.hueVal / 360.0) * parent.height - 3))
                            color: "white"
                            border.color: "black"
                            border.width: 1
                        }

                        MouseArea {
                            anchors.fill: parent
                            function setHue(my) {
                                var h = Math.max(0.0, Math.min(1.0, my / parent.height)) * 360.0
                                root.hueVal = h
                                root.updateFromHsv()
                            }
                            onPressed: function(mouse) { setHue(mouse.y) }
                            onPositionChanged: function(mouse) {
                                if (mouse.buttons & Qt.LeftButton) setHue(mouse.y)
                            }
                        }
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumWidth: 220
                    spacing: 16

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 0

                        ColumnLayout {
                            spacing: 4
                            Text { text: "Atual"; font.pixelSize: 12; color: "#666666" }
                            Rectangle {
                                Layout.preferredWidth: 100
                                Layout.preferredHeight: 50
                                color: root.initialColor
                                border.color: "#999999"
                                border.width: 1
                            }
                        }

                        ColumnLayout {
                            spacing: 4
                            Text { text: "Nova"; font.pixelSize: 12; color: "#666666" }
                            Rectangle {
                                Layout.preferredWidth: 100
                                Layout.preferredHeight: 50
                                color: Qt.rgba(root.rVal / 255.0, root.gVal / 255.0, root.bVal / 255.0, 1.0)
                                border.color: "#999999"
                                border.width: 1
                            }
                        }
                    }

                    GridLayout {
                        columns: 2
                        rowSpacing: 8
                        columnSpacing: 12
                        Layout.fillWidth: true

                        Text { text: "Vermelho:"; color: "#222222" }
                        SpinBox {
                            id: spinR
                            objectName: "spinR"
                            from: 0
                            to: 255
                            editable: true
                            implicitWidth: 130
                            Layout.fillWidth: true
                            Layout.preferredWidth: 130
                            value: root.rVal
                            onValueChanged: {
                                if (root.rVal !== value) {
                                    root.rVal = value
                                    root.updateFromRgb()
                                }
                            }
                        }

                        Text { text: "Verde:"; color: "#222222" }
                        SpinBox {
                            id: spinG
                            objectName: "spinG"
                            from: 0
                            to: 255
                            editable: true
                            implicitWidth: 130
                            Layout.fillWidth: true
                            Layout.preferredWidth: 130
                            value: root.gVal
                            onValueChanged: {
                                if (root.gVal !== value) {
                                    root.gVal = value
                                    root.updateFromRgb()
                                }
                            }
                        }

                        Text { text: "Azul:"; color: "#222222" }
                        SpinBox {
                            id: spinB
                            objectName: "spinB"
                            from: 0
                            to: 255
                            editable: true
                            implicitWidth: 130
                            Layout.fillWidth: true
                            Layout.preferredWidth: 130
                            value: root.bVal
                            onValueChanged: {
                                if (root.bVal !== value) {
                                    root.bVal = value
                                    root.updateFromRgb()
                                }
                            }
                        }

                        Text { text: "Hexadecimal:"; color: "#222222" }
                        TextField {
                            id: hexInput
                            objectName: "hexInput"
                            implicitWidth: 130
                            Layout.fillWidth: true
                            Layout.preferredWidth: 130
                            color: "#222222"
                            background: Rectangle {
                                color: "#FFFFFF"
                                border.color: "#CCCCCC"
                                border.width: 1
                                radius: 4
                            }
                            text: "#000000"
                            maximumLength: 7
                            onAccepted: root.updateFromHex(text)
                            onEditingFinished: root.updateFromHex(text)
                        }
                    }

                    Item { Layout.fillHeight: true }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                FluentCheckBox {
                    id: cbAddToPalette
                    objectName: "cbAddToPalette"
                    text: "Adicionar à paleta"
                    checked: root.addToPalette
                    onToggled: root.addToPalette = checked
                }

                Item { Layout.fillWidth: true }

                Button {
                    id: btnCancel
                    objectName: "btnCancel"
                    text: "Cancelar"
                    implicitHeight: 34
                    leftPadding: 16
                    rightPadding: 16
                    onClicked: root.close()
                    background: Rectangle {
                        radius: 4
                        color: btnCancel.down ? "#D5DAE0" : (btnCancel.hovered ? "#E6EAEF" : "#F3F4F6")
                        border.color: "#B8BFC8"
                        border.width: 1
                    }
                    contentItem: Text {
                        text: btnCancel.text
                        font: btnCancel.font
                        color: "#222222"
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Button {
                    id: btnOK
                    objectName: "btnOK"
                    text: "OK"
                    highlighted: true
                    implicitHeight: 34
                    leftPadding: 18
                    rightPadding: 18
                    onClicked: root.accept()
                    background: Rectangle {
                        radius: 4
                        color: btnOK.down ? "#005A9E" : (btnOK.hovered ? "#0067B8" : "#0078D7")
                        border.color: "#005A9E"
                        border.width: 1
                    }
                    contentItem: Text {
                        text: btnOK.text
                        font: btnOK.font
                        color: "#FFFFFF"
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
        }
    }
}
