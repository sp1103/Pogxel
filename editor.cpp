#include "editor.h"
#include "ui_editor.h"
#include "palettepushbutton.h"

Editor::Editor(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Editor)
{
    ui->setupUi(this);
    initJoren(parent);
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
