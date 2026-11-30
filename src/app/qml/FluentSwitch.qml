import QtQuick
import QtQuick.Controls

Switch {
    id: control
    hoverEnabled: true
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
            ? (control.enabled ? (control.hovered ? theme.accentHover : theme.accent) : theme.accentDisabled)
            : (control.enabled ? (control.hovered ? theme.surfaceHoverSoft : theme.inputBg) : theme.surfaceDisabled)
        border.color: control.checked
            ? (control.enabled ? (control.hovered ? theme.accentHover : theme.accent) : theme.accentDisabled)
            : (control.enabled ? (control.hovered ? theme.checkBorderHover : theme.checkBorder) : theme.borderSubtle)
        border.width: 1.5

        Rectangle {
            x: control.checked ? parent.width - width - 3 : 3
            anchors.verticalCenter: parent.verticalCenter
            width: 14
            height: 14
            radius: 7
            color: control.checked ? theme.accentText : (control.enabled ? theme.switchKnobOff : theme.textDisabled)

            Behavior on x {
                NumberAnimation { duration: 100 }
            }
        }
    }

    contentItem: Text {
        text: control.text
        font: control.font
        color: control.enabled ? theme.textPrimary : theme.textDisabled
        verticalAlignment: Text.AlignVCenter
        leftPadding: control.indicator.width + control.spacing
    }
}
