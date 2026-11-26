import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ColumnLayout {
    id: effectsPanel
    objectName: "effectsPanel"
    visible: window.activeTab === 6 && !canvasItem.hasSelection && !canvasItem.cropActive
    anchors.fill: parent
    anchors.margins: 12
    spacing: 12

    Text {
        text: "Efeitos e filtros de cor"
        font.bold: true
        font.pixelSize: 15
        color: "#222222"
    }

    GridLayout {
        id: effectsGrid
        objectName: "effectsGrid"
        Layout.fillWidth: true
        columns: 4
        columnSpacing: 6
        rowSpacing: 8

        Repeater {
            id: effectsRepeater
            model: canvasItem.effectPresetsList

            Button {
                objectName: "btnEffectPreset" + index
                text: modelData.name
                Layout.fillWidth: true
                Layout.preferredHeight: 68
                padding: 3
                highlighted: canvasItem.effectPreset === modelData.index
                ToolTip.visible: hovered
                ToolTip.text: modelData.name

                background: Rectangle {
                    radius: 4
                    color: canvasItem.effectPreset === modelData.index ? "#DCEBFA" : (parent.hovered ? "#EAECEF" : "#FFFFFF")
                    border.color: canvasItem.effectPreset === modelData.index ? "#0078D7" : "#CCCCCC"
                    border.width: canvasItem.effectPreset === modelData.index ? 2 : 1
                }

                contentItem: ColumnLayout {
                    spacing: 2

                    Image {
                        Layout.preferredWidth: 42
                        Layout.preferredHeight: 42
                        Layout.alignment: Qt.AlignHCenter
                        source: modelData.previewUrl
                        fillMode: Image.PreserveAspectFit
                        cache: false
                    }

                    Text {
                        text: modelData.name
                        font.pixelSize: 9
                        font.bold: canvasItem.effectPreset === modelData.index
                        color: "#222222"
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                    }
                }

                onClicked: canvasItem.effectPreset = modelData.index
            }
        }
    }

    Rectangle {
        Layout.fillWidth: true
        height: 1
        color: "#CCCCCC"
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 8

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "Intensidade"
                font.bold: true
                font.pixelSize: 13
                color: "#222222"
            }
            Item { Layout.fillWidth: true }
            Text {
                id: lblEffectIntensity
                objectName: "lblEffectIntensity"
                text: canvasItem.effectIntensity + " %"
                font.pixelSize: 12
                color: "#222222"
            }
        }

        FluentSlider {
            id: sliderEffectIntensity
            objectName: "sliderEffectIntensity"
            Layout.fillWidth: true
            from: 0
            to: 100
            stepSize: 1
            live: true

            function applyValue() {
                canvasItem.effectIntensity = Math.round(value)
            }

            onMoved: applyValue()
            onValueChanged: {
                if (pressed) {
                    applyValue()
                }
            }

            Binding {
                target: sliderEffectIntensity
                property: "value"
                value: canvasItem.effectIntensity
                when: !sliderEffectIntensity.pressed
                restoreMode: Binding.RestoreBindingOrValue
            }
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        Button {
            id: btnResetEffect
            objectName: "btnResetEffect"
            text: "Repor"
            enabled: canvasItem.effectPreset !== 0
            Layout.fillWidth: true
            onClicked: canvasItem.resetEffectPreview()
        }

        Button {
            id: btnApplyEffect
            objectName: "btnApplyEffect"
            text: "Aplicar"
            highlighted: true
            enabled: canvasItem.effectPreset !== 0 && canvasItem.effectIntensity > 0 && !canvasItem.activeLayerHidden
            Layout.fillWidth: true
            onClicked: canvasItem.applyActiveEffect()

            background: Rectangle {
                radius: 4
                color: !btnApplyEffect.enabled ? "#D8DDE3" : (btnApplyEffect.down ? "#005A9E" : "#0067B8")
                border.color: !btnApplyEffect.enabled ? "#BFC6CE" : "#005A9E"
                border.width: 1
            }

            contentItem: Text {
                text: btnApplyEffect.text
                font: btnApplyEffect.font
                color: btnApplyEffect.enabled ? "#FFFFFF" : "#4F565E"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }

    Item { Layout.fillHeight: true }
}
