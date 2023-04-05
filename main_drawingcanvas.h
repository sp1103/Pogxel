/*!
 * The Drawing canvas regards the drawable area of the program
 * It tracks information for editing the behind the scenes data
 *
 * \authors Isaac Glover, Documentation by Joren Larm, Reviewed by Samuel Powell
 * \date 4/3/2023
*/

#ifndef MAIN_DRAWINGCANVAS_H
#define MAIN_DRAWINGCANVAS_H

#include <QGraphicsView>
#include <QMouseEvent>

/*!
 * \brief The DrawingCanvas class The drawing/display surface for the pixel editing program
 */
class DrawingCanvas : public QGraphicsView
{
    Q_OBJECT

    /*!
     * \brief lastPosition
     */
    QPoint lastPosition;

public:

    /*!
     * \brief DrawingCanvas Initializes the canvas to default
     * \param parent The parent of the Drawing Canvas
     */
    explicit DrawingCanvas(QWidget* parent = 0);

    /*!
     * \brief mousePressEvent For tracking when the mouse is clicked
     * \param e The event information (positional data)
     */
    virtual void mousePressEvent(QMouseEvent *e);

    /*!
     * \brief mouseMoveEvent For tracking when the mouse is moved
     * \param e The event information (positional data)
     */
    virtual void mouseMoveEvent(QMouseEvent *e);

signals:

    /*!
     * \brief mousePressed Notifies relevant classes that the drawing canvas has been clicked on
     */
    void mousePressed(QPoint);
};

#endif // MAIN_DRAWINGCANVAS_H
