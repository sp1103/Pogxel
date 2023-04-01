#include "main_workspace.h"

MainWorkspace::MainWorkspace()
{
    // use an enum here
    currentTool = 1;
}

MainWorkspace::~MainWorkspace()
{
    /*
    for(QGraphicsPixmapItem* pixmap : layers)
    {
        delete pixmap;
    }
    layers.clear();
    */
}

void MainWorkspace::firstCall(int pixel, int canvasL, int canvasH, QColor startColor)
{
    pixelRatio = pixel;
    canvasLength = canvasL;
    canvasHeight = canvasH;

    scene = new QGraphicsScene(0, 0, pixelRatio, pixelRatio);

    //Create a blank image of size 64 by 64
    image = QImage(pixelRatio, pixelRatio, QImage::Format_ARGB32);
    image.fill(qRgba(0, 0, 0, 0));

    //Set the default brush color
    brushColor = startColor;

    //Display the created scene
    emit displayScene(scene);
}

void MainWorkspace::drawPixel(QPoint pos)
{
    //Find the x and y coordinates converted from canvas to pixels
    int x = (pos.x() - (canvasLength-canvasHeight)/2) * scene->width() / canvasHeight + 1;
    int y = pos.y() * scene->height() /canvasHeight;

    if(currentTool == 1) //Pen tool
    {
        //Set the clicked on pixel to the current brush color
        image.setPixel(x, y, brushColor.rgba());
    }
    else if(currentTool == 0) //Eraser tool
    {
        //Set the clicked on pixel to a blank pixel
        image.setPixel(x, y, qRgba(0, 0, 0, 0));
    }

    //replace the pixmap of the current layer
    layers[currentLayer]->setPixmap(QPixmap::fromImage(image));
}

void MainWorkspace::addLayer()
{
    //Create a blank image of size 64 by 64
    QImage newImage(pixelRatio, pixelRatio, QImage::Format_ARGB32);
    newImage.fill(qRgba(0, 0, 0, 0));

    //Add the created image to the list of layers as a pixmap item
    layers.push_back(new QGraphicsPixmapItem(QPixmap::fromImage(newImage)));

    //Add the item to the scene
    scene->addItem(layers[layers.count()-1]);
}

void MainWorkspace::changeLayer(int layer)
{
    //Set the current layer index and image to be that of the new layer
    currentLayer = layer;
    image = layers[currentLayer]->pixmap().toImage();
}

void MainWorkspace::setVisibility(int pos, bool vis)
{
    layers[pos]->setVisible(vis);
}

void MainWorkspace::setColor(QColor newColor)
{
    brushColor = newColor;
}

void MainWorkspace::onActiveScene(QGraphicsScene* newScene)
{
    scene = newScene;

    currentLayer = 0;
    layers.clear();

    for(auto pixmap : scene->items())
    {
        layers.push_back((QGraphicsPixmapItem*) pixmap);
    }

    image = layers[currentLayer]->pixmap().toImage();

    emit sendLayers(layers.size());
    emit displayScene(scene);
}

void MainWorkspace::setTool(int tool)
{
    currentTool = tool;
}
