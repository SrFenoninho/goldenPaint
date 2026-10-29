#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include "check.h"
#include "canvas_item.h"

#include <algorithm>
#include <cstdint>
#include <vector>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);
    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    window->requestActivate();
    QTest::qWait(20);
    QCoreApplication::processEvents();

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);

    auto clickItem = [&](const char* objectName) {
        auto* item = window->findChild<QQuickItem*>(objectName);
        CHECK(item != nullptr);
        CHECK(item->isVisible());
        const QPoint pos = item->mapToScene(QPointF(item->width() / 2.0, item->height() / 2.0)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pos);
        QCoreApplication::processEvents();
        return item;
    };

    auto toWin = [&](int cx, int cy) -> QPoint {
        return canvasItem->mapToScene(QPointF(cx, cy)).toPoint();
    };

    auto typeText = [&](const QString& s) {
        auto* input = window->findChild<QQuickItem*>("textBoxInput");
        CHECK(input != nullptr);
        input->forceActiveFocus();
        QCoreApplication::processEvents();
        for (QChar ch : s) {
            QKeyEvent press(QEvent::KeyPress, 0, Qt::NoModifier, QString(ch));
            QKeyEvent release(QEvent::KeyRelease, 0, Qt::NoModifier, QString(ch));
            QCoreApplication::sendEvent(input, &press);
            QCoreApplication::sendEvent(input, &release);
        }
        QCoreApplication::processEvents();
    };

    clickItem("btnTabText");
    CHECK(window->property("activeTab").toInt() == 3);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);

    auto* comboFont = window->findChild<QQuickItem*>("comboFontFamily");
    auto* inputSize = window->findChild<QQuickItem*>("inputFontSize");
    auto* btnBold = window->findChild<QQuickItem*>("btnTextBold");
    auto* btnItalic = window->findChild<QQuickItem*>("btnTextItalic");
    auto* btnUnderline = window->findChild<QQuickItem*>("btnTextUnderline");
    auto* btnLeft = window->findChild<QQuickItem*>("btnAlignLeft");
    auto* btnCenter = window->findChild<QQuickItem*>("btnAlignCenter");
    auto* btnRight = window->findChild<QQuickItem*>("btnAlignRight");
    auto* switchBg = window->findChild<QQuickItem*>("switchTextBg");
    CHECK(comboFont != nullptr && inputSize != nullptr);
    CHECK(btnBold != nullptr && btnItalic != nullptr && btnUnderline != nullptr);
    CHECK(btnLeft != nullptr && btnCenter != nullptr && btnRight != nullptr && switchBg != nullptr);

    // Medidas de specs/ui/painel-texto.md: lista 280x36, tamanho 80x36, botoes 36x36
    CHECK(static_cast<int>(comboFont->width()) == 280);
    CHECK(static_cast<int>(comboFont->height()) == 36);
    CHECK(static_cast<int>(inputSize->width()) == 80);
    CHECK(static_cast<int>(inputSize->height()) == 36);
    CHECK(static_cast<int>(btnBold->width()) == 36 && static_cast<int>(btnBold->height()) == 36);
    CHECK(static_cast<int>(btnLeft->width()) == 36 && static_cast<int>(btnLeft->height()) == 36);
    CHECK(!canvasItem->fontFamilies().isEmpty());

    const std::vector<uint8_t> initialBytes = canvasItem->layerStack().activeLayer().canvas().rawData();

    // 1. Abrir caixa em (120, 100), digitar e cancelar com Escape antes de fixar
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(120, 100));
    QCoreApplication::processEvents();
    CHECK(canvasItem->textBoxActive());
    // Largura inicial 240 px, altura inicial 80 px
    CHECK(canvasItem->textBoxRect() == QRect(120, 100, 240, 80));

    auto* textBoxInput = window->findChild<QQuickItem*>("textBoxInput");
    CHECK(textBoxInput != nullptr && textBoxInput->isVisible());
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();

    typeText(QStringLiteral("Cancelar"));
    CHECK(canvasItem->textContent() == QStringLiteral("Cancelar"));

    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->textBoxActive());
    CHECK(!canvasItem->canUndo());
    CHECK(canvasItem->layerStack().activeLayer().canvas().rawData() == initialBytes);

    // 2. Ativar estilos, cor vermelha pura, digitar e fixar clicando fora; desfazer e refazer byte a byte
    clickItem("btnTextBold");
    clickItem("btnTextItalic");
    clickItem("btnTextUnderline");
    CHECK(canvasItem->textBold());
    CHECK(canvasItem->textItalic());
    CHECK(canvasItem->textUnderline());

    canvasItem->setTextFontSize(26);
    CHECK(canvasItem->textFontSize() == 26);
    canvasItem->setActiveColor(QColor(255, 0, 0, 255));

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(80, 80));
    QCoreApplication::processEvents();
    CHECK(canvasItem->textBoxActive());
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("Texto 2D"));

    // Clicar fora em (20, 20) fixa o texto na camada ativa
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(20, 20));
    QCoreApplication::processEvents();
    CHECK(!canvasItem->textBoxActive());
    CHECK(canvasItem->canUndo());

    const auto& layer0 = canvasItem->layerStack().activeLayer().canvas();
    const std::vector<uint8_t> afterRedText = layer0.rawData();
    CHECK(afterRedText != initialBytes);

    // Conta manual Porter-Duff Over de vermelho (255, 0, 0, a) sobre fundo branco (255, 255, 255, 255):
    // outR = (255*a + 255*(255 - a)) / 255 = 255; outG = (0*a + 255*(255 - a)) / 255 = 255 - a < 255 para a > 0; outB = outG.
    int redTintedPixels = 0;
    for (int y = 80; y < 180; ++y) {
        for (int x = 80; x < 320; ++x) {
            const golden::Color c = layer0.pixel(x, y);
            if (c.g < 255 || c.b < 255) {
                CHECK(c.r == 255);
                CHECK(c.g == c.b);
                CHECK(c.a == 255);
                ++redTintedPixels;
            }
        }
    }
    CHECK(redTintedPixels > 50);

    // Ctrl+Z desfaz byte a byte; Ctrl+Y refaz byte a byte
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerStack().activeLayer().canvas().rawData() == initialBytes);

    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerStack().activeLayer().canvas().rawData() == afterRedText);

    canvasItem->undo();
    canvasItem->setTextBold(false);
    canvasItem->setTextItalic(false);
    canvasItem->setTextUnderline(false);

    // 3. Alinhamento exclusivo Esquerda vs Direita e fixacao ao mudar de ferramenta
    canvasItem->addLayer();
    CHECK(canvasItem->activeLayerIndex() == 1);

    auto centroidXInBox = [&](int bx, int by, int bw, int bh) -> double {
        const auto& c = canvasItem->layerStack().activeLayer().canvas();
        double sumX = 0.0;
        double sumW = 0.0;
        for (int y = by; y < by + bh; ++y) {
            for (int x = bx; x < bx + bw; ++x) {
                const uint8_t a = c.pixel(x, y).a;
                if (a > 0) {
                    sumX += static_cast<double>(x) * static_cast<double>(a);
                    sumW += static_cast<double>(a);
                }
            }
        }
        CHECK(sumW > 0.0);
        return sumX / sumW;
    };

    clickItem("btnTabText");
    clickItem("btnAlignLeft");
    CHECK(canvasItem->textAlignment() == 0);

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(100, 100));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("OI"));

    // Mudar para o separador Pinceis fixa automaticamente o texto pendente
    clickItem("btnTabBrushes");
    CHECK(!canvasItem->textBoxActive());
    // Conta manual: caixa [100, 340) tem centro geometrico em 100 + 240 / 2 = 220; alinhado a esquerda fica < 220
    const double cxLeft = centroidXInBox(100, 100, 240, 80);
    CHECK(cxLeft < 200.0);
    canvasItem->undo();

    clickItem("btnTabText");
    clickItem("btnAlignCenter");
    CHECK(canvasItem->textAlignment() == 1);
    clickItem("btnAlignRight");
    CHECK(canvasItem->textAlignment() == 2);

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(100, 100));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("OI"));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(20, 20));
    QCoreApplication::processEvents();
    // Conta manual: alinhado a direita na caixa [100, 340) coloca centroide acima do meio 220
    const double cxRight = centroidXInBox(100, 100, 240, 80);
    CHECK(cxRight > 240.0);
    CHECK(cxRight > cxLeft + 80.0);
    canvasItem->undo();

    // 4. Quebra automatica de linha ao estreitar pela alca lateral direita
    clickItem("btnAlignLeft");
    auto spanYActiveLayer = [&]() -> int {
        const auto& c = canvasItem->layerStack().activeLayer().canvas();
        int minY = c.height();
        int maxY = -1;
        for (int y = 0; y < c.height(); ++y) {
            for (int x = 0; x < c.width(); ++x) {
                if (c.pixel(x, y).a > 0) {
                    minY = std::min(minY, y);
                    maxY = std::max(maxY, y);
                }
            }
        }
        CHECK(maxY >= minY);
        return maxY - minY + 1;
    };

    canvasItem->setTextFontSize(18);
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(60, 60));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("Linha longa com varias palavras"));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(10, 10));
    QCoreApplication::processEvents();
    const int heightWide = spanYActiveLayer();
    canvasItem->undo();

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(60, 60));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("Linha longa com varias palavras"));

    auto* handle = window->findChild<QQuickItem*>("textBoxResizeHandle");
    CHECK(handle != nullptr && handle->isVisible());
    const QPoint hStart = handle->mapToScene(QPointF(handle->width() / 2.0, handle->height() / 2.0)).toPoint();
    // Conta manual: estreitar 150 px reduz largura de 240 para 240 - 150 = 90 px, forcando quebra em varias linhas
    const QPoint hEnd(hStart.x() - static_cast<int>(std::round(150.0 * canvasItem->zoom())), hStart.y());
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, hStart);
    QTest::mouseMove(window, hEnd);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, hEnd);
    QCoreApplication::processEvents();
    CHECK(canvasItem->textBoxRect().width() <= 100);

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(10, 10));
    QCoreApplication::processEvents();
    const int heightNarrow = spanYActiveLayer();
    // Conta manual: caixa estreita (90 px) quebra o texto em varias linhas aumentando a altura (heightNarrow > heightWide + 15)
    CHECK(heightNarrow > heightWide + 15);
    canvasItem->undo();

    // 4b. Alargar a caixa de texto: demonstrar que alargar a caixa reduz a altura ocupada
    // Regra: texto longo numa caixa estreita aumenta a altura, e alargar a caixa reduz a altura.
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(60, 60));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("Linha longa com varias palavras"));

    auto* handle2 = window->findChild<QQuickItem*>("textBoxResizeHandle");
    CHECK(handle2 != nullptr && handle2->isVisible());
    const QPoint hStart2 = handle2->mapToScene(QPointF(handle2->width() / 2.0, handle2->height() / 2.0)).toPoint();
    // Estreitar primeiro para ~90 px
    const QPoint hNarrow(hStart2.x() - static_cast<int>(std::round(150.0 * canvasItem->zoom())), hStart2.y());
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, hStart2);
    QTest::mouseMove(window, hNarrow);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, hNarrow);
    QCoreApplication::processEvents();
    CHECK(canvasItem->textBoxRect().width() <= 100);

    // Agora alargar a caixa arrastando a alca para a direita (+200 px)
    const QPoint hCurrent = handle2->mapToScene(QPointF(handle2->width() / 2.0, handle2->height() / 2.0)).toPoint();
    const QPoint hWide(hCurrent.x() + static_cast<int>(std::round(200.0 * canvasItem->zoom())), hCurrent.y());
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, hCurrent);
    QTest::mouseMove(window, hWide);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, hWide);
    QCoreApplication::processEvents();
    CHECK(canvasItem->textBoxRect().width() >= 250);

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(10, 10));
    QCoreApplication::processEvents();
    const int heightWidened = spanYActiveLayer();
    // Conta manual: ao alargar a caixa (>= 250 px), o texto quebra em menos linhas, reduzindo a altura (heightWidened < heightNarrow)
    CHECK(heightWidened < heightNarrow);
    canvasItem->undo();

    // 5. Fundo transparente vs fundo opaco da caixa em camada transparente
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(70, 70));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("X"));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(10, 10));
    QCoreApplication::processEvents();

    int transparentCount = 0;
    for (int y = 70; y < 150; ++y) {
        for (int x = 70; x < 310; ++x) {
            if (canvasItem->layerStack().activeLayer().canvas().pixel(x, y).a == 0) {
                ++transparentCount;
            }
        }
    }
    CHECK(transparentCount > 10000);
    canvasItem->undo();

    clickItem("switchTextBg");
    CHECK(canvasItem->textOpaqueBackground());
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(70, 70));
    QCoreApplication::processEvents();
    textBoxInput->forceActiveFocus();
    QCoreApplication::processEvents();
    typeText(QStringLiteral("X"));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(10, 10));
    QCoreApplication::processEvents();

    // Conta manual: caixa 240 x 80 = 19200 pixeis todos preenchidos com alfa opaco 255
    int opaqueCount = 0;
    for (int y = 70; y < 150; ++y) {
        for (int x = 70; x < 310; ++x) {
            if (canvasItem->layerStack().activeLayer().canvas().pixel(x, y).a == 255) {
                ++opaqueCount;
            }
        }
    }
    CHECK(opaqueCount == 240 * 80);
    canvasItem->undo();

    // 6. Recusa abrir caixa de texto quando a camada ativa esta escondida
    const std::vector<uint8_t> beforeHidden = canvasItem->layerStack().activeLayer().canvas().rawData();
    canvasItem->setLayerVisibility(canvasItem->activeLayerIndex(), false);
    CHECK(canvasItem->isActiveLayerHidden());
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, toWin(90, 90));
    QCoreApplication::processEvents();
    CHECK(!canvasItem->textBoxActive());
    CHECK(canvasItem->layerStack().activeLayer().canvas().rawData() == beforeHidden);

    return 0;
}
