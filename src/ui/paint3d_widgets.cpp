// Golden Paint - Custom Paint 3D Fluent Widgets & Modals

#include "paint3d_widgets.h"

#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QImageReader>
#include <QLabel>
#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QScrollArea>
#include <QSvgRenderer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ui {

namespace {
constexpr double kPi = 3.14159265358979323846;
}

QIcon loadSvgIcon(const QString& path, const QSize& sz)
{
    QSvgRenderer renderer(path);
    if (!renderer.isValid()) return QIcon();
    QPixmap pm(sz * 2);
    pm.setDevicePixelRatio(2.0);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    renderer.render(&p, QRectF(0, 0, sz.width(), sz.height()));
    return QIcon(pm);
}

QIcon renderGlyphIcon(const QString& svgBody, const QColor& strokeColor, const QSize& sz)
{
    QByteArray data = QStringLiteral(
        "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' "
        "fill='none' stroke='%1' stroke-width='1.85' stroke-linecap='round' stroke-linejoin='round'>%2</svg>")
        .arg(strokeColor.name(), svgBody).toUtf8();
    QSvgRenderer renderer(data);
    QPixmap pm(sz * 2);
    pm.setDevicePixelRatio(2.0);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    renderer.render(&p, QRectF(0, 0, sz.width(), sz.height()));
    return QIcon(pm);
}

QIcon renderWhiteGlyphIcon(const QString& svgBody, const QSize& sz)
{
    return renderGlyphIcon(svgBody, QColor(0xFF, 0xFF, 0xFF), sz);
}

QIcon renderShapeIcon(krita_engine::Shape2DKind kind, bool dark, const QSize& sz)
{
    QPixmap pm(sz * 2);
    pm.setDevicePixelRatio(2.0);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    QRectF r(4.0, 4.0, sz.width() - 8.0, sz.height() - 8.0);
    QPainterPath path = krita_engine::buildShape2DPath(kind, r);
    QPen pen(dark ? QColor(0xE6, 0xEC, 0xF5) : QColor(0x2B, 0x3A, 0x55), 1.8,
             Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);
    return QIcon(pm);
}

// =========================================================================
// FluentSwitch
// =========================================================================

FluentSwitch::FluentSwitch(bool checked, QWidget* parent)
    : QWidget(parent), m_checked(checked)
{
    setFixedSize(44, 22);
    setCursor(Qt::PointingHandCursor);
}

void FluentSwitch::setChecked(bool checked)
{
    if (m_checked == checked) return;
    m_checked = checked;
    update();
}

void FluentSwitch::setDarkMode(bool dark)
{
    m_dark = dark;
    update();
}

void FluentSwitch::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    QRectF r(1.0, 1.0, width() - 2.0, height() - 2.0);
    qreal rad = r.height() * 0.5;

    if (m_checked) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0x00, 0x67, 0xB8));
        p.drawRoundedRect(r, rad, rad);
        p.setBrush(Qt::white);
        p.drawEllipse(QPointF(r.right() - rad, r.center().y()), 6.5, 6.5);
    } else {
        p.setPen(QPen(m_dark ? QColor(0x88, 0x93, 0xA6) : QColor(0x33, 0x3A, 0x45), 1.6));
        p.setBrush(m_dark ? QColor(0x23, 0x27, 0x2E) : Qt::white);
        p.drawRoundedRect(r, rad, rad);
        p.setPen(Qt::NoPen);
        p.setBrush(m_dark ? QColor(0xC5, 0xCD, 0xD9) : QColor(0x2B, 0x33, 0x40));
        p.drawEllipse(QPointF(r.left() + rad, r.center().y()), 5.5, 5.5);
    }
}

void FluentSwitch::mousePressEvent(QMouseEvent*)
{
    m_checked = !m_checked;
    update();
    emit toggled(m_checked);
}

// =========================================================================
// LightWheelWidget (Paint 3D "Roda de luzes" — 11-painel-efeitos.png)
// =========================================================================

LightWheelWidget::LightWheelWidget(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(152, 152);
    setCursor(Qt::PointingHandCursor);
}

void LightWheelWidget::setDarkMode(bool dark)
{
    m_dark = dark;
    update();
}

void LightWheelWidget::reset()
{
    m_angleDeg = 315.0;
    m_strength = 0.0;
    update();
}

void LightWheelWidget::updateFromPos(const QPointF& pos)
{
    QPointF c(width() * 0.5, height() * 0.5);
    double dx = pos.x() - c.x();
    double dy = pos.y() - c.y();
    m_angleDeg = std::atan2(dy, dx) * 180.0 / kPi;
    if (m_angleDeg < 0) m_angleDeg += 360.0;
    m_strength = 0.65;
    update();
    emit lightChanged(m_angleDeg, m_strength);
}

void LightWheelWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPointF c(width() * 0.5, height() * 0.5);
    qreal outerR = 56.0;
    qreal innerR = 32.0;

    // Outer navy/slate orbit ring
    p.setPen(QPen(m_dark ? QColor(0x6E, 0x7A, 0x90) : QColor(0x2B, 0x37, 0x5A), 1.8));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(c, outerR, outerR);

    // Center soft lit sphere
    double rad = m_angleDeg * kPi / 180.0;
    QPointF sunPos(c.x() + std::cos(rad) * outerR, c.y() + std::sin(rad) * outerR);
    QRadialGradient sphereGrad(c + QPointF(std::cos(rad) * 14.0, std::sin(rad) * 14.0), innerR * 1.4);
    sphereGrad.setColorAt(0.0, m_dark ? QColor(0x52, 0x5D, 0x70) : QColor(0xEC, 0xF1, 0xF5));
    sphereGrad.setColorAt(1.0, m_dark ? QColor(0x2B, 0x31, 0x3D) : QColor(0xC9, 0xD2, 0xDA));
    p.setPen(Qt::NoPen);
    p.setBrush(sphereGrad);
    p.drawEllipse(c, innerR, innerR);

    // Sun handle on the ring
    p.setBrush(m_dark ? QColor(0x23, 0x27, 0x2E) : QColor(0xF3, 0xF4, 0xF6));
    p.setPen(Qt::NoPen);
    p.drawEllipse(sunPos, 15.0, 15.0);

    QColor sunCol = (m_strength > 0.01) ? QColor(0x00, 0x67, 0xB8)
                                        : (m_dark ? QColor(0xD8, 0xDF, 0xEA) : QColor(0x2B, 0x37, 0x5A));
    p.setPen(QPen(sunCol, 1.8));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(sunPos, 5.0, 5.0);
    for (int i = 0; i < 8; ++i) {
        double a = i * kPi / 4.0;
        p.drawLine(sunPos + QPointF(std::cos(a) * 7.5, std::sin(a) * 7.5),
                   sunPos + QPointF(std::cos(a) * 11.0, std::sin(a) * 11.0));
    }
}

void LightWheelWidget::mousePressEvent(QMouseEvent* ev)
{
    if (ev->button() == Qt::LeftButton) {
        m_dragging = true;
        updateFromPos(ev->position());
    }
}

void LightWheelWidget::mouseMoveEvent(QMouseEvent* ev)
{
    if (m_dragging) updateFromPos(ev->position());
}

void LightWheelWidget::mouseReleaseEvent(QMouseEvent*)
{
    m_dragging = false;
}

// =========================================================================
// Paint3DColorDialog (07-seletor-cor-hsv.png)
// =========================================================================

class Paint3DColorDialog::SvSquare : public QWidget {
public:
    explicit SvSquare(QWidget* parent = nullptr) : QWidget(parent) {
        setFixedSize(256, 256);
        setCursor(Qt::CrossCursor);
    }
    void setHsv(qreal h, qreal s, qreal v) { m_h = h; m_s = s; m_v = v; update(); }
    std::function<void(qreal, qreal)> onChanged;

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        QColor pure = QColor::fromHsvF(std::clamp(m_h, 0.0, 1.0), 1.0, 1.0);
        QLinearGradient gH(0, 0, width(), 0);
        gH.setColorAt(0.0, Qt::white);
        gH.setColorAt(1.0, pure);
        p.fillRect(rect(), gH);

        QLinearGradient gV(0, 0, 0, height());
        gV.setColorAt(0.0, QColor(0, 0, 0, 0));
        gV.setColorAt(1.0, QColor(0, 0, 0, 255));
        p.fillRect(rect(), gV);

        p.setPen(QPen(QColor(0x99, 0x99, 0x99), 1));
        p.drawRect(rect().adjusted(0, 0, -1, -1));

        int cx = int(std::lround(m_s * (width() - 1)));
        int cy = int(std::lround((1.0 - m_v) * (height() - 1)));
        p.setPen(QPen(Qt::white, 2));
        p.drawRect(cx - 6, cy - 6, 12, 12);
        p.setPen(QPen(Qt::black, 1));
        p.drawRect(cx - 7, cy - 7, 14, 14);
    }
    void mousePressEvent(QMouseEvent* ev) override { m_drag = true; pick(ev->position()); }
    void mouseMoveEvent(QMouseEvent* ev) override { if (m_drag) pick(ev->position()); }
    void mouseReleaseEvent(QMouseEvent*) override { m_drag = false; }

