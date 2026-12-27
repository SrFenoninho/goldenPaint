// Golden Paint - Krita-Derived 2D Vector Path Shapes (Paint 3D 2D Shapes Catalog)
// Adapted from Krita pathshapes (plugins/flake/pathshapes/star/StarShape.cpp):
//   SPDX-FileCopyrightText: 2006-2009 Jan Hambrecht <jaham@gmx.net>
//   SPDX-License-Identifier: LGPL-2.0-or-later / GPL-3.0-or-later

#include "krita_shapes.h"

#include <QTransform>
#include <cmath>

namespace krita_engine {

namespace {

constexpr double kPi = 3.14159265358979323846;

QPointF normPt(const QRectF& r, double nx, double ny)
{
    return QPointF(r.left() + nx * r.width(), r.top() + ny * r.height());
}

QPainterPath regularPolygon(const QRectF& r, int sides, double startAngleRad = -kPi * 0.5)
{
    QPainterPath p;
    QPointF c = r.center();
    double rx = r.width() * 0.5;
    double ry = r.height() * 0.5;
    for (int i = 0; i < sides; ++i) {
        double a = startAngleRad + (2.0 * kPi * i) / sides;
        QPointF pt(c.x() + std::cos(a) * rx, c.y() + std::sin(a) * ry);
        if (i == 0) p.moveTo(pt);
        else p.lineTo(pt);
    }
    p.closeSubpath();
    return p;
}

// Krita StarShape polar tip/base radius generator
QPainterPath starPolygon(const QRectF& r, int points, double innerRatio)
{
    QPainterPath p;
    QPointF c = r.center();
    double rx = r.width() * 0.5;
    double ry = r.height() * 0.5;
    for (int i = 0; i < points * 2; ++i) {
        double a = -kPi * 0.5 + (kPi * i) / points;
        double scale = (i % 2 == 0) ? 1.0 : innerRatio;
        QPointF pt(c.x() + std::cos(a) * rx * scale, c.y() + std::sin(a) * ry * scale);
        if (i == 0) p.moveTo(pt);
        else p.lineTo(pt);
    }
    p.closeSubpath();
    return p;
}

} // anonymous namespace

bool isCurveShape(Shape2DKind kind)
{
    return kind == Shape2DKind::Line || kind == Shape2DKind::Curve3 ||
           kind == Shape2DKind::Curve4 || kind == Shape2DKind::Curve5;
}

int curveControlPointCount(Shape2DKind kind)
{
    switch (kind) {
    case Shape2DKind::Line:   return 2;
    case Shape2DKind::Curve3: return 3;
    case Shape2DKind::Curve4: return 4;
    case Shape2DKind::Curve5: return 5;
    default: return 0;
    }
}

QVector<Shape2DKind> lineAndCurveKinds()
{
    return { Shape2DKind::Line, Shape2DKind::Curve3, Shape2DKind::Curve4, Shape2DKind::Curve5 };
}

QVector<Shape2DKind> closedShape2DKinds()
{
    return {
        Shape2DKind::Circle, Shape2DKind::Capsule, Shape2DKind::Rectangle, Shape2DKind::RoundedRect, Shape2DKind::Triangle,
        Shape2DKind::Pentagon, Shape2DKind::Hexagon, Shape2DKind::Diamond, Shape2DKind::RightTriangle, Shape2DKind::ArrowUp,
        Shape2DKind::ArrowRight, Shape2DKind::PieArc, Shape2DKind::Star5, Shape2DKind::Star6, Shape2DKind::Star4,
        Shape2DKind::SunBurst, Shape2DKind::SpeechRect, Shape2DKind::SpeechRound, Shape2DKind::CrossX, Shape2DKind::Checkmark,
        Shape2DKind::Crescent, Shape2DKind::Flag, Shape2DKind::Lightning, Shape2DKind::Heart
    };
}

QString shape2DName(Shape2DKind kind, bool pt)
{
    switch (kind) {
    case Shape2DKind::Line:          return pt ? QStringLiteral("Linha") : QStringLiteral("Line");
    case Shape2DKind::Curve3:        return pt ? QStringLiteral("Curva 3 pontos") : QStringLiteral("3-point curve");
    case Shape2DKind::Curve4:        return pt ? QStringLiteral("Curva 4 pontos") : QStringLiteral("4-point curve");
    case Shape2DKind::Curve5:        return pt ? QStringLiteral("Curva 5 pontos") : QStringLiteral("5-point curve");
    case Shape2DKind::Circle:        return pt ? QStringLiteral("Círculo") : QStringLiteral("Circle");
    case Shape2DKind::Capsule:       return pt ? QStringLiteral("Cápsula") : QStringLiteral("Capsule");
    case Shape2DKind::Rectangle:     return pt ? QStringLiteral("Quadrado") : QStringLiteral("Square");
    case Shape2DKind::RoundedRect:   return pt ? QStringLiteral("Retângulo arredondado") : QStringLiteral("Rounded rectangle");
    case Shape2DKind::Triangle:      return pt ? QStringLiteral("Triângulo") : QStringLiteral("Triangle");
    case Shape2DKind::Pentagon:      return pt ? QStringLiteral("Pentágono") : QStringLiteral("Pentagon");
    case Shape2DKind::Hexagon:       return pt ? QStringLiteral("Hexágono") : QStringLiteral("Hexagon");
    case Shape2DKind::Diamond:       return pt ? QStringLiteral("Losango") : QStringLiteral("Diamond");
    case Shape2DKind::RightTriangle: return pt ? QStringLiteral("Triângulo retângulo") : QStringLiteral("Right triangle");
    case Shape2DKind::ArrowUp:       return pt ? QStringLiteral("Seta") : QStringLiteral("Arrow up");
    case Shape2DKind::ArrowRight:    return pt ? QStringLiteral("Seta direita") : QStringLiteral("Arrow right");
    case Shape2DKind::PieArc:        return pt ? QStringLiteral("Setor") : QStringLiteral("Pie");
    case Shape2DKind::Star5:         return pt ? QStringLiteral("Estrela 5 pontas") : QStringLiteral("5-point star");
    case Shape2DKind::Star6:         return pt ? QStringLiteral("Estrela 6 pontas") : QStringLiteral("6-point star");
    case Shape2DKind::Star4:         return pt ? QStringLiteral("Estrela 4 pontas") : QStringLiteral("4-point star");
    case Shape2DKind::SunBurst:      return pt ? QStringLiteral("Sol") : QStringLiteral("Sunburst");
    case Shape2DKind::SpeechRect:    return pt ? QStringLiteral("Balão retangular") : QStringLiteral("Square callout");
    case Shape2DKind::SpeechRound:   return pt ? QStringLiteral("Balão redondo") : QStringLiteral("Round callout");
    case Shape2DKind::CrossX:        return pt ? QStringLiteral("Cruz") : QStringLiteral("Cross");
    case Shape2DKind::Checkmark:     return pt ? QStringLiteral("Visto") : QStringLiteral("Checkmark");
    case Shape2DKind::Crescent:      return pt ? QStringLiteral("Lua crescente") : QStringLiteral("Crescent");
    case Shape2DKind::Flag:          return pt ? QStringLiteral("Bandeira") : QStringLiteral("Flag");
    case Shape2DKind::Lightning:     return pt ? QStringLiteral("Relâmpago") : QStringLiteral("Lightning");
    case Shape2DKind::Heart:         return pt ? QStringLiteral("Coração") : QStringLiteral("Heart");
    }
    return QStringLiteral("Shape");
}

QPainterPath buildShape2DPath(Shape2DKind kind, const QRectF& rect)
{
    QRectF r = rect.normalized();
    if (r.width() < 1.0) r.setWidth(1.0);
    if (r.height() < 1.0) r.setHeight(1.0);

    QPainterPath p;
    switch (kind) {
    case Shape2DKind::Line:
        p.moveTo(normPt(r, 0.08, 0.88));
        p.lineTo(normPt(r, 0.92, 0.12));
        break;
    case Shape2DKind::Curve3:
        p.moveTo(normPt(r, 0.08, 0.78));
        p.quadTo(normPt(r, 0.50, 0.05), normPt(r, 0.92, 0.78));
        break;
    case Shape2DKind::Curve4:
        p.moveTo(normPt(r, 0.08, 0.78));
        p.cubicTo(normPt(r, 0.34, 0.02), normPt(r, 0.66, 0.98), normPt(r, 0.92, 0.22));
        break;
    case Shape2DKind::Curve5:
        p.moveTo(normPt(r, 0.06, 0.78));
        p.quadTo(normPt(r, 0.28, 0.05), normPt(r, 0.50, 0.50));
        p.quadTo(normPt(r, 0.72, 0.95), normPt(r, 0.94, 0.22));
        break;
    case Shape2DKind::Circle:
        p.addEllipse(r);
        break;
    case Shape2DKind::Capsule: {
        double rad = std::min(r.width(), r.height()) * 0.49;
        p.addRoundedRect(r, rad, rad);
        break;
    }
    case Shape2DKind::Rectangle:
        p.addRect(r);
        break;
    case Shape2DKind::RoundedRect: {
        double rad = std::min(r.width(), r.height()) * 0.20;
        p.addRoundedRect(r, rad, rad);
        break;
    }
    case Shape2DKind::Triangle:
        p.moveTo(normPt(r, 0.50, 0.02));
        p.lineTo(normPt(r, 0.98, 0.98));
        p.lineTo(normPt(r, 0.02, 0.98));
        p.closeSubpath();
        break;
    case Shape2DKind::Pentagon:
        return regularPolygon(r, 5);
    case Shape2DKind::Hexagon:
        return regularPolygon(r, 6);
    case Shape2DKind::Diamond:
        p.moveTo(normPt(r, 0.50, 0.02));
        p.lineTo(normPt(r, 0.98, 0.50));
        p.lineTo(normPt(r, 0.50, 0.98));
        p.lineTo(normPt(r, 0.02, 0.50));
        p.closeSubpath();
        break;
    case Shape2DKind::RightTriangle:
        p.moveTo(normPt(r, 0.04, 0.04));
        p.lineTo(normPt(r, 0.96, 0.96));
        p.lineTo(normPt(r, 0.04, 0.96));
        p.closeSubpath();
        break;
    case Shape2DKind::ArrowUp:
        p.moveTo(normPt(r, 0.50, 0.02));
        p.lineTo(normPt(r, 0.96, 0.45));
        p.lineTo(normPt(r, 0.68, 0.45));
        p.lineTo(normPt(r, 0.68, 0.98));
        p.lineTo(normPt(r, 0.32, 0.98));
        p.lineTo(normPt(r, 0.32, 0.45));
        p.lineTo(normPt(r, 0.04, 0.45));
        p.closeSubpath();
        break;
    case Shape2DKind::ArrowRight:
        p.moveTo(normPt(r, 0.02, 0.30));
        p.lineTo(normPt(r, 0.58, 0.30));
        p.lineTo(normPt(r, 0.58, 0.04));
        p.lineTo(normPt(r, 0.98, 0.50));
        p.lineTo(normPt(r, 0.58, 0.96));
        p.lineTo(normPt(r, 0.58, 0.70));
        p.lineTo(normPt(r, 0.02, 0.70));
        p.closeSubpath();
        break;
    case Shape2DKind::PieArc:
        p.moveTo(r.center());
        p.arcTo(r, 0.0, 270.0);
        p.closeSubpath();
        break;
    case Shape2DKind::Star5:
        return starPolygon(r, 5, 0.42);
    case Shape2DKind::Star6:
        return starPolygon(r, 6, 0.50);
    case Shape2DKind::Star4:
        return starPolygon(r, 4, 0.30);
    case Shape2DKind::SunBurst:
        return starPolygon(r, 12, 0.72);
    case Shape2DKind::SpeechRect: {
        QRectF body(r.left(), r.top(), r.width(), r.height() * 0.76);
        double rad = std::min(body.width(), body.height()) * 0.16;
        p.moveTo(body.left() + rad, body.top());
        p.lineTo(body.right() - rad, body.top());
        p.quadTo(body.topRight(), QPointF(body.right(), body.top() + rad));
        p.lineTo(body.right(), body.bottom() - rad);
        p.quadTo(body.bottomRight(), QPointF(body.right() - rad, body.bottom()));
        p.lineTo(r.left() + r.width() * 0.38, body.bottom());
        p.lineTo(r.left() + r.width() * 0.18, r.bottom());
        p.lineTo(r.left() + r.width() * 0.22, body.bottom());
        p.lineTo(body.left() + rad, body.bottom());
        p.quadTo(body.bottomLeft(), QPointF(body.left(), body.bottom() - rad));
        p.lineTo(body.left(), body.top() + rad);
        p.quadTo(body.topLeft(), QPointF(body.left() + rad, body.top()));
        p.closeSubpath();
        break;
    }
    case Shape2DKind::SpeechRound: {
        QRectF body(r.left(), r.top(), r.width(), r.height() * 0.78);
        QPainterPath oval;
        oval.addEllipse(body);
        QPainterPath tail;
        tail.moveTo(normPt(r, 0.26, 0.68));
        tail.lineTo(normPt(r, 0.14, 0.98));
        tail.lineTo(normPt(r, 0.44, 0.74));
        tail.closeSubpath();
        return oval.united(tail);
    }
    case Shape2DKind::CrossX:
        p.moveTo(normPt(r, 0.18, 0.04));
        p.lineTo(normPt(r, 0.50, 0.36));
        p.lineTo(normPt(r, 0.82, 0.04));
        p.lineTo(normPt(r, 0.96, 0.18));
        p.lineTo(normPt(r, 0.64, 0.50));
        p.lineTo(normPt(r, 0.96, 0.82));
        p.lineTo(normPt(r, 0.82, 0.96));
        p.lineTo(normPt(r, 0.50, 0.64));
        p.lineTo(normPt(r, 0.18, 0.96));
        p.lineTo(normPt(r, 0.04, 0.82));
        p.lineTo(normPt(r, 0.36, 0.50));
        p.lineTo(normPt(r, 0.04, 0.18));
        p.closeSubpath();
        break;
    case Shape2DKind::Checkmark:
        p.moveTo(normPt(r, 0.08, 0.54));
        p.lineTo(normPt(r, 0.22, 0.40));
        p.lineTo(normPt(r, 0.40, 0.60));
        p.lineTo(normPt(r, 0.82, 0.12));
        p.lineTo(normPt(r, 0.96, 0.26));
        p.lineTo(normPt(r, 0.40, 0.88));
        p.closeSubpath();
        break;
    case Shape2DKind::Crescent: {
        QPainterPath outer, inner;
        outer.addEllipse(r);
        QRectF cut = r.translated(r.width() * 0.28, -r.height() * 0.06);
        inner.addEllipse(cut);
        return outer.subtracted(inner);
    }
    case Shape2DKind::Flag:
        p.moveTo(normPt(r, 0.08, 0.12));
        p.cubicTo(normPt(r, 0.36, 0.00), normPt(r, 0.64, 0.26), normPt(r, 0.92, 0.14));
        p.lineTo(normPt(r, 0.92, 0.72));
        p.cubicTo(normPt(r, 0.64, 0.84), normPt(r, 0.36, 0.58), normPt(r, 0.08, 0.70));
        p.closeSubpath();
        break;
    case Shape2DKind::Lightning:
        p.moveTo(normPt(r, 0.58, 0.02));
        p.lineTo(normPt(r, 0.12, 0.54));
        p.lineTo(normPt(r, 0.46, 0.54));
        p.lineTo(normPt(r, 0.34, 0.98));
        p.lineTo(normPt(r, 0.88, 0.44));
        p.lineTo(normPt(r, 0.52, 0.44));
        p.closeSubpath();
        break;
    case Shape2DKind::Heart: {
        p.moveTo(normPt(r, 0.50, 0.94));
        p.cubicTo(normPt(r, 0.02, 0.64), normPt(r, 0.00, 0.14), normPt(r, 0.28, 0.08));
        p.cubicTo(normPt(r, 0.42, 0.05), normPt(r, 0.50, 0.18), normPt(r, 0.50, 0.26));
        p.cubicTo(normPt(r, 0.50, 0.18), normPt(r, 0.58, 0.05), normPt(r, 0.72, 0.08));
        p.cubicTo(normPt(r, 1.00, 0.14), normPt(r, 0.98, 0.64), normPt(r, 0.50, 0.94));
        p.closeSubpath();
        break;
    }
    }
    return p;
}

QPainterPath buildCurvePath(Shape2DKind kind, const QVector<QPointF>& pts)
{
    QPainterPath p;
    if (pts.size() < 2) return p;
    p.moveTo(pts[0]);
    if (kind == Shape2DKind::Line || pts.size() == 2) {
        p.lineTo(pts.last());
    } else if (kind == Shape2DKind::Curve3 || pts.size() == 3) {
        p.quadTo(pts[1], pts[2]);
    } else if (kind == Shape2DKind::Curve4 || pts.size() == 4) {
        p.cubicTo(pts[1], pts[2], pts[3]);
    } else if (pts.size() >= 5) {
        QPointF mid((pts[1] + pts[3]) * 0.5);
        p.quadTo(pts[1], pts[2]);
        p.quadTo(pts[3], pts[4]);
    }
    return p;
}

void paintShape2D(QPainter& painter, Shape2DKind kind, const QRectF& rect,
                  const Shape2DStyle& style, const QVector<QPointF>& curvePts)
{
    painter.save();
    QRectF r = rect.normalized();
    if (isCurveShape(kind) && !curvePts.isEmpty()) {
        qreal minX = curvePts[0].x(), maxX = minX, minY = curvePts[0].y(), maxY = minY;
        for (const auto& pt : curvePts) {
            minX = std::min(minX, pt.x()); maxX = std::max(maxX, pt.x());
            minY = std::min(minY, pt.y()); maxY = std::max(maxY, pt.y());
        }
        r = QRectF(QPointF(minX, minY), QPointF(maxX, maxY));
    }
    // Auto-disable anti-aliasing on small shapes / pixel-art canvases so shapes stay 100% SOLID (never translucent gray!)
    const bool smallShape = (r.width() <= 48.0 || r.height() <= 48.0);
    const bool useAA = style.antiAlias && !smallShape;
    painter.setRenderHint(QPainter::Antialiasing, useAA);
    painter.setOpacity(std::clamp(style.opacity, 0.0, 1.0));

    const int sw = std::max(1, style.strokeWidth);

    // Inset closed shape rect by half stroke width so stroke stays strictly INSIDE the bounding box
    QRectF drawRect = r;
    if (!isCurveShape(kind) && style.hasStroke) {
        qreal inset = std::min(sw * 0.5, std::min(r.width(), r.height()) * 0.45);
        if (!useAA) {
            // Snap to integer pixel bounds for razor-sharp pixel-art shapes
            drawRect = QRectF(std::floor(r.left()) + inset,
                              std::floor(r.top()) + inset,
                              std::max<qreal>(1.0, std::round(r.width()) - inset * 2.0),
                              std::max<qreal>(1.0, std::round(r.height()) - inset * 2.0));
        } else {
            drawRect = r.adjusted(inset, inset, -inset, -inset);
        }
    } else if (!isCurveShape(kind) && !useAA) {
        drawRect = QRectF(std::floor(r.left()), std::floor(r.top()),
                          std::max<qreal>(1.0, std::round(r.width())),
                          std::max<qreal>(1.0, std::round(r.height())));
    }

    QPainterPath path;
    if (isCurveShape(kind) && !curvePts.isEmpty()) {
        path = buildCurvePath(kind, curvePts);
    } else {
        QPointF center = drawRect.center();
        painter.translate(center);
        painter.rotate(style.rotationDeg);
        painter.scale(style.flipH ? -1.0 : 1.0, style.flipV ? -1.0 : 1.0);
        painter.translate(-center);
        path = buildShape2DPath(kind, drawRect);
    }

    if (!isCurveShape(kind) && style.hasFill) {
        painter.fillPath(path, QBrush(style.fillColor));
    }
    if (style.hasStroke || isCurveShape(kind)) {
        QPen pen(style.strokeColor, sw, Qt::SolidLine,
                 useAA ? Qt::RoundCap : Qt::SquareCap,
                 useAA ? Qt::RoundJoin : Qt::MiterJoin);
        painter.strokePath(path, pen);
    }
    painter.restore();
}

} // namespace krita_engine
