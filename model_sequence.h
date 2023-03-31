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

    void addLayer(QPixmap layer);
    void deleteCurrentLayer();

    void sendFirstFrame();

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
    unsigned int activeFrame;
    unsigned int activeLayer;

    // the size of the project image (all images in the project same size)
    QSize size;

    // TODO
//    bool onionskinenabled;

signals:
    // will emit a single-layer pixmap the preview window can display
    // (or that can be displayed on any other surfaces not currently being edited
    void activeScene(QGraphicsScene* scene);

public slots:
    // signals received from Ui

    // user clicks on frame in timeline
    void setActiveFrame(unsigned int index);
    // frame rate selected from Ui
    void setFrameRate(unsigned int newFrameRate);

//    void sendFrame();
    // play button pressed
    void playSequence();
    // stop button pressed
    void stopSequence();
    // add frame button pressed
    void addFrame();
    // delete frame button pressed
    void deleteCurrentFrame();

};

#endif // MODEL_SEQUENCE_H
