import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: layersPanelLayout
    objectName: "layersPanelLayout"
    anchors.fill: parent
    anchors.margins: 16
    spacing: 10
    visible: window.activeTab === 2 && !window.showSelectionPanel && !canvasItem.cropActive

    Text {
        text: "Camadas"
        font.bold: true
        font.pixelSize: 15
        color: "#222222"
    }

    // Bloco superior de propriedades da camada ativa
    ColumnLayout {
        Layout.fillWidth: true
        spacing: 6

        Text {
            text: "Modo de mistura"
            font.pixelSize: 12
            color: "#222222"
        }

        ComboBox {
            id: layerBlendModeCombo
            objectName: "layerBlendModeCombo"
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            model: ["Normal", "Multiplicar", "Ecrã", "Sobrepor", "Escurecer", "Clarear", "Diferença"]
            currentIndex: canvasItem.activeLayerBlendMode
            onActivated: function(index) {
                canvasItem.activeLayerBlendMode = index
            }
            contentItem: Text {
                leftPadding: 8
                text: layerBlendModeCombo.displayText
                font: layerBlendModeCombo.font
                color: "#222222"
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
            background: Rectangle {
                color: "#FFFFFF"
                border.color: "#CCCCCC"
                border.width: 1
                radius: 4
            }
            popup: Popup {
                y: layerBlendModeCombo.height
                width: layerBlendModeCombo.width
                implicitHeight: contentItem.implicitHeight
                padding: 1
                contentItem: ListView {
                    clip: true
                    implicitHeight: contentHeight
                    model: layerBlendModeCombo.popup.visible ? layerBlendModeCombo.delegateModel : null
                    currentIndex: layerBlendModeCombo.highlightedIndex
                    ScrollIndicator.vertical: ScrollIndicator { }
                }
                background: Rectangle {
                    color: "#FFFFFF"
                    border.color: "#CCCCCC"
                }
            }
            delegate: ItemDelegate {
                width: layerBlendModeCombo.width
                contentItem: Text {
                    text: modelData
                    color: highlighted ? "#FFFFFF" : "#222222"
                    font: layerBlendModeCombo.font
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: highlighted ? "#0067B8" : "transparent"
                }
                highlighted: layerBlendModeCombo.highlightedIndex === index
            }
        }

        Text {
            text: "Opacidade: " + canvasItem.activeLayerOpacity + " %"
            font.pixelSize: 12
            color: "#222222"
        }

        FluentSlider {
            id: layerOpacitySlider
            objectName: "layerOpacitySlider"
            Layout.fillWidth: true
            from: 0
            to: 100
            stepSize: 1
            live: true

            onMoved: {
                if (pressed) {
                    canvasItem.previewActiveLayerOpacity(Math.round(value))
                } else {
                    canvasItem.activeLayerOpacity = Math.round(value)
                }
            }
            onValueChanged: {
                if (pressed) {
                    canvasItem.previewActiveLayerOpacity(Math.round(value))
                }
            }
            onPressedChanged: {
                if (!pressed) {
                    canvasItem.commitActiveLayerOpacity()
                }
            }

            Binding {
                target: layerOpacitySlider
                property: "value"
                value: canvasItem.activeLayerOpacity
                when: !layerOpacitySlider.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }
        }
    }

    Rectangle {
        Layout.fillWidth: true
        height: 1
        color: "#D0D3D4"
    }

    ListView {
        id: layersListView
        objectName: "layersListView"
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        spacing: 4
        model: canvasItem.layersList

        ScrollBar.vertical: ScrollBar {
            id: layersScrollBar
            objectName: "layersScrollBar"
            policy: ScrollBar.AsNeeded
        }

        delegate: Rectangle {
            id: layerDelegateItem
            objectName: "layerItem_" + modelData.index
            width: Math.max(0, layersListView.width - (layersScrollBar.size < 1.0 ? 12 : 0))
            height: 60
            radius: 4
            color: modelData.isActive ? "#D8E6F3" : "#FFFFFF"
            border.color: modelData.isActive ? "#0067B8" : "#E0E0E0"
            border.width: 1

            property bool isEditingName: false

            Rectangle {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 4
                radius: 2
                color: "#0067B8"
                visible: modelData.isActive
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                spacing: 8

                FluentButton {
                    id: btnLayerVisibility
                    objectName: "btnLayerVisibility"
                    Layout.preferredWidth: 32
                    Layout.preferredHeight: 32
                    padding: 0
                    text: modelData.visible ? "\ue220" : "\ue224"
                    font.family: phosphorFont.name
                    font.pixelSize: 16
                    ToolTip.visible: hovered
                    ToolTip.text: modelData.visible ? "Ocultar camada" : "Mostrar camada"
                    onClicked: {
                        canvasItem.toggleLayerVisibility(modelData.index)
                    }
                }

                Rectangle {
                    id: layerThumbRect
                    objectName: "layerThumb_" + modelData.index
                    Layout.preferredWidth: 48
                    Layout.preferredHeight: 48
                    color: "#F4F6F8"
                    border.color: modelData.isActive ? "#0067B8" : "#B8BFC8"
                    border.width: 1
                    radius: 2
                    clip: true

                    Image {
                        anchors.fill: parent
                        anchors.margins: 1
                        source: modelData.thumbnailUrl
                        fillMode: Image.PreserveAspectFit
                        opacity: modelData.visible ? 1.0 : 0.4
                        cache: false
                    }

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: canvasItem.selectLayer(modelData.index)
                    }
                }

                // Nome da camada com edição em linha por duplo clique
                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    Text {
                        id: layerNameLabel
                        objectName: "layerNameLabel"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        text: modelData.name
                        font.pixelSize: 13
                        font.bold: modelData.isActive
                        color: modelData.visible ? "#222222" : "#888888"
                        elide: Text.ElideRight
                        visible: !layerDelegateItem.isEditingName
                    }

                    TextField {
                        id: layerNameInput
                        objectName: "layerNameInput"
                        anchors.fill: parent
                        anchors.margins: 4
                        verticalAlignment: TextInput.AlignVCenter
                        text: modelData.name
                        visible: layerDelegateItem.isEditingName
                        focus: layerDelegateItem.isEditingName

                        function cancelRename() {
                            if (!layerDelegateItem.isEditingName) return
                            layerNameInput.text = modelData.name
                            layerDelegateItem.isEditingName = false
                        }

                        function commitRename() {
                            if (!layerDelegateItem.isEditingName) return
                            var trimmed = text.trim()
                            if (trimmed.length > 0 && trimmed !== modelData.name) {
                                canvasItem.renameLayer(modelData.index, trimmed)
                            } else {
                                layerNameInput.text = modelData.name
                            }
                            layerDelegateItem.isEditingName = false
                        }

                        Keys.onEscapePressed: function(event) {
                            cancelRename()
                            event.accepted = true
                        }
                        Keys.onReturnPressed: function(event) {
                            commitRename()
                            event.accepted = true
                        }
                        Keys.onEnterPressed: function(event) {
                            commitRename()
                            event.accepted = true
                        }
                        onAccepted: {
                            commitRename()
                        }
                        onActiveFocusChanged: {
                            if (!activeFocus && layerDelegateItem.isEditingName) {
                                commitRename()
                            }
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        enabled: !layerDelegateItem.isEditingName
                        onClicked: {
                            canvasItem.selectLayer(modelData.index)
                        }
                        onDoubleClicked: {
                            layerDelegateItem.isEditingName = true
                            layerNameInput.text = modelData.name
                            layerNameInput.forceActiveFocus()
                            layerNameInput.selectAll()
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        Layout.fillWidth: true
        height: 1
        color: "#D0D3D4"
    }

    RowLayout {
        Layout.fillWidth: true
        Layout.preferredHeight: 50
        spacing: 6

        FluentButton {
            id: btnAddLayer
            objectName: "btnAddLayer"
            Layout.preferredWidth: 38
            Layout.preferredHeight: 36
            padding: 0
            text: "\ue3d4"
            font.family: phosphorFont.name
            font.pixelSize: 16
            ToolTip.visible: hovered
            ToolTip.text: "Nova camada"
            onClicked: canvasItem.addLayer()
        }

        FluentButton {
            id: btnMoveLayerUp
            objectName: "btnMoveLayerUp"
            Layout.preferredWidth: 38
            Layout.preferredHeight: 36
            padding: 0
            text: "\ue13c"
            font.family: phosphorFont.name
            font.pixelSize: 16
            enabled: canvasItem.activeLayerIndex < canvasItem.layerCount - 1
            ToolTip.visible: hovered
            ToolTip.text: "Subir camada"
            onClicked: canvasItem.moveActiveLayerUp()
        }

        FluentButton {
            id: btnMoveLayerDown
            objectName: "btnMoveLayerDown"
            Layout.preferredWidth: 38
            Layout.preferredHeight: 36
            padding: 0
            text: "\ue136"
            font.family: phosphorFont.name
            font.pixelSize: 16
            enabled: canvasItem.activeLayerIndex > 0
            ToolTip.visible: hovered
            ToolTip.text: "Descer camada"
            onClicked: canvasItem.moveActiveLayerDown()
        }

        FluentButton {
            id: btnDuplicateLayer
            objectName: "btnDuplicateLayer"
            Layout.preferredWidth: 38
            Layout.preferredHeight: 36
            padding: 0
            text: "\ue1ca"
            font.family: phosphorFont.name
            font.pixelSize: 16
            ToolTip.visible: hovered
            ToolTip.text: "Duplicar camada"
            onClicked: canvasItem.duplicateActiveLayer()
        }

        FluentButton {
            id: btnMergeLayerDown
            objectName: "btnMergeLayerDown"
            Layout.preferredWidth: 38
            Layout.preferredHeight: 36
            padding: 0
            text: "\ue05c"
            font.family: phosphorFont.name
            font.pixelSize: 16
            enabled: canvasItem.activeLayerIndex > 0
            ToolTip.visible: hovered
            ToolTip.text: "Fundir com camada abaixo"
            onClicked: canvasItem.mergeActiveDown()
        }

        FluentButton {
            id: btnDeleteLayer
            objectName: "btnDeleteLayer"
            Layout.preferredWidth: 38
            Layout.preferredHeight: 36
            padding: 0
            text: "\ue4a6"
            font.family: phosphorFont.name
            font.pixelSize: 16
            ToolTip.visible: hovered
            ToolTip.text: "Eliminar camada"
            enabled: canvasItem.layerCount > 1
            onClicked: canvasItem.removeActiveLayer()
        }
    }
}
