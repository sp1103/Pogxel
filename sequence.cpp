/*!
 * Data model for the playback of frames
 * Also handles serialization/deserialization tasks for the editor
 *
 * \authors Charles Knudson, Samuel Powell, Reviewed by: Joren Larm
 * \date 4/4/23
 */

#include "sequence.h"
#include <QPainter>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>
#include <QFile>
#include <QStringLiteral>
#include <QGraphicsItem>

/*!
 * \brief Sequence::Sequence initializes to a square size, sets up a timer on this
 * \param squareSize height = squareSize, width = squareSize
 * \param parent intentionally parented to the TimelineForm class
 */
Sequence::Sequence(unsigned int squareSize, QWidget *parent)
    : QWidget(parent)
    , frameDuration(100)
    , frameIndex(0)
    , m_isPlaying(false)
    , size(squareSize, squareSize)
{
    frameTimer = new QTimer(this);
    frameTimer->setSingleShot(true);
    connect(frameTimer, &QTimer::timeout, this, &Sequence::onPlaySequence);
}

/*!
 * \brief Sequence::~Sequence all of this members are created with this parent -- destructors
 * 			for them are called automatically when this gets deleted. We only explicitly
 * 			delete this' children when performing regular functions like removing frames.
 */
Sequence::~Sequence(){};

/*!
 * \brief Sequence::addLayer grabs the active frame and adds a layer to it
 * \param layer a pixmap to be added to the frame
 */
void Sequence::addLayer(const QPixmap& layer)
{
    frames.value(frameIndex)->addPixmap(layer);
}

/*!
 * \brief Sequence::getFrameCount
 * \return the size of the list holding the frame pointers
 */
unsigned int Sequence::getFrameCount()
{
    return frames.size();
}

/*!
 * \brief Sequence::getActiveFrame gets index of currently active frame
 * \return this->frameIndex
 */
unsigned int Sequence::getActiveFrame()
{
    return frameIndex;
}

/*!
 * \brief Sequence::setActiveFrame is triggered from TimelineForm in code or with the
 * 			frame selection radio buttons.
 * \param index in frames to be set active
 */
void Sequence::setActiveFrame(unsigned int index) {
    if (frameIndex >= frames.size()){
        qDebug("frame selector button malfunction -- returning...");
        return;
    }
    frameIndex = index;
    emit activeScene(frames.at(frameIndex));
}

/*!
 * \brief Sequence::isPlaying provides logic with whenther to activate frame selection
 * 			buttons when auto-checked during animation playing.
 * \return true if playing animation
 */
