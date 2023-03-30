#include "form_timeline.h"
#include "ui_timelineform.h"

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm)
{
    ui->setupUi(this);
    connect(ui->play_button, &QPushButton::clicked, this, &TimelineForm::onPlayButtonClicked);
    connect(ui->stop_button, &QPushButton::clicked, this, &TimelineForm::onStopButtonClicked);
}

TimelineForm::~TimelineForm()
{
    delete ui;
}

void TimelineForm::onPlayButtonClicked()
{
    emit playButtonClicked();
}

void TimelineForm::onStopButtonClicked()
{
    emit stopButtonClicked();
}
