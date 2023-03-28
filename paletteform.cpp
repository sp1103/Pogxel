#include "paletteform.h"
#include "ui_paletteform.h"

PaletteForm::PaletteForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PaletteForm)
{
    ui->setupUi(this);
}

PaletteForm::~PaletteForm()
{
    delete ui;
}
