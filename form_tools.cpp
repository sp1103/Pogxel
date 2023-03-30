#include "form_tools.h"
#include "ui_toolform.h"

ToolForm::ToolForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ToolForm)
{
    ui->setupUi(this);

    connect(ui->pencil_button, &QPushButton::clicked, this, &ToolForm::onPenToolClicked);
    connect(ui->eraser_button, &QPushButton::clicked, this, &ToolForm::onEraserToolClicked);
}

ToolForm::~ToolForm()
{
    delete ui;
}

void ToolForm::onPenToolClicked()
{
    ui->eraser_button->setChecked(false);
    ui->pencil_button->setChecked(true);
    emit toolSelected(1);
}

void ToolForm::onEraserToolClicked()
{
    ui->eraser_button->setChecked(true);
    ui->pencil_button->setChecked(false);
    emit toolSelected(0);
}
