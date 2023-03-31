#include "form_timeline.h"
#include "ui_timelineform.h"

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm)
{
    ui->setupUi(this);

    sequence = new Sequence(32, 32);
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_1.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_1.png"));
    sequence->addFrame();
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_2.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_2.png"));
    sequence->addFrame();
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_3.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_3.png"));
    sequence->addFrame();
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_4.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_4.png"));

    connect(sequence, &Sequence::activeScene, this, &TimelineForm::onActiveScene);
    connect(ui->play_button, &QPushButton::clicked, sequence, &Sequence::playSequence);
    connect(ui->stop_button, &QPushButton::clicked, sequence, &Sequence::stopSequence);
}

TimelineForm::~TimelineForm()
{
    delete ui;
    delete sequence;
}

// slot to relay timeline active scene and play it in the preview window/editor
void TimelineForm::onActiveScene(QGraphicsScene* scene)
{
    emit activeScene(scene);
}
