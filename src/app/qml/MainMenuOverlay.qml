import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: menuOverlay
    objectName: "menuOverlay"
    anchors.fill: parent
    color: theme.panelAltBg
    visible: window.menuOpen
    z: 100

    property string activeSection: "saveAs"

    onVisibleChanged: {
        if (visible) {
            activeSection = "saveAs"
        }
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    component MenuNavButton : Button {
        id: navEntry
        property string iconGlyph: ""
        property bool activeEntry: false
        flat: true
        padding: 0
        implicitHeight: 44
        Layout.fillWidth: true
        Layout.preferredHeight: 44

        background: Rectangle {
            color: navEntry.activeEntry ? theme.surfacePressed : (navEntry.hovered ? theme.surfaceHover : "transparent")

            Rectangle {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 4
                color: theme.accentBright
                visible: navEntry.activeEntry
            }
        }

        contentItem: RowLayout {
            spacing: 14

            Item { Layout.preferredWidth: 18 }

            Text {
                text: navEntry.iconGlyph
                font.family: phosphorFont.name
                font.pixelSize: 18
                color: theme.textPrimary
                verticalAlignment: Text.AlignVCenter
            }

            Text {
                text: navEntry.text
                font.pixelSize: 14
                font.bold: navEntry.activeEntry
                color: theme.textPrimary
                verticalAlignment: Text.AlignVCenter
                Layout.fillWidth: true
                elide: Text.ElideRight
            }

            Item { Layout.preferredWidth: 12 }
        }
    }

    Rectangle {
        id: menuPanel
        objectName: "menuPanel"
        width: Math.max(260, Math.round(parent.width * 0.2083))
        height: parent.height
        color: theme.panelAltBg
        anchors.left: parent.left
        anchors.top: parent.top

        Rectangle {
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 1
            color: theme.divider
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.rightMargin: 1
            spacing: 0

            Item {
                Layout.fillWidth: true
                Layout.preferredHeight: 40

                Text {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 18
                    anchors.rightMargin: 16
                    anchors.verticalCenter: parent.verticalCenter
                    text: (canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath.split(/[\\/]/).pop() : i18n.t("app.untitled")) + " - Golden Paint"
                    font.pixelSize: 12
                    color: theme.textPrimary
                    elide: Text.ElideMiddle
                }
            }

            MenuNavButton {
                id: btnMenuBack
                objectName: "btnMenuBack"
                text: i18n.t("menu.back")
                iconGlyph: "\ue058"
                onClicked: window.menuOpen = false
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.leftMargin: 16
                Layout.rightMargin: 16
                Layout.topMargin: 6
                Layout.bottomMargin: 6
                height: 1
                color: theme.divider
            }

            MenuNavButton {
                id: btnMenuNew
                objectName: "btnMenuNew"
                text: i18n.t("menu.new")
                iconGlyph: "\ue236"
                onClicked: window.triggerNew()
            }

            MenuNavButton {
                id: btnMenuOpen
                objectName: "btnMenuOpen"
                text: i18n.t("menu.open")
                iconGlyph: "\ue256"
                onClicked: window.triggerOpen()
            }

            MenuNavButton {
                id: btnMenuInsert
                objectName: "btnMenuInsert"
                text: i18n.t("menu.insert")
                iconGlyph: "\ue2cc"
                onClicked: window.triggerInsert()
            }

            MenuNavButton {
                id: btnMenuSave
                objectName: "btnMenuSave"
                text: i18n.t("menu.save")
                iconGlyph: "\ue248"
                onClicked: window.triggerSave()
            }

            MenuNavButton {
                id: btnMenuSaveAs
                objectName: "btnMenuSaveAs"
                text: i18n.t("menu.saveAs")
                iconGlyph: "\ueaf4"
                activeEntry: menuOverlay.activeSection === "saveAs"
                onClicked: menuOverlay.activeSection = "saveAs"
            }

            MenuNavButton {
                id: btnMenuExport
                objectName: "btnMenuExport"
                text: i18n.t("menu.export")
                iconGlyph: "\ueaf0"
                onClicked: {
                    window.menuOpen = false
                    window.exportDialog.open()
                }
            }

            MenuNavButton {
                id: btnMenuPrint
                objectName: "btnMenuPrint"
                text: i18n.t("menu.print")
                iconGlyph: "\ue3dc"
                onClicked: window.triggerPrint()
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.leftMargin: 16
                Layout.rightMargin: 16
                Layout.topMargin: 6
                Layout.bottomMargin: 6
                height: 1
                color: theme.divider
            }

            MenuNavButton {
                id: btnMenuSettings
                objectName: "btnMenuSettings"
                text: i18n.t("menu.settings")
                iconGlyph: "\ue272"
                onClicked: {
                    window.menuOpen = false
                    window.settingsDialog.open()
                }
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                Layout.leftMargin: 18
                Layout.rightMargin: 16
                Layout.bottomMargin: 16
                spacing: 8

                Rectangle {
                    width: 16
                    height: 16
                    radius: 8
                    color: "transparent"
                    border.color: theme.textSecondary
                    border.width: 1.5

                    Text {
                        anchors.centerIn: parent
                        text: "i"
                        font.pixelSize: 10
                        font.bold: true
                        color: theme.textSecondary
                    }
                }

                Text {
                    text: "Golden Paint v1.0.0 (MIT)"
                    font.pixelSize: 12
                    color: theme.textSecondary
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                }
            }
        }
    }

    Rectangle {
        id: menuRightPane
        objectName: "menuRightPane"
        anchors.left: menuPanel.right
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        color: theme.menuRightBg

        Flickable {
            id: menuRightScroll
            anchors.fill: parent
            contentWidth: width
            contentHeight: menuRightCol.implicitHeight + 80
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            visible: menuOverlay.activeSection === "saveAs"

            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
            }

            ColumnLayout {
                id: menuRightCol
                x: 56
                y: 48
                width: Math.max(0, menuRightScroll.width - 104)
                spacing: 0

            Text {
                text: i18n.t("menu.saveCopyTitle")
                font.pixelSize: 22
                color: theme.headingAccent
            }

            Item { Layout.preferredHeight: 4 }

            Text {
                text: i18n.t("menu.saveCopySub")
                font.pixelSize: 13
                color: theme.textSecondary
            }

            Item { Layout.preferredHeight: 16 }

            RowLayout {
                spacing: 14

                Button {
                    id: btnSaveAsImage
                    objectName: "btnSaveAsImage"
                    text: i18n.t("menu.imageTile")
                    flat: true
                    padding: 8
                    implicitWidth: 112
                    implicitHeight: 112
                    Layout.preferredWidth: 112
                    Layout.preferredHeight: 112
                    onClicked: window.triggerSaveAsImage()

                    background: Rectangle {
                        radius: 4
                        color: btnSaveAsImage.hovered ? theme.surfaceHoverSoft : theme.surfaceBg
                        border.color: btnSaveAsImage.hovered ? theme.accentBright : theme.borderSubtle
                        border.width: 1
                    }

                    contentItem: ColumnLayout {
                        spacing: 8

                        Item { Layout.fillHeight: true }

                        Text {
                            text: "\ue2ca"
                            font.family: phosphorFont.name
                            font.pixelSize: 34
                            color: theme.headingAccent
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Text {
                            text: btnSaveAsImage.text
                            font.pixelSize: 13
                            color: theme.textPrimary
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Item { Layout.fillHeight: true }
                    }
                }

                Button {
                    id: btnSaveAsExport
                    objectName: "btnSaveAsExport"
                    text: i18n.t("menu.exportTile")
                    flat: true
                    padding: 8
                    implicitWidth: 112
                    implicitHeight: 112
                    Layout.preferredWidth: 112
                    Layout.preferredHeight: 112
                    onClicked: {
                        window.menuOpen = false
                        window.exportDialog.open()
                    }

                    background: Rectangle {
                        radius: 4
                        color: btnSaveAsExport.hovered ? theme.surfaceHoverSoft : theme.surfaceBg
                        border.color: btnSaveAsExport.hovered ? theme.accentBright : theme.borderSubtle
                        border.width: 1
                    }

                    contentItem: ColumnLayout {
                        spacing: 8

                        Item { Layout.fillHeight: true }

                        Text {
                            text: "\ueaf0"
                            font.family: phosphorFont.name
                            font.pixelSize: 34
                            color: theme.headingAccent
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Text {
                            text: btnSaveAsExport.text
                            font.pixelSize: 13
                            color: theme.textPrimary
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Item { Layout.fillHeight: true }
                    }
                }
            }

            Item { Layout.preferredHeight: 28 }

            Text {
                text: i18n.t("menu.saveProjectTitle")
                font.pixelSize: 22
                color: theme.headingAccent
            }

            Item { Layout.preferredHeight: 4 }

            Text {
                text: i18n.t("menu.saveProjectSub")
                font.pixelSize: 13
                color: theme.textSecondary
            }

            Item { Layout.preferredHeight: 14 }

            Button {
                id: btnSaveAsProject
                objectName: "btnSaveAsProject"
                text: i18n.t("menu.projectTile")
                flat: true
                padding: 8
                implicitWidth: 112
                implicitHeight: 112
                Layout.preferredWidth: 112
                Layout.preferredHeight: 112
                onClicked: window.triggerSaveAs()

                background: Rectangle {
                    radius: 4
                    color: btnSaveAsProject.hovered ? theme.surfaceHoverSoft : theme.surfaceBg
                    border.color: btnSaveAsProject.hovered ? theme.accentBright : theme.borderSubtle
                    border.width: 1
                }

                contentItem: ColumnLayout {
                    spacing: 8

                    Item { Layout.fillHeight: true }

                    Text {
                        text: "\ue466"
                        font.family: phosphorFont.name
                        font.pixelSize: 34
                        color: theme.headingAccent
                        Layout.alignment: Qt.AlignHCenter
                    }

                    Text {
                        text: btnSaveAsProject.text
                        font.pixelSize: 12
                        color: theme.textPrimary
                        Layout.alignment: Qt.AlignHCenter
                    }

                    Item { Layout.fillHeight: true }
                }
            }

            ColumnLayout {
                id: recentFilesSection
                objectName: "recentFilesSection"
                Layout.fillWidth: true
                Layout.topMargin: 24
                spacing: 8
                visible: canvasItem.recentFiles.length > 0

                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        text: i18n.t("menu.recentFiles")
                        font.pixelSize: 16
                        font.bold: true
                        color: theme.headingAccent
                    }
                    Item { Layout.fillWidth: true }
                    FluentButton {
                        id: btnClearRecentFiles
                        objectName: "btnClearRecentFiles"
                        text: i18n.t("common.clear")
                        font.pixelSize: 11
                        implicitHeight: 28
                        leftPadding: 10
                        rightPadding: 10
                        onClicked: canvasItem.clearRecentFiles()
                    }
                }

                Flickable {
                    id: recentFilesFlickable
                    Layout.fillWidth: true
                    Layout.preferredHeight: Math.min(200, recentFilesCol.implicitHeight)
                    contentWidth: width
                    contentHeight: recentFilesCol.implicitHeight
                    clip: true
                    boundsBehavior: Flickable.StopAtBounds

                    ScrollBar.vertical: ScrollBar {
                        policy: ScrollBar.AsNeeded
                    }

                    ColumnLayout {
                        id: recentFilesCol
                        width: parent.width
                        spacing: 4

                        Repeater {
                            model: canvasItem.recentFiles
                            delegate: Button {
                                id: recentFileBtn
                                objectName: "btnRecentFile_" + index
                                text: modelData.split(/[\\/]/).pop()
                                Layout.fillWidth: true
                                Layout.preferredHeight: 34
                                flat: true
                                leftPadding: 10
                                rightPadding: 10
                                topPadding: 0
                                bottomPadding: 0
                                hoverEnabled: true
                                ToolTip.visible: hovered
                                ToolTip.text: modelData
                                onClicked: window.openSpecificPath(modelData)

                                background: Rectangle {
                                    radius: 4
                                    color: parent.hovered ? theme.surfaceHover : theme.surfaceBg
                                    border.color: theme.borderSubtle
                                    border.width: 1
                                }

                                contentItem: RowLayout {
                                    spacing: 8

                                    Text {
                                        text: modelData.split(/[\\/]/).pop()
                                        font.pixelSize: 12
                                        font.bold: true
                                        color: theme.textPrimary
                                        elide: Text.ElideRight
                                        Layout.maximumWidth: Math.max(120, Math.round(recentFileBtn.width * 0.45))
                                    }

                                    Text {
                                        text: modelData
                                        font.pixelSize: 11
                                        color: theme.textMuted
                                        elide: Text.ElideMiddle
                                        Layout.fillWidth: true
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    }
}
