/// TODO Deprecated

#ifndef FORM_COLORSELECTION_H
#define FORM_COLORSELECTION_H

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

#endif // FORM_COLORSELECTION_H
