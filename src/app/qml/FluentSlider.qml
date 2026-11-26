import QtQuick
import QtQuick.Controls

Slider {
    id: control
    hoverEnabled: true
    implicitWidth: 160
    implicitHeight: 24

    background: Rectangle {
        x: control.leftPadding
        y: control.topPadding + control.availableHeight / 2 - height / 2
        implicitWidth: 160
        implicitHeight: 4
        width: control.availableWidth
        height: 4
        radius: 2
        color: !control.enabled ? "#DCDFE4" : (control.hovered ? "#B3BAC4" : "#C4C9D0")

        Rectangle {
            width: control.visualPosition * parent.width
            height: parent.height
            radius: 2
            color: !control.enabled ? "#9AA3AE" : (control.hovered ? "#005EA8" : "#0067B8")
        }
    }

    handle: Rectangle {
        x: control.leftPadding + control.visualPosition * (control.availableWidth - width)
        y: control.topPadding + control.availableHeight / 2 - height / 2
        implicitWidth: 16
        implicitHeight: 16
        width: 16
        height: 16
        radius: 8
        scale: control.enabled && (control.hovered || control.pressed) ? 1.1 : 1.0
        color: !control.enabled ? "#A6AEB8" : (control.pressed ? "#004E8C" : (control.hovered ? "#005EA8" : "#0067B8"))
        border.color: "#FFFFFF"
        border.width: 2
    }
}
