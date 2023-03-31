#include "main_layerbutton.h"

LayerButton::LayerButton(QWidget *parent) : QPushButton(parent)
{
    layerNumber = 0;
}

LayerButton::LayerButton(int layer, const QString &text, QWidget *parent) : QPushButton(text, parent)
{
    layerNumber = layer;

    connect(this, &LayerButton::clicked, this, &LayerButton::onPress);
}

void LayerButton::onPress()
{
    emit buttonClicked(layerNumber);
}
