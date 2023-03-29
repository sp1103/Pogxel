#ifndef PALETTEFORM_H
#define PALETTEFORM_H

#include <QWidget>

namespace Ui {
class PaletteForm;
}

class PaletteForm : public QWidget
{
    Q_OBJECT

public:
    explicit PaletteForm(QWidget *parent = nullptr);
    ~PaletteForm();

public slots:
    void onPaletteButtonClick(QColor color);
    void addPalette(QColor);

private:
    Ui::PaletteForm *ui;
    QWidget* parentForPaletteButtons;
    size_t currentPaletteColumn;
    size_t currentPaletteRow;

    void addPaletteButton(QColor color);

};

#endif // PALETTEFORM_H
