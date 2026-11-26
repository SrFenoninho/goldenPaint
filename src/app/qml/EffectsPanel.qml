import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

Flickable {
    id: effectsPanel
    objectName: "effectsPanel"
    visible: window.activeTab === 6 && !window.showSelectionPanel && !canvasItem.cropActive
    anchors.fill: parent
    contentWidth: width
    contentHeight: effectsContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    ColumnLayout {
        id: effectsContent
        x: 16
        y: 16
        width: Math.max(0, effectsPanel.width - 32)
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
                    Layout.preferredWidth: 1
                    Layout.minimumWidth: 0
                    Layout.preferredHeight: 74
                    padding: 4
                    hoverEnabled: true
                    highlighted: canvasItem.effectPreset === modelData.index
                    ToolTip.visible: hovered
                    ToolTip.text: modelData.name

                    background: Rectangle {
                        radius: 4
                        color: canvasItem.effectPreset === modelData.index ? "#DCEBFA" : (parent.hovered ? "#EAECEF" : "#FFFFFF")
                        border.color: canvasItem.effectPreset === modelData.index ? "#0067B8" : "#CCCCCC"
                        border.width: canvasItem.effectPreset === modelData.index ? 2 : 1
                    }

                    contentItem: ColumnLayout {
                        spacing: 3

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
                            font.pixelSize: 10
                            font.bold: canvasItem.effectPreset === modelData.index
                            color: "#222222"
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                            Layout.minimumWidth: 0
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
            id: effectIntensitySection
            objectName: "effectIntensitySection"
            Layout.fillWidth: true
            spacing: 8
            enabled: canvasItem.effectPreset !== 0

            RowLayout {
                Layout.fillWidth: true
                Text {
                    text: "Intensidade"
                    font.bold: true
                    font.pixelSize: 13
                    color: effectIntensitySection.enabled ? "#222222" : "#596068"
                }
                Item { Layout.fillWidth: true }
                Text {
                    id: lblEffectIntensity
                    objectName: "lblEffectIntensity"
                    text: canvasItem.effectIntensity + " %"
                    font.pixelSize: 12
                    color: effectIntensitySection.enabled ? "#222222" : "#596068"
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
                enabled: canvasItem.effectPreset !== 0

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

            FluentButton {
                id: btnResetEffect
                objectName: "btnResetEffect"
                text: "Repor"
                enabled: canvasItem.effectPreset !== 0
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                implicitHeight: 36
                onClicked: canvasItem.resetEffectPreview()
            }

            FluentButton {
                id: btnApplyEffect
                objectName: "btnApplyEffect"
                text: "Aplicar"
                highlighted: true
                enabled: canvasItem.effectPreset !== 0 && canvasItem.effectIntensity > 0 && !canvasItem.activeLayerHidden
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.preferredHeight: 36
                implicitHeight: 36
                onClicked: canvasItem.applyActiveEffect()
            }
        }
    }
}
