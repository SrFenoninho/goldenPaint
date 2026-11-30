import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: zoomControls
    objectName: "zoomControls"
    width: 296
    implicitWidth: 296
    Layout.preferredWidth: 296
    height: 36
    implicitHeight: 36
    Layout.preferredHeight: 36
    radius: 5
    color: theme.zoomBarBg
    border.color: theme.divider
    border.width: 1

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 6
        anchors.rightMargin: 6
        anchors.topMargin: 4
        anchors.bottomMargin: 4
        spacing: 4

        Button {
            id: btnZoomOut
            objectName: "btnZoomOut"
            text: "\ue30e"
            font.family: phosphorFont.name
            font.pixelSize: 16
            flat: true
            padding: 0
            implicitWidth: 28
            implicitHeight: 28
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            ToolTip.visible: hovered
            ToolTip.text: i18n.t("zoom.outTip")
            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)

            background: Rectangle {
                radius: 4
                color: btnZoomOut.down ? theme.zoomBarPressed : (btnZoomOut.hovered ? theme.zoomBarHover : "transparent")
            }

            contentItem: Text {
                text: btnZoomOut.text
                font: btnZoomOut.font
                color: theme.textPrimary
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Slider {
            id: sliderZoom
            objectName: "sliderZoom"
            Layout.fillWidth: true
            Layout.preferredWidth: 88
            Layout.preferredHeight: 28
            implicitHeight: 28
            padding: 0
            from: 0.0
            to: 1.0
            live: true

            function applyValue() {
                var minZ = canvasItem.minZoom
                var maxZ = canvasItem.maxZoom
                var z = (maxZ > minZ) ? (minZ * Math.pow(maxZ / minZ, value)) : minZ
                canvasItem.setZoomAnchored(z, workspace.width / 2, workspace.height / 2)
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderZoom
                property: "value"
                value: (canvasItem.maxZoom > canvasItem.minZoom)
                    ? Math.max(0.0, Math.min(1.0, Math.log(Math.max(canvasItem.minZoom, canvasItem.zoom) / canvasItem.minZoom) / Math.log(canvasItem.maxZoom / canvasItem.minZoom)))
                    : 0.0
                when: !sliderZoom.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }

            background: Rectangle {
                x: sliderZoom.leftPadding
                y: sliderZoom.topPadding + sliderZoom.availableHeight / 2 - height / 2
                implicitWidth: 88
                implicitHeight: 4
                width: sliderZoom.availableWidth
                height: 4
                radius: 2
                color: theme.sliderTrack

                Rectangle {
                    width: sliderZoom.visualPosition * parent.width
                    height: parent.height
                    color: theme.accent
                    radius: 2
                }
            }

            handle: Rectangle {
                x: sliderZoom.leftPadding + sliderZoom.visualPosition * (sliderZoom.availableWidth - width)
                y: sliderZoom.topPadding + sliderZoom.availableHeight / 2 - height / 2
                implicitWidth: 14
                implicitHeight: 14
                width: 14
                height: 14
                radius: 7
                color: theme.accent
                border.color: theme.sliderHandleBorder
                border.width: 2
            }
        }

        Button {
            id: btnZoomIn
            objectName: "btnZoomIn"
            text: "\ue310"
            font.family: phosphorFont.name
            font.pixelSize: 16
            flat: true
            padding: 0
            implicitWidth: 28
            implicitHeight: 28
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            ToolTip.visible: hovered
            ToolTip.text: i18n.t("zoom.inTip")
            onClicked: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)

            background: Rectangle {
                radius: 4
                color: btnZoomIn.down ? theme.zoomBarPressed : (btnZoomIn.hovered ? theme.zoomBarHover : "transparent")
            }

            contentItem: Text {
                text: btnZoomIn.text
                font: btnZoomIn.font
                color: theme.textPrimary
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: btnZoomFit
            objectName: "btnZoomFit"
            text: "\ue1d0"
            font.family: phosphorFont.name
            font.pixelSize: 16
            flat: true
            padding: 0
            implicitWidth: 28
            implicitHeight: 28
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            ToolTip.visible: hovered
            ToolTip.text: i18n.t("zoom.fitTip")
            onClicked: canvasItem.fitToWindow(workspace.width, workspace.height)

            background: Rectangle {
                radius: 4
                color: btnZoomFit.down ? theme.zoomBarPressed : (btnZoomFit.hovered ? theme.zoomBarHover : "transparent")
            }

            contentItem: Text {
                text: btnZoomFit.text
                font: btnZoomFit.font
                color: theme.textPrimary
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: btnZoomReset
            objectName: "btnZoomReset"
            text: Math.round(canvasItem.zoom * 100) + " %"
            font.pixelSize: 12
            font.bold: true
            flat: true
            padding: 2
            implicitWidth: 72
            implicitHeight: 28
            Layout.preferredWidth: 72
            Layout.preferredHeight: 28
            ToolTip.visible: hovered
            ToolTip.text: i18n.t("zoom.resetTip")
            onClicked: canvasItem.resetView(workspace.width, workspace.height)

            background: Rectangle {
                radius: 4
                color: btnZoomReset.down ? theme.zoomBarPressed : (btnZoomReset.hovered ? theme.zoomBarHover : "transparent")
            }

            contentItem: Text {
                id: lblZoomPercent
                objectName: "lblZoomPercent"
                text: btnZoomReset.text
                font: btnZoomReset.font
                fontSizeMode: Text.HorizontalFit
                minimumPixelSize: 9
                elide: Text.ElideRight
                color: theme.textPrimary
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