bool Sequence::isPlaying()
{
    return m_isPlaying;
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

/*!
 * \brief Sequence::getWidth
 * \return width of the project
 */
unsigned int Sequence::getWidth()
{
    return size.width();
}

/*!
 * \brief Sequence::getHeight
 * \return height of the project
 */
unsigned int Sequence::getHeight()
{
    return size.height();
}

// ------------------------- SLOTS --------------------

/*!
 * \brief Sequence::addFrame is triggered when importing a sprite sheet or manually clicking
 * 			the add frame button in the UI -- adds another scene to the frames list.
 */
void Sequence::onAddFrame()
{
    QGraphicsScene* newScene = new QGraphicsScene(QRect(0, 0, size.width(), size.height()), this);
    QPixmap baseLayerTransparent(size);
    baseLayerTransparent.fill(Qt::transparent);
    newScene->addPixmap(baseLayerTransparent);
    // only increase the frame index for active frame if it isn't the very first frame
    if (frames.size() > 0)
        frameIndex++;
    // insert will push back if idx == size
    frames.insert(frameIndex, newScene);
    // emit for main ui update
    emit activeScene(frames.at(frameIndex));
    // emit for adding frame selection button in timeline
    emit frameAdded();
}

/*!
 * \brief Sequence::deleteFrame destroys the underlying QGraphicsScene representing
 * 			a frame, adjusts indices accordingly, sets an adjacent frame as active.
 * 			Will not execute if there is only one frame in the project.
 */
void Sequence::onDeleteFrame()
{
    if (frames.size() == 1) {
        emit sendError("Error: last frame cannot be deleted");
        return;
    }
    onOnionSkinClicked(false);
    delete frames.value(frameIndex);
    frames.removeAt(frameIndex);

    // if it was the last frame, move the index back one, otherwise stays where it is
    if (frameIndex == frames.size()){
        frameIndex--;
    }
    // for the main UI
    emit activeScene(frames.at(frameIndex));
    // for removing frame selector button
    emit frameDeleted();
}

/*!
 * \brief Sequence::setFrameRate set by user, default is 10 fps, this function
 * 			converts that to a duration used by the frame timer when playing.
 * 			Bound by [1, 24].
 * \param frameString the string from the dropdown or entered manually.
 */
void Sequence::onSelectedFrameRate(const QString& frameString) {
    bool parseSuccess;
    unsigned int frames = frameString.toUInt(&parseSuccess);
    if (!parseSuccess || frames < 1 || frames > 24){
        emit sendError("Error: frame rate must be in range [1, 24]");
        return;
    }
    frameDuration = 1000 / (frames);
}

/*!
 * \brief Sequence::playSequence self-propagates by repeatedly setting a timer
 * 			and cycling frames as active until the stop button is pressed.
 */
void Sequence::onPlaySequence() {
    m_isPlaying = true;
    frameIndex++;
    if (frameIndex >= frames.size())
        frameIndex = 0;
    setActiveFrame(frameIndex);
    frameTimer->start(frameDuration);
}

/*!
 * \brief Sequence::stopSequence stops the animation, active frame will be the one
 * 			landed on when the stop button is pressed.
 */
void Sequence::onStopSequence() {
    m_isPlaying = false;
    frameTimer->stop();
}

/*!
 * \brief Sequence::onOnionSkinClicked shows in fading opacities the last few frames for reference.
 * 			listens for the onion skin button in the TimelineForm ui.
 * \param isClicked
 */
void Sequence::onOnionSkinClicked(bool isClicked)
{
    QList<QPixmap> previousFrames;
    if(isClicked) {
        //Find the index of the third to last frame
        int startIndex = frameIndex-3;
        if(startIndex < 0) {
            startIndex = 0;
        }
        //Add the last three frames to the list
        for(unsigned int i = startIndex; i < frameIndex; i++) {
            previousFrames.push_back(QPixmap::fromImage(flattenFrame(frames[i])));
        }
    }
    emit toggleOnionSkin(previousFrames);
}

// --------------------- SERIALIZATION --------------------

/*!
 * \brief Sequence::read Reads the data in this structure to a referenced json object.
 * \param json object reference to be read to
 */
void Sequence::read(const QJsonObject& json)
{
    int frameCount = 0;
    if (json.contains("numberOfFrames") && json["numberOfFrames"].isDouble())
        frameCount = json["numberOfFrames"].toInt();

    if (json.contains("frames") && json["frames"].isObject()) {
        QJsonObject allFrames = json["frames"].toObject();
        for (int i = 0; i < frameCount; ++i) {
            QString frameID = QString("frame%1").arg(i);
            if (!allFrames.contains(frameID))
                break;
            QJsonArray allRows = allFrames[frameID].toArray();
            QImage frameImage(this->size, QImage::Format_ARGB32);
            frameImage.fill(Qt::transparent);
            for (int row = 0; row < size.height(); ++row) {
                QJsonArray singleRow = allRows.at(row).toArray();
                for (int col = 0; col < size.width(); ++col) {
                    QJsonArray pixel = singleRow.at(col).toArray();
                    // error colors default to opaque red
                    int red = pixel.at(0).toInt();
                    int green = pixel.at(1).toInt();
                    int blue = pixel.at(2).toInt();
                    int alpha = pixel.at(3).toInt();
                    frameImage.setPixelColor(
                                col,
                                row,
                                QColor::fromRgba(qRgba(red, green, blue, alpha)));
                }
            }
            // when loading in a new project, only the project's layers should exist
            frames.value(frameIndex)->clear();
            addLayer(QPixmap::fromImage(frameImage));
            // don't want to add an extra frame at the end
            if (i < frameCount - 1)
                onAddFrame();
        }
    }
    setActiveFrame(0);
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

// ------------------ PRIVATE ------------------

/*!
 * \brief Sequence::flattenFrame renders all the layers in a scene to a single image
 * \param scene a scene from the sequence
 * \return image containing all scene layers
 */
QImage Sequence::flattenFrame(QGraphicsScene* scene)
{
    // do not render the background grid
    QBrush grid(scene->backgroundBrush());
    scene->setBackgroundBrush(Qt::NoBrush);

    scene->clearSelection();
    scene->setSceneRect(scene->itemsBoundingRect());

    QImage image(scene->sceneRect().size().toSize(), QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    scene->render(&painter);

    scene->setBackgroundBrush(grid);
    return image;
}