private:
    void pick(const QPointF& pt) {
        m_s = std::clamp(pt.x() / std::max(1, width() - 1), 0.0, 1.0);
        m_v = std::clamp(1.0 - pt.y() / std::max(1, height() - 1), 0.0, 1.0);
        update();
        if (onChanged) onChanged(m_s, m_v);
    }
    qreal m_h = 0.65, m_s = 0.7, m_v = 0.8;
    bool m_drag = false;
};

class Paint3DColorDialog::HueBar : public QWidget {
public:
    explicit HueBar(QWidget* parent = nullptr) : QWidget(parent) {
        setFixedSize(256, 26);
        setCursor(Qt::PointingHandCursor);
    }
    void setHue(qreal h) { m_h = h; update(); }
    std::function<void(qreal)> onChanged;

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        QLinearGradient grad(0, 0, width(), 0);
        for (int i = 0; i <= 6; ++i)
            grad.setColorAt(i / 6.0, QColor::fromHsvF((i % 6) / 6.0, 1.0, 1.0));
        p.fillRect(rect().adjusted(0, 2, 0, -2), grad);

        int cx = int(std::lround(m_h * (width() - 1)));
        p.setPen(QPen(Qt::white, 2));
        p.drawRect(cx - 5, 1, 10, height() - 3);
        p.setPen(QPen(Qt::black, 1));
        p.drawRect(cx - 6, 0, 12, height() - 1);
    }
    void mousePressEvent(QMouseEvent* ev) override { m_drag = true; pick(ev->position()); }
    void mouseMoveEvent(QMouseEvent* ev) override { if (m_drag) pick(ev->position()); }
    void mouseReleaseEvent(QMouseEvent*) override { m_drag = false; }

private:
    void pick(const QPointF& pt) {
        m_h = std::clamp(pt.x() / std::max(1, width() - 1), 0.0, 0.9999);
        update();
        if (onChanged) onChanged(m_h);
    }
    qreal m_h = 0.65;
    bool m_drag = false;
};

