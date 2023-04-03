#ifndef MAIN_WORKSPACE_H
#define MAIN_WORKSPACE_H

#include "qgraphicsscene.h"
#include <QObject>
#include <QGraphicsPixmapItem>
#include <ToolsEnum.h>

class MainWorkspace : public QObject
{
    Q_OBJECT

    QGraphicsScene *scene;
    QList<QGraphicsPixmapItem*> layers;

    QImage image;
    int currentLayerIndex;
    QColor brushColor;
    int pixelRatio;
    int canvasLength;
    int canvasHeight;
    ToolsEnum::Tools currentTool;

public:
    MainWorkspace();
    ~MainWorkspace();

    const QPixmap GRID_PIXMAP = QPixmap(":/graphics/images/grid.png");

public slots:

    //Call to setup a new canvas
    void onSetUp(int, int, int, QColor);

    //Draws a pixel at the given point
    void onDrawPixel(QPoint);

    //Adds a layer to the scene
    void onAddLayer();

    //Changes the current editing layer
    void onChangeLayer(int);

    //Sets the visibility of the layer matching the given index
    void onSetVisibility(int, bool);

    //Sets the current drawing color
    void onSetColor(const QColor&);

    //Sets the current active scene
    void onActiveScene(QGraphicsScene*);

    //Sets the current drawing tool
    void onSetTool(ToolsEnum::Tools toolType);

    //Deletes the current layer
    void onDeleteCurrentLayer();

signals:

    //Signals that the layer has been updated
    void updatedLayer(int, QPixmap);

    //Sends the current scene being drawn
    void displayScene(QGraphicsScene* scene);

    //Sends the layers of the current scene to be displayed.
    void sendLayers(QList<QPixmap>);
};

#endif // MAIN_WORKSPACE_H
