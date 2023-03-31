#include "main_visibilitybox.h"

VisibilityBox::VisibilityBox(QWidget *parent) : QCheckBox(parent)
{
    layerNumber = 0;
}

VisibilityBox::VisibilityBox(int layer, QWidget *parent) : QCheckBox(parent)
{
    layerNumber = layer;

    connect(this, &VisibilityBox::clicked, this, &VisibilityBox::onPress);
}

void VisibilityBox::onPress(bool checked)
{
    emit checkClicked(layerNumber, checked);
}
