import QtQuick
import QtQuick.Controls
import GoldenPaint

ApplicationWindow {
    id: window
    visible: true
    width: 1024
    height: 768
    title: "golden_paint"
    color: "#e8e8e8"

    Shortcut {
        sequences: ["Ctrl+Z"]
        onActivated: canvasItem.undo()
    }

    Shortcut {
        sequences: ["Ctrl+Y", "Ctrl+Shift+Z"]
        onActivated: canvasItem.redo()
    }

    ScrollView {
        anchors.fill: parent
        contentWidth: canvasContainer.width + 40
        contentHeight: canvasContainer.height + 40

        Item {
            id: canvasContainer
            width: canvasItem.width
            height: canvasItem.height
            anchors.centerIn: parent

            Rectangle {
                anchors.fill: parent
                color: "white"
                border.color: "#c0c0c0"
                border.width: 1
            }

            GoldenCanvasItem {
                id: canvasItem
                objectName: "canvasItem"
                anchors.fill: parent

                MouseArea {
                    anchors.fill: parent
                    preventStealing: true

                    onPressed: function(mouse) {
                        canvasItem.startStroke(Math.round(mouse.x), Math.round(mouse.y))
                    }

                    onPositionChanged: function(mouse) {
                        if (mouse.buttons & Qt.LeftButton) {
                            canvasItem.continueStroke(Math.round(mouse.x), Math.round(mouse.y))
                        }
                    }

                    onReleased: function() {
                        canvasItem.endStroke()
                    }
                }
            }
        }
    }
}
