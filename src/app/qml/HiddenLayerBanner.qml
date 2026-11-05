import QtQuick 2.15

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
        text: "Camada oculta"
        color: "#FFFFFF"
        font.bold: true
        font.pixelSize: 13
    }
}
