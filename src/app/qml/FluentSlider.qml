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
        color: !control.enabled ? theme.sliderTrackDisabled : (control.hovered ? theme.sliderTrackHover : theme.sliderTrack)

        Rectangle {
            width: control.visualPosition * parent.width
            height: parent.height
            radius: 2
            color: !control.enabled ? theme.textDisabled : (control.hovered ? theme.accentHover : theme.accent)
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
        color: !control.enabled ? theme.textDisabled : (control.pressed ? theme.accentPressed : (control.hovered ? theme.accentHover : theme.accent))
        border.color: theme.sliderHandleBorder
        border.width: 2
    }
}
