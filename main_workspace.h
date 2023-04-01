#ifndef MAIN_WORKSPACE_H
#define MAIN_WORKSPACE_H

#include "qgraphicsscene.h"
#include <QObject>
#include <QGraphicsPixmapItem>

class MainWorkspace : public QObject
{
    Q_OBJECT

    QGraphicsScene *scene;
    QVector<QGraphicsPixmapItem*> layers;

    QImage image;
    int currentLayer;
    QColor brushColor;
    int pixelRatio;
    int canvasLength;
    int canvasHeight;
    int currentTool;

public:
    MainWorkspace();
    ~MainWorkspace();

public slots:

    void firstCall(int, int, int, QColor);
    void drawPixel(QPoint);
    void addLayer();
    void changeLayer(int);
    void setVisibility(int, bool);
    void setColor(QColor);
    void onActiveScene(QGraphicsScene*);
    void setTool(int);

signals:

    void displayScene(QGraphicsScene* scene);
    void sendLayers(int);
};

#endif // MAIN_WORKSPACE_H
