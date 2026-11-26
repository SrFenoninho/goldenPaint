import QtQuick
import QtQuick.Controls

Slider {
    id: control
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
        color: control.enabled ? "#C4C9D0" : "#DCDFE4"

        Rectangle {
            width: control.visualPosition * parent.width
            height: parent.height
            radius: 2
            color: control.enabled ? "#0078D7" : "#9AA3AE"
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
        color: control.enabled ? (control.pressed ? "#005A9E" : "#0078D7") : "#A6AEB8"
        border.color: "#FFFFFF"
        border.width: 2
    }
}
