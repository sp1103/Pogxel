/*!
 * The main workspace organizes the functioning of the undocked features of the editor
 * Canvas Drawing, preview, etc.
 *
 * \authors Isaac Glover, Joren Larm, Reviewed by Samuel Powell
*/

#ifndef MAIN_WORKSPACE_H
#define MAIN_WORKSPACE_H

#include "qgraphicsscene.h"
#include <QObject>
#include <QGraphicsPixmapItem>
#include <ToolsEnum.h>

class MainWorkspace : public QObject
{
    Q_OBJECT

    /*!
     * \brief scene A means of drawing/display
     */
    QGraphicsScene *scene;

    /*!
     * \brief layers A collection of layers displayed in the workspace
     */
    QList<QGraphicsPixmapItem*> layers;

    /*!
     * \brief onionSkinFrames Hold the low opacity previous frames when onion skinning is active
     */
    QList<QGraphicsPixmapItem*> onionSkinFrames;

    /*!
     * \brief image Member for the pixels the user is currently editing
     */
    QImage image;

    /*!
     * \brief currentLayerIndex Tracks the layer being edited
     */
    int currentLayerIndex;

    /*!
     * \brief brushColor Tracks the color the pencil tool is to be drawing with
     */
    QColor brushColor;

    /*!
     * \brief pixelRatio
     */
    int pixelRatio;

    /*!
     * \brief canvasLength
     */
    int canvasLength;

    /*!
     * \brief canvasHeight
     */
    int canvasHeight;

    /*!
     * \brief currentTool
     */
    ToolsEnum::Tools currentTool;

public:

    /*!
     * \brief MainWorkspace Initializes the workspace to default
     */
    MainWorkspace();

    /*!
     * Procedure for managing any allocated resources
    */
    ~MainWorkspace();

    /*!
     * \brief GRID_PIXMAP The displayed grid that is always in preview and in the drawing canvas
     */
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

    /*!
     * \brief sendError Sends an error message to be reported to the user.
     * \param errorMessage The message to be displayed.
     */
    void sendError(const QString& errorMessage);
};

#endif // MAIN_WORKSPACE_H
