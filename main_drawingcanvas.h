#ifndef MAIN_DRAWINGCANVAS_H
#define MAIN_DRAWINGCANVAS_H

#include <QGraphicsView>
#include <QMouseEvent>

class DrawingCanvas : public QGraphicsView
{
    Q_OBJECT

    QPoint lastPosition;

public:

    explicit DrawingCanvas(QWidget* parent = 0);

    virtual void mousePressEvent(QMouseEvent *e);
    virtual void mouseMoveEvent(QMouseEvent *e);

signals:

    void mousePressed(QPoint);
};

#endif // MAIN_DRAWINGCANVAS_H
