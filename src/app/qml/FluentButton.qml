import QtQuick
import QtQuick.Controls

Button {
    id: control
    hoverEnabled: true
    implicitHeight: 34
    leftPadding: 10
    rightPadding: 10
    topPadding: 4
    bottomPadding: 4

    background: Rectangle {
        radius: 4
        color: {
            if (!control.enabled) {
                return theme.surfaceDisabled
            }
            if (control.highlighted) {
                if (control.down) return theme.accentPressed
                if (control.hovered) return theme.accentHover
                return theme.accent
            }
            if (control.down) return theme.surfacePressed
            if (control.hovered) return theme.surfaceHover
            return theme.surfaceBg
        }
        border.color: {
            if (!control.enabled) return theme.borderSubtle
            if (control.highlighted) return theme.accentBorder
            return control.hovered ? theme.borderHover : theme.borderSubtle
        }
        border.width: 1
    }

    contentItem: Text {
        text: control.text
        font: control.font
        color: !control.enabled ? theme.textDisabled : (control.highlighted ? theme.accentText : theme.textPrimary)
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}
