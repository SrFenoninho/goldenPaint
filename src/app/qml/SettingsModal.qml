import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: settingsDialog
    objectName: "settingsDialog"
    anchors.fill: parent
    color: theme.modalScrim
    visible: false
    z: 225

    readonly property var autoSaveIntervals: [0, 30, 60, 120, 300]

    function intervalIndexForSec(sec) {
        for (var i = 0; i < autoSaveIntervals.length; ++i) {
            if (autoSaveIntervals[i] === sec) return i
        }
        return sec <= 0 ? 0 : 2
    }

    function open() {
        inputDefaultWidth.text = canvasItem.defaultCanvasWidth.toString()
        inputDefaultHeight.text = canvasItem.defaultCanvasHeight.toString()
        switchDefaultTransparent.checked = canvasItem.defaultCanvasTransparent
        switchShowPixelGrid.checked = canvasItem.showPixelGridSetting
        comboAutoSaveInterval.currentIndex = intervalIndexForSec(canvasItem.autoSaveIntervalSec)
        visible = true
    }

    function close() {
        visible = false
    }

    function saveAndClose() {
        var w = parseInt(inputDefaultWidth.text)
        var h = parseInt(inputDefaultHeight.text)
        if (!isNaN(w)) canvasItem.defaultCanvasWidth = Math.max(16, Math.min(8192, w))
        if (!isNaN(h)) canvasItem.defaultCanvasHeight = Math.max(16, Math.min(8192, h))
        canvasItem.defaultCanvasTransparent = switchDefaultTransparent.checked
        canvasItem.showPixelGridSetting = switchShowPixelGrid.checked
        var idx = Math.max(0, Math.min(autoSaveIntervals.length - 1, comboAutoSaveInterval.currentIndex))
        canvasItem.autoSaveIntervalSec = autoSaveIntervals[idx]
        close()
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        id: settingsCard
        objectName: "settingsCard"
        anchors.centerIn: parent
        width: 470
        implicitHeight: Math.max(410, settingsCol.implicitHeight + 40)
        height: Math.min(parent.height - 40, implicitHeight)
        color: theme.cardBg
        radius: 6
        border.color: theme.border
        border.width: 1

        ColumnLayout {
            id: settingsCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 20
            spacing: 12

            Text {
                text: i18n.t("settings.title")
                font.pixelSize: 16
                font.bold: true
                color: theme.textPrimary
            }

            Text {
                text: i18n.t("settings.quickTitle")
                font.pixelSize: 13
                font.bold: true
                color: theme.textPrimary
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Text {
                    text: i18n.t("settings.languageLabel")
                    font.pixelSize: 12
                    color: theme.textSecondary
                    Layout.preferredWidth: 82
                }

                FluentButton {
                    id: btnQuickLangEn
                    objectName: "btnQuickLangEn"
                    text: "English"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    highlighted: canvasItem.language === "en"
                    onClicked: {
                        canvasItem.language = "en"
                        canvasItem.languageChosen = true
                    }
                }

                FluentButton {
                    id: btnQuickLangPt
                    objectName: "btnQuickLangPt"
                    text: "Português (PT)"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    highlighted: canvasItem.language === "pt"
                    onClicked: {
                        canvasItem.language = "pt"
                        canvasItem.languageChosen = true
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Text {
                    text: i18n.t("settings.themeLabel")
                    font.pixelSize: 12
                    color: theme.textSecondary
                    Layout.preferredWidth: 82
                }

                FluentButton {
                    id: btnQuickThemeLight
                    objectName: "btnQuickThemeLight"
                    text: i18n.t("settings.themeLight")
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    highlighted: !canvasItem.darkMode
                    onClicked: canvasItem.darkMode = false
                }

                FluentButton {
                    id: btnQuickThemeDark
                    objectName: "btnQuickThemeDark"
                    text: i18n.t("settings.themeDark")
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    highlighted: canvasItem.darkMode
                    onClicked: canvasItem.darkMode = true
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: theme.divider
            }

            Text {
                text: i18n.t("settings.defaultCanvasTitle")
                font.pixelSize: 13
                font.bold: true
                color: theme.textPrimary
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: i18n.t("common.widthPx"); font.pixelSize: 12; color: theme.textPrimary }
                    TextField {
                        id: inputDefaultWidth
                        objectName: "inputDefaultWidth"
                        Layout.fillWidth: true
                        color: theme.textPrimary
                        selectionColor: theme.accent
                        selectedTextColor: theme.accentText
                        background: Rectangle { color: theme.inputBg; border.color: inputDefaultWidth.activeFocus ? theme.accentBright : theme.border; border.width: 1; radius: 4 }
                        inputMethodHints: Qt.ImhDigitsOnly
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: i18n.t("common.heightPx"); font.pixelSize: 12; color: theme.textPrimary }
                    TextField {
                        id: inputDefaultHeight
                        objectName: "inputDefaultHeight"
                        Layout.fillWidth: true
                        color: theme.textPrimary
                        selectionColor: theme.accent
                        selectedTextColor: theme.accentText
                        background: Rectangle { color: theme.inputBg; border.color: inputDefaultHeight.activeFocus ? theme.accentBright : theme.border; border.width: 1; radius: 4 }
                        inputMethodHints: Qt.ImhDigitsOnly
                    }
                }
            }

            FluentSwitch {
                id: switchDefaultTransparent
                objectName: "switchDefaultTransparent"
                text: i18n.t("settings.defaultTransparent")
            }

            FluentSwitch {
                id: switchShowPixelGrid
                objectName: "switchShowPixelGrid"
                text: i18n.t("settings.showPixelGrid")
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 4
                Text { text: i18n.t("settings.autoSaveInterval"); font.pixelSize: 12; color: theme.textPrimary }
                ComboBox {
                    id: comboAutoSaveInterval
                    objectName: "comboAutoSaveInterval"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 34
                    model: i18n.autoSaveLabelsModel
                    contentItem: Text {
                        leftPadding: 8
                        rightPadding: 24
                        text: comboAutoSaveInterval.displayText
                        font: comboAutoSaveInterval.font
                        color: theme.textPrimary
                        verticalAlignment: Text.AlignVCenter
                    }
                    indicator: Text {
                        x: comboAutoSaveInterval.width - width - 10
                        y: (comboAutoSaveInterval.height - height) / 2
                        text: "\ue136"
                        font.family: phosphorFont.name
                        font.pixelSize: 13
                        color: theme.textSecondary
                    }
                    background: Rectangle { color: theme.inputBg; border.color: theme.border; border.width: 1; radius: 4 }
                    popup: Popup {
                        y: comboAutoSaveInterval.height
                        width: comboAutoSaveInterval.width
                        implicitHeight: contentItem.implicitHeight + 2
                        padding: 1
                        contentItem: ListView {
                            clip: true
                            implicitHeight: contentHeight
                            model: comboAutoSaveInterval.popup.visible ? comboAutoSaveInterval.delegateModel : null
                            currentIndex: comboAutoSaveInterval.highlightedIndex
                        }
                        background: Rectangle { color: theme.cardBg; border.color: theme.border }
                    }
                    delegate: ItemDelegate {
                        width: comboAutoSaveInterval.width
                        contentItem: Text {
                            text: modelData
                            color: highlighted ? theme.accentText : theme.textPrimary
                            font: comboAutoSaveInterval.font
                            verticalAlignment: Text.AlignVCenter
                        }
                        background: Rectangle { color: highlighted ? theme.accent : "transparent" }
                        highlighted: comboAutoSaveInterval.highlightedIndex === index
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 6
                spacing: 10

                FluentButton {
                    id: btnResetSettings
                    objectName: "btnResetSettings"
                    text: i18n.t("settings.resetDefaults")
                    leftPadding: 12
                    rightPadding: 12
                    onClicked: {
                        inputDefaultWidth.text = "800"
                        inputDefaultHeight.text = "600"
                        switchDefaultTransparent.checked = false
                        switchShowPixelGrid.checked = true
                        comboAutoSaveInterval.currentIndex = settingsDialog.intervalIndexForSec(60)
                    }
                }

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnCancelSettings
                    objectName: "btnCancelSettings"
                    text: i18n.t("common.cancel")
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: settingsDialog.close()
                }

                FluentButton {
                    id: btnSaveSettings
                    objectName: "btnSaveSettings"
                    text: i18n.t("common.save")
                    highlighted: true
                    leftPadding: 14
                    rightPadding: 14
                    onClicked: settingsDialog.saveAndClose()
                }
            }
        }
    }
}
