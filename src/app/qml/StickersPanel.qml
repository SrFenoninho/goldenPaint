import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ColumnLayout {
    id: stickersPanel
    objectName: "stickersPanel"
    visible: window.activeTab === 5 && !window.showSelectionPanel && !canvasItem.cropActive
    anchors.fill: parent
    anchors.margins: 16
    spacing: 10

    RowLayout {
        Layout.fillWidth: true
        spacing: 4

        FluentButton {
            id: btnStickerCatFigurative
            objectName: "btnStickerCatFigurative"
            text: "Autocolantes"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            leftPadding: 6
            rightPadding: 6
            font.pixelSize: 12
            highlighted: canvasItem.stickerCategory === 0
            onClicked: canvasItem.stickerCategory = 0
        }

        FluentButton {
            id: btnStickerCatTextures
            objectName: "btnStickerCatTextures"
            text: "Texturas"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            leftPadding: 6
            rightPadding: 6
            font.pixelSize: 12
            highlighted: canvasItem.stickerCategory === 1
            onClicked: canvasItem.stickerCategory = 1
        }

        FluentButton {
            id: btnStickerCatCustom
            objectName: "btnStickerCatCustom"
            text: "Próprios"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            leftPadding: 6
            rightPadding: 6
            font.pixelSize: 12
            highlighted: canvasItem.stickerCategory === 2
            onClicked: canvasItem.stickerCategory = 2
        }
    }

    FluentButton {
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
        contentHeight: Math.max(height, stickerGrid.implicitHeight + 8)
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        ScrollBar.vertical: ScrollBar {
            id: stickerGalleryScrollBar
            objectName: "stickerGalleryScrollBar"
            policy: ScrollBar.AsNeeded
        }

        Text {
            id: lblEmptyCustomStickers
            objectName: "lblEmptyCustomStickers"
            visible: canvasItem.stickerCategory === 2 && canvasItem.stickerCatalog.length === 0
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.topMargin: 24
            anchors.leftMargin: 8
            anchors.rightMargin: 8
            text: "Nenhum autocolante próprio adicionado.\nUse o botão acima para importar imagens PNG, JPG ou SVG."
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: 12
            color: "#4A525A"
        }

        GridLayout {
            id: stickerGrid
            objectName: "stickerGrid"
            width: Math.max(0, stickerGalleryScroll.width - (stickerGalleryScrollBar.size < 1.0 ? 14 : 0))
            columns: 3
            columnSpacing: 8
            rowSpacing: 8

            Repeater {
                id: stickerRepeater
                model: canvasItem.stickerCatalog

                Item {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.minimumWidth: 0
                    Layout.preferredHeight: 96
                    implicitHeight: 96

                    Button {
                        objectName: "btnStickerItem" + index
                        anchors.fill: parent
                        text: modelData.name
                        padding: 5
                        hoverEnabled: true
                        ToolTip.visible: hovered
                        ToolTip.text: modelData.name

                        background: Rectangle {
                            radius: 4
                            color: parent.hovered ? "#DFE6EE" : "#FFFFFF"
                            border.color: parent.hovered ? "#0067B8" : "#CCCCCC"
                            border.width: 1
                        }

                        contentItem: ColumnLayout {
                            spacing: 3

                            Image {
                                Layout.preferredWidth: 52
                                Layout.preferredHeight: 52
                                Layout.alignment: Qt.AlignHCenter
                                source: modelData.thumbnailUrl
                                fillMode: Image.PreserveAspectFit
                                cache: false
                            }

                            Text {
                                objectName: "lblStickerItem" + index
                                text: modelData.name
                                font.pixelSize: 10
                                color: "#222222"
                                wrapMode: Text.WordWrap
                                maximumLineCount: 2
                                elide: Text.ElideRight
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }

                        onClicked: canvasItem.selectCatalogSticker(modelData.index)
                    }

                    FluentButton {
                        objectName: "btnDeleteCustomSticker_" + index
                        visible: canvasItem.stickerCategory === 2
                        anchors.top: parent.top
                        anchors.right: parent.right
                        anchors.margins: 3
                        width: 22
                        height: 22
                        padding: 0
                        z: 2
                        text: "\ue4a6"
                        font.family: phosphorFont.name
                        font.pixelSize: 12
                        ToolTip.visible: hovered
                        ToolTip.text: "Eliminar autocolante"
                        onClicked: canvasItem.removeCustomSticker(modelData.index)
                    }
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
                color: stickerInstanceControls.enabled ? "#222222" : "#596068"
            }
            Item { Layout.fillWidth: true }
            Text {
                id: lblStickerOpacity
                objectName: "lblStickerOpacity"
                text: canvasItem.stickerOpacity + " %"
                font.pixelSize: 12
                color: stickerInstanceControls.enabled ? "#222222" : "#596068"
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
            enabled: canvasItem.stickerBoxActive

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

            FluentButton {
                id: btnStickerRotLeft
                objectName: "btnStickerRotLeft"
                text: "\ue038"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                enabled: canvasItem.stickerBoxActive
                ToolTip.visible: hovered
                ToolTip.text: "Rodar 90 graus para a esquerda"
                onClicked: canvasItem.stickerRotation = canvasItem.stickerRotation - 90
            }

            FluentButton {
                id: btnStickerRotRight
                objectName: "btnStickerRotRight"
                text: "\ue036"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                enabled: canvasItem.stickerBoxActive
                ToolTip.visible: hovered
                ToolTip.text: "Rodar 90 graus para a direita"
                onClicked: canvasItem.stickerRotation = canvasItem.stickerRotation + 90
            }

            FluentButton {
                id: btnStickerFlipH
                objectName: "btnStickerFlipH"
                text: "\ued6a"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                enabled: canvasItem.stickerBoxActive
                highlighted: canvasItem.stickerBoxActive && canvasItem.stickerFlipH
                ToolTip.visible: hovered
                ToolTip.text: "Inverter horizontalmente"
                onClicked: canvasItem.stickerFlipH = !canvasItem.stickerFlipH
            }

            FluentButton {
                id: btnStickerFlipV
                objectName: "btnStickerFlipV"
                text: "\ued6c"
                font.family: phosphorFont.name
                font.pixelSize: 16
                Layout.fillWidth: true
                enabled: canvasItem.stickerBoxActive
                highlighted: canvasItem.stickerBoxActive && canvasItem.stickerFlipV
                ToolTip.visible: hovered
                ToolTip.text: "Inverter verticalmente"
                onClicked: canvasItem.stickerFlipV = !canvasItem.stickerFlipV
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            FluentButton {
                id: btnPanelStickerStamp
                objectName: "btnPanelStickerStamp"
                text: "Carimbo"
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                enabled: canvasItem.stickerBoxActive
                onClicked: canvasItem.stampActiveSticker()
            }

            FluentButton {
                id: btnPanelStickerCommit
                objectName: "btnPanelStickerCommit"
                text: "Confirmar"
                highlighted: true
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                enabled: canvasItem.stickerBoxActive
                onClicked: canvasItem.commitActiveSticker()
            }
        }
    }
}
