/*!
 * \authors Charles Knudson, Samuel Powell
 * \date 4/4/23
 */

#include "model_sequence.h"
#include <QPainter>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>
#include <QFile>
#include <QStringLiteral>
#include <QGraphicsItem>

// floating widget for now
Sequence::Sequence(unsigned int sizeX, unsigned int sizeY, QWidget *parent)
    : QWidget(parent)
    , frameDuration(100)
    , frameIndex(0)
    , layerIndex(0)
    , m_isPlaying(false)
    , size(sizeX, sizeY)
{
    // went for the single shot option -- gets retriggered by playSequence() itself
    frameTimer = new QTimer(this);
    errorTimer = new QTimer(this);
    errorTimer->setSingleShot(true);
    frameTimer->setSingleShot(true);
    connect(frameTimer, &QTimer::timeout, this, &Sequence::playSequence);
    connect(errorTimer, &QTimer::timeout, this, &Sequence::clearErrorMessage);

    // frame and layer 0 should be initialized from main workspace when new project clicked
}

Sequence::~Sequence()
{
    delete frameTimer;
    delete errorTimer;
    // afaik, a good way to scrub the list
    for (auto frame : frames) {
        delete frame;
    }
}

// insert a new frame immediately after the active frame in the sequence
// fix this to have an optional pixmap passed in
void Sequence::addFrame() {
//    if (frames.size() == 20) { //Some max to be decided
//        //Show error message
//    }
    qDebug("frame added"); //Just for testing purposes
    QGraphicsScene* newScene = new QGraphicsScene(QRect(0, 0, size.width(), size.height()));
    QPixmap baseLayerTransparent(size);
    baseLayerTransparent.fill(Qt::transparent);
    newScene->addPixmap(baseLayerTransparent);

    // if frames is empty, we don't want to increment the indexer
    if (frames.size() > 0)
        frameIndex++;

    frames.insert(frameIndex, newScene); //Otherwise add new frame
    emit activeScene(frames.at(frameIndex));
    // frame added is for the timeline to update its button selection index
    emit frameAdded();
}

// add a layer to the active frame, immediately after the active layer
void Sequence::addLayer(const QPixmap& layer)
{
    // currently cannot figure out how to insert item in graphics scene at a select layer
    frames.value(frameIndex)->addPixmap(layer);
}

void Sequence::deleteFrame()
{
    if (frames.size() == 1) {
        const QString error = "Error: Last Frame Can Not Be Deleted";
        errorTimer->start(3000);
        emit errorGiven(error);
        return; //Want to prevent last frame from being deleted and causing a crash
    }

    qDebug("deleting index %d, frame count is %lld", frameIndex, frames.size());

    onOnionSkinClicked(false);

    // logic for where in the list we are
    // trying to find valid order to delete scene in once ref is changed
    delete frames.value(frameIndex);
    frames.removeAt(frameIndex);

    // if it was the last frame, move the index back one, otherwise stays where it is
    if (frameIndex == frames.size()){
        frameIndex--;
    }
    emit activeScene(frames.at(frameIndex));
    emit frameDeleted();
}

// the active frame has been set by selecting it from the UI -- it will emit a
// signal that we receive with this slot and set the frame active that was clicked
void Sequence::setActiveFrame(unsigned int index) {
    if (frameIndex >= frames.size()){
        qDebug("frame selector button malfunction -- returning...");
        return;
    }
    frameIndex = index;
    emit activeScene(frames.at(frameIndex));
}

unsigned int Sequence::getActiveFrame()
{
    return frameIndex;
}

/*!
 * \brief Sequence::getFlattenedFrames compounds each frame's layers into a single image and
 * 			returns it in a list.
 * \return list of images of all flattened frames
 */
QList<QImage> Sequence::getFlattenedFrames() {
    QList<QImage> flattenedFrames;
    for (QGraphicsScene* scene : frames)
        flattenedFrames.push_back(flattenFrame(scene));
    return flattenedFrames;
}

// we set the duration of the frame timer from here
// assume frame rate in frames per second
// frames will be set through signals, locked at only valid input
// the slider will be bound by [1, 20]. bool isPlaying will control
// the timed loop
void Sequence::setFrameRate(const QString& frameString) {
    // we convert to miliseconds per frame here, for the timer
    // not concerned about integer division precision -- frame rates
    // will be much lower than 1000

    // eventually have the ability to display error to user and revert with bools like this
    bool parseSuccess;
    unsigned int frames = frameString.toUInt(&parseSuccess);
    if (!parseSuccess || frames < 1 || frames > 24){
        const QString error = "Error: Invalid Frame Rate Requested -- Must Be Range [1, 24]";
        errorTimer->start(3000);
        emit errorGiven(error);
        return;
    }
    frameDuration = 1000 / (frames);
}

// Sets active frame, scene signaled. it continues setting the timer that triggers it,
// rotating through all the frames at the specified framerate (determined by
// frame duration) until playback stops.
// the sequence can be started from a button click, or continued by the timer.
void Sequence::playSequence() {
    m_isPlaying = true;
    frameIndex++;
    if (frameIndex >= frames.size())
        frameIndex = 0;
    setActiveFrame(frameIndex);
    frameTimer->start(frameDuration);

}