Paint3DColorDialog::Paint3DColorDialog(const QColor& initial, bool dark, bool pt, QWidget* parent)
    : QDialog(parent)
    , m_color(initial.isValid() ? initial : QColor(0x3F, 0x48, 0xCC))
{
    setWindowTitle(pt ? QStringLiteral("Editar cor") : QStringLiteral("Edit color"));
    setModal(true);
    setFixedSize(412, 412);

    float fh = 0, fs = 0, fv = 0;
    m_color.getHsvF(&fh, &fs, &fv);
    m_h = (fh >= 0.0f) ? fh : 0.0;
    m_s = fs;
    m_v = fv;

    setStyleSheet(dark
        ? QStringLiteral("QDialog { background: #23272E; color: #FFFFFF; border: 1px solid #4E5888; }"
                         "QLabel { color: #FFFFFF; font-size: 13px; }"
                         "QSpinBox, QLineEdit { background: #1C2026; color: #FFFFFF; border: 1px solid #444C5A; padding: 4px 8px; min-height: 24px; }"
                         "QPushButton { background: #2E3440; color: #FFFFFF; border: 1px solid #444C5A; padding: 8px 20px; font-size: 13px; }"
                         "QPushButton:hover { background: #3B4252; }")
        : QStringLiteral("QDialog { background: #FFFFFF; color: #222222; border: 1px solid #8A7EC8; }"
                         "QLabel { color: #333333; font-size: 13px; }"
                         "QSpinBox, QLineEdit { background: #FFFFFF; color: #222222; border: 1px solid #CCCCCC; padding: 4px 8px; min-height: 24px; }"
                         "QPushButton { background: #D8DADC; color: #222222; border: none; padding: 8px 20px; font-size: 13px; }"
                         "QPushButton:hover { background: #C8CCCF; }"));

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(20, 18, 20, 18);
    root->setSpacing(12);

    auto* title = new QLabel(pt ? QStringLiteral("Editar cor") : QStringLiteral("Edit color"), this);
    title->setStyleSheet(QStringLiteral("font-size: 16px; font-weight: 500;"));
    root->addWidget(title);

    auto* mid = new QHBoxLayout();
    mid->setSpacing(16);

    auto* leftCol = new QVBoxLayout();
    leftCol->setSpacing(12);
    m_svSquare = new SvSquare(this);
    m_hueBar = new HueBar(this);
    leftCol->addWidget(m_svSquare);
    leftCol->addWidget(m_hueBar);
    mid->addLayout(leftCol);

    auto* rightCol = new QVBoxLayout();
    rightCol->setSpacing(6);
    m_previewBox = new QWidget(this);
    m_previewBox->setFixedSize(96, 68);
    rightCol->addWidget(m_previewBox);

    auto addField = [&](const QString& lbl, QWidget* edit) {
        rightCol->addWidget(new QLabel(lbl, this));
        rightCol->addWidget(edit);
    };
    m_spinR = new QSpinBox(this); m_spinR->setRange(0, 255); m_spinR->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_spinG = new QSpinBox(this); m_spinG->setRange(0, 255); m_spinG->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_spinB = new QSpinBox(this); m_spinB->setRange(0, 255); m_spinB->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_hexEdit = new QLineEdit(this);
    addField(pt ? QStringLiteral("Vermelho") : QStringLiteral("Red"), m_spinR);
    addField(pt ? QStringLiteral("Verde") : QStringLiteral("Green"), m_spinG);
    addField(pt ? QStringLiteral("Azul") : QStringLiteral("Blue"), m_spinB);
    addField(QStringLiteral("Hex"), m_hexEdit);
    rightCol->addStretch();
    mid->addLayout(rightCol);
    root->addLayout(mid);

    auto* btns = new QHBoxLayout();
    btns->setSpacing(12);
    auto* okBtn = new QPushButton(QStringLiteral("OK"), this);
    auto* cancelBtn = new QPushButton(pt ? QStringLiteral("Cancelar") : QStringLiteral("Cancel"), this);
    okBtn->setMinimumHeight(34);
    cancelBtn->setMinimumHeight(34);
    btns->addWidget(okBtn);
    btns->addWidget(cancelBtn);
    root->addLayout(btns);

    m_svSquare->onChanged = [this](qreal s, qreal v) {
        m_s = s; m_v = v;
        m_color = QColor::fromHsvF(m_h, m_s, m_v);
        syncControlsFromColor();
    };
    m_hueBar->onChanged = [this](qreal h) {
        m_h = h;
        m_color = QColor::fromHsvF(m_h, m_s, m_v);
        syncControlsFromColor();
    };

    auto onRgbEdit = [this]() {
        if (m_updating) return;
        m_color = QColor(m_spinR->value(), m_spinG->value(), m_spinB->value());
        float fh = 0, fs = 0, fv = 0;
        m_color.getHsvF(&fh, &fs, &fv);
        if (fh >= 0.0f) m_h = fh;
        m_s = fs; m_v = fv;
        syncControlsFromColor();
    };
    connect(m_spinR, &QSpinBox::valueChanged, this, onRgbEdit);
    connect(m_spinG, &QSpinBox::valueChanged, this, onRgbEdit);
    connect(m_spinB, &QSpinBox::valueChanged, this, onRgbEdit);
    connect(m_hexEdit, &QLineEdit::editingFinished, this, [this]() {
        if (m_updating) return;
        QString txt = m_hexEdit->text().trimmed();
        if (!txt.startsWith('#')) txt.prepend('#');
        QColor c(txt);
        if (c.isValid()) {
            m_color = c;
            float fh = 0, fs = 0, fv = 0;
            m_color.getHsvF(&fh, &fs, &fv);
            if (fh >= 0.0f) m_h = fh;
            m_s = fs; m_v = fv;
            syncControlsFromColor();
        }
    });
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    syncControlsFromColor();
}

void Paint3DColorDialog::syncControlsFromColor()
{
    m_updating = true;
    m_svSquare->setHsv(m_h, m_s, m_v);
    m_hueBar->setHue(m_h);
    m_previewBox->setStyleSheet(QStringLiteral("background: %1; border: 1px solid #999999;").arg(m_color.name()));
    m_spinR->setValue(m_color.red());
    m_spinG->setValue(m_color.green());
    m_spinB->setValue(m_color.blue());
    m_hexEdit->setText(m_color.name().mid(1));
    m_updating = false;
}

// =========================================================================
// Paint3DMenuOverlay (02-menu-arquivo.png)
// =========================================================================

