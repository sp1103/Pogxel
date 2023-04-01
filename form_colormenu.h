#ifndef FORM_COLORMENU_H
#define FORM_COLORMENU_H

#include "qcolordialog.h"
#include <QWidget>

namespace Ui {
class Form_ColorMenu;
}

class Form_ColorMenu : public QWidget
{
    Q_OBJECT

public:
    explicit Form_ColorMenu(QWidget *parent = nullptr);
    ~Form_ColorMenu();

private:

    Ui::Form_ColorMenu *ui;

    QColor currentColor;

    QWidget* parentForPaletteButtons;

    QColorDialog *colorDialogOptionsWidget;

    size_t currentPaletteColumn;
    size_t currentPaletteRow;

    void addPaletteButton();

private slots:

    void onPaletteButtonClick(QColor color);

    void onAddPaletteButton();

    void setColor();

signals:

    void colorChange(QColor color);

};

#endif // FORM_COLORMENU_H
