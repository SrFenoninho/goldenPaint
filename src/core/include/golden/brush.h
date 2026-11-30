#pragma once

#include "canvas.h"
#include "rect.h"

namespace golden {

enum class BrushType {
    SimpleBrush,
    Marker,
    Calligraphy,
    OilBrush,
    Watercolor,
    PixelPen,
    GraphitePencil,
    Crayon,
    SprayCan
};

class Brush {
public:
    Brush(BrushType type = BrushType::SimpleBrush, Color color = {0, 0, 0, 255}, int size = 4, float opacity = 1.0f);

    BrushType type() const;
    void setType(BrushType type);

    Color color() const;
    void setColor(Color color);

    int size() const;
    void setSize(int size);

    float opacity() const;
    void setOpacity(float opacity);

    bool useMyPaint() const { return m_useMyPaint; }
    void setUseMyPaint(bool u) { m_useMyPaint = u; }

    bool pixelPerfect() const { return m_pixelPerfect; }
    void setPixelPerfect(bool pp) { m_pixelPerfect = pp; }

    bool pixelSquareTip() const { return m_pixelSquareTip; }
    void setPixelSquareTip(bool sq) { m_pixelSquareTip = sq; }

    void setTouchedMask(std::vector<uint8_t>* mask, int width, int height) const;

    void resetRng(uint32_t seed = 0x12345678) const;

    Rect stroke_to(Canvas& target, int x0, int y0, int x1, int y1) const;
    Rect paintPoint(Canvas& canvas, Point p) const;
    Rect paintLine(Canvas& canvas, Point from, Point to) const;

    Rect beginStroke(Canvas& canvas, Point p, float pressure = 1.0f) const;
    Rect continueStroke(Canvas& canvas, Point p, double dtime, float pressure = 1.0f) const;
    Rect endStroke(Canvas& canvas) const;
    void abortStroke() const;

private:
    BrushType m_type{BrushType::SimpleBrush};
    Color m_color{0, 0, 0, 255};
    int m_size{4};
    float m_opacity{1.0f};
    mutable float m_strokeOpacityScale{1.0f};
    mutable uint32_t m_rngState{0x12345678};
    mutable Point m_lastStrokePoint{0, 0};
    bool m_useMyPaint{true};
    bool m_pixelPerfect{true};
    bool m_pixelSquareTip{true};

    mutable bool m_strokeActive{false};
    mutable std::vector<uint8_t> m_strokeVisited;
    mutable Point m_recentPts[2]{{0, 0}, {0, 0}};
    mutable int m_recentCount{0};
    mutable Point m_prevFreshPoint{0, 0};
    mutable Color m_prevFreshBackup{0, 0, 0, 0};
    mutable uint8_t m_prevFreshTouchBackup{0};
    mutable bool m_prevFreshValid{false};
    mutable int m_strokeCanvasW{0};
    mutable int m_strokeCanvasH{0};
    mutable std::vector<uint8_t>* m_touchedMask{nullptr};
    mutable int m_touchedMaskW{0};
    mutable int m_touchedMaskH{0};
};

class SimpleBrush : public Brush {
public:
    SimpleBrush(Color color = {0, 0, 0, 255}, int size = 4)
        : Brush(BrushType::SimpleBrush, color, size, 1.0f) {
        setUseMyPaint(false);
    }
};

} // namespace golden
