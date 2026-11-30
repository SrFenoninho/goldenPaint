import QtQuick

Canvas {
    id: iconCanvas
    property int shapeType: 0
    property color strokeColor: "#222222"

    width: 20
    height: 20
    antialiasing: true

    onShapeTypeChanged: requestPaint()
    onStrokeColorChanged: requestPaint()
    onVisibleChanged: if (visible) requestPaint()
    Component.onCompleted: requestPaint()

    onPaint: {
        var ctx = getContext("2d")
        ctx.clearRect(0, 0, width, height)
        ctx.strokeStyle = strokeColor
        ctx.fillStyle = strokeColor
        ctx.lineWidth = 1.65
        ctx.lineJoin = "round"
        ctx.lineCap = "round"

        var x = 2.5
        var y = 2.5
        var w = width - 5.0
        var h = height - 5.0
        var cx = x + w * 0.5
        var cy = y + h * 0.5
        var rx = w * 0.5
        var ry = h * 0.5

        function drawRegularPoly(sides) {
            for (var i = 0; i < sides; ++i) {
                var a = -Math.PI * 0.5 + i * (Math.PI * 2.0 / sides)
                var px = cx + rx * Math.cos(a)
                var py = cy + ry * Math.sin(a)
                if (i === 0) ctx.moveTo(px, py)
                else ctx.lineTo(px, py)
            }
            ctx.closePath()
        }

        function drawStar(points, innerRatio) {
            var total = points * 2
            var step = Math.PI / points
            for (var i = 0; i < total; ++i) {
                var a = -Math.PI * 0.5 + i * step
                var sc = (i % 2 === 0) ? 1.0 : innerRatio
                var px = cx + rx * sc * Math.cos(a)
                var py = cy + ry * sc * Math.sin(a)
                if (i === 0) ctx.moveTo(px, py)
                else ctx.lineTo(px, py)
            }
            ctx.closePath()
        }

        function drawRoundRect(rx0, ry0, rw, rh, rad) {
            var r = Math.min(rad, rw * 0.5, rh * 0.5)
            ctx.moveTo(rx0 + r, ry0)
            ctx.lineTo(rx0 + rw - r, ry0)
            ctx.quadraticCurveTo(rx0 + rw, ry0, rx0 + rw, ry0 + r)
            ctx.lineTo(rx0 + rw, ry0 + rh - r)
            ctx.quadraticCurveTo(rx0 + rw, ry0 + rh, rx0 + rw - r, ry0 + rh)
            ctx.lineTo(rx0 + r, ry0 + rh)
            ctx.quadraticCurveTo(rx0, ry0 + rh, rx0, ry0 + rh - r)
            ctx.lineTo(rx0, ry0 + r)
            ctx.quadraticCurveTo(rx0, ry0, rx0 + r, ry0)
            ctx.closePath()
        }

        ctx.beginPath()

        if (shapeType === 0) {
            ctx.moveTo(x + 0.5, y + h - 0.5)
            ctx.lineTo(x + w - 0.5, y + 0.5)
        } else if (shapeType === 1) {
            ctx.moveTo(x, y + h * 0.85)
            ctx.quadraticCurveTo(cx, y - h * 0.25, x + w, y + h * 0.85)
        } else if (shapeType === 2) {
            ctx.moveTo(x, cy)
            ctx.bezierCurveTo(x + w * 0.33, y - h * 0.35, x + w * 0.67, y + h * 1.35, x + w, cy)
        } else if (shapeType === 17) {
            var q = [
                { x: x, y: cy },
                { x: x + w * 0.25, y: y + h * 0.08 },
                { x: cx, y: cy },
                { x: x + w * 0.75, y: y + h * 0.92 },
                { x: x + w, y: cy }
            ]
            ctx.moveTo(q[0].x, q[0].y)
            for (var s = 0; s < 4; ++s) {
                var pPrev = (s === 0) ? q[0] : q[s - 1]
                var pCurr = q[s]
                var pNext = q[s + 1]
                var pNext2 = (s + 2 < 5) ? q[s + 2] : q[4]
                ctx.bezierCurveTo(
                    pCurr.x + (pNext.x - pPrev.x) / 6.0,
                    pCurr.y + (pNext.y - pPrev.y) / 6.0,
                    pNext.x - (pNext2.x - pCurr.x) / 6.0,
                    pNext.y - (pNext2.y - pCurr.y) / 6.0,
                    pNext.x, pNext.y
                )
            }
        } else if (shapeType === 3) {
            var x0 = x + 0.5, y0 = y + h - 0.5
            var x1 = x + w - 0.5, y1 = y + 0.5
            ctx.moveTo(x0, y0)
            ctx.lineTo(x1, y1)
            var dx = x1 - x0, dy = y1 - y0
            var len = Math.sqrt(dx * dx + dy * dy)
            var ux = dx / len, uy = dy / len
            var nx = -uy, ny = ux
            var headLen = 5.4
            var headHalfW = headLen * 0.55
            var bx = x1 - ux * headLen
            var by = y1 - uy * headLen
            ctx.moveTo(bx + nx * headHalfW, by + ny * headHalfW)
            ctx.lineTo(x1, y1)
            ctx.lineTo(bx - nx * headHalfW, by - ny * headHalfW)
        } else if (shapeType === 4) {
            ctx.rect(x, y + 1.5, w, h - 3.0)
        } else if (shapeType === 5) {
            var rrh = h - 3.0
            drawRoundRect(x, y + 1.5, w, rrh, Math.min(w, rrh) * 0.25)
        } else if (shapeType === 18) {
            var ch = h - 5.0
            drawRoundRect(x, y + 2.5, w, ch, ch * 0.5)
        } else if (shapeType === 6) {
            ctx.ellipse(x, y + 1.5, w, h - 3.0)
        } else if (shapeType === 7) {
            ctx.moveTo(cx, y + 0.5)
            ctx.lineTo(x + w, y + h - 0.5)
            ctx.lineTo(x, y + h - 0.5)
            ctx.closePath()
        } else if (shapeType === 20) {
            ctx.moveTo(x + 0.5, y + 0.5)
            ctx.lineTo(x + w - 0.5, y + h - 0.5)
            ctx.lineTo(x + 0.5, y + h - 0.5)
            ctx.closePath()
        } else if (shapeType === 19) {
            ctx.moveTo(cx, y)
            ctx.lineTo(x + w, cy)
            ctx.lineTo(cx, y + h)
            ctx.lineTo(x, cy)
            ctx.closePath()
        } else if (shapeType === 8) {
            drawRegularPoly(5)
        } else if (shapeType === 9) {
            drawRegularPoly(6)
        } else if (shapeType === 22) {
            drawStar(4, 0.36)
        } else if (shapeType === 10) {
            drawStar(5, 0.382)
        } else if (shapeType === 23) {
            drawStar(6, 0.50)
        } else if (shapeType === 11) {
            var stR = y + h * 0.28, sbR = y + h * 0.72, hbR = x + w * 0.55
            ctx.moveTo(x, stR)
            ctx.lineTo(hbR, stR)
            ctx.lineTo(hbR, y)
            ctx.lineTo(x + w, cy)
            ctx.lineTo(hbR, y + h)
            ctx.lineTo(hbR, sbR)
            ctx.lineTo(x, sbR)
            ctx.closePath()
        } else if (shapeType === 12) {
            var stL = y + h * 0.28, sbL = y + h * 0.72, hbL = x + w * 0.45
            ctx.moveTo(x + w, stL)
            ctx.lineTo(hbL, stL)
            ctx.lineTo(hbL, y)
            ctx.lineTo(x, cy)
            ctx.lineTo(hbL, y + h)
            ctx.lineTo(hbL, sbL)
            ctx.lineTo(x + w, sbL)
            ctx.closePath()
        } else if (shapeType === 13) {
            var slU = x + w * 0.28, srU = x + w * 0.72, hbU = y + h * 0.45
            ctx.moveTo(slU, y + h)
            ctx.lineTo(slU, hbU)
            ctx.lineTo(x, hbU)
            ctx.lineTo(cx, y)
            ctx.lineTo(x + w, hbU)
            ctx.lineTo(srU, hbU)
            ctx.lineTo(srU, y + h)
            ctx.closePath()
        } else if (shapeType === 14) {
            var slD = x + w * 0.28, srD = x + w * 0.72, hbD = y + h * 0.55
            ctx.moveTo(slD, y)
            ctx.lineTo(slD, hbD)
            ctx.lineTo(x, hbD)
            ctx.lineTo(cx, y + h)
            ctx.lineTo(x + w, hbD)
            ctx.lineTo(srD, hbD)
            ctx.lineTo(srD, y)
            ctx.closePath()
        } else if (shapeType === 21) {
            ctx.moveTo(x + 0.42 * w, y)
            ctx.lineTo(x + 0.82 * w, y)
            ctx.lineTo(x + 0.56 * w, y + 0.40 * h)
            ctx.lineTo(x + 0.88 * w, y + 0.40 * h)
            ctx.lineTo(x + 0.24 * w, y + h)
            ctx.lineTo(x + 0.44 * w, y + 0.55 * h)
            ctx.lineTo(x + 0.14 * w, y + 0.55 * h)
            ctx.closePath()
        } else if (shapeType === 15) {
            ctx.moveTo(cx, y + 0.28 * h)
            ctx.bezierCurveTo(cx - 0.12 * w, y, x, y, x, y + 0.36 * h)
            ctx.bezierCurveTo(x, y + 0.65 * h, cx - 0.15 * w, y + 0.82 * h, cx, y + h)
            ctx.bezierCurveTo(cx + 0.15 * w, y + 0.82 * h, x + w, y + 0.65 * h, x + w, y + 0.36 * h)
            ctx.bezierCurveTo(x + w, y, cx + 0.12 * w, y, cx, y + 0.28 * h)
            ctx.closePath()
        } else if (shapeType === 16) {
            var bodyH = h * 0.74
            var bot = y + bodyH
            var br = Math.min(w, bodyH) * 0.20
            var tailRight = Math.min(x + w - br, x + w * 0.48)
            var tailLeft = Math.max(x + br, x + w * 0.24)
            ctx.moveTo(x + br, y)
            ctx.lineTo(x + w - br, y)
            ctx.quadraticCurveTo(x + w, y, x + w, y + br)
            ctx.lineTo(x + w, bot - br)
            ctx.quadraticCurveTo(x + w, bot, x + w - br, bot)
            ctx.lineTo(tailRight, bot)
            ctx.lineTo(x + w * 0.18, y + h)
            ctx.lineTo(tailLeft, bot)
            ctx.lineTo(x + br, bot)
            ctx.quadraticCurveTo(x, bot, x, bot - br)
            ctx.lineTo(x, y + br)
            ctx.quadraticCurveTo(x, y, x + br, y)
            ctx.closePath()
        } else if (shapeType === 24) {
            var obH = h * 0.76
            var ocy = y + obH * 0.5
            var ory = obH * 0.5
            var a0 = 102 * Math.PI / 180.0
            var a1 = -232 * Math.PI / 180.0
            for (var k = 0; k <= 32; ++k) {
                var t = k / 32.0
                var ang = a0 + (a1 - a0) * t
                var ox = cx + rx * Math.cos(ang)
                var oy = ocy + ory * Math.sin(ang)
                if (k === 0) ctx.moveTo(ox, oy)
                else ctx.lineTo(ox, oy)
            }
            ctx.lineTo(x + 0.16 * w, y + h)
            ctx.closePath()
        } else if (shapeType === 25) {
            var cbH = h * 0.72
            var ccy = y + cbH * 0.5
            var cry = cbH * 0.5
            var lobes = 8
            var lStep = Math.PI * 2.0 / lobes
            ctx.moveTo(cx + rx * 0.76, ccy)
            for (var lb = 0; lb < lobes; ++lb) {
                var la0 = lb * lStep
                var la1 = (lb + 1) * lStep
                ctx.bezierCurveTo(
                    cx + rx * 1.08 * Math.cos(la0 + 0.25 * lStep),
                    ccy + cry * 1.08 * Math.sin(la0 + 0.25 * lStep),
                    cx + rx * 1.08 * Math.cos(la0 + 0.75 * lStep),
                    ccy + cry * 1.08 * Math.sin(la0 + 0.75 * lStep),
                    cx + rx * 0.76 * Math.cos(la1),
                    ccy + cry * 0.72 * Math.sin(la1)
                )
            }
            ctx.closePath()
            ctx.stroke()

            ctx.beginPath()
            ctx.arc(x + 0.29 * w, y + 0.83 * h, 1.35, 0, Math.PI * 2.0)
            ctx.fill()
            ctx.beginPath()
            ctx.arc(x + 0.16 * w, y + 0.94 * h, 0.95, 0, Math.PI * 2.0)
            ctx.fill()
            return
        }

        ctx.stroke()
    }
}
