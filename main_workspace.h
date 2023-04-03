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
    QList<QGraphicsPixmapItem*> onionSkinFrames;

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

    /*!
     * \brief onSetUp Call to setup a new canvas
     */
    void onSetUp(int, int, QColor);

    /*!
     * \brief onDrawPixel Draws a pixel at the given point
     */
    void onDrawPixel(QPoint);


    /*!
     * \brief onAddLayer Adds a layer to the scene
     */
    void onAddLayer();

    /*!
     * \brief Changes the current editing layer
    */
    void onChangeLayer(int);

    /*!
     * \brief onSetVisibility Sets the visibility of the layer matching the given index
     */
    void onSetVisibility(int, bool);

    /*!
     * \brief onSetColor Sets the current drawing color
     */
    void onSetColor(const QColor&);

    /*!
     * \brief onActiveScene Sets the current active scene
     */
    void onActiveScene(QGraphicsScene*);

    /*!
     * \brief onSetTool Sets the current drawing tool
     * \param toolType The tool being set
     */
    void onSetTool(ToolsEnum::Tools toolType);

    /*!
     * \brief onDeleteCurrentLayer Deletes the current layer
     */
    void onDeleteCurrentLayer();

    /**
     * @brief onToggleOnionSkin Toggles the onion skin
     */
    void onToggleOnionSkin(QList<QPixmap> previousFrames);

signals:

    /*!
     * \brief updatedLayer Signals that the layer has been updated
     * \param index The index of the updated layer
     * \param LayerInfo a pixmap representing the values of the updated layer
     */
    void updatedLayer(int index, QPixmap layerInfo);

    /*!
     * \brief displayScene Sends the current scene being drawn
     * \param scene The scene to display
     */
    void displayScene(QGraphicsScene* scene);

    /*!
     * \brief sendLayers Sends the layers of the current scene to be displayed.
     * \param layers The layers being sent
     */
    void sendLayers(const QList<QPixmap>& layers);
};

#endif // MAIN_WORKSPACE_H
