/// TODO Deprecated

#ifndef FORM_PALETTE_H
#define FORM_PALETTE_H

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
    void addPaletteButton(QColor);

signals:
    void setCurrentColor(QColor color);

private:
    Ui::PaletteForm *ui;
    size_t currentPaletteColumn;
    size_t currentPaletteRow;
};

#endif // FORM_PALETTE_H
