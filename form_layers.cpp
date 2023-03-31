#include "form_layers.h"
#include "ui_form_layers.h"
#include "main_visibilitybox.h"
#include "main_layerbutton.h"
#include <QDebug>

LayersForm::LayersForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LayersForm)
{
    ui->setupUi(this);

    connect(ui->addLayerButton, &QPushButton::clicked, this, &LayersForm::addLayer);
}

LayersForm::~LayersForm()
{
    delete ui;
    delete currentLayer;
}

void LayersForm::setUp()
{
    addLayer();
    currentLayer = layerButtons[0];
    layerClicked(0);
}

void LayersForm::addLayer()
{
    addLayerToDisplay();
    emit layerAdded();
}

void LayersForm::layerClicked(int layer)
{

    //Turn off the previous layer
    currentLayer->toggle();
    currentLayer = layerButtons[layer];

    emit layerSelected(layer);
}

void LayersForm::checkBoxClicked(int layer, bool value)
{
    emit layerVisibility(layer, value);
}

void LayersForm::displayLayers(int numLayers)
{
    //clear the layers
    for(QPushButton* button : layerButtons)
    {
        ui->layersGrid->removeWidget(button);
        delete button;
    }

    layerButtons.clear();

    for(QCheckBox* checkMark : layerChecks)
    {
        ui->layersGrid->removeWidget(checkMark);
        delete checkMark;
    }

    layerChecks.clear();

    //Display the new layers
    for(int i = 0; i<numLayers; i++)
    {
        addLayerToDisplay();
    }

    currentLayer = layerButtons[0];
    currentLayer->toggle();
}

void LayersForm::addLayerToDisplay()
{
    //Create a new push button and add a connection to the layerClicked method
    LayerButton* newLayer = new LayerButton(ui->layersGrid->count()/2 - 1, "Layer_" + QString::number(ui->layersGrid->count()/2 - 1));
    newLayer->connect(newLayer, &LayerButton::buttonClicked, this, &LayersForm::layerClicked);
    newLayer->setCheckable(true);

    //Add the new push button to the vector and ui, then tell the model a layer has been added
    layerButtons.append(newLayer);
    ui->layersGrid->addWidget(newLayer);

    //Create a new check box and add a connection to the checkBoxClicked method
    VisibilityBox* newCheckBox = new VisibilityBox((ui->layersGrid->count()-1)/2 - 1);
    newCheckBox->connect(newCheckBox, &VisibilityBox::checkClicked, this, &LayersForm::checkBoxClicked);
    newCheckBox->toggle();

    //Add the checkbox to the ui and the vector. (Checkbox Vector is temporary for testing)
    layerChecks.append(newCheckBox);
    ui->layersGrid->addWidget(newCheckBox);
}
