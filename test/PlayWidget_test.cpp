#include "PlayWidget.hpp"

#include <QApplication>
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

#include <gtest/gtest.h>

TEST(PlayWidgetTest, TwoPlayersCanAlternateAndRequestHint) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    static int argc = 1;
    static char appName[] = "lab2_tests";
    static char* argv[] = {appName, nullptr};
    QApplication app(argc, argv);
    PlayWidget widget;

    auto* mode = widget.findChild<QComboBox*>();
    ASSERT_NE(mode, nullptr);
    mode->setCurrentIndex(1);

    auto* grid = widget.findChild<QGridLayout*>();
    ASSERT_NE(grid, nullptr);
    auto cell = [grid](int row, int col) {
        return qobject_cast<QPushButton*>(
            grid->itemAtPosition(row, col)->widget());
    };

    cell(0, 0)->click();
    cell(1, 0)->click();
    cell(0, 1)->click();
    cell(1, 1)->click();
    EXPECT_EQ(cell(0, 0)->text(), "X");
    EXPECT_EQ(cell(1, 0)->text(), "O");

    QPushButton* hint = nullptr;
    for (auto* button : widget.findChildren<QPushButton*>())
        if (button->text() == "Подсказать ход")
            hint = button;
    ASSERT_NE(hint, nullptr);
    ASSERT_TRUE(hint->isEnabled());
    hint->click();

    EXPECT_TRUE(cell(0, 2)->styleSheet().contains("#ffe39b"));
    bool foundHint = false;
    for (auto* label : widget.findChildren<QLabel*>())
        foundHint |= label->text().contains("Подсказка для X: строка 1, столбец 3");
    EXPECT_TRUE(foundHint);

    cell(0, 2)->click();
    EXPECT_EQ(cell(0, 2)->text(), "X");
    EXPECT_FALSE(hint->isEnabled());

    mode->setCurrentIndex(0);
    EXPECT_EQ(cell(0, 0)->text(), "");
    EXPECT_TRUE(hint->isHidden());

    cell(0, 0)->click();
    QApplication::processEvents();
    EXPECT_EQ(cell(0, 0)->text(), "X");
    int oCount = 0;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            oCount += cell(row, col)->text() == "O";
    EXPECT_EQ(oCount, 1);

    mode->setCurrentIndex(1);
    cell(0, 0)->click();
    hint->click();
    bool foundHintForO = false;
    for (auto* label : widget.findChildren<QLabel*>())
        foundHintForO |= label->text().contains("Подсказка для O:");
    EXPECT_TRUE(foundHintForO);

    int highlightedEmptyCells = 0;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            highlightedEmptyCells += cell(row, col)->text().isEmpty() &&
                cell(row, col)->styleSheet().contains("#ffe39b");
    EXPECT_EQ(highlightedEmptyCells, 1);
}
