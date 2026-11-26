import QtQuick
import QtQuick.Controls

Switch {
    id: control
    spacing: 8
    padding: 0
    topPadding: 2
    bottomPadding: 2
    implicitHeight: Math.max(24, contentItem.implicitHeight + topPadding + bottomPadding)

    indicator: Rectangle {
        implicitWidth: 40
        implicitHeight: 20
        x: control.leftPadding
        y: parent.height / 2 - height / 2
        radius: 10
        color: control.checked
            ? (control.enabled ? "#0078D7" : "#8FBBE0")
            : (control.enabled ? "#FFFFFF" : "#EAECEF")
        border.color: control.checked
            ? (control.enabled ? "#0078D7" : "#8FBBE0")
            : (control.enabled ? "#6E7681" : "#B8BFC7")
        border.width: 1.5

        Rectangle {
            x: control.checked ? parent.width - width - 3 : 3
            anchors.verticalCenter: parent.verticalCenter
            width: 14
            height: 14
            radius: 7
            color: control.checked ? "#FFFFFF" : (control.enabled ? "#4A525A" : "#9AA3AE")

            Behavior on x {
                NumberAnimation { duration: 100 }
            }
        }
    }

    contentItem: Text {
        text: control.text
        font: control.font
        color: control.enabled ? "#222222" : "#6E7681"
        verticalAlignment: Text.AlignVCenter
        leftPadding: control.indicator.width + control.spacing
    }
}
