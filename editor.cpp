#include "editor.h"
#include "ui_editor.h"
#include "palettepushbutton.h"

Editor::Editor(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);
    initJoren(parent);
    initCharles();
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

    connect(ui->color_add_button, &QPushButton::clicked, this, &Editor::addPalette);
}

void Editor::onPaletteButtonClick(QColor color)
{
    qDebug("Color %d %d %d", color.red(), color.green(), color.blue());
    QString style = QString("background-color:rgb(%1, %2, %3)").arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));
    ui->current_color_display->setStyleSheet(style);
}

void Editor::addPalette()
{
    addPaletteButton(QColor(0,0,0));
}

void Editor::addPaletteButton(QColor color)
{
    PalettePushButton* paletteButton = new PalettePushButton(parentForPaletteButtons, color);
    connect(paletteButton, &PalettePushButton::sendColor, this, &Editor::onPaletteButtonClick);
    ui->pallette_container->addWidget(paletteButton, currentPaletteRow, currentPaletteColumn);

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
    connect(ui->play_button, &QPushButton::clicked, sequence, &Sequence::playSequence);
    connect(ui->stop_button, &QPushButton::clicked, sequence, &Sequence::stopSequence);
}

// slot to receive timeline rendered image and play it in the preview window
void Editor::onRenderSignal(QGraphicsScene* scene)
{
    ui->preview_window->setScene(scene);
}

