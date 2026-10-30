import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: zoomControls
    objectName: "zoomControls"
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.margins: 20
    width: 280
    implicitWidth: 280
    height: 38
    radius: 4
    color: "#E0E0E0"
    border.color: "#B0B0B0"
    border.width: 1

    RowLayout {
        anchors.fill: parent
        anchors.margins: 4
        spacing: 8

        Button {
            id: btnZoomOut
            objectName: "btnZoomOut"
            text: "\ue30e"
            font.family: phosphorFont.name
            font.pixelSize: 16
            ToolTip.visible: hovered
            ToolTip.text: "Reduzir zoom"
            Layout.preferredWidth: 28
            Layout.fillHeight: true
            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)
        }

        Slider {
            id: sliderZoom
            objectName: "sliderZoom"
            Layout.fillWidth: true
            Layout.preferredWidth: 120
            from: 1.0
            to: 25600.0
            value: canvasItem.zoom * 100
            onMoved: canvasItem.setZoomAnchored(value / 100, workspace.width / 2, workspace.height / 2)
        }

        Button {
            id: btnZoomIn
            objectName: "btnZoomIn"
            text: "\ue310"
            font.family: phosphorFont.name
            font.pixelSize: 16
            ToolTip.visible: hovered
            ToolTip.text: "Aumentar zoom"
            Layout.preferredWidth: 28
            Layout.fillHeight: true
            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)
        }

        Button {
            id: btnZoomReset
            objectName: "btnZoomReset"
            text: Math.round(canvasItem.zoom * 100) + " %"
            Layout.fillHeight: true
            onClicked: canvasItem.resetView(workspace.width, workspace.height)
        }
    }
}
