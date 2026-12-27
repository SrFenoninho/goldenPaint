// Golden Paint - Krita-Derived 2D Vector Path Shapes (Paint 3D 2D Shapes Catalog)
// Adapted from Krita pathshapes (plugins/flake/pathshapes/star/StarShape.cpp):
//   SPDX-FileCopyrightText: 2006-2009 Jan Hambrecht <jaham@gmx.net>
//   SPDX-License-Identifier: LGPL-2.0-or-later / GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QPainter>
#include <QPainterPath>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QVector>

namespace krita_engine {

enum class Shape2DKind {
    // Lines & Curves (row 1 in Paint 3D 08-painel-formas-2d.png)
    Line = 0,
    Curve3,
    Curve4,
    Curve5,
    // 20 2D Shapes (4 rows x 5 cols in Paint 3D 08-painel-formas-2d.png)
    Circle,
    Capsule,
    Rectangle,
    RoundedRect,
    Triangle,
    Pentagon,
    Hexagon,
    Diamond,
    RightTriangle,
    ArrowUp,
    ArrowRight,
    PieArc,
    Star5,
    Star6,
    Star4,
    SunBurst,
    SpeechRect,
    SpeechRound,
    CrossX,
    Checkmark,
    Crescent,
    Flag,
    Lightning,
    Heart
};

struct Shape2DStyle {
    bool hasFill = false;
    QColor fillColor = QColor(0x3F, 0x48, 0xCC);
    bool hasStroke = true;
    QColor strokeColor = QColor(0x11, 0x11, 0x11);
    int strokeWidth = 4;
    qreal opacity = 1.0;
    qreal rotationDeg = 0.0;
    bool flipH = false;
    bool flipV = false;
    bool antiAlias = true;
};

bool isCurveShape(Shape2DKind kind);
int curveControlPointCount(Shape2DKind kind);
QString shape2DName(Shape2DKind kind, bool pt = false);
QVector<Shape2DKind> lineAndCurveKinds();
QVector<Shape2DKind> closedShape2DKinds();

// Build normalized or sized QPainterPath inside rect
QPainterPath buildShape2DPath(Shape2DKind kind, const QRectF& rect);
QPainterPath buildCurvePath(Shape2DKind kind, const QVector<QPointF>& pts);

// Render floating shape or curve onto QPainter (used for live canvas preview & commit)
void paintShape2D(QPainter& painter, Shape2DKind kind, const QRectF& rect,
                  const Shape2DStyle& style, const QVector<QPointF>& curvePts = {});

} // namespace krita_engine
