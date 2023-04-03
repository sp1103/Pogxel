#include "form_tools.h"
#include "ui_form_tools.h"

ToolsForm::ToolsForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ToolsForm)
{
    ui->setupUi(this);

    connect(ui->pencil_button, &QPushButton::clicked, this, &ToolsForm::onPenToolClicked);
    connect(ui->eraser_button, &QPushButton::clicked, this, &ToolsForm::onEraserToolClicked);
}

ToolsForm::~ToolsForm()
{
    delete ui;
}

void ToolsForm::onPenToolClicked()
{
    ui->eraser_button->setChecked(false);
    ui->pencil_button->setChecked(true);
    emit toolSelected(ToolsEnum::pencilTool);
}

void ToolsForm::onEraserToolClicked()
{
    ui->eraser_button->setChecked(true);
    ui->pencil_button->setChecked(false);
    emit toolSelected(ToolsEnum::eraserTool);
}
