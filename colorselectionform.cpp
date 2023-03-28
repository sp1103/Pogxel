#include "colorselectionform.h"
#include "ui_colorselectionform.h"

ColorSelectionForm::ColorSelectionForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ColorSelectionForm)
{
    ui->setupUi(this);
}

ColorSelectionForm::~ColorSelectionForm()
{
    delete ui;
}
