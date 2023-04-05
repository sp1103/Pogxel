/*!
 * Data model for the playback of frames
 * Also handles serialization/deserialization tasks for the editor
 *
 * \author Charles Knudson, Samuel Powell
 * \date 4/4/2023
*/

#ifndef MODEL_SEQUENCE_H
#define MODEL_SEQUENCE_H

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

public:
    Sequence(unsigned int sizeX, unsigned int sizeY, QWidget* parent = nullptr);
    ~Sequence();

    void addLayer(const QPixmap& layer);
    void deleteCurrentLayer();

    void sendFirstFrame();

    // allows buttons to be made for the frame selector
    unsigned int getFrameCount();
    unsigned int getActiveFrame();
    bool isPlaying();

    // allows iteration of frames in this QList frames with a pointer
    QList<QImage> getFlattenedFrames();

    // get dimensions
    unsigned int getWidth();
    unsigned int getHeight();







    // ------------------ SERIALIZATION ------------------


    // Sequence class contains all state necessary for saving.
    // read and write to/from json objects
    // non-destructive -- will need to go through deletion process before
    // loading into a current project -- spit the json back out to timeline form
    // and then call delete on this timeline, create a new timeline and then load
    // -- this is easy way to clean up timeline as long as we delete everything here
    // that we should

    // consider adding a new() or init() or clear() function in Editor that re-initializes everything
    // so that there are no dangling pointers to destroyed objects on the heap (workspace
    // will have a pointer to the scene for example)

    // in timeline form, make new sequence pointer, load from file, call delete on old pointer, set to this

    // if is playing, should stop before loading, saving

    // QJsonValues contain the type enum of Bool, Null, Double, String, Array... etc, double can be cast "toInteger()"
    // for a 64 bit int

    // flatten scene, return a QImage for serialization

public:
    // flatten scene, return a QImage for serialization
    QImage flattenFrame(QGraphicsScene* scene);
    // deals only with json objects, by ref so can mutate or read only from
    void read(const QJsonObject& json);
    void write(QJsonObject& json);






private:
    // holds scenes as frames, there IS a memory leak associated with this, we need
    // to implement pointer deletion every time we remove a pointer from this list
    // (do not delete a pointer in the list, remove it first and then call delete on it)
    QList<QGraphicsScene*> frames;

    // can house a persistent frame timer dedicated to this
    QTimer* frameTimer;
    // will tell the frame timer how long to go for
    unsigned int frameDuration;

    // indices for active
    unsigned int frameIndex;
    unsigned int layerIndex;

    // strictly so the UI doesn't try to tell us to select frames with selector during animation play
    // use m_ notation to not conflict with getter, should use m_ notation with all members though
    bool m_isPlaying;

    // the size of the project image (all images in the project same size)
    QSize size;

    // TODO
//    bool onionskinenabled;

signals:
    // will emit a single-layer pixmap the preview window can display
    // (or that can be displayed on any other surfaces not currently being edited
    void activeScene(QGraphicsScene* scene);
    void frameAdded();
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

public slots:
    // signals received from Ui

    // user clicks on frame in timeline
    void setActiveFrame(unsigned int index);
    // frame rate selected from Ui
    void setFrameRate(const QString& rateString);

//    void sendFrame();
    // play button pressed
    void playSequence();
    // stop button pressed
    void stopSequence();
    // add frame button pressed
    void addFrame();
    // delete frame button pressed
    void deleteFrame();

    /**
     * @brief onOnionSkinClicked Tells the workspace to toggle onion skin
     */
    void onOnionSkinClicked(bool isClicked);
};

#endif // MODEL_SEQUENCE_H
