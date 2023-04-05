#include "editor.h"
#include "ui_editor.h"
#include "timelineform.h"
#include <QFile>


Editor::Editor(MainWorkspace& canvasModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);

    errorTimer = new QTimer(this);
    errorTimer->setSingleShot(true);

	// Connecting Color Menu to things that need color

    connect(ui->c_widget, &ColorMenuForm::colorChange, &canvasModel, &MainWorkspace::onSetColor);
 
      //Connect the workspace to the layers widget to display the layers properly.
    connect(ui->layers_widget, &LayersForm::layerAdded, &canvasModel, &MainWorkspace::onAddLayer);
    connect(ui->layers_widget, &LayersForm::layerSelected, &canvasModel, &MainWorkspace::onChangeLayer);
    connect(ui->layers_widget, &LayersForm::layerVisibility, &canvasModel, &MainWorkspace::onSetVisibility);
    connect(ui->layers_widget, &LayersForm::deleteCurrentLayer, &canvasModel, &MainWorkspace::onDeleteCurrentLayer);
    connect(&canvasModel, &MainWorkspace::sendLayers, ui->layers_widget, &LayersForm::onDisplayLayers);
    connect(&canvasModel, &MainWorkspace::updatedLayer, ui->layers_widget, &LayersForm::onUpdatedLayer);

    //Connect the workspace with the editor to display and edit the canvas
    connect(&canvasModel, &MainWorkspace::displayScene, this, &Editor::onDisplayScene);
    connect(ui->workspace_view, &DrawingCanvas::mousePressed, &canvasModel, &MainWorkspace::onDrawPixel);

    //Connect the workspace to the timeline
    connect(ui->td_widget, &TimelineForm::activeScene, &canvasModel, &MainWorkspace::onActiveScene);

    //Connect the workspace to the tools bar
    connect(ui->tooldoc_widget, &ToolsForm::toolSelected, &canvasModel, &MainWorkspace::onSetTool);

    //Create the initial scene
    canvasModel.onSetUp(ui->workspace_view->width() , ui->workspace_view->height(), qRgba(0, 0, 0, 255));

    ui->layers_widget->onSetUp();

    // map the menu and new proj dialogue
    connect(ui->actionSave, &QAction::triggered, ui->td_widget, &TimelineForm::onSaveFile);
    connect(ui->actionLoad, &QAction::triggered, ui->td_widget, &TimelineForm::onLoadFile);
    connect(ui->actionNew, &QAction::triggered, &creationDialog, &CreationDialog::exec);
    connect(&creationDialog, &CreationDialog::createCanvas, ui->td_widget, &TimelineForm::onNewProject);
    connect(ui->actionImport, &QAction::triggered, ui->td_widget, &TimelineForm::onImportPng);
    connect(ui->actionExport, &QAction::triggered, ui->td_widget, &TimelineForm::onExportSpritesheet);

    //Connect the onion skin to the workspace
    connect(ui->td_widget, &TimelineForm::toggleOnionSkin, &canvasModel, &MainWorkspace::onToggleOnionSkin);

    //Connect the keyboard inputs
    connect(this, &Editor::onionShortcutPressed, ui->td_widget, &TimelineForm::onOnionShortcutPressed);

    //Connect all error propagation from other ui docks
    connect(ui->td_widget, &TimelineForm::sendError, this, &Editor::onSendError);
    connect(errorTimer, &QTimer::timeout, this, &Editor::onErrorTimeout);
    connect(&canvasModel, &MainWorkspace::sendError, this, &Editor::onSendError);

    // Ensures reliable behavior cross platform
    int result = 0;
    while(!result)
        result = creationDialog.exec();
}

Editor::~Editor()
{
    delete ui;
}

void Editor::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
    {
        ui->td_widget->onSaveFile();
        QApplication::quit();
    }

    if (event->key() == Qt::Key_B) //B key pressed
        ui->tooldoc_widget->onPenToolClicked();

    if (event->key() == Qt::Key_E) //E key pressed
        ui->tooldoc_widget->onEraserToolClicked();

    if (event->key() == Qt::Key_O) //O key pressed
        emit onionShortcutPressed();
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

void Editor::onSendError(const QString& message)
{
    ui->error_label->setText(message);
    errorTimer->start(3000);
}

void Editor::onErrorTimeout()
{
    ui->error_label->setText("");
}

