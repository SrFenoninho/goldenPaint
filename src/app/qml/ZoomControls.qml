import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: zoomControls
    objectName: "zoomControls"
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.rightMargin: 24
    anchors.bottomMargin: 24
    width: 296
    implicitWidth: 296
    height: 36
    z: 10
    radius: 6
    color: "#ECEEEF"
    border.color: "#C8CDD3"
    border.width: 1

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 6
        anchors.rightMargin: 6
        anchors.topMargin: 4
        anchors.bottomMargin: 4
        spacing: 6

        Button {
            id: btnZoomOut
            objectName: "btnZoomOut"
            text: "\ue30e"
            font.family: phosphorFont.name
            font.pixelSize: 16
            flat: true
            padding: 0
            implicitWidth: 28
            implicitHeight: 28
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            ToolTip.visible: hovered
            ToolTip.text: "Reduzir zoom"
            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)

            background: Rectangle {
                radius: 4
                color: btnZoomOut.down ? "#CFD5DC" : (btnZoomOut.hovered ? "#DCE1E7" : "transparent")
            }

            contentItem: Text {
                text: btnZoomOut.text
                font: btnZoomOut.font
                color: "#222222"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Slider {
            id: sliderZoom
            objectName: "sliderZoom"
            Layout.fillWidth: true
            Layout.preferredWidth: 112
            Layout.preferredHeight: 28
            implicitHeight: 28
            padding: 0
            from: 0.0
            to: 1.0
            live: true

            function applyValue() {
                var minZ = canvasItem.minZoom
                var maxZ = canvasItem.maxZoom
                var z = (maxZ > minZ) ? (minZ * Math.pow(maxZ / minZ, value)) : minZ
                canvasItem.setZoomAnchored(z, workspace.width / 2, workspace.height / 2)
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderZoom
                property: "value"
                value: (canvasItem.maxZoom > canvasItem.minZoom)
                    ? Math.max(0.0, Math.min(1.0, Math.log(Math.max(canvasItem.minZoom, canvasItem.zoom) / canvasItem.minZoom) / Math.log(canvasItem.maxZoom / canvasItem.minZoom)))
                    : 0.0
                when: !sliderZoom.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }

            background: Rectangle {
                x: sliderZoom.leftPadding
                y: sliderZoom.topPadding + sliderZoom.availableHeight / 2 - height / 2
                implicitWidth: 112
                implicitHeight: 4
                width: sliderZoom.availableWidth
                height: 4
                radius: 2
                color: "#C4C9D0"

                Rectangle {
                    width: sliderZoom.visualPosition * parent.width
                    height: parent.height
                    color: "#0078D7"
                    radius: 2
                }
            }

            handle: Rectangle {
                x: sliderZoom.leftPadding + sliderZoom.visualPosition * (sliderZoom.availableWidth - width)
                y: sliderZoom.topPadding + sliderZoom.availableHeight / 2 - height / 2
                implicitWidth: 14
                implicitHeight: 14
                width: 14
                height: 14
                radius: 7
                color: "#0078D7"
                border.color: "#FFFFFF"
                border.width: 2
            }
        }

        Button {
            id: btnZoomIn
            objectName: "btnZoomIn"
            text: "\ue310"
            font.family: phosphorFont.name
            font.pixelSize: 16
            flat: true
            padding: 0
            implicitWidth: 28
            implicitHeight: 28
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            ToolTip.visible: hovered
            ToolTip.text: "Aumentar zoom"
            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)

            background: Rectangle {
                radius: 4
                color: btnZoomIn.down ? "#CFD5DC" : (btnZoomIn.hovered ? "#DCE1E7" : "transparent")
            }

            contentItem: Text {
                text: btnZoomIn.text
                font: btnZoomIn.font
                color: "#222222"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: btnZoomReset
            objectName: "btnZoomReset"
            text: Math.round(canvasItem.zoom * 100) + " %"
            font.pixelSize: 12
            font.bold: true
            flat: true
            padding: 0
            implicitWidth: 64
            implicitHeight: 28
            Layout.preferredWidth: 64
            Layout.preferredHeight: 28
            onClicked: canvasItem.resetView(workspace.width, workspace.height)

            background: Rectangle {
                radius: 4
                color: btnZoomReset.down ? "#CFD5DC" : (btnZoomReset.hovered ? "#DCE1E7" : "transparent")
            }

            contentItem: Text {
                text: btnZoomReset.text
                font: btnZoomReset.font
                color: "#222222"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
