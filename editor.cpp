#include "editor.h"
#include "ui_editor.h"
#include "palettepushbutton.h"
#include "layerbutton.h"
#include "visibilitybox.h"
#include "timelineform.h"

Editor::Editor(MainWorkspace& canvasModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);
    initJoren(parent);
    initCharles();
    initIsaac(canvasModel);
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

// ---------------- JOREN - PALLETTE -------------

void Editor::initJoren(QWidget* parent) {
    parentForPaletteButtons = parent;

    currentPaletteColumn = 0;
    currentPaletteRow = 0;

    addPaletteButton(QColor(0,0,0));
    addPaletteButton(QColor(255,0,0));
    addPaletteButton(QColor(0,255,0));
    addPaletteButton(QColor(0,0,255));

    // Button For Adding

    //connect(ui->color_add_button, &QPushButton::clicked, this, &Editor::addPalette);
}

void Editor::onPaletteButtonClick(QColor color)
{
    qDebug("Color %d %d %d", color.red(), color.green(), color.blue());
    QString style = QString("background-color:rgb(%1, %2, %3)").arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));
    ui->color_selection_dock->setStyleSheet(style);

    //Tell the mainworkspace to change the color used to draw
    emit changeColor(color);
}

void Editor::addPalette()
{
    addPaletteButton(QColor(0,0,0));
}

void Editor::addPaletteButton(QColor color)
{
    PalettePushButton* paletteButton = new PalettePushButton(parentForPaletteButtons, color);
    connect(paletteButton, &PalettePushButton::sendColor, this, &Editor::onPaletteButtonClick);
    //ui->palette_container->addWidget(paletteButton, currentPaletteRow, currentPaletteColumn);

    qDebug("%d, %d", (int)currentPaletteColumn, (int)currentPaletteRow);

    currentPaletteColumn++;
    if (currentPaletteColumn > 3)
    {
        currentPaletteRow++;
        currentPaletteColumn = 0;
    }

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
    connect(this, &Editor::changeColor, &model, &MainWorkspace::setColor);
    connect(ui->layers_widget, &LayersForm::layerAdded, &model, &MainWorkspace::addLayer);
    connect(ui->layers_widget, &LayersForm::layerSelected, &model, &MainWorkspace::changeLayer);
    connect(ui->layers_widget, &LayersForm::layerVisibility, &model, &MainWorkspace::setVisibility);
    connect(&model, &MainWorkspace::displayScene, this, &Editor::setScene);
    connect(ui->workspace_view, &DrawingCanvas::mousePressed, &model, &MainWorkspace::drawPixel);
    connect(this, &Editor::created, &model, &MainWorkspace::firstCall);
    connect(this, &Editor::setUpLayers, ui->layers_widget, &LayersForm::setUp);

    //Emit to substitute for the creation of the canvas.
    emit created(64,ui->workspace_view->width() , ui->workspace_view->height(), qRgba(98, 73, 127, 255));
    emit setUpLayers();
}

void Editor::setScene(QGraphicsScene* scene)
{
    //Set the canvas to display the scene, then scale the scene to match the canvas
    ui->workspace_view->setScene(scene);
    ui->workspace_view->scale(ui->workspace_view->height()/(scene->height()),ui->workspace_view->height()/(scene->width()));
}