Paint3DMenuOverlay::Paint3DMenuOverlay(QWidget* parent)
    : QWidget(parent)
{
    setAutoFillBackground(true);
    auto* hbox = new QHBoxLayout(this);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(0);

    // Left rail matching 02-menu-arquivo.png (width ~260px)
    m_leftRail = new QWidget(this);
    m_leftRail->setFixedWidth(256);
    auto* railLay = new QVBoxLayout(m_leftRail);
    railLay->setContentsMargins(0, 12, 0, 16);
    railLay->setSpacing(2);

    auto makeNavBtn = [&](const QString& text) {
        auto* b = new QPushButton(text, m_leftRail);
        b->setFlat(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumHeight(44);
        b->setIconSize(QSize(20, 20));
        b->setProperty("menuNav", true);
        return b;
    };

    m_btnBack     = makeNavBtn(QStringLiteral("Back"));
    m_btnNew      = makeNavBtn(QStringLiteral("New"));
    m_btnOpen     = makeNavBtn(QStringLiteral("Open"));
    m_btnInsert   = makeNavBtn(QStringLiteral("Insert"));
    m_btnSave     = makeNavBtn(QStringLiteral("Save"));
    m_btnSaveAs   = makeNavBtn(QStringLiteral("Save as"));
    m_btnPrint    = makeNavBtn(QStringLiteral("Print"));
    m_btnSettings = makeNavBtn(QStringLiteral("Settings"));

    railLay->addWidget(m_btnBack);
    railLay->addSpacing(10);
    railLay->addWidget(m_btnNew);
    railLay->addWidget(m_btnOpen);
    railLay->addWidget(m_btnInsert);
    railLay->addWidget(m_btnSave);
    railLay->addWidget(m_btnSaveAs);
    railLay->addWidget(m_btnPrint);
    railLay->addStretch();
    railLay->addWidget(m_btnSettings);
    hbox->addWidget(m_leftRail);

    // Right content stack (Open / Save As / Settings)
    m_rightStack = new QStackedWidget(this);

    // Page 0: Open + Recent Projects (02-menu-arquivo.png)
    auto* openPage = new QWidget(m_rightStack);
    auto* openLay = new QVBoxLayout(openPage);
    openLay->setContentsMargins(42, 32, 42, 32);
    openLay->setSpacing(18);
    auto* openHeading = new QLabel(QStringLiteral("Open"), openPage);
    openHeading->setObjectName(QStringLiteral("menuHeading"));
    openHeading->setProperty("menuKey", QStringLiteral("open"));
    openLay->addWidget(openHeading);

    auto* browseBtn = new QPushButton(QStringLiteral("Browse files"), openPage);
    browseBtn->setObjectName(QStringLiteral("menuActionBtn"));
    browseBtn->setProperty("menuKey", QStringLiteral("browse"));
    browseBtn->setFixedSize(180, 38);
    browseBtn->setCursor(Qt::PointingHandCursor);
    openLay->addWidget(browseBtn, 0, Qt::AlignLeft);

    auto* recentLbl = new QLabel(QStringLiteral("Recent projects"), openPage);
    recentLbl->setObjectName(QStringLiteral("menuSubHeading"));
    recentLbl->setProperty("menuKey", QStringLiteral("recent"));
    openLay->addWidget(recentLbl);

    auto* scroll = new QScrollArea(openPage);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    m_recentGridHost = new QWidget(scroll);
    new QGridLayout(m_recentGridHost);
    scroll->setWidget(m_recentGridHost);
    openLay->addWidget(scroll, 1);
    m_rightStack->addWidget(openPage);

    // Page 1: Save As (04-menu-guardar-como.png)
    auto* savePage = new QWidget(m_rightStack);
    auto* saveLay = new QVBoxLayout(savePage);
    saveLay->setContentsMargins(42, 32, 42, 32);
    saveLay->setSpacing(18);
    auto* saveHeading = new QLabel(QStringLiteral("Save as"), savePage);
    saveHeading->setObjectName(QStringLiteral("menuHeading"));
    saveHeading->setProperty("menuKey", QStringLiteral("save_as"));
    saveLay->addWidget(saveHeading);

    auto* cardsRow = new QHBoxLayout();
    cardsRow->setSpacing(18);
    m_imgCard = new QPushButton(QStringLiteral("  Image\n  PNG, JPEG, WebP, BMP, TIFF"), savePage);
    m_imgCard->setObjectName(QStringLiteral("menuSaveCard"));
    m_imgCard->setProperty("menuKey", QStringLiteral("save_img"));
    m_imgCard->setIconSize(QSize(28, 28));
    m_imgCard->setFixedSize(240, 110);
    m_imgCard->setCursor(Qt::PointingHandCursor);
    m_oraCard = new QPushButton(QStringLiteral("  OpenRaster Project\n  .ora (preserves all layers)"), savePage);
    m_oraCard->setObjectName(QStringLiteral("menuSaveCard"));
    m_oraCard->setProperty("menuKey", QStringLiteral("save_ora"));
    m_oraCard->setIconSize(QSize(28, 28));
    m_oraCard->setFixedSize(260, 110);
    m_oraCard->setCursor(Qt::PointingHandCursor);
    cardsRow->addWidget(m_imgCard);
    cardsRow->addWidget(m_oraCard);
    cardsRow->addStretch();
    saveLay->addLayout(cardsRow);
    saveLay->addStretch();
    m_rightStack->addWidget(savePage);

    // Page 2: Settings (Theme & Language)
    auto* setPage = new QWidget(m_rightStack);
    auto* setLay = new QVBoxLayout(setPage);
    setLay->setContentsMargins(42, 32, 42, 32);
    setLay->setSpacing(18);
    auto* setHeading = new QLabel(QStringLiteral("Settings"), setPage);
    setHeading->setObjectName(QStringLiteral("menuHeading"));
    setHeading->setProperty("menuKey", QStringLiteral("settings"));
    setLay->addWidget(setHeading);

    auto* darkRow = new QHBoxLayout();
    auto* darkLbl = new QLabel(QStringLiteral("Dark Mode"), setPage);
    darkLbl->setProperty("menuKey", QStringLiteral("dark_mode"));
    m_darkSwitch = new FluentSwitch(false, setPage);
    darkRow->addWidget(darkLbl);
    darkRow->addSpacing(20);
    darkRow->addWidget(m_darkSwitch);
    darkRow->addStretch();
    setLay->addLayout(darkRow);

    auto* langRow = new QHBoxLayout();
    auto* langLbl = new QLabel(QStringLiteral("Language:"), setPage);
    langLbl->setProperty("menuKey", QStringLiteral("language"));
    langRow->addWidget(langLbl);
    m_langPtBtn = new QPushButton(QStringLiteral("Português (PT)"), setPage);
    m_langEnBtn = new QPushButton(QStringLiteral("English (EN)"), setPage);
    m_langPtBtn->setObjectName(QStringLiteral("menuActionBtn"));
    m_langEnBtn->setObjectName(QStringLiteral("menuActionBtn"));
    m_langPtBtn->setCheckable(true);
    m_langEnBtn->setCheckable(true);
    m_langPtBtn->setFixedHeight(36);
    m_langEnBtn->setFixedHeight(36);
    langRow->addWidget(m_langPtBtn);
    langRow->addWidget(m_langEnBtn);
    langRow->addStretch();
    setLay->addLayout(langRow);
    setLay->addStretch();
    m_rightStack->addWidget(setPage);

    hbox->addWidget(m_rightStack, 1);

    connect(m_btnBack, &QPushButton::clicked, this, &Paint3DMenuOverlay::backRequested);
    connect(m_btnNew, &QPushButton::clicked, this, &Paint3DMenuOverlay::newRequested);
    connect(m_btnOpen, &QPushButton::clicked, this, [this]() { m_rightStack->setCurrentIndex(0); });
    connect(m_btnInsert, &QPushButton::clicked, this, &Paint3DMenuOverlay::insertImageRequested);
    connect(m_btnSave, &QPushButton::clicked, this, &Paint3DMenuOverlay::saveRequested);
    connect(m_btnSaveAs, &QPushButton::clicked, this, [this]() { m_rightStack->setCurrentIndex(1); });
    connect(m_btnPrint, &QPushButton::clicked, this, &Paint3DMenuOverlay::printRequested);
    connect(m_btnSettings, &QPushButton::clicked, this, [this]() { m_rightStack->setCurrentIndex(2); });

    connect(browseBtn, &QPushButton::clicked, this, &Paint3DMenuOverlay::openBrowseRequested);
    connect(m_imgCard, &QPushButton::clicked, this, &Paint3DMenuOverlay::exportImageRequested);
    connect(m_oraCard, &QPushButton::clicked, this, &Paint3DMenuOverlay::saveAsOraRequested);
    connect(m_darkSwitch, &FluentSwitch::toggled, this, &Paint3DMenuOverlay::darkModeToggled);
    connect(m_langPtBtn, &QPushButton::clicked, this, [this]() { emit languageChanged(true); });
    connect(m_langEnBtn, &QPushButton::clicked, this, [this]() { emit languageChanged(false); });

    rebuildStyle();
}

void Paint3DMenuOverlay::setThemeAndLang(bool dark, bool pt)
{
    m_dark = dark;
    m_pt = pt;
    m_darkSwitch->setChecked(dark);
    m_darkSwitch->setDarkMode(dark);

    m_btnBack->setText(pt ? QStringLiteral("  Anterior") : QStringLiteral("  Back"));
    m_btnNew->setText(pt ? QStringLiteral("  Novo") : QStringLiteral("  New"));
    m_btnOpen->setText(pt ? QStringLiteral("  Abrir") : QStringLiteral("  Open"));
    m_btnInsert->setText(pt ? QStringLiteral("  Inserir imagem") : QStringLiteral("  Insert image"));
    m_btnSave->setText(pt ? QStringLiteral("  Guardar") : QStringLiteral("  Save"));
    m_btnSaveAs->setText(pt ? QStringLiteral("  Guardar como") : QStringLiteral("  Save as"));
    m_btnPrint->setText(pt ? QStringLiteral("  Imprimir / PDF") : QStringLiteral("  Print / PDF"));
    m_btnSettings->setText(pt ? QStringLiteral("  Definições") : QStringLiteral("  Settings"));
    m_langPtBtn->setChecked(pt);
    m_langEnBtn->setChecked(!pt);

    const QColor ic = dark ? QColor(0xFF, 0xFF, 0xFF) : QColor(0x22, 0x28, 0x34);
    m_btnBack->setIcon(renderGlyphIcon(QStringLiteral("<line x1='19' y1='12' x2='5' y2='12'/><polyline points='12 19 5 12 12 5'/>"), ic));
    m_btnNew->setIcon(renderGlyphIcon(QStringLiteral("<path d='M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z'/><polyline points='14 2 14 8 20 8'/><line x1='12' y1='18' x2='12' y2='12'/><line x1='9' y1='15' x2='15' y2='15'/>"), ic));
    m_btnOpen->setIcon(renderGlyphIcon(QStringLiteral("<path d='M22 19a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h5l2 3h9a2 2 0 0 1 2 2z'/>"), ic));
    m_btnInsert->setIcon(renderGlyphIcon(QStringLiteral("<rect x='3' y='3' width='18' height='18' rx='2'/><circle cx='8.5' cy='8.5' r='1.5'/><polyline points='21 15 16 10 5 21'/>"), ic));
    m_btnSave->setIcon(renderGlyphIcon(QStringLiteral("<path d='M19 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11l5 5v11a2 2 0 0 1-2 2z'/><polyline points='17 21 17 13 7 13 7 21'/><polyline points='7 3 7 8 15 8'/>"), ic));
    m_btnSaveAs->setIcon(renderGlyphIcon(QStringLiteral("<path d='M17 3H5a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h14a2 2 0 0 0 2-2V7l-4-4z'/><polyline points='15 21 15 13 9 13 9 21'/><line x1='12' y1='6' x2='12' y2='10'/><line x1='10' y1='8' x2='14' y2='8'/>"), ic));
    m_btnPrint->setIcon(renderGlyphIcon(QStringLiteral("<polyline points='6 9 6 2 18 2 18 9'/><path d='M6 18H4a2 2 0 0 1-2-2v-5a2 2 0 0 1 2-2h16a2 2 0 0 1 2 2v5a2 2 0 0 1-2 2h-2'/><rect x='6' y='14' width='12' height='8'/>"), ic));
    m_btnSettings->setIcon(renderGlyphIcon(QStringLiteral("<circle cx='12' cy='12' r='3'/><path d='M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9c.26.6.85 1 1.51 1H21a2 2 0 0 1 0 4h-.09c-.66 0-1.25.4-1.51 1z'/>"), ic));
    if (m_imgCard) m_imgCard->setIcon(renderGlyphIcon(QStringLiteral("<rect x='3' y='3' width='18' height='18' rx='2'/><circle cx='8.5' cy='8.5' r='1.5'/><polyline points='21 15 16 10 5 21'/>"), ic, QSize(28, 28)));
    if (m_oraCard) m_oraCard->setIcon(renderGlyphIcon(QStringLiteral("<polygon points='12 2 2 7 12 12 22 7 12 2'/><polyline points='2 12 12 17 22 12'/><polyline points='2 17 12 22 22 17'/>"), ic, QSize(28, 28)));

    for (auto* lbl : findChildren<QLabel*>()) {
        QString k = lbl->property("menuKey").toString();
        if (k == QLatin1String("open")) lbl->setText(pt ? QStringLiteral("Abrir") : QStringLiteral("Open"));
        else if (k == QLatin1String("recent")) lbl->setText(pt ? QStringLiteral("Projetos recentes") : QStringLiteral("Recent projects"));
        else if (k == QLatin1String("save_as")) lbl->setText(pt ? QStringLiteral("Guardar como") : QStringLiteral("Save as"));
        else if (k == QLatin1String("settings")) lbl->setText(pt ? QStringLiteral("Definições") : QStringLiteral("Settings"));
        else if (k == QLatin1String("dark_mode")) lbl->setText(pt ? QStringLiteral("Modo escuro") : QStringLiteral("Dark mode"));
        else if (k == QLatin1String("language")) lbl->setText(pt ? QStringLiteral("Idioma:") : QStringLiteral("Language:"));
    }
    for (auto* btn : findChildren<QPushButton*>()) {
        QString k = btn->property("menuKey").toString();
        if (k == QLatin1String("browse"))
            btn->setText(pt ? QStringLiteral("Procurar ficheiros") : QStringLiteral("Browse files"));
        else if (k == QLatin1String("save_img"))
            btn->setText(pt ? QStringLiteral("Imagem\nPNG, JPEG, WebP, BMP, TIFF")
                            : QStringLiteral("Image\nPNG, JPEG, WebP, BMP, TIFF"));
        else if (k == QLatin1String("save_ora"))
            btn->setText(pt ? QStringLiteral("Projeto OpenRaster\n.ora (mantém todas as camadas)")
                            : QStringLiteral("OpenRaster Project\n.ora (preserves all layers)"));
    }
    rebuildStyle();
}

void Paint3DMenuOverlay::refreshRecentFiles(const QStringList& recentPaths)
{
    auto* grid = qobject_cast<QGridLayout*>(m_recentGridHost->layout());
    if (!grid) return;
    while (QLayoutItem* item = grid->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->setParent(nullptr);
            w->deleteLater();
        }
        delete item;
    }
    int col = 0, row = 0;
    for (const QString& path : recentPaths) {
        QFileInfo fi(path);
        if (!fi.exists()) continue;
        auto* card = new QPushButton(fi.fileName(), m_recentGridHost);
        card->setObjectName(QStringLiteral("menuSaveCard"));
        card->setFixedSize(200, 96);
        card->setToolTip(path);
        card->setCursor(Qt::PointingHandCursor);
        connect(card, &QPushButton::clicked, this, [this, path]() { emit openFileRequested(path); });
        grid->addWidget(card, row, col);
        if (++col >= 3) { col = 0; ++row; }
    }
    grid->setRowStretch(row + 1, 1);
    grid->setColumnStretch(3, 1);
}

