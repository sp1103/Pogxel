#include "main_workspace.h"

MainWorkspace::MainWorkspace()
{
    // use an enum here
    currentTool = ToolsEnum::pencilTool;
}

MainWorkspace::~MainWorkspace()
{
}

void MainWorkspace::onSetUp(int canvasL, int canvasH, QColor startColor)
{
    canvasLength = canvasL;
    canvasHeight = canvasH;

    scene = new QGraphicsScene(0, 0, pixelRatio, pixelRatio);
    currentLayerIndex = 0;

    //Create a blank image of size 64 by 64
    image = QImage(pixelRatio, pixelRatio, QImage::Format_ARGB32);
    image.fill(qRgba(0, 0, 0, 0));

    scene->setBackgroundBrush(GRID_PIXMAP);

    //Set the default brush color
    brushColor = startColor;

    //Display the created scene
    emit displayScene(scene);
}

void MainWorkspace::onDrawPixel(QPoint pos)
{
    //Find the x and y coordinates converted from canvas to pixels
    int x = (pos.x() - (canvasLength-canvasHeight)/2) * scene->width() / canvasHeight;
    int y = pos.y() * scene->height() /canvasHeight;

    //Check that the coordinates provided are on the canvas. and that the current frame is valid
    if(((x >= 0 && x < pixelRatio) && (y >= 0 && y < pixelRatio)) && (currentLayerIndex < (layers.count())))
    {
        //Check which tool is being used
        if(currentTool == ToolsEnum::pencilTool) //Pen tool
        {
            //Set the clicked on pixel to the current brush color
            image.setPixelColor(QPoint(x, y), brushColor);
        }
        else if(currentTool == ToolsEnum::eraserTool) //Eraser tool
        {
            //Set the clicked on pixel to a blank pixel
            image.setPixelColor(x, y, Qt::transparent);
        }

        emit updatedLayer(currentLayerIndex, QPixmap::fromImage(image));

        //replace the pixmap of the current layer
        layers[currentLayerIndex]->setPixmap(QPixmap::fromImage(image));
    }
}

void MainWorkspace::onAddLayer()
{
    //Create a blank image of size given by pixel ratio
    QImage newImage(pixelRatio, pixelRatio, QImage::Format_ARGB32);
    newImage.fill(qRgba(0, 0, 0, 0));

    //Add the created image to the list of layers as a pixmap item
    layers.push_back(new QGraphicsPixmapItem(QPixmap::fromImage(newImage)));

    //Add the item to the scene
    scene->addItem(layers[layers.count()-1]);
}

void MainWorkspace::onChangeLayer(int layer)
{
    //Set the current layer index and image to be that of the new layer
    currentLayerIndex = layer;
    image = layers[currentLayerIndex]->pixmap().toImage();
}

void MainWorkspace::onSetVisibility(int pos, bool vis)
{
    layers[pos]->setVisible(vis);
}

void MainWorkspace::onSetColor(const QColor& newColor)
{
    qDebug("Brush Color: %d %d %d %d", newColor.red(), newColor.green(), newColor.blue(), newColor.alpha());
    brushColor = newColor;
}

void MainWorkspace::onActiveScene(QGraphicsScene* newScene)
{
    //Remove any previous onion skin
    QList<QPixmap> empty;
    onToggleOnionSkin(empty);

    //Set up the scene
    pixelRatio = newScene->width();
    scene = newScene;
    scene->setBackgroundBrush(GRID_PIXMAP);

    currentLayerIndex = 0;
    layers.clear();
    QList<QPixmap> pixmaps;

    for(auto pixmap : scene->items())
    {
        if(((QGraphicsPixmapItem*) pixmap)->zValue() != -1)
        {
            layers.push_front((QGraphicsPixmapItem*) pixmap);
            pixmaps.push_front(((QGraphicsPixmapItem*) pixmap)->pixmap());
            pixmap->setVisible(true);
        }
    }

    image = layers[currentLayerIndex]->pixmap().toImage();

    emit sendLayers(pixmaps);
    emit displayScene(scene);
}

void MainWorkspace::onSetTool(ToolsEnum::Tools toolType)
{
    currentTool = toolType;
}

void MainWorkspace::onDeleteCurrentLayer()
{
    //You can not delete the grid layer
    //The program will crash if you delete the last non-grid layer and then cycle the frame selection
    if(layers.count() == 1)
    {
        emit sendError("Error: Last Layer Can Not Be Deleted");
        return;
    }

    //Remove the old layer
    QGraphicsPixmapItem* currentLayer = layers[currentLayerIndex];
    layers.removeAt(currentLayerIndex);
    scene->removeItem(currentLayer);
    delete currentLayer;

    //Set a new selected layer if there are still remaining layers
    if(layers.count() != 0)
    {
        currentLayerIndex = 0;
        image = layers[currentLayerIndex]->pixmap().toImage();
    }

    //Update the number of layers

    QList<QPixmap> pixmaps;

    for(auto pixmap : scene->items())
    {
        if(((QGraphicsPixmapItem*) pixmap)->zValue() != -1)
        {
            pixmaps.push_front(((QGraphicsPixmapItem*) pixmap)->pixmap());
        }
    }

    emit sendLayers(pixmaps);
}

void MainWorkspace::onToggleOnionSkin(QList<QPixmap> previousFrames)
{
    //Delete the previously displayed frames
    for(QGraphicsPixmapItem* pixmap : onionSkinFrames)
    {
        scene->removeItem(pixmap);
        delete pixmap;
    }

    onionSkinFrames.clear();

    //Add the new frames

    float opacity = .6;

    for(const QPixmap &frame : previousFrames)
    {
        //Convert the frame to a QGraphicsPixmapItem
        QGraphicsPixmapItem* onionFrame = new QGraphicsPixmapItem(frame);
        onionFrame->setZValue(-1);
        onionFrame->setOpacity(opacity);
        scene->addItem(onionFrame);
        onionSkinFrames.push_back(onionFrame);
        opacity -= .2;
    }
}
