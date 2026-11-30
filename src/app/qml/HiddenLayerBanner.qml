import QtQuick

Rectangle {
    id: bannerHiddenLayer
    objectName: "bannerHiddenLayer"
    visible: canvasItem.activeLayerHidden
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.top: parent.top
    anchors.topMargin: 12
    color: "#D9534F"
    radius: 4
    height: 32
    width: labelHiddenLayer.implicitWidth + 24
    z: 10

    Text {
        id: labelHiddenLayer
        objectName: "labelHiddenLayer"
        anchors.centerIn: parent
        text: i18n.t("banner.hiddenLayer")
        color: "#FFFFFF"
        font.bold: true
        font.pixelSize: 13
    }

    SequentialAnimation {
        id: pulseAnim
        PropertyAnimation { target: bannerHiddenLayer; property: "scale"; to: 1.06; duration: 90 }
        PropertyAnimation { target: bannerHiddenLayer; property: "scale"; to: 1.0; duration: 120 }
    }

    Connections {
        target: canvasItem
        function onHiddenLayerActionBlocked() {
            pulseAnim.restart()
        }
    }
}
