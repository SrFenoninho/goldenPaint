import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

Flickable {
    id: textPanelLayout
    objectName: "textPanelLayout"
    anchors.fill: parent
    visible: window.activeTab === 3 && !window.showSelectionPanel && !canvasItem.cropActive
    contentWidth: width
    contentHeight: textContent.implicitHeight + 32
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
    }

    ColumnLayout {
        id: textContent
        x: 16
        y: 16
        width: Math.max(0, textPanelLayout.width - 32)
        spacing: 12

    Text {
        text: i18n.t("text.title")
        font.bold: true
        font.pixelSize: 15
        color: theme.textPrimary
    }

    ColumnLayout {
        spacing: 4
        Layout.fillWidth: true

        Text {
            text: i18n.t("text.fontFamily")
            font.pixelSize: 12
            color: theme.textPrimary
        }

        ComboBox {
            id: comboFontFamily
            objectName: "comboFontFamily"
            Layout.preferredWidth: 280
            Layout.preferredHeight: 36
            model: canvasItem.fontFamilies
            currentIndex: Math.max(0, canvasItem.fontFamilies.indexOf(canvasItem.textFontFamily))
            onActivated: function(idx) {
                if (idx >= 0 && idx < canvasItem.fontFamilies.length) {
                    canvasItem.textFontFamily = canvasItem.fontFamilies[idx]
                }
            }
            contentItem: Text {
                leftPadding: 8
                rightPadding: 24
                text: comboFontFamily.displayText
                font: comboFontFamily.font
                color: theme.textPrimary
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
            indicator: Text {
                x: comboFontFamily.width - width - 10
                y: (comboFontFamily.height - height) / 2
                text: "\ue136"
                font.family: phosphorFont.name
                font.pixelSize: 13
                color: theme.textSecondary
            }
            background: Rectangle {
                color: theme.inputBg
                border.color: theme.border
                border.width: 1
                radius: 4
            }
            popup: Popup {
                y: comboFontFamily.height
                width: comboFontFamily.width
                height: Math.min(280, Math.max(40, contentItem.implicitHeight + 2))
                implicitHeight: Math.min(280, Math.max(40, contentItem.implicitHeight + 2))
                padding: 1
                contentItem: ListView {
                    clip: true
                    implicitHeight: contentHeight
                    model: comboFontFamily.popup.visible ? comboFontFamily.delegateModel : null
                    currentIndex: comboFontFamily.highlightedIndex
                    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
                }
                background: Rectangle {
                    color: theme.cardBg
                    border.color: theme.border
                }
            }
            delegate: ItemDelegate {
                width: comboFontFamily.width
                contentItem: Text {
                    text: modelData
                    color: highlighted ? theme.accentText : theme.textPrimary
                    font.family: modelData
                    font.pixelSize: 13
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: highlighted ? theme.accent : "transparent"
                }
                highlighted: comboFontFamily.highlightedIndex === index
            }
        }
    }

    RowLayout {
        spacing: 12
        Layout.fillWidth: true

        ColumnLayout {
            spacing: 4
            Text {
                text: i18n.t("text.fontSize")
                font.pixelSize: 12
                color: theme.textPrimary
            }

            ComboBox {
                id: inputFontSize
                objectName: "inputFontSize"
                Layout.preferredWidth: 80
                Layout.preferredHeight: 36
                editable: true
                model: [8, 9, 10, 11, 12, 14, 16, 18, 20, 24, 28, 36, 48, 72, 96, 144]

                function syncEditText() {
                    var targetStr = canvasItem.textFontSize.toString()
                    var idx = model.indexOf(canvasItem.textFontSize)
                    if (idx >= 0 && currentIndex !== idx) {
                        currentIndex = idx
                    }
                    if (editText !== targetStr) {
                        editText = targetStr
                    }
                }

                function commitSizeText(raw) {
                    var val = parseInt(raw)
                    if (!isNaN(val) && val > 0) {
                        canvasItem.textFontSize = val
                    }
                    syncEditText()
                }

                Component.onCompleted: syncEditText()

                Connections {
                    target: canvasItem
                    function onTextOptionsChanged() {
                        inputFontSize.syncEditText()
                    }
                }

                onActivated: function(idx) {
                    if (idx >= 0 && idx < model.length) {
                        canvasItem.textFontSize = model[idx]
                        syncEditText()
                    }
                }

                onAccepted: commitSizeText(editText)

                contentItem: TextInput {
                    leftPadding: 8
                    rightPadding: 22
                    text: inputFontSize.editText
                    font: inputFontSize.font
                    color: theme.textPrimary
                    selectionColor: theme.accent
                    selectedTextColor: theme.accentText
                    verticalAlignment: Text.AlignVCenter
                    inputMethodHints: Qt.ImhDigitsOnly
                    onTextEdited: inputFontSize.editText = text
                    onEditingFinished: inputFontSize.commitSizeText(text)
                }

                indicator: Text {
                    x: inputFontSize.width - width - 8
                    y: (inputFontSize.height - height) / 2
                    text: "\ue136"
                    font.family: phosphorFont.name
                    font.pixelSize: 12
                    color: theme.textSecondary
                }

                background: Rectangle {
                    color: theme.inputBg
                    border.color: theme.border
                    border.width: 1
                    radius: 4
                }

                popup: Popup {
                    y: inputFontSize.height
                    width: inputFontSize.width
                    implicitHeight: Math.min(220, contentItem.implicitHeight + 2)
                    padding: 1
                    contentItem: ListView {
                        clip: true
                        implicitHeight: contentHeight
                        model: inputFontSize.popup.visible ? inputFontSize.delegateModel : null
                        currentIndex: inputFontSize.highlightedIndex
                        ScrollIndicator.vertical: ScrollIndicator { }
                    }
                    background: Rectangle {
                        color: theme.cardBg
                        border.color: theme.border
                    }
                }

                delegate: ItemDelegate {
                    width: inputFontSize.width
                    contentItem: Text {
                        text: modelData
                        color: highlighted ? theme.accentText : theme.textPrimary
                        font: inputFontSize.font
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle {
                        color: highlighted ? theme.accent : "transparent"
                    }
                    highlighted: inputFontSize.highlightedIndex === index
                }
            }
        }

        ColumnLayout {
            spacing: 4
            Text {
                text: i18n.t("text.style")
                font.pixelSize: 12
                color: theme.textPrimary
            }

            RowLayout {
                spacing: 6

                Rectangle {
                    id: btnTextBold
                    objectName: "btnTextBold"
                    property string text: "\ue5be"
                    width: 36
                    height: 36
                    radius: 4
                    color: canvasItem.textBold ? theme.accent : theme.surfaceBg
                    border.color: canvasItem.textBold ? theme.accentBorder : theme.border
                    border.width: 1

                    Text {
                        anchors.centerIn: parent
                        text: parent.text
                        font.family: phosphorFont.name
                        font.pixelSize: 18
                        color: canvasItem.textBold ? theme.accentText : theme.textPrimary
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: canvasItem.textBold = !canvasItem.textBold
                    }
                }

                Rectangle {
                    id: btnTextItalic
                    objectName: "btnTextItalic"
                    property string text: "\ue5c0"
                    width: 36
                    height: 36
                    radius: 4
                    color: canvasItem.textItalic ? theme.accent : theme.surfaceBg
                    border.color: canvasItem.textItalic ? theme.accentBorder : theme.border
                    border.width: 1

                    Text {
                        anchors.centerIn: parent
                        text: parent.text
                        font.family: phosphorFont.name
                        font.pixelSize: 18
                        color: canvasItem.textItalic ? theme.accentText : theme.textPrimary
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: canvasItem.textItalic = !canvasItem.textItalic
                    }
                }

                Rectangle {
                    id: btnTextUnderline
                    objectName: "btnTextUnderline"
                    property string text: "\ue5c4"
                    width: 36
                    height: 36
                    radius: 4
                    color: canvasItem.textUnderline ? theme.accent : theme.surfaceBg
                    border.color: canvasItem.textUnderline ? theme.accentBorder : theme.border
                    border.width: 1

                    Text {
                        anchors.centerIn: parent
                        text: parent.text
                        font.family: phosphorFont.name
                        font.pixelSize: 18
                        color: canvasItem.textUnderline ? theme.accentText : theme.textPrimary
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: canvasItem.textUnderline = !canvasItem.textUnderline
                    }
                }

                Rectangle {
                    id: btnTextStrike
                    objectName: "btnTextStrike"
                    property string text: "\ue5c2"
                    width: 36
                    height: 36
                    radius: 4
                    color: canvasItem.textStrike ? theme.accent : theme.surfaceBg
                    border.color: canvasItem.textStrike ? theme.accentBorder : theme.border
                    border.width: 1

                    Text {
                        anchors.centerIn: parent
                        text: parent.text
                        font.family: phosphorFont.name
                        font.pixelSize: 18
                        color: canvasItem.textStrike ? theme.accentText : theme.textPrimary
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: canvasItem.textStrike = !canvasItem.textStrike
                    }
                }
            }
        }
    }

    ColumnLayout {
        spacing: 4
        Layout.fillWidth: true

        Text {
            text: i18n.t("text.alignment")
            font.pixelSize: 12
            color: theme.textPrimary
        }

        RowLayout {
            spacing: 6

            Rectangle {
                id: btnAlignLeft
                objectName: "btnAlignLeft"
                property string text: "\ue484"
                width: 36
                height: 36
                radius: 4
                color: canvasItem.textAlignment === 0 ? theme.accent : theme.surfaceBg
                border.color: canvasItem.textAlignment === 0 ? theme.accentBorder : theme.border
                border.width: 1

                Text {
                    anchors.centerIn: parent
                    text: parent.text
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    color: canvasItem.textAlignment === 0 ? theme.accentText : theme.textPrimary
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: canvasItem.textAlignment = 0
                }
            }

            Rectangle {
                id: btnAlignCenter
                objectName: "btnAlignCenter"
                property string text: "\ue480"
                width: 36
                height: 36
                radius: 4
                color: canvasItem.textAlignment === 1 ? theme.accent : theme.surfaceBg
                border.color: canvasItem.textAlignment === 1 ? theme.accentBorder : theme.border
                border.width: 1

                Text {
                    anchors.centerIn: parent
                    text: parent.text
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    color: canvasItem.textAlignment === 1 ? theme.accentText : theme.textPrimary
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: canvasItem.textAlignment = 1
                }
            }

            Rectangle {
                id: btnAlignRight
                objectName: "btnAlignRight"
                property string text: "\ue486"
                width: 36
                height: 36
                radius: 4
                color: canvasItem.textAlignment === 2 ? theme.accent : theme.surfaceBg
                border.color: canvasItem.textAlignment === 2 ? theme.accentBorder : theme.border
                border.width: 1

                Text {
                    anchors.centerIn: parent
                    text: parent.text
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    color: canvasItem.textAlignment === 2 ? theme.accentText : theme.textPrimary
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: canvasItem.textAlignment = 2
                }
            }
        }
    }

    FluentSwitch {
        id: switchTextBg
        objectName: "switchTextBg"
        text: i18n.t("text.opaqueBg")
        checked: canvasItem.textOpaqueBackground
        onToggled: canvasItem.textOpaqueBackground = checked
    }

    RowLayout {
        id: rowTextBgColor
        objectName: "rowTextBgColor"
        Layout.fillWidth: true
        spacing: 8
        visible: canvasItem.textOpaqueBackground

        Text {
            text: i18n.t("text.bgColor")
            font.pixelSize: 12
            color: theme.textPrimary
        }

        Rectangle {
            id: textBgColorSwatch
            objectName: "textBgColorSwatch"
            width: 28
            height: 28
            radius: 3
            color: canvasItem.textBackgroundColor
            border.color: theme.borderStrong
            border.width: 1

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: window.openColorDialogFor("textBg", canvasItem.textBackgroundColor, false)
            }
        }

        FluentButton {
            id: btnTextBgColor
            objectName: "btnTextBgColor"
            text: i18n.t("common.chooseColor")
            Layout.fillWidth: true
            Layout.preferredHeight: 32
            font.pixelSize: 12
            onClicked: window.openColorDialogFor("textBg", canvasItem.textBackgroundColor, false)
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        Text {
            text: i18n.t("text.textColor")
            font.bold: true
            font.pixelSize: 14
            color: theme.textPrimary
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Rectangle {
                id: textActiveColorDisplay
                objectName: "textActiveColorDisplay"
                Layout.fillWidth: true
                height: 38
                color: canvasItem.activeColor
                border.color: theme.borderStrong
                border.width: 1

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: window.openColorDialogFor("active", canvasItem.activeColor, false)
                }
            }

            FluentButton {
                id: btnTextAddColor
                objectName: "btnTextAddColor"
                text: "\ue3d4"
                font.family: phosphorFont.name
                font.pixelSize: 18
                padding: 0
                Layout.preferredWidth: 38
                Layout.preferredHeight: 38
                ToolTip.visible: hovered
                ToolTip.text: i18n.t("common.addCustomColorTip")
                onClicked: window.openColorDialogFor("active", canvasItem.activeColor, true)
            }

            Rectangle {
                id: btnTextEyeDropper
                objectName: "btnTextEyeDropper"
                property string text: "\ue568"
                width: 44
                height: 38
                radius: 4
                color: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool ? theme.accent : theme.surfaceBg
                border.color: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool ? theme.accentBorder : theme.border
                border.width: 1

                Text {
                    anchors.centerIn: parent
                    text: parent.text
                    font.family: phosphorFont.name
                    font.pixelSize: 18
                    color: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool ? theme.accentText : theme.textPrimary
                }

                MouseArea {
                    id: textEyeDropperMa
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        if (canvasItem.currentTool !== GoldenCanvasItem.TextTool &&
                            canvasItem.currentTool !== GoldenCanvasItem.EyeDropperTool) {
                            canvasItem.currentTool = GoldenCanvasItem.TextTool
                        }
                        canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
                    }
                }
                ToolTip.visible: textEyeDropperMa.containsMouse
                ToolTip.text: i18n.t("common.eyedropperTip")
            }
        }

        Grid {
            id: textPaletteGrid
            columns: 6
            spacing: 5

            Repeater {
                id: textPaletteRepeater
                objectName: "textPaletteRepeater"
                model: canvasItem.paletteColors
                delegate: Rectangle {
                    width: 44
                    height: 44
                    radius: 0
                    color: modelData
                    border.color: Qt.colorEqual(canvasItem.activeColor, modelData) ? theme.accentBright : theme.borderStrong
                    border.width: Qt.colorEqual(canvasItem.activeColor, modelData) ? 3 : 1

                    MouseArea {
                        anchors.fill: parent
                        onClicked: canvasItem.activeColor = modelData
                    }
                }
            }
        }
    }
    }
}
