// Golden Paint - Custom Paint 3D Fluent Widgets & Modals
// Matches original Paint 3D screenshots: 02-menu-arquivo, 07-seletor-cor-hsv, 11-painel-efeitos, 12-painel-tela

#pragma once

#include "krita_engine/krita_shapes.h"

#include <QColor>
#include <QDialog>
#include <QIcon>
#include <QLineEdit>
#include <QProxyStyle>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QWidget>

namespace ui {

// Crisp SVG / vector icon loaders
QIcon loadSvgIcon(const QString& path, const QSize& sz = QSize(24, 24));
QIcon renderShapeIcon(krita_engine::Shape2DKind kind, bool dark, const QSize& sz = QSize(28, 28));
QIcon renderGlyphIcon(const QString& svgBody, const QColor& strokeColor, const QSize& sz = QSize(20, 20));
QIcon renderWhiteGlyphIcon(const QString& svgBody, const QSize& sz = QSize(22, 22));

// ProxyStyle so clicking anywhere on ANY QSlider jumps smoothly under the mouse
class AbsoluteSliderStyle : public QProxyStyle {
public:
    using QProxyStyle::QProxyStyle;
    int styleHint(StyleHint hint, const QStyleOption* option = nullptr,
                  const QWidget* widget = nullptr, QStyleHintReturn* returnData = nullptr) const override
    {
        if (hint == QStyle::SH_Slider_AbsoluteSetButtons)
            return Qt::LeftButton | Qt::MiddleButton;
        return QProxyStyle::styleHint(hint, option, widget, returnData);
    }
};

// Paint 3D Fluent pill toggle switch (12-painel-tela.png)
class FluentSwitch : public QWidget {
    Q_OBJECT
public:
    explicit FluentSwitch(bool checked = false, QWidget* parent = nullptr);
    bool isChecked() const { return m_checked; }
    void setChecked(bool checked);
    void setDarkMode(bool dark);

signals:
    void toggled(bool checked);

protected:
    QSize sizeHint() const override { return QSize(44, 22); }
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;

private:
    bool m_checked = false;
    bool m_dark = false;
};

// Paint 3D circular "Roda de luzes" (11-painel-efeitos.png)
class LightWheelWidget : public QWidget {
    Q_OBJECT
public:
    explicit LightWheelWidget(QWidget* parent = nullptr);
    qreal angleDeg() const { return m_angleDeg; }
    qreal strength() const { return m_strength; }
    void setDarkMode(bool dark);
    void reset();

signals:
    void lightChanged(qreal angleDeg, qreal strength);

protected:
    QSize sizeHint() const override { return QSize(176, 176); }
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* ev) override;
    void mouseMoveEvent(QMouseEvent* ev) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    void updateFromPos(const QPointF& pos);

    qreal m_angleDeg = 315.0;
    qreal m_strength = 0.0;
    bool m_dragging = false;
    bool m_dark = false;
};

// Paint 3D "Editar cor" HSV Color Picker Modal (07-seletor-cor-hsv.png)
class Paint3DColorDialog : public QDialog {
    Q_OBJECT
public:
    explicit Paint3DColorDialog(const QColor& initial, bool dark, bool pt, QWidget* parent = nullptr);
    QColor selectedColor() const { return m_color; }

private:
    class SvSquare;
    class HueBar;

    void syncControlsFromColor();

    QColor m_color;
    qreal m_h = 0.65, m_s = 0.7, m_v = 0.8;
    bool m_updating = false;

    SvSquare* m_svSquare = nullptr;
    HueBar* m_hueBar = nullptr;
    QWidget* m_previewBox = nullptr;
    QSpinBox* m_spinR = nullptr;
    QSpinBox* m_spinG = nullptr;
    QSpinBox* m_spinB = nullptr;
    QLineEdit* m_hexEdit = nullptr;
};

// Paint 3D full-window File Menu overlay (02-menu-arquivo.png)
class Paint3DMenuOverlay : public QWidget {
    Q_OBJECT
public:
    explicit Paint3DMenuOverlay(QWidget* parent = nullptr);
    void setThemeAndLang(bool dark, bool pt);
    void refreshRecentFiles(const QStringList& recentPaths);

signals:
    void backRequested();
    void newRequested();
    void openFileRequested(const QString& path);
    void openBrowseRequested();
    void insertImageRequested();
    void saveRequested();
    void saveAsOraRequested();
    void exportImageRequested();
    void printRequested();
    void darkModeToggled(bool dark);
    void languageChanged(bool pt);

private:
    void rebuildStyle();

    bool m_dark = false;
    bool m_pt = true;

    QWidget* m_leftRail = nullptr;
    QStackedWidget* m_rightStack = nullptr;
    QWidget* m_recentGridHost = nullptr;
    FluentSwitch* m_darkSwitch = nullptr;
    QPushButton* m_langEnBtn = nullptr;
    QPushButton* m_langPtBtn = nullptr;

    QPushButton* m_btnBack = nullptr;
    QPushButton* m_btnNew = nullptr;
    QPushButton* m_btnOpen = nullptr;
    QPushButton* m_btnInsert = nullptr;
    QPushButton* m_btnSave = nullptr;
    QPushButton* m_btnSaveAs = nullptr;
    QPushButton* m_btnPrint = nullptr;
    QPushButton* m_btnSettings = nullptr;
    QPushButton* m_imgCard = nullptr;
    QPushButton* m_oraCard = nullptr;
};

} // namespace ui
