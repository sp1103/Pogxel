#include "main_editor.h"
#include "ui_main_editor.h"
#include "form_timeline.h"
#include "form_palette.h"

Editor::Editor(MainWorkspace& canvasModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);
    initIsaac(canvasModel);

    connect(&colorWheel, &ColorSelection::addColorToPalette, ui->pd_widget, &PaletteForm::addPaletteButton);
    connect(ui->pd_widget, &PaletteForm::setCurrentColor, &colorWheel, &ColorSelection::setCurrentColor);
    connect(ui->cd_widget, &ColorSelectionForm::addColorToPalette, &colorWheel, &ColorSelection::onColorAdded);
    connect(ui->td_widget, &TimelineForm::activeScene, this, &Editor::setScene);
}

Editor::~Editor()
{
    delete ui;
}

void Editor::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
        QApplication::quit();
}


// ------------------ Isaac -- PixelEditing --------------------

void Editor::initIsaac(MainWorkspace& model)
{   
    connect(ui->pd_widget, &PaletteForm::setCurrentColor, &model, &MainWorkspace::setColor);
    connect(ui->layers_widget, &LayersForm::layerAdded, &model, &MainWorkspace::addLayer);
    connect(ui->layers_widget, &LayersForm::layerSelected, &model, &MainWorkspace::changeLayer);
    connect(ui->layers_widget, &LayersForm::layerVisibility, &model, &MainWorkspace::setVisibility);
    connect(&model, &MainWorkspace::displayScene, this, &Editor::setScene);
    connect(ui->workspace_view, &DrawingCanvas::mousePressed, &model, &MainWorkspace::drawPixel);
    connect(this, &Editor::created, &model, &MainWorkspace::firstCall);
    connect(this, &Editor::setUpLayers, ui->layers_widget, &LayersForm::setUp);

    connect(ui->td_widget, &TimelineForm::activeScene, &model, &MainWorkspace::openScene);
    connect(&model, &MainWorkspace::sendLayers, ui->layers_widget, &LayersForm::displayLayers);

    connect(ui->tooldoc_widget, &ToolsForm::toolSelected, &model, &MainWorkspace::setTool);

    //Emit to substitute for the creation of the canvas.
    emit created(64,ui->workspace_view->width() , ui->workspace_view->height(), qRgba(0, 0, 0, 255));
    emit setUpLayers();
}

void Editor::setScene(QGraphicsScene* scene)
{
    //Set the canvas to display the scene, then scale the scene to match the canvas
    ui->workspace_view->setScene(scene);
    ui->preview_window->setScene(scene);

    ui->workspace_view->resetTransform();
    ui->workspace_view->scale(ui->workspace_view->height()/(scene->height()),ui->workspace_view->height()/(scene->width()));
}


