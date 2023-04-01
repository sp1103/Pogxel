#include "model_colorselection.h"


ColorSelection::ColorSelection(QObject *parent)
    : QObject{parent}
    , currentColor(QColor(50, 100, 100, 255))
{

}

void ColorSelection::onColorAdded()
{
    emit addColorToPalette(currentColor);
    qDebug("color added triggered in color selection");
}

void ColorSelection::setCurrentColor(const QColor& newColor)
{
    currentColor = newColor;
}
