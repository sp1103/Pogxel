#include "timelineform.h"
#include "ui_timelineform.h"

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm)
{
    ui->setupUi(this);
}

TimelineForm::~TimelineForm()
{
    delete ui;
}