// stops the timer
void Sequence::stopSequence() {
    m_isPlaying = false;
    frameTimer->stop();
}

// send first frame upon initialization
void Sequence::sendFirstFrame()
{
    emit activeScene(frames.at(0));
}

unsigned int Sequence::getFrameCount()
{
    return frames.size();
}

bool Sequence::isPlaying()
{
    return m_isPlaying;
}

void Sequence::clearErrorMessage() {
    emit removeErrorMessage();
}

// --------------------- SERIALIZATION --------------------

void Sequence::read(const QJsonObject& json)
{
    int width = 0, height = 0, frameCount = 0;
    if (json.contains("width") && json["width"].isDouble())
        width = json["width"].toInt();
    if (json.contains("height") && json["height"].isDouble())
        height = json["height"].toInt();

    this->size.setWidth(width);
    this->size.setHeight(height);

    if (json.contains("numberOfFrames") && json["numberOfFrames"].isDouble())
        frameCount = json["numberOfFrames"].toInt();

    // did a little error checking up here but not worth it for every pixel

    if (json.contains("frames") && json["frames"].isObject()) {
        QJsonObject allFrames = json["frames"].toObject();
        for (int i = 0; i < frameCount; ++i) {
            QString frameID = QString("frame%1").arg(i);
            if (!allFrames.contains(frameID))
                break;
            QJsonArray allRows = allFrames[frameID].toArray();
            QImage frameImage(this->size, QImage::Format_ARGB32);
            frameImage.fill(Qt::transparent);
            for (int row = 0; row < height; ++row) {
                QJsonArray singleRow = allRows.at(row).toArray();
                for (int col = 0; col < width; ++col) {
                    QJsonArray pixel = singleRow.at(col).toArray();
                    // error colors default to opaque red
                    int red = pixel.at(0).toInt();
                    int green = pixel.at(1).toInt();
                    int blue = pixel.at(2).toInt();
                    int alpha = pixel.at(3).toInt();
                    frameImage.setPixelColor(col, row, QColor::fromRgba(qRgba(red, green, blue, alpha)));
                }
            }
            frames.value(frameIndex)->clear();
            addLayer(QPixmap::fromImage(frameImage));
            // don't want to add an extra frame at the end
            if (i < frameCount - 1)
                addFrame();
        }
    }
    frameIndex = 0;
    emit activeScene(frames.at(frameIndex));
}

/*!
 * \brief Sequence::write writes all the data in this sequence to a json object
 * \param json object to be written to
 */
void Sequence::write(QJsonObject& json)
{
    // add field by field to the object
    // a json array is just an array of arrays however deep you want
    json["width"] = size.width();
    json["height"] = size.height();
    json["numberOfFrames"] = frames.size();

    // we begin by building, rows of columns of pixels here taking care to format
    // without indentations the rows and pixels

    // the example in class of .ssp shows frames as an object with object fields inside,
    // only then do the arrays start, despite misleading assignment instructions of
    // "frames with an array of frames" -- it is an object with fields, not an array
    QJsonObject allFrames;
    for (int frame = 0; frame < frames.size(); ++frame){
        // single frame holds array of rows
        // since each frame needs to be named "frame[n]",
        // each frame will be an individual object
        QJsonArray singleFrame;

        // does this automatically give value copy?
        QImage image = flattenFrame(this->frames.value(frame));

        for (int row = 0; row < size.height(); ++row) {
            QJsonArray singleRow;
            for (int col = 0; col < size.width(); col++) {
                QJsonArray pixel;
                // should be explicit about value type and casting -- guaranteed by docs
                pixel.append(QJsonValue((int)(image.pixelColor(col, row).red())));
                pixel.append(QJsonValue((int)(image.pixelColor(col, row).green())));
                pixel.append(QJsonValue((int)(image.pixelColor(col, row).blue())));
                pixel.append(QJsonValue((int)(image.pixelColor(col, row).alpha())));
                singleRow.append(pixel);
            }
            singleFrame.append(singleRow);
        }
        QString frameID = QString("frame%1").arg(frame);
        allFrames[frameID] = singleFrame;
    }
    json["frames"] = allFrames;
}

/*!
 * \brief Sequence::flattenFrame renders all the layers in a scene to a single image
 * \param scene a scene from the sequence
 * \return image containing all scene layers
 */
QImage Sequence::flattenFrame(QGraphicsScene* scene)
{
    scene->clearSelection();
    scene->setSceneRect(scene->itemsBoundingRect());

    QImage image(scene->sceneRect().size().toSize(), QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    scene->render(&painter);
    return image;
}

void Sequence::onOnionSkinClicked(bool isClicked)
{
    QList<QPixmap> previousFrames;

    if(isClicked)
    {
        //Find the index of the third to last frame
        int startIndex = frameIndex-3;
        if(startIndex < 0)
        {
            startIndex = 0;
        }

        //Add the last three frames to the list
        for(unsigned int i = startIndex; i < frameIndex; i++)
        {
            previousFrames.push_back(QPixmap::fromImage(flattenFrame(frames[i])));
        }
    }

    emit toggleOnionSkin(previousFrames);
}

unsigned int Sequence::getWidth()
{
    return size.width();
}

unsigned int Sequence::getHeight()
{
    return size.height();
}

