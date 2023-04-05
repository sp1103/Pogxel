/*!
 * \authors Charles Knudson
 * \date 4/4/23
 */

#include "timelineform.h"
#include "ui_timelineform.h"
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>

TimelineForm::TimelineForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimelineForm),
    lastFilePath("")
{
    ui->setupUi(this);

    //Add the onion skin icon
    QIcon onionSkinIcon(":/graphics/images/onion_icon");
    ui->onion_skin_button->setIcon(onionSkinIcon);

    QIcon plusIcon(":/graphics/images/plus_icon");
    ui->add_frame_button->setIcon(plusIcon);

    QIcon minusIcon(":/graphics/images/minus_icon");
    ui->delete_frame_button->setIcon(minusIcon);

    QIcon playIcon(":/graphics/images/play_icon");
    ui->play_sequence_button->setIcon(playIcon);

    QIcon stopIcon(":/graphics/images/stop_icon");
    ui->stop_sequence_button->setIcon(stopIcon);

    //Populate frame rate box
    ui->fps_combo_box->addItem("6");
    ui->fps_combo_box->addItem("8");
    ui->fps_combo_box->addItem("10");
    ui->fps_combo_box->addItem("12");
    ui->fps_combo_box->addItem("18");
    ui->fps_combo_box->addItem("24");
    ui->fps_combo_box->setCurrentIndex(2);

    sequence = new Sequence(32);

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
    // error messages for user, red text underneath drawing canvas
    connect(sequence, &Sequence::sendError, this, &TimelineForm::onSendError);

    // forward active scene signal from timeline data for use in main workspace and preview window
    connect(sequence, &Sequence::activeScene, this, &TimelineForm::onActiveScene);

    // timeline controls
    connect(ui->play_sequence_button, &QPushButton::clicked, sequence, &Sequence::onPlaySequence);
    connect(ui->play_sequence_button, &QPushButton::clicked, ui->onion_skin_button, &QPushButton::setChecked);
    connect(ui->stop_sequence_button, &QPushButton::clicked, sequence, &Sequence::onStopSequence);

    // add/remove frames, set framerate
    connect(ui->add_frame_button, &QPushButton::clicked, sequence, &Sequence::onAddFrame);
    connect(ui->delete_frame_button, &QPushButton::clicked, sequence, &Sequence::onDeleteFrame);
    connect(ui->fps_combo_box, &QComboBox::textActivated, sequence, &Sequence::onSelectedFrameRate);
    connect(ui->fps_line_edit, &QLineEdit::textChanged, sequence, &Sequence::onSelectedFrameRate);

    // signals to maintain button index sync with number of frames
    connect(sequence, &Sequence::frameAdded, this, &TimelineForm::addFrameSelector);
    connect(sequence, &Sequence::frameDeleted, this, &TimelineForm::removeFrameSelector);

    //Connections for onion skin
    connect(ui->onion_skin_button, &QPushButton::clicked, sequence, &Sequence::onOnionSkinClicked);
    connect(sequence, &Sequence::toggleOnionSkin, this, &TimelineForm::toggleOnionSkin);

    // all necessary signals will propagate from this when not called with constructor
    sequence->onAddFrame();
}

/*!
 * \brief TimelineForm::onNewProject provides a means of initializing to a select size when the
 * 			user clicks "new" button
 *
 * \param scene
 */
void TimelineForm::onNewProject(int size)
{
    qDebug("init new sequence size: %d", size);
    delete sequence;
    sequence = new Sequence(size, this);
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
    // this is particularly used to cycle the buttons during animation and guarantee that
    // when the animation is stopped, the button and the active frame match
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
    // must be added to ui one button at a time -- button group cannot be added to UI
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
    QString path = getPath();
    QString file = QFileDialog::getSaveFileName(this, "Select File to Save", path, tr("*.ssp"));
    if (!saveSequenceToFile(file))
        emit sendError("Error: Could not save file");
    else lastFilePath = file;
}

void TimelineForm::onLoadFile()
{
    QString path = getPath();
    QString file = QFileDialog::getOpenFileName(this, "Select File to Open", path, tr("*.ssp"));
    if (!loadSequenceFromFile(file))
        emit sendError("Error: Could not load file");
}

void TimelineForm::onImportPng()
{
    QString path = getPath();
    QString file = QFileDialog::getOpenFileName(this, "Select File to Import", path, tr("*.png"));
    QImage image(file);
    unsigned int width = image.width();
    qDebug("import width: %d", width);
    unsigned int height = image.height();
    qDebug("import height: %d", height);
    qDebug("import sequence width: %d", sequence->getWidth());
    if (width == height && width == sequence->getWidth())
        sequence->addLayer(QPixmap::fromImage(image));
    else if (height == sequence->getHeight() && width % height == 0) {
        // add a sprite sheet on a series of frames on their own layer, creating new frames if need
        int ssFrameCount = width / height;
        for (int i = 0; i < ssFrameCount; ++i) {
            QImage layer(height, height, QImage::Format_ARGB32);
            // fill in pixels a column at a time
            for (unsigned int col = i * height; col < height * (i + 1); ++col) {
                for (unsigned int row = 0; row < height; ++row) {
                    layer.setPixelColor(col % height, row, image.pixelColor(col, row));
                }
            }
            sequence->addLayer(QPixmap::fromImage(layer));
            // if not the last image in sheet and at max frames, new frame needs to be added
            if (i < ssFrameCount - 1) {
                if (sequence->getActiveFrame() == (sequence->getFrameCount() - 1)) {
                    sequence->onAddFrame();
                } else {
                    sequence->setActiveFrame(sequence->getActiveFrame() + 1);
                }
            }

        }
    }
    else emit sendError("Error: Sprite (or sprite sheet) must match project size");
    sequence->setActiveFrame(sequence->getActiveFrame());
}

/*!
 * \brief TimelineForm::onExportSpritesheet saves a png the height of the project and width = size * frame count
 */
void TimelineForm::onExportSpritesheet()
{
    QString path = getPath();
    const QString file = QFileDialog::getSaveFileName(this, "Select File to Export", path, tr("*.png"));
    int width = sequence->getWidth() * sequence->getFrameCount();
    int height = sequence->getHeight();
    QImage toSave(width, height, QImage::Format_ARGB32);
    int frameIdx = 0;
    for (const QImage& frame : sequence->getFlattenedFrames()) {
        for (int col = frameIdx * height; col < height * (frameIdx + 1); ++col) {
            for (int row = 0; row < height; ++row) {
                toSave.setPixelColor(col, row, frame.pixelColor(col % height, row));
            }
        }
        frameIdx++;
    }
    if (!toSave.save(file))
        emit sendError("Error: Could not export spritesheet");
}

bool TimelineForm::saveSequenceToFile(const QString& filename)
{
    QFile saveFile(filename);

    if(!saveFile.open(QIODevice::WriteOnly)) {
        return false; // TimelineForm responds to errors
    }

    QJsonObject sequenceObject;
    sequence->write(sequenceObject);

    // write returns -1 if an error occurred, otherwise number of bytes written
    if(saveFile.write(QJsonDocument(sequenceObject).toJson()) == -1) {
        return false;
    }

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

void TimelineForm::onSendError(const QString& message)
{
    emit sendError(message);
}

/*!
 * \brief TimelineForm::setPath sets last used path if exists, home path otherwise
 */
QString TimelineForm::getPath()
{
    return lastFilePath.size() > 0 ? lastFilePath : QDir::homePath();
}


