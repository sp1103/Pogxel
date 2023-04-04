#include "main_drawingcanvas.h"

DrawingCanvas::DrawingCanvas(QWidget* parent) : QGraphicsView(parent)
{
    lastPosition = QPoint(0,0);
}

void DrawingCanvas::mousePressEvent(QMouseEvent *e)
{
    emit mousePressed(e->pos());

    lastPosition = e->pos();
}

void DrawingCanvas::mouseMoveEvent(QMouseEvent *e)
{
    QLineF drawPath(lastPosition, e->pos());

    //Check if there is a gap in movement
    if(drawPath.length() >= 3)
    {
        //find 1/10 the length of the line
        float length = drawPath.length() / 10;

        for(int i = 0; i < 10; i++)
        {
            drawPath.setLength(drawPath.length() - length);

            emit mousePressed(QPoint(drawPath.p2().x(), drawPath.p2().y()));
        }
    }

    emit mousePressed(e->pos());
    lastPosition = e->pos();
}
