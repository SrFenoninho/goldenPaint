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
                return "#E1E4E8"
            }
            if (control.highlighted) {
                if (control.down) return "#004E8C"
                if (control.hovered) return "#005EA8"
                return "#0067B8"
            }
            if (control.down) return "#DCE1E7"
            if (control.hovered) return "#EAECEF"
            return "#FFFFFF"
        }
        border.color: {
            if (!control.enabled) return "#C8CDD3"
            if (control.highlighted) return "#005A9E"
            return control.hovered ? "#8FA3B8" : "#C8CDD3"
        }
        border.width: 1
    }

    contentItem: Text {
        text: control.text
        font: control.font
        color: !control.enabled ? "#596068" : (control.highlighted ? "#FFFFFF" : "#222222")
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}
