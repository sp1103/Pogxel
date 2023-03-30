#ifndef COLORSELECTIONFORM_H
#define COLORSELECTIONFORM_H

#include <QWidget>

namespace Ui {
class ColorSelectionForm;
}

class ColorSelectionForm : public QWidget
{
    Q_OBJECT

public:
    explicit ColorSelectionForm(QWidget *parent = nullptr);
    ~ColorSelectionForm();

private:
    Ui::ColorSelectionForm *ui;

signals:
    void addColorToPalette();

public slots:
    void onAddColorClicked();
};

#endif // COLORSELECTIONFORM_H
