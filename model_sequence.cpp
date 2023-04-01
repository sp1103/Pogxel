#include "model_sequence.h"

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
    frameTimer->setSingleShot(true);
    connect(frameTimer, &QTimer::timeout, this, &Sequence::playSequence);

    // frame and layer 0 should be initialized
    addFrame();
}

Sequence::~Sequence()
{
    delete frameTimer;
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
    baseLayerTransparent.fill(qRgba(255, 255, 255, 255));
    newScene->addPixmap(baseLayerTransparent);

    // if frames is empty, we don't want to increment the indexer
    if (frames.size() > 0)
        frameIndex++;

    frames.insert(frameIndex, newScene); //Otherwise add new frame
    emit activeScene(frames.at(frameIndex));
    emit frameAdded();
}

// add a layer to the active frame, immediately after the active layer
void Sequence::addLayer(QPixmap layer)
{
    // currently cannot figure out how to insert item in graphics scene at a select layer
    frames.value(frameIndex)->addPixmap(layer);
}

void Sequence::deleteFrame()
{
    if (frames.size() == 1) {
        return; //Want to prevent last frame from being deleted and causing a crash
    }

    qDebug("deleting index %d, frame count is %lld", frameIndex, frames.size());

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
        qDebug("invalid frame rate requested -- must be range [1, 24]");
        return;
    }
        // error message for user here
    frameDuration = 1000 / (frames);
}

// this renders the stack of layers in the current frame to an image to be sent
// through the render signal. it continues setting the timer that triggers it,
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

int Sequence::getFrameCount()
{
    return frames.size();
}

bool Sequence::isPlaying()
{
    return m_isPlaying;
}
