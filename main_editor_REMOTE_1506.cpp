#include "main_editor.h"
#include "ui_main_editor.h"
#include "form_timeline.h"

Editor::Editor(MainWorkspace& canvasModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);
    initIsaac(canvasModel);

    // Connecting Color Menu to things that need color
    connect(ui->c_widget, &Form_ColorMenu::colorChange, &colorWheel, &ColorSelection::setCurrentColor);
    connect(ui->c_widget, &Form_ColorMenu::colorChange, &canvasModel, &MainWorkspace::setColor);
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
    connect(ui->layers_widget, &LayersForm::layerAdded, &model, &MainWorkspace::addLayer);
    connect(ui->layers_widget, &LayersForm::layerSelected, &model, &MainWorkspace::changeLayer);
    connect(ui->layers_widget, &LayersForm::layerVisibility, &model, &MainWorkspace::setVisibility);
    connect(&model, &MainWorkspace::displayScene, this, &Editor::onDisplayScene);
    connect(ui->workspace_view, &DrawingCanvas::mousePressed, &model, &MainWorkspace::drawPixel);
    connect(this, &Editor::created, &model, &MainWorkspace::firstCall);
    connect(this, &Editor::setUpLayers, ui->layers_widget, &LayersForm::setUp);

    connect(ui->td_widget, &TimelineForm::activeScene, &model, &MainWorkspace::onActiveScene);
    connect(&model, &MainWorkspace::sendLayers, ui->layers_widget, &LayersForm::displayLayers);

    connect(ui->tooldoc_widget, &ToolsForm::toolSelected, &model, &MainWorkspace::setTool);

    //Emit to substitute for the creation of the canvas.
    emit created(64,ui->workspace_view->width() , ui->workspace_view->height(), qRgba(0, 0, 0, 255));
    emit setUpLayers();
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


