import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ColumnLayout {
    id: stickersPanel
    objectName: "stickersPanel"
    visible: window.activeTab === 5 && !canvasItem.hasSelection && !canvasItem.cropActive
    anchors.fill: parent
    anchors.margins: 12
    spacing: 10

    RowLayout {
        Layout.fillWidth: true
        spacing: 4

        Button {
            id: btnStickerCatFigurative
            objectName: "btnStickerCatFigurative"
            text: "Adesivos"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            highlighted: canvasItem.stickerCategory === 0
            onClicked: canvasItem.stickerCategory = 0
        }

        Button {
            id: btnStickerCatTextures
            objectName: "btnStickerCatTextures"
            text: "Texturas"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            highlighted: canvasItem.stickerCategory === 1
            onClicked: canvasItem.stickerCategory = 1
        }

        Button {
            id: btnStickerCatCustom
            objectName: "btnStickerCatCustom"
            text: "Próprios"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            highlighted: canvasItem.stickerCategory === 2
            onClicked: canvasItem.stickerCategory = 2
        }
    }

    Button {
        id: btnAddCustomSticker
        objectName: "btnAddCustomSticker"
        visible: canvasItem.stickerCategory === 2
        text: "Adicionar autocolante"
        Layout.fillWidth: true
        Layout.preferredHeight: 36
        highlighted: true
        onClicked: {
            var file = canvasItem.getOpenFileNameNative("Adicionar autocolante",
                "Imagens (*.svg *.png *.jpg *.jpeg *.bmp *.webp);;Todos os ficheiros (*)")
            if (file && file !== "") {
                canvasItem.addCustomSticker(file)
            }
        }
    }

    Flickable {
        id: stickerGalleryScroll
        objectName: "stickerGalleryScroll"
        Layout.fillWidth: true
        Layout.fillHeight: true
        contentWidth: width
        contentHeight: stickerGrid.implicitHeight + 8
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        ScrollBar.vertical: ScrollBar {
            id: stickerGalleryScrollBar
            objectName: "stickerGalleryScrollBar"
            policy: ScrollBar.AsNeeded
        }

        GridLayout {
            id: stickerGrid
            objectName: "stickerGrid"
            width: stickerGalleryScroll.width - 12
            columns: 3
            columnSpacing: 8
            rowSpacing: 8

            Repeater {
                id: stickerRepeater
                model: canvasItem.stickerCatalog

                Button {
                    objectName: "btnStickerItem" + index
                    text: modelData.name
                    Layout.preferredWidth: 88
                    Layout.preferredHeight: 82
                    padding: 4
                    ToolTip.visible: hovered
                    ToolTip.text: modelData.name

                    background: Rectangle {
                        radius: 4
                        color: parent.hovered ? "#DFE6EE" : "#FFFFFF"
                        border.color: parent.hovered ? "#0078D7" : "#CCCCCC"
                        border.width: 1
                    }

                    contentItem: ColumnLayout {
                        spacing: 2

                        Image {
                            Layout.preferredWidth: 64
                            Layout.preferredHeight: 64
                            Layout.alignment: Qt.AlignHCenter
                            source: modelData.thumbnailUrl
                            fillMode: Image.PreserveAspectFit
                            cache: false
                        }

                        Text {
                            text: modelData.name
                            font.pixelSize: 10
                            color: "#222222"
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    onClicked: canvasItem.selectCatalogSticker(modelData.index)
                }
            }
        }
    }

    Rectangle {
        Layout.fillWidth: true
        height: 1
        color: "#CCCCCC"
    }

    ColumnLayout {
        id: stickerInstanceControls
        objectName: "stickerInstanceControls"
        Layout.fillWidth: true
        spacing: 8
        enabled: canvasItem.stickerBoxActive

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "Opacidade"
                font.bold: true
                font.pixelSize: 13
                color: "#222222"
            }
            Item { Layout.fillWidth: true }
            Text {
                id: lblStickerOpacity
                objectName: "lblStickerOpacity"
                text: canvasItem.stickerOpacity + " %"
                font.pixelSize: 12
                color: "#222222"
            }
        }

        FluentSlider {
            id: sliderStickerOpacity
            objectName: "sliderStickerOpacity"
            Layout.fillWidth: true
            from: 0
            to: 100
            stepSize: 1
            live: true

            function applyValue() {
                canvasItem.stickerOpacity = Math.round(value)
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderStickerOpacity
                property: "value"
                value: canvasItem.stickerOpacity
                when: !sliderStickerOpacity.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6

            Button {
                id: btnStickerRotLeft
                objectName: "btnStickerRotLeft"
                text: "\ue096"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                ToolTip.visible: hovered
                ToolTip.text: "Rodar 90 graus para a esquerda"
                onClicked: canvasItem.stickerRotation = canvasItem.stickerRotation - 90
            }

            Button {
                id: btnStickerRotRight
                objectName: "btnStickerRotRight"
                text: "\ue094"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                ToolTip.visible: hovered
                ToolTip.text: "Rodar 90 graus para a direita"
                onClicked: canvasItem.stickerRotation = canvasItem.stickerRotation + 90
            }

            Button {
                id: btnStickerFlipH
                objectName: "btnStickerFlipH"
                text: "\ueb06"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                highlighted: canvasItem.stickerFlipH
                ToolTip.visible: hovered
                ToolTip.text: "Inverter horizontalmente"
                onClicked: canvasItem.stickerFlipH = !canvasItem.stickerFlipH
            }

            Button {
                id: btnStickerFlipV
                objectName: "btnStickerFlipV"
                text: "\ueb04"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                highlighted: canvasItem.stickerFlipV
                ToolTip.visible: hovered
                ToolTip.text: "Inverter verticalmente"
                onClicked: canvasItem.stickerFlipV = !canvasItem.stickerFlipV
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Button {
                id: btnPanelStickerStamp
                objectName: "btnPanelStickerStamp"
                text: "Carimbo"
                Layout.fillWidth: true
                onClicked: canvasItem.stampActiveSticker()
            }

            Button {
                id: btnPanelStickerCommit
                objectName: "btnPanelStickerCommit"
                text: "Confirmar"
                highlighted: true
                Layout.fillWidth: true
                onClicked: canvasItem.commitActiveSticker()

                background: Rectangle {
                    radius: 4
                    color: !btnPanelStickerCommit.enabled ? "#D8DDE3" : (btnPanelStickerCommit.down ? "#005A9E" : "#0067B8")
                    border.color: !btnPanelStickerCommit.enabled ? "#BFC6CE" : "#005A9E"
                    border.width: 1
                }

                contentItem: Text {
                    text: btnPanelStickerCommit.text
                    font: btnPanelStickerCommit.font
                    color: btnPanelStickerCommit.enabled ? "#FFFFFF" : "#4F565E"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }
}