void Paint3DMenuOverlay::rebuildStyle()
{
    QString railBg = m_dark ? QStringLiteral("#20242B") : QStringLiteral("#EAECEF");
    QString rightBg = m_dark ? QStringLiteral("#181B20") : QStringLiteral("#F7F8FA");
    QString textCol = m_dark ? QStringLiteral("#FFFFFF") : QStringLiteral("#222222");
    QString cardBg = m_dark ? QStringLiteral("#262B34") : QStringLiteral("#FFFFFF");
    QString hoverBg = m_dark ? QStringLiteral("#303642") : QStringLiteral("#DCE1E8");
    QString borderCol = m_dark ? QStringLiteral("#3C4452") : QStringLiteral("#D0D5DC");

    setStyleSheet(QStringLiteral(
        "Paint3DMenuOverlay { background: %1; color: %2; }"
        "QPushButton[menuNav=\"true\"] { text-align: left; padding-left: 24px; font-size: 14px; color: %2; border: none; background: transparent; }"
        "QPushButton[menuNav=\"true\"]:hover { background: %4; }"
        "QLabel#menuHeading { font-size: 24px; font-weight: 400; color: %2; }"
        "QLabel#menuSubHeading { font-size: 16px; color: %2; }"
        "QLabel { color: %2; font-size: 14px; }"
        "QPushButton#menuActionBtn { background: %4; color: %2; border: 1px solid %5; padding: 6px 16px; font-size: 13px; }"
        "QPushButton#menuActionBtn:hover { border-color: #0067B8; }"
        "QPushButton#menuActionBtn:checked { background: #0067B8; color: #FFFFFF; border-color: #0067B8; }"
        "QPushButton#menuSaveCard { background: %3; color: %2; border: 1px solid %5; font-size: 13px; padding: 12px; text-align: left; }"
        "QPushButton#menuSaveCard:hover { border: 2px solid #0067B8; }"
    ).arg(rightBg, textCol, cardBg, hoverBg, borderCol));
    m_leftRail->setStyleSheet(QStringLiteral("background: %1; border-right: 1px solid %2;").arg(railBg, borderCol));
}

} // namespace ui
