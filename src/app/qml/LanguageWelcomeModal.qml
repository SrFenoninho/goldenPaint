import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: languageWelcomeDialog
    objectName: "languageWelcomeDialog"
    anchors.fill: parent
    color: theme.modalScrim
    visible: !canvasItem.languageChosen
    z: 240

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        onWheel: function(wheel) { wheel.accepted = true }
    }

    Rectangle {
        id: languageWelcomeCard
        objectName: "languageWelcomeCard"
        anchors.centerIn: parent
        width: 460
        implicitHeight: Math.max(250, welcomeCol.implicitHeight + 48)
        height: implicitHeight
        color: theme.cardBg
        radius: 8
        border.color: theme.border
        border.width: 1

        ColumnLayout {
            id: welcomeCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 24
            spacing: 16

            RowLayout {
                Layout.fillWidth: true
                spacing: 10

                Image {
                    source: "qrc:/assets/GoldenPaint.png"
                    Layout.preferredWidth: 32
                    Layout.preferredHeight: 32
                    fillMode: Image.PreserveAspectFit
                    smooth: true
                    mipmap: true
                }

                Text {
                    text: i18n.t("welcome.title")
                    font.pixelSize: 18
                    font.bold: true
                    color: theme.textPrimary
                    Layout.fillWidth: true
                }
            }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: i18n.t("welcome.subtitle")
                font.pixelSize: 13
                color: theme.textSecondary
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                FluentButton {
                    id: btnWelcomeLangEn
                    objectName: "btnWelcomeLangEn"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 54
                    highlighted: canvasItem.language === "en"
                    text: "English (" + i18n.t("welcome.enSub") + ")"
                    font.pixelSize: 13
                    font.bold: canvasItem.language === "en"
                    onClicked: canvasItem.language = "en"
                }

                FluentButton {
                    id: btnWelcomeLangPt
                    objectName: "btnWelcomeLangPt"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 54
                    highlighted: canvasItem.language === "pt"
                    text: "Português (Portugal)"
                    font.pixelSize: 13
                    font.bold: canvasItem.language === "pt"
                    onClicked: canvasItem.language = "pt"
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 4

                Item { Layout.fillWidth: true }

                FluentButton {
                    id: btnWelcomeConfirm
                    objectName: "btnWelcomeConfirm"
                    text: i18n.t("welcome.continue")
                    highlighted: true
                    leftPadding: 22
                    rightPadding: 22
                    Layout.preferredHeight: 36
                    onClicked: canvasItem.languageChosen = true
                }
            }
        }
    }
}
