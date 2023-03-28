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

private:
    Ui::PaletteForm *ui;
};

#endif // PALETTEFORM_H
