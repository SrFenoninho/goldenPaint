import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Flickable {
    id: selectionPanelLayout
    objectName: "selectionPanelLayout"
    anchors.fill: parent
    visible: window.showSelectionPanel
    contentWidth: width
    contentHeight: selectionContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    ColumnLayout {
        id: selectionContent
        x: 16
        y: 16
        width: Math.max(0, selectionPanelLayout.width - 32)
        spacing: 12

        Text {
            text: i18n.t("selection.title")
            font.bold: true
            font.pixelSize: 15
            color: theme.textPrimary
        }

        FluentButton {
            id: btnCropSelection
            objectName: "btnCropSelection"
            text: i18n.t("selection.crop")
            highlighted: true
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            onClicked: canvasItem.cropToSelection()
        }

        FluentButton {
            id: btnMakeSticker
            objectName: "btnMakeSticker"
            text: i18n.t("selection.makeSticker")
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            onClicked: {
                if (canvasItem.createStickerFromSelection()) {
                    window.activeTab = 5
                }
            }
        }

        FluentButton {
            id: btnConfirmSelection
            objectName: "btnConfirmSelection"
            text: i18n.t("selection.confirm")
            visible: canvasItem.hasFloatingSelection
            Layout.fillWidth: true
            Layout.preferredHeight: 34
            onClicked: canvasItem.commitFloatingSelection()
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: theme.divider
        }

        Text {
            text: i18n.t("selection.rotateFlipTitle")
            font.bold: true
            font.pixelSize: 13
            color: theme.textPrimary
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6

            FluentButton {
                id: btnSelRotLeft
                objectName: "btnSelRotLeft"
                text: "\ue038"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                ToolTip.visible: hovered
                ToolTip.text: i18n.t("selection.rotLeftTip")
                onClicked: canvasItem.rotateSelection90(false)
            }

            FluentButton {
                id: btnSelRotRight
                objectName: "btnSelRotRight"
                text: "\ue036"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                ToolTip.visible: hovered
                ToolTip.text: i18n.t("selection.rotRightTip")
                onClicked: canvasItem.rotateSelection90(true)
            }

            FluentButton {
                id: btnSelFlipH
                objectName: "btnSelFlipH"
                text: "\ued6a"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                highlighted: canvasItem.selectionFlipH
                ToolTip.visible: hovered
                ToolTip.text: i18n.t("selection.flipHTip")
                onClicked: canvasItem.flipSelection(true)
            }

            FluentButton {
                id: btnSelFlipV
                objectName: "btnSelFlipV"
                text: "\ued6c"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                padding: 0
                highlighted: canvasItem.selectionFlipV
                ToolTip.visible: hovered
                ToolTip.text: i18n.t("selection.flipVTip")
                onClicked: canvasItem.flipSelection(false)
            }
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: theme.divider
        }

        GridLayout {
            columns: 2
            columnSpacing: 8
            rowSpacing: 8
            Layout.fillWidth: true

            FluentButton {
                id: btnCut
                objectName: "btnCut"
                text: i18n.t("selection.cut")
                Layout.fillWidth: true
                onClicked: canvasItem.cutSelection()
            }

            FluentButton {
                id: btnCopy
                objectName: "btnCopy"
                text: i18n.t("selection.copy")
                Layout.fillWidth: true
                onClicked: canvasItem.copySelection()
            }

            FluentButton {
                id: btnPaste
                objectName: "btnPaste"
                text: i18n.t("selection.paste")
                Layout.fillWidth: true
                onClicked: canvasItem.pasteSelection(workspace.width, workspace.height)
            }

            FluentButton {
                id: btnDelete
                objectName: "btnDelete"
                text: i18n.t("selection.delete")
                Layout.fillWidth: true
                onClicked: canvasItem.deleteSelection()
            }
        }
    }
}
