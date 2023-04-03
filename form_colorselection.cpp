/// TODO Deprecated

#include "form_colorselection.h"
#include "ui_form_colorselection.h"

ColorSelectionForm::ColorSelectionForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ColorSelectionForm)
{
    ui->setupUi(this);
    connect(ui->add_color_button, &QPushButton::clicked, this, &ColorSelectionForm::onAddColorClicked);
}

ColorSelectionForm::~ColorSelectionForm()
{
    delete ui;
}

void ColorSelectionForm::onAddColorClicked()
{
    emit addColorToPalette();
}
