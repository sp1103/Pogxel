#include "form_layers.h"
#include "qlabel.h"
#include "ui_form_layers.h"
#include "main_visibilitybox.h"
#include "main_layerbutton.h"
#include <QDebug>

LayersForm::LayersForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LayersForm)
{
    ui->setupUi(this);

    QIcon plusIcon(":/graphics/images/plus_icon");
    ui->add_layer_button->setIcon(plusIcon);

    QIcon minusIcon(":/graphics/images/minus_icon");
    ui->delete_layer_button->setIcon(minusIcon);

    connect(ui->add_layer_button, &QPushButton::clicked, this, &LayersForm::onAddLayerButton);
    connect(ui->delete_layer_button, &QPushButton::clicked, this, &LayersForm::onDeleteLayerButton);
}

LayersForm::~LayersForm()
{
    delete ui;
    delete currentLayer;
}

void LayersForm::onSetUp()
{
    onAddLayerButton();
}

void LayersForm::onAddLayerButton()
{
    QPixmap baseLayerTransparent(32, 32);
    baseLayerTransparent.fill(qRgba(255, 255, 255, 0));

    addLayerToDisplay(baseLayerTransparent, ui->label_layout->count());    
    emit layerAdded();

    //If this is the only layer select it
    if(layerButtons.count() == 1)
    {
        currentLayer = layerButtons[0];
        onLayerClickedButton(0);
    }
    else //Select the layer
    {
        layerButtons[layerButtons.count()-1]->click();
    }
}

void LayersForm::onLayerClickedButton(int layer)
{
    //Turn off the previous layer
    currentLayer->toggle();
    currentLayer = layerButtons[layer];

    emit layerSelected(layer);
}

void LayersForm::onCheckBoxClicked(int layer, bool value)
{
    emit layerVisibility(layer, value);
}

void LayersForm::onDisplayLayers(const QList<QPixmap>& layers)
{
    //clear the layers
    for(QLabel* label : layerDisplays)
    {
        ui->display_layout->removeWidget(label);
        delete label;
    }

    layerDisplays.clear();

    for(QPushButton* button : layerButtons)
    {
        ui->label_layout->removeWidget(button);
        delete button;
    }

    layerButtons.clear();

    for(QCheckBox* checkMark : layerChecks)
    {
        ui->visibility_layout->removeWidget(checkMark);
        delete checkMark;
    }

    layerChecks.clear();

    //Display the new layers
    for(int i = 0; i < layers.count(); i++)
    {
        addLayerToDisplay(layers[i], i);
    }

    //Make sure there are layers
    if(layerButtons.count() > 0)
    {
        currentLayer = layerButtons[0];
        currentLayer->toggle();
    }
}

void LayersForm::onUpdatedLayer(int index, QPixmap layer)
{
    if(index < layerDisplays.count())
    {
        layerDisplays[index]->setPixmap(layer);
    }
}

void LayersForm::addLayerToDisplay(QPixmap layer, int index)
{
    //Adds a label to display the pixmap
    QLabel* display = new QLabel();
    display->setScaledContents(true);
    display->setMaximumSize(32, 32);
    display->setPixmap(layer.scaledToHeight(32));

    ui->display_layout->insertWidget(0, display);
    layerDisplays.append(display);

    //Create a new push button and add a connection to the layerClicked method
    LayerButton* newLayer = new LayerButton(index, "Layer_" + QString::number(ui->label_layout->count()));
    newLayer->connect(newLayer, &LayerButton::buttonClicked, this, &LayersForm::onLayerClickedButton);
    newLayer->setCheckable(true);

    //Add the new push button to the vector and ui, then tell the model a layer has been added
    layerButtons.append(newLayer);
    ui->label_layout->insertWidget(0, newLayer);

    //Create a new check box and add a connection to the checkBoxClicked method
    VisibilityBox* newCheckBox = new VisibilityBox(index);
    newCheckBox->connect(newCheckBox, &VisibilityBox::checkClicked, this, &LayersForm::onCheckBoxClicked);
    newCheckBox->toggle();

    //Add the checkbox to the ui and the vector. (Checkbox Vector is temporary for testing)
    layerChecks.append(newCheckBox);
    ui->visibility_layout->insertWidget(0, newCheckBox);
}

void LayersForm::onDeleteLayerButton()
{
    emit deleteCurrentLayer();
}
