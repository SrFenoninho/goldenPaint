import QtQuick
import QtQuick.Controls

CheckBox {
    id: control
    hoverEnabled: true
    spacing: 8
    padding: 0
    topPadding: 2
    bottomPadding: 2
    implicitHeight: Math.max(22, contentItem.implicitHeight + topPadding + bottomPadding)

    indicator: Rectangle {
        implicitWidth: 18
        implicitHeight: 18
        x: control.leftPadding
        y: parent.height / 2 - height / 2
        radius: 3
        color: control.checked
            ? (control.enabled ? (control.hovered ? theme.accentHover : theme.accent) : theme.accentDisabled)
            : (control.enabled ? (control.hovered ? theme.surfaceHoverSoft : theme.inputBg) : theme.surfaceDisabled)
        border.color: control.checked
            ? (control.enabled ? (control.hovered ? theme.accentHover : theme.accent) : theme.accentDisabled)
            : (control.enabled ? (control.hovered ? theme.checkBorderHover : theme.checkBorder) : theme.borderSubtle)
        border.width: 1.5

        Canvas {
            anchors.fill: parent
            visible: control.checked
            onVisibleChanged: if (visible) requestPaint()
            onPaint: {
                var ctx = getContext("2d")
                ctx.clearRect(0, 0, width, height)
                ctx.strokeStyle = "#FFFFFF"
                ctx.lineWidth = 2.2
                ctx.lineCap = "round"
                ctx.lineJoin = "round"
                ctx.beginPath()
                ctx.moveTo(4, 9.5)
                ctx.lineTo(7.5, 13)
                ctx.lineTo(14, 5.5)
                ctx.stroke()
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
