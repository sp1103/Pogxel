#include "model_sequence.h"

// floating widget for now
Sequence::Sequence(unsigned int sizeX, unsigned int sizeY, QWidget *parent)
    : QWidget(parent)
    , frameDuration(100)
    , activeFrame(0)
    , activeLayer(0)
    , size(sizeX, sizeY)
{
    // went for the single shot option -- gets retriggered by playSequence() itself
    frameTimer = new QTimer(this);
    frameTimer->setSingleShot(true);
    connect(frameTimer, &QTimer::timeout, this, &Sequence::playSequence);

    // frame and layer 0 should be initialized

    QGraphicsScene* firstFrame = new QGraphicsScene(QRect(0, 0, size.width(), size.height()));
    frames.push_back(firstFrame);
}

Sequence::~Sequence()
{
    delete frameTimer;
    // afaik, a good way to scrub the list
    for (auto frame : frames)
        delete frame;
}

//Timelineproof::Timelineproof(QObject *parent) : QObject(parent)
//{
//    //For demo purposes
//    Frame img1;
//    Frame img2;
//    img1.addLayer(QImage(":/img/img/Image1.png"));
//    img2.addLayer(QImage(":/img/img/Image2.png"));
//    frames.push_back(img1);
//    frames.push_back(img2);
//    frameIndex=0;
//}

// insert a new frame immediately after the active frame in the sequence
void Sequence::addFrame() {
//    if (frames.size() == 20) { //Some max to be decided
//        //Show error message
//    }
    qDebug("frame added"); //Just for testing purposes
    frames.insert(++activeFrame, new QGraphicsScene(QRect(0, 0, size.width(), size.height()))); //Otherwise add new frame
    emit activeScene(frames.at(activeFrame));
}

// add a layer to the active frame, immediately after the active layer
void Sequence::addLayer(QPixmap layer)
{
    // currently cannot figure out how to insert item in graphics scene at a select layer
    frames.value(activeFrame)->addPixmap(layer);
}

void Sequence::deleteCurrentFrame()
{
    qDebug("Frame deleted"); //Just for testing purposes
    if (frames.size() == 1) {
        return; //Want to prevent last frame from being deleted and causing a crash
    }
    // we call delete here to destroy the heap object
    delete frames.value(activeFrame);
    frames.removeAt(activeFrame--);
    emit activeScene(frames.at(activeFrame));
}

// the active frame has been set by selecting it from the UI -- it will emit a
// signal that we receive with this slot and set the frame active that was clicked
void Sequence::setActiveFrame(unsigned int index) {
    activeFrame = index;
    emit activeScene(frames.at(activeFrame));
}

// we set the duration of the frame timer from here
// assume frame rate in frames per second
// frames will be set through signals, locked at only valid input
// the slider will be bound by [1, 20]. bool isPlaying will control
// the timed loop
void Sequence::setFrameRate(unsigned int framesPerSecond) {
    // we convert to miliseconds per frame here, for the timer
    // not concerned about integer division precision -- frame rates
    // will be much lower than 1000
    frameDuration = 1000 / (framesPerSecond);
}

// this renders the stack of layers in the current frame to an image to be sent
// through the render signal. it continues setting the timer that triggers it,
// rotating through all the frames at the specified framerate (determined by
// frame duration) until playback stops.
// the sequence can be started from a button click, or continued by the timer.
void Sequence::playSequence() {
    activeFrame++;
    if (activeFrame >= frames.size())
        activeFrame = 0;
    emit activeScene(frames.at(activeFrame));
    frameTimer->start(frameDuration);

    // by using a while loop here we freeze the UI -- this is blocking
    // believe this was source of inconsistent playback. Prefer to emit
    // a signal triggered rendered image at timer expirations
//    while (framen < frames.size() && loopActive == true) {
//        double millisecondsBetweenFrames = 1000/(double)frameRate;
//        QTimer::singleShot(millisecondsBetweenFrames + (framen*millisecondsBetweenFrames), this, &Sequence::sendFrame);
//        framen++;
//    }
}

// stops the timer
void Sequence::stopSequence() {
    frameTimer->stop();
}

// send first frame upon initialization
void Sequence::sendFirstFrame()
{
    emit activeScene(frames.at(0));
}
