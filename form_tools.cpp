/*!
 * Reviewed By Joren Larm
*/

#include "form_tools.h"
#include "ui_form_tools.h"

ToolsForm::ToolsForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ToolsForm)
{
    ui->setupUi(this);

    // Icon assignment
    QIcon pencilIcon(":/graphics/images/pen_icon");
    ui->pencil_button->setIcon(pencilIcon);
    ui->pencil_button->setIconSize(QSize(32, 32));

    QIcon eraserIcon(":/graphics/images/eraser_icon");
    ui->eraser_button->setIcon(eraserIcon);
    ui->eraser_button->setIconSize(QSize(32, 32));

    // Tool Signal Connection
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
