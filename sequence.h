/*!
 * Data model for the playback of frames
 * Also handles serialization/deserialization tasks for the editor
 *
 * \author Charles Knudson, Samuel Powell, Reviewed by: Joren Larm
 * \date 4/4/2023
*/

#ifndef SEQUENCE_H
#define SEQUENCE_H

#include <QWidget>
#include <QTimer>
#include <QPixmap>
#include <QGraphicsScene>

/*!
 * \brief The Sequence class represents a series of images as part of an animation.
 * 			these images are called frames, and consist of layers of QPixmaps
 */
class Sequence : public QWidget
{
    Q_OBJECT
    // frames represented as graphics scene pointers, with this as parent
    QList<QGraphicsScene*> frames;
    // persistent frame duration timer, with this as parent
    QTimer* frameTimer;
    // set from the ui, default 10
    unsigned int frameDuration;
    // track active frame
    unsigned int frameIndex;
    // strictly so the UI doesn't try to tell us to select frames with selector during animation play
    bool m_isPlaying;
    // the size of the project image (all images in the project same size)
    QSize size;


public:
    /*!
     * \brief Sequence::Sequence initializes to a square size, sets up a timer on this
     * \param squareSize height = squareSize, width = squareSize
     * \param parent intentionally parented to the TimelineForm class
     */
    Sequence(unsigned int squareSize, QWidget* parent = nullptr);

    /*!
     * \brief Sequence::~Sequence all of this members are created with this parent -- destructors
     * 			for them are called automatically when this gets deleted. We only explicitly
     * 			delete this' children when performing regular functions like removing frames.
     */
    ~Sequence();

    /*!
     * \brief Sequence::addLayer grabs the active frame and adds a layer to it
     * \param layer a pixmap to be added to the frame
     */
    void addLayer(const QPixmap& layer);

    /*!
     * \brief Sequence::getFrameCount
     * \return the size of the list holding the frame pointers
     */
    unsigned int getFrameCount();

    /*!
     * \brief Sequence::getActiveFrame gets index of currently active frame
     * \return this->frameIndex
     */
    unsigned int getActiveFrame();

    /*!
     * \brief Sequence::setActiveFrame is triggered from TimelineForm in code or with the
     * 			frame selection radio buttons.
     * \param index in frames to be set active
     */
    void setActiveFrame(unsigned int index);

    /*!
     * \brief Sequence::isPlaying provides logic with whenther to activate frame selection
     * 			buttons when auto-checked during animation playing.
     * \return true if playing animation
     */
    bool isPlaying();

    /*!
     * \brief Sequence::getFlattenedFrames compounds each frame's layers into a single image and
     * 			returns it in a list.
     * \return list of images of all flattened frames
     */
    QList<QImage> getFlattenedFrames();

    /*!
     * \brief Sequence::getWidth
     * \return width of the project
     */
    unsigned int getWidth();

    /*!
     * \brief Sequence::getHeight
     * \return height of the project
     */
    unsigned int getHeight();

    // ----------------- SERIALIZATION ------------------

    /*!
     * \brief Sequence::read Reads the data in this structure to a referenced json object.
     * \param json object reference to be read to
     */
    void read(const QJsonObject& json);

    /*!
     * \brief Sequence::write writes all the data in this sequence to a json object
     * \param json object to be written to
     */
    void write(QJsonObject& json);

public slots:
    /*!
     * \brief Sequence::addFrame is triggered when importing a sprite sheet or manually clicking
     * 			the add frame button in the UI -- adds another scene to the frames list.
     */
    void onAddFrame();

    /*!
     * \brief Sequence::deleteFrame destroys the underlying QGraphicsScene representing
     * 			a frame, adjusts indices accordingly, sets an adjacent frame as active.
     * 			Will not execute if there is only one frame in the project.
     */
    void onDeleteFrame();

    /*!
     * \brief Sequence::setFrameRate set by user, default is 10 fps, this function
     * 			converts that to a duration used by the frame timer when playing.
     * 			Bound by [1, 24].
     * \param frameString the string from the dropdown or entered manually.
     */
    void onSelectedFrameRate(const QString& rateString);

    /*!
     * \brief Sequence::playSequence self-propagates by repeatedly setting a timer
     * 			and cycling frames as active until the stop button is pressed.
     */
    void onPlaySequence();

    /*!
     * \brief Sequence::stopSequence stops the animation, active frame will be the one
     * 			landed on when the stop button is pressed.
     */
    void onStopSequence();


    /**
     * @brief onOnionSkinClicked Tells the workspace to toggle onion skin
     */
    void onOnionSkinClicked(bool isClicked);

private:
    /*!
     * \brief Sequence::flattenFrame renders all the layers in a scene to a single image
     * \param scene a scene from the sequence
     * \return image containing all scene layers
     */
    QImage flattenFrame(QGraphicsScene* scene);

signals:
    /*!
     * \brief activeScene tells the UI when a scene is selected
     * \param scene
     */
    void activeScene(QGraphicsScene* scene);

    /*!
     * \brief frameAdded tells the timeline to add a frame button
     */
    void frameAdded();

    /*!
     * \brief frameAdded tells the timeline to remove a frame button
     */
    void frameDeleted();

    /*!
     * \brief toggleOnionSkin Tells the mainworkspace to display the given layers
     * \param previousLayers The previous layers to display.
     */
    void toggleOnionSkin(QList<QPixmap> previousLayers);

    /*!
     * \brief sendError Sends an error message to be reported to the user.
     * \param errorMessage The message to be displayed.
     */
    void sendError(const QString& errorMessage);
};

#endif // SEQUENCE_H
