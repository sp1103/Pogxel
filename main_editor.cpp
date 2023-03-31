#include "main_editor.h"
#include "ui_editor.h"
#include "form_timeline.h"
#include "form_palette.h"

Editor::Editor(MainWorkspace& canvasModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);
    initCharles();
    initIsaac(canvasModel);

    connect(&colorWheel, &ColorSelection::addColorToPalette, ui->pd_widget, &PaletteForm::addPaletteButton);
    connect(ui->pd_widget, &PaletteForm::setCurrentColor, &colorWheel, &ColorSelection::setCurrentColor);
    connect(ui->cd_widget, &ColorSelectionForm::addColorToPalette, &colorWheel, &ColorSelection::onColorAdded);
}

Editor::~Editor()
{
    delete ui;
    delete sequence;
}

void Editor::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
        QApplication::quit();
}


// ----------------- Charles -- RENDER ANIM -----------------

void Editor::initCharles()
{
    sequence = new Sequence(32, 32);
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_1.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_1.png"));
    sequence->addFrame();
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_2.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_2.png"));
    sequence->addFrame();
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_3.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_3.png"));
    sequence->addFrame();
    sequence->addLayer(QPixmap(":/graphics/images/duck_body_4.png"));
    sequence->addLayer(QPixmap(":/graphics/images/duck_appendages_4.png"));

    connect(sequence, &Sequence::sendScene, this, &Editor::onRenderSignal);
    connect(ui->td_widget, &TimelineForm::playButtonClicked, sequence, &Sequence::playSequence);
    connect(ui->td_widget, &TimelineForm::stopButtonClicked, sequence, &Sequence::stopSequence);
}

// slot to receive timeline rendered image and play it in the preview window
void Editor::onRenderSignal(QGraphicsScene* scene)
{
    ui->preview_window->setScene(scene);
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

    connect(sequence, &Sequence::sendScene, &model, &MainWorkspace::openScene);
    connect(&model, &MainWorkspace::sendLayers, ui->layers_widget, &LayersForm::displayLayers);

    connect(ui->tooldoc_widget, &ToolForm::toolSelected, &model, &MainWorkspace::setTool);

    //Emit to substitute for the creation of the canvas.
    emit created(64,ui->workspace_view->width() , ui->workspace_view->height(), qRgba(0, 0, 0, 255));
    emit setUpLayers();

    //Get the first frame of the sequence
    sequence->sendFirstFrame();
}

void Editor::setScene(QGraphicsScene* scene)
{
    //Set the canvas to display the scene, then scale the scene to match the canvas
    ui->workspace_view->setScene(scene);

    ui->workspace_view->resetTransform();
    ui->workspace_view->scale(ui->workspace_view->height()/(scene->height()),ui->workspace_view->height()/(scene->width()));
}


