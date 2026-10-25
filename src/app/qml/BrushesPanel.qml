import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import GoldenPaint 1.0

ColumnLayout {
    id: brushesPanelLayout
    objectName: "brushesPanelLayout"
    anchors.fill: parent
    anchors.margins: 18
    spacing: 12
    visible: window.activeTab === 0

    property alias btnToolMarker: btnMarker
    property alias btnToolCalligraphy: btnCalligraphy
    property alias btnToolOilBrush: btnOil
    property alias btnToolWatercolor: btnWater
    property alias btnToolPixelPen: btnPixel
    property alias btnToolGraphitePencil: btnPencil
    property alias btnToolEraser: btnErase
    property alias btnToolCrayon: btnWax
    property alias btnToolSprayCan: btnSpray
    property alias btnToolFill: btnBucket
    property alias btnToolBrush: btnMarker

    Text {
        text: "Ferramentas de arte"
        font.bold: true
        font.pixelSize: 15
        color: "#222222"
    }

    // Grelha de dez ferramentas (2 linhas horizontais de 5 colunas cada)
    Grid {
        id: toolsGrid
        objectName: "toolsGrid"
        columns: 5
        rowSpacing: 8
        columnSpacing: 8
        Layout.alignment: Qt.AlignHCenter

        // 1. Caneta de marcador
        Rectangle {
            id: btnMarker
            objectName: "btnToolMarker"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.MarkerTool || canvasItem.currentTool === GoldenCanvasItem.BrushTool
            color: isActive ? "#FFFFFF" : (maMarker.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.strokeStyle = "#333333";
                    ctx.lineWidth = 4;
                    ctx.lineCap = "square";
                    ctx.beginPath();
                    ctx.moveTo(8, 24);
                    ctx.lineTo(24, 8);
                    ctx.stroke();
                }
            }

            MouseArea {
                id: maMarker
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.MarkerTool
            }
            ToolTip.visible: maMarker.containsMouse
            ToolTip.text: "Caneta de marcador"
            ToolTip.delay: 400
        }

        // 2. Caneta de caligrafia
        Rectangle {
            id: btnCalligraphy
            objectName: "btnToolCalligraphy"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.CalligraphyTool
            color: isActive ? "#FFFFFF" : (maCal.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#333333";
                    ctx.beginPath();
                    ctx.moveTo(10, 24);
                    ctx.lineTo(16, 26);
                    ctx.lineTo(24, 10);
                    ctx.lineTo(18, 8);
                    ctx.closePath();
                    ctx.fill();
                }
            }

            MouseArea {
                id: maCal
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.CalligraphyTool
            }
            ToolTip.visible: maCal.containsMouse
            ToolTip.text: "Caneta de caligrafia"
            ToolTip.delay: 400
        }

        // 3. Pincel a óleo
        Rectangle {
            id: btnOil
            objectName: "btnToolOilBrush"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.OilBrushTool
            color: isActive ? "#FFFFFF" : (maOil.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#8D6E63";
                    ctx.fillRect(13, 16, 6, 12);
                    ctx.fillStyle = "#4E342E";
                    ctx.beginPath();
                    ctx.moveTo(11, 16);
                    ctx.lineTo(21, 16);
                    ctx.lineTo(18, 6);
                    ctx.lineTo(14, 6);
                    ctx.closePath();
                    ctx.fill();
                }
            }

            MouseArea {
                id: maOil
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.OilBrushTool
            }
            ToolTip.visible: maOil.containsMouse
            ToolTip.text: "Pincel a óleo"
            ToolTip.delay: 400
        }

        // 4. Aguarela
        Rectangle {
            id: btnWater
            objectName: "btnToolWatercolor"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.WatercolorTool
            color: isActive ? "#FFFFFF" : (maWater.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#0288D1";
                    ctx.beginPath();
                    ctx.arc(16, 16, 9, 0, 2 * Math.PI);
                    ctx.fill();
                    ctx.fillStyle = "#B3E5FC";
                    ctx.beginPath();
                    ctx.arc(16, 16, 5, 0, 2 * Math.PI);
                    ctx.fill();
                }
            }

            MouseArea {
                id: maWater
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.WatercolorTool
            }
            ToolTip.visible: maWater.containsMouse
            ToolTip.text: "Aguarela"
            ToolTip.delay: 400
        }

        // 5. Caneta de píxel
        Rectangle {
            id: btnPixel
            objectName: "btnToolPixelPen"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.PixelPenTool
            color: isActive ? "#FFFFFF" : (maPixel.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#333333";
                    ctx.fillRect(8, 8, 4, 4);
                    ctx.fillRect(14, 14, 4, 4);
                    ctx.fillRect(20, 20, 4, 4);
                }
            }

            MouseArea {
                id: maPixel
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.PixelPenTool
            }
            ToolTip.visible: maPixel.containsMouse
            ToolTip.text: "Caneta de píxel"
            ToolTip.delay: 400
        }

        // 6. Lápis de grafite
        Rectangle {
            id: btnPencil
            objectName: "btnToolGraphitePencil"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.GraphitePencilTool
            color: isActive ? "#FFFFFF" : (maPencil.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#FFA000";
                    ctx.fillRect(13, 6, 6, 16);
                    ctx.fillStyle = "#212121";
                    ctx.beginPath();
                    ctx.moveTo(13, 22);
                    ctx.lineTo(19, 22);
                    ctx.lineTo(16, 28);
                    ctx.closePath();
                    ctx.fill();
                }
            }

            MouseArea {
                id: maPencil
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.GraphitePencilTool
            }
            ToolTip.visible: maPencil.containsMouse
            ToolTip.text: "Lápis de grafite"
            ToolTip.delay: 400
        }

        // 7. Borracha
        Rectangle {
            id: btnErase
            objectName: "btnToolEraser"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.EraserTool
            color: isActive ? "#FFFFFF" : (maErase.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#E91E63";
                    ctx.fillRect(8, 10, 16, 7);
                    ctx.fillStyle = "#EEEEEE";
                    ctx.fillRect(8, 17, 16, 7);
                }
            }

            MouseArea {
                id: maErase
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.EraserTool
            }
            ToolTip.visible: maErase.containsMouse
            ToolTip.text: "Borracha"
            ToolTip.delay: 400
        }

        // 8. Giz de cera
        Rectangle {
            id: btnWax
            objectName: "btnToolCrayon"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.CrayonTool
            color: isActive ? "#FFFFFF" : (maWax.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#4CAF50";
                    ctx.fillRect(12, 10, 8, 14);
                    ctx.beginPath();
                    ctx.moveTo(12, 10);
                    ctx.lineTo(20, 10);
                    ctx.lineTo(16, 5);
                    ctx.closePath();
                    ctx.fill();
                }
            }

            MouseArea {
                id: maWax
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.CrayonTool
            }
            ToolTip.visible: maWax.containsMouse
            ToolTip.text: "Giz de cera"
            ToolTip.delay: 400
        }

        // 9. Aerógrafo
        Rectangle {
            id: btnSpray
            objectName: "btnToolSprayCan"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.SprayCanTool
            color: isActive ? "#FFFFFF" : (maSpray.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#78909C";
                    ctx.fillRect(8, 14, 10, 14);
                    ctx.fillStyle = "#37474F";
                    ctx.fillRect(11, 10, 4, 4);
                    // Gotas dispersas
                    ctx.fillStyle = "#009688";
                    ctx.fillRect(22, 9, 2, 2);
                    ctx.fillRect(26, 12, 2, 2);
                    ctx.fillRect(23, 17, 2, 2);
                }
            }

            MouseArea {
                id: maSpray
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.SprayCanTool
            }
            ToolTip.visible: maSpray.containsMouse
            ToolTip.text: "Aerógrafo"
            ToolTip.delay: 400
        }

        // 10. Balde de preenchimento
        Rectangle {
            id: btnBucket
            objectName: "btnToolFill"
            width: 50; height: 50; radius: 4
            property bool isActive: canvasItem.currentTool === GoldenCanvasItem.FloodFillTool
            color: isActive ? "#FFFFFF" : (maBucket.containsMouse ? "#E2E5E8" : "#ECEFF1")
            border.color: isActive ? "#0078D7" : "#CCCCCC"
            border.width: isActive ? 2 : 1

            Canvas {
                anchors.centerIn: parent
                width: 32; height: 32
                onPaint: {
                    var ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);
                    ctx.fillStyle = "#1565C0";
                    ctx.beginPath();
                    ctx.moveTo(9, 11);
                    ctx.lineTo(21, 11);
                    ctx.lineTo(18, 24);
                    ctx.lineTo(12, 24);
                    ctx.closePath();
                    ctx.fill();
                    // Gota a verter
                    ctx.fillStyle = "#42A5F5";
                    ctx.beginPath();
                    ctx.arc(24, 21, 3, 0, 2 * Math.PI);
                    ctx.fill();
                }
            }

            MouseArea {
                id: maBucket
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: canvasItem.currentTool = GoldenCanvasItem.FloodFillTool
            }
            ToolTip.visible: maBucket.containsMouse
            ToolTip.text: "Balde de preenchimento"
            ToolTip.delay: 400
        }
    }

    // Controlos de afinação do traço
    ColumnLayout {
        Layout.fillWidth: true
        spacing: 8
        visible: canvasItem.currentTool !== GoldenCanvasItem.FloodFillTool && canvasItem.currentTool !== GoldenCanvasItem.EyeDropperTool

        // Deslizador de Espessura
        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "Espessura"
                font.pixelSize: 13
                color: "#333333"
            }
            Item { Layout.fillWidth: true }
            Text {
                text: (canvasItem.currentTool === GoldenCanvasItem.EraserTool ? canvasItem.eraserSize : canvasItem.brushSize) + " px"
                font.pixelSize: 13
                font.bold: true
                color: "#333333"
            }
        }

        Slider {
            id: sliderSize
            objectName: "sliderSize"
            Layout.fillWidth: true
            from: 1
            to: 100
            value: canvasItem.currentTool === GoldenCanvasItem.EraserTool ? canvasItem.eraserSize : canvasItem.brushSize
            onMoved: {
                if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                    canvasItem.eraserSize = Math.round(value);
                } else {
                    canvasItem.brushSize = Math.round(value);
                }
            }
        }

        // Deslizador de Opacidade (visível em ferramentas de pintura com cor)
        RowLayout {
            Layout.fillWidth: true
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
            Text {
                text: "Opacidade"
                font.pixelSize: 13
                color: "#333333"
            }
            Item { Layout.fillWidth: true }
            Text {
                text: canvasItem.brushOpacity + " %"
                font.pixelSize: 13
                font.bold: true
                color: "#333333"
            }
        }

        Slider {
            id: sliderOpacity
            objectName: "sliderOpacity"
            Layout.fillWidth: true
            from: 0
            to: 100
            value: canvasItem.brushOpacity
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
            onMoved: canvasItem.brushOpacity = Math.round(value)
        }

        // Menu suspenso de Acabamento
        Text {
            text: "Acabamento"
            font.pixelSize: 13
            color: "#333333"
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
        }

        ComboBox {
            id: comboFinish
            objectName: "comboFinish"
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            model: ["Mate", "Brilhante", "Metal baço", "Metal polido"]
            currentIndex: 0
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
        }
    }

    // Área de cor (oculta na borracha)
    ColumnLayout {
        id: colorSection
        objectName: "colorSection"
        Layout.fillWidth: true
        spacing: 10

        Text {
            text: "Cor ativa"
            font.bold: true
            font.pixelSize: 14
            color: "#222222"
            visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
        }

        RowLayout {
            spacing: 12

            Rectangle {
                id: activeColorDisplay
                objectName: "activeColorDisplay"
                width: 44
                height: 44
                color: canvasItem.activeColor
                border.color: "#888888"
                border.width: 2
                radius: 4
                visible: canvasItem.currentTool !== GoldenCanvasItem.EraserTool
            }

            Button {
                id: btnToolEyeDropper
                objectName: "btnToolEyeDropper"
                width: 44
                height: 44
                text: "Pipeta"
                highlighted: canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool
                onClicked: canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
            }
        }

        Text {
            text: "Paleta"
            font.pixelSize: 13
            color: "#333333"
        }

        // Matriz de 18 amostras quadradas em 3 linhas e 6 colunas (44x44 px, passo regular)
        Grid {
            id: paletteGrid
            objectName: "paletteGrid"
            columns: 6
            columnSpacing: 1
            rowSpacing: 1

            Repeater {
                id: paletteRepeater
                objectName: "paletteRepeater"
                model: canvasItem.paletteColors

                delegate: Rectangle {
                    objectName: "paletteSwatch_" + index
                    width: 44
                    height: 44
                    color: modelData
                    border.color: canvasItem.activeColor === modelData ? "#0078d7" : "#aaaaaa"
                    border.width: canvasItem.activeColor === modelData ? 3 : 1
                    radius: 22

                    MouseArea {
                        objectName: "paletteMouseArea_" + index
                        anchors.fill: parent
                        onClicked: canvasItem.activeColor = modelData
                    }
                }
            }
        }

        Button {
            id: btnAddColor
            objectName: "btnAddColor"
            width: 44
            height: 44
            text: "+"
            onClicked: colorDialog.open(canvasItem.activeColor)
        }
    }

    Item { Layout.fillHeight: true }
}
