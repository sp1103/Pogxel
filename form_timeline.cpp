#include "form_timeline.h"
#include "ui_form_timeline.h"
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm)
{
    ui->setupUi(this);

    //Add the onion skin icon
    QIcon onionSkinIcon(":/graphics/images/onion_icon");
    ui->onion_skin_button->setIcon(onionSkinIcon);

    //Populate frame rate box
    ui->fps_combo_box->addItem("6");
    ui->fps_combo_box->addItem("8");
    ui->fps_combo_box->addItem("10");
    ui->fps_combo_box->addItem("12");
    ui->fps_combo_box->addItem("18");
    ui->fps_combo_box->addItem("24");
    ui->fps_combo_box->setCurrentIndex(2);

    sequence = new Sequence(32, 32);

    // add the exclusive button group to the Ui, connect signals to process selections
    frameSelectors = new QButtonGroup();
    frameSelectors->setExclusive(true);
    connect(frameSelectors, &QButtonGroup::idToggled, this, &TimelineForm::onFrameSelected);

    initSequence();
}

TimelineForm::~TimelineForm()
{
    delete ui;
    delete sequence;
    for (auto button : frameSelectors->buttons())
        delete button;
    delete frameSelectors;
}

// separate function for connecting signals/slots to sequence can be run when sequence delete/new
// and reinitializing all buttons that signal it
void TimelineForm::initSequence()
{
    // set error label text color to red
    ui->error_message_label->setStyleSheet("color: red");

    connect(sequence, &Sequence::errorGiven, ui->error_message_label, &QLabel::setText);
    connect(sequence, &Sequence::removeErrorMessage, ui->error_message_label, &QLabel::clear);

    // forward active scene signal from timeline data for use in main workspace and preview window
    connect(sequence, &Sequence::activeScene, this, &TimelineForm::onActiveScene);

    // timeline controls
    connect(ui->play_sequence_button, &QPushButton::clicked, sequence, &Sequence::playSequence);
    connect(ui->play_sequence_button, &QPushButton::clicked, ui->onion_skin_button, &QPushButton::setChecked);
    connect(ui->stop_sequence_button, &QPushButton::clicked, sequence, &Sequence::stopSequence);

    // add/remove frames, set framerate
    connect(ui->add_frame_button, &QPushButton::clicked, sequence, &Sequence::addFrame);
    connect(ui->delete_frame_button, &QPushButton::clicked, sequence, &Sequence::deleteFrame);
    connect(ui->fps_combo_box, &QComboBox::textActivated, sequence, &Sequence::setFrameRate);
    connect(ui->fps_line_edit, &QLineEdit::textChanged, sequence, &Sequence::setFrameRate);

    //
    connect(sequence, &Sequence::frameAdded, this, &TimelineForm::addFrameSelector);
    connect(sequence, &Sequence::frameDeleted, this, &TimelineForm::removeFrameSelector);

    //Connections for onion skin
    connect(ui->onion_skin_button, &QPushButton::clicked, sequence, &Sequence::onOnionSkinClicked);
    connect(sequence, &Sequence::toggleOnionSkin, this, &TimelineForm::toggleOnionSkin);

    // all necessary signals will propagate from this when not called with constructor
    sequence->addFrame();

}

/*!
 * \brief TimelineForm::onNewProject provides a means of initializing to a select size when the
 * 			user clicks "new" button
 *
 * \param scene
 */
void TimelineForm::onNewProject(int size)
{
    delete sequence;
    sequence = new Sequence(size, size, this);
    for (auto button : frameSelectors->buttons()) {
        frameSelectors->removeButton(button);
        delete button;
    }
    initSequence();
}

// slot to relay timeline active scene and play it in the preview window/editor
void TimelineForm::onActiveScene(QGraphicsScene* scene)
{
    emit activeScene(scene);

    sequence->onOnionSkinClicked(ui->onion_skin_button->isChecked());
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
    QRadioButton* button = new QRadioButton(QString("FRAME[ %1 ]").arg(id), this);
    button->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
    frameSelectors->addButton(button, id);
    // must be added to ui one button at a time
    ui->frame_display_layout->addWidget(button);
    int idx = sequence->getActiveFrame();
    frameSelectors->button(idx)->setChecked(true);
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
    if (!saveSequenceToFile(file))
        qDebug("error saving file");
}

void TimelineForm::onLoadFile()
{
    QString file = QFileDialog::getOpenFileName(this, "Select File to Open", QDir::homePath(), tr("*.ssp"));
    if (!loadSequenceFromFile(file))
        qDebug("error loading file");
}

bool TimelineForm::saveSequenceToFile(const QString& filename)
{
    QFile saveFile(filename);

    if(!saveFile.open(QIODevice::WriteOnly)) {
        qDebug("error saving");
        return false; // TimelineForm responds to errors
    }

    QJsonObject sequenceObject;
    sequence->write(sequenceObject);

    saveFile.write(QJsonDocument(sequenceObject).toJson());
    return true;
}

bool TimelineForm::loadSequenceFromFile(const QString& filename)
{
    QFile loadFile(filename);
    if (!loadFile.open(QIODevice::ReadOnly)){
        qDebug("error reading file");
        return false;
    }

    QByteArray saveData = loadFile.readAll();
    QJsonDocument loadDoc(QJsonDocument::fromJson(saveData));

    QJsonObject json = loadDoc.object();

    int width = 0;
    if (json.contains("width") && json["width"].isDouble())
        width = json["width"].toInt();
    if (!width) return false;

    onNewProject(width);
    sequence->read(loadDoc.object());
    return true;
}

void TimelineForm::onOnionShortcutPressed()
{
    ui->onion_skin_button->click();
}


