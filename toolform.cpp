#include "toolform.h"
#include "ui_toolform.h"

ToolForm::ToolForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ToolForm)
{
    ui->setupUi(this);
}

ToolForm::~ToolForm()
{
    delete ui;
}
