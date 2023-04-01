#ifndef FORM_LAYERS_H
#define FORM_LAYERS_H

#include "qlabel.h"
#include <QWidget>
#include <QPushButton>
#include <QCheckBox>

namespace Ui {
class LayersForm;
}

class LayersForm : public QWidget
{
    Q_OBJECT

    QPushButton* currentLayer;
    QList<QPushButton*> layerButtons;
    QList<QCheckBox*> layerChecks;
    QList<QLabel*> layerDisplays;

public:
    explicit LayersForm(QWidget *parent = nullptr);
    ~LayersForm();

public slots:

    //Sets the layers up with a default of one layer
    void setUp();

    //Adds a layer to the display. Requires a QPixmap which displays the pixels on the added layer.
    void addLayer();

    //Called when the layer is clicked. Requires an int representing the index of the layer.
    void layerClicked(int);

    //Called when the visibility checkbox is clicked. Requires an int representing the index of the layer.
    void checkBoxClicked(int, bool);

    //Displays the given number of layers. Requires a list of pixmaps representing the layers to be set.
    void displayLayers(QList<QPixmap>);

    //Update the pixmap
    void onUpdatedLayer(int, QPixmap);

    //Tells the workspace to delete the current layer
    void deleteLayer();

signals:

    //Called when a layer has been added to the list of layers.
    void layerAdded();

    //Called when a layer has been selected.
    void layerSelected(int);

    //Called when a layers visibility has been changed. Gives the index of the layer.
    void layerVisibility(int, bool);

    //Called to tell the main workspace to delete the current layer

    void deleteCurrentLayer();

private:
    Ui::LayersForm *ui;

    //Helper used to add widgets to the form.
    void addLayerToDisplay(QPixmap, int);
};

#endif // FORM_LAYERS_H
