#include "main_editor.h"
#include "ui_main_editor.h"
#include "form_timeline.h"
#include <QFile>


Editor::Editor(MainWorkspace& canvasModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);

	// Connecting Color Menu to things that need color
    connect(ui->c_widget, &Form_ColorMenu::colorChange, &colorWheel, &ColorSelection::setCurrentColor);
    connect(ui->c_widget, &Form_ColorMenu::colorChange, &canvasModel, &MainWorkspace::setColor);
 
      //Connect the workspace to the layers widget to display the layers properly.
    connect(ui->layers_widget, &LayersForm::layerAdded, &canvasModel, &MainWorkspace::addLayer);
    connect(ui->layers_widget, &LayersForm::layerSelected, &canvasModel, &MainWorkspace::changeLayer);
    connect(ui->layers_widget, &LayersForm::layerVisibility, &canvasModel, &MainWorkspace::setVisibility);
    connect(ui->layers_widget, &LayersForm::deleteCurrentLayer, &canvasModel, &MainWorkspace::onDeleteCurrentLayer);
    connect(&canvasModel, &MainWorkspace::sendLayers, ui->layers_widget, &LayersForm::displayLayers);
    connect(&canvasModel, &MainWorkspace::updatedLayer, ui->layers_widget, &LayersForm::onUpdatedLayer);

    //Connect the workspace with the editor to display and edit the canvas
    connect(&canvasModel, &MainWorkspace::displayScene, this, &Editor::onDisplayScene);
    connect(ui->workspace_view, &DrawingCanvas::mousePressed, &canvasModel, &MainWorkspace::drawPixel);

    //Connect the workspace to the timeline
    connect(ui->td_widget, &TimelineForm::activeScene, &canvasModel, &MainWorkspace::onActiveScene);

    //Connect the workspace to the tools bar
    connect(ui->tooldoc_widget, &ToolsForm::toolSelected, &canvasModel, &MainWorkspace::setTool);

    //Create the initial scene
    canvasModel.setUp(32,ui->workspace_view->width() , ui->workspace_view->height(), qRgba(0, 0, 0, 255));

    ui->layers_widget->setUp();

    // map the save button in the menu
    connect(ui->actionSave, &QAction::triggered, ui->td_widget, &TimelineForm::onSaveFile);
    connect(ui->actionLoad, &QAction::triggered, ui->td_widget, &TimelineForm::onLoadFile);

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


// receives signal for displayscene from main workspace
void Editor::onDisplayScene(QGraphicsScene* scene)
{
    //Set the canvas to display the scene, then scale the scene to match the canvas
    ui->workspace_view->setScene(scene);
    ui->preview_window->setScene(scene);

    ui->workspace_view->resetTransform();
    ui->workspace_view->scale(ui->workspace_view->height()/(scene->height()),ui->workspace_view->height()/(scene->width()));
}


