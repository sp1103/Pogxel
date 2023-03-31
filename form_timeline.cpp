#include "form_timeline.h"
#include "ui_form_timeline.h"

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm)
{
    ui->setupUi(this);

    //Populate frame rate box
    ui->frame_rate_box->addItem("0");
    ui->frame_rate_box->addItem("1");
    ui->frame_rate_box->addItem("2");
    ui->frame_rate_box->addItem("3");
    ui->frame_rate_box->addItem("4");
    ui->frame_rate_box->addItem("5");
    ui->frame_rate_box->addItem("6");
    ui->frame_rate_box->addItem("7");
    ui->frame_rate_box->addItem("8");
    ui->frame_rate_box->addItem("9");
    ui->frame_rate_box->addItem("10");
    ui->frame_rate_box->addItem("11");
    ui->frame_rate_box->addItem("12");
    ui->frame_rate_box->addItem("13");
    ui->frame_rate_box->addItem("14");
    ui->frame_rate_box->addItem("15");
    ui->frame_rate_box->addItem("16");
    ui->frame_rate_box->addItem("17");
    ui->frame_rate_box->addItem("18");
    ui->frame_rate_box->addItem("19");
    ui->frame_rate_box->addItem("20");
    ui->frame_rate_box->addItem("21");
    ui->frame_rate_box->addItem("22");
    ui->frame_rate_box->addItem("23");
    ui->frame_rate_box->addItem("24");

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
    connect(ui->add_button, &QPushButton::clicked, sequence, &Sequence::addFrame);
    connect(ui->delete_button, &QPushButton::clicked, sequence, &Sequence::deleteCurrentFrame);
    connect(ui->frame_rate_box, &QComboBox::activated, sequence, &Sequence::setFrameRate);
    connect(ui->customFrameRate, &QLineEdit::editingFinished, this, &TimelineForm::activateCustomFrameRate);
    connect(this, &TimelineForm::sendCustomFrameRate, sequence, &Sequence::setFrameRate);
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

void TimelineForm::activateCustomFrameRate() {
    QString rate = ui->customFrameRate->text();
    int frameRate = rate.toInt();
    emit sendCustomFrameRate(frameRate);
}
