#include "form_timeline.h"
#include "ui_form_timeline.h"
#include "QFileDialog"

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm)
{
    ui->setupUi(this);

    //Populate frame rate box
    ui->fps_combo_box->addItem("6");
    ui->fps_combo_box->addItem("8");
    ui->fps_combo_box->addItem("10");
    ui->fps_combo_box->addItem("12");
    ui->fps_combo_box->addItem("18");
    ui->fps_combo_box->addItem("24");
    ui->fps_combo_box->setCurrentIndex(2);

    // adding pre-included images from file for testing
    sequence = new Sequence(32, 32);

    // forward active scene signal from timeline data for use in main workspace and preview window
    connect(sequence, &Sequence::activeScene, this, &TimelineForm::onActiveScene);

    // timeline controls
    connect(ui->play_sequence_button, &QPushButton::clicked, sequence, &Sequence::playSequence);
    connect(ui->stop_sequence_button, &QPushButton::clicked, sequence, &Sequence::stopSequence);

    // add/remove frames, set framerate
    connect(ui->add_frame_button, &QPushButton::clicked, sequence, &Sequence::addFrame);
    connect(ui->delete_frame_button, &QPushButton::clicked, sequence, &Sequence::deleteFrame);
    connect(ui->fps_combo_box, &QComboBox::textActivated, sequence, &Sequence::setFrameRate);
    connect(ui->fps_line_edit, &QLineEdit::textChanged, sequence, &Sequence::setFrameRate);

    // add the exclusive button group to the Ui, connect signals to process selections
    frameSelectors = new QButtonGroup();
    frameSelectors->setExclusive(true);
    connect(frameSelectors, &QButtonGroup::idToggled, this, &TimelineForm::onFrameSelected);
    connect(sequence, &Sequence::frameAdded, this, &TimelineForm::addFrameSelector);
    connect(sequence, &Sequence::frameDeleted, this, &TimelineForm::removeFrameSelector);

    // add a TEMP button to load a test animation
    connect(ui->load_test_anim_button, &QPushButton::clicked, this, &TimelineForm::onLoadTestAnimation);

    // we have to add the first frame selector button here, otherwise
    // the signal emitted in creating the sequence will never be seen
    addFrameSelector();
    frameSelectors->button(0)->setChecked(true);
}

TimelineForm::~TimelineForm()
{
    delete ui;
    delete sequence;
    for (auto button : frameSelectors->buttons())
        delete button;
    delete frameSelectors;
}

void TimelineForm::onLoadTestAnimation()
{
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

    //Select the first frame
    sequence->setActiveFrame(0);
}

// slot to relay timeline active scene and play it in the preview window/editor
void TimelineForm::onActiveScene(QGraphicsScene* scene)
{
    emit activeScene(scene);
    // if the active scene doesn't match the frame selector we need to update its position
    // however, it's possible buttons haven't finished adding when frame is selected
    if (frameSelectors->buttons().size() == sequence->getFrameCount()) {
        int idx = sequence->getActiveFrame();
        frameSelectors->button(idx)->setChecked(true);
    }
}

// makes a button on the heap, adds it to the button group and the UI
void TimelineForm::addFrameSelector()
{
    // name the button "button n" here and give it an ID of size -- it gets passed in signal
    int id = frameSelectors->buttons().size();
    QRadioButton* button = new QRadioButton(QString("FRAME[ %1 ]").arg(id));
    button->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
    frameSelectors->addButton(button, id);
    // must be added to ui one button at a time
    ui->frame_display_layout->addWidget(button);
}

// removes a button ref from both the UI and the button group, deletes it.
void TimelineForm::removeFrameSelector()
{
    int lastID = frameSelectors->buttons().size() - 1;
    QAbstractButton* toRemove = frameSelectors->button(lastID);
    ui->frame_display_layout->removeWidget(toRemove);
    frameSelectors->removeButton(toRemove);
    delete toRemove;
}

// this goes one-way -- to tell the sequence to hard-set the scene selected from ui
void TimelineForm::onFrameSelected(int buttonID, bool checked)
{
    if (!checked || sequence->isPlaying()) return;
    sequence->setActiveFrame(buttonID);
}

// TESTING SAVE -- receive signal directly from editor UI
void TimelineForm::onSaveFile()
{
    QString file = QFileDialog::getSaveFileName(this, "Select File to Save", QDir::homePath(), tr("*.ssp"));
    sequence->saveSequence(file);
}

void TimelineForm::onLoadFile()
{
    QString file = QFileDialog::getOpenFileName(this, "Select File to Open", QDir::homePath(), tr("*.ssp"));
    sequence->loadSequence(file);
}


