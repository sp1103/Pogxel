#include "paletteform.h"
#include "ui_paletteform.h"
#include "palettepushbutton.h"
#include "qdebug.h"

PaletteForm::PaletteForm(QWidget* parent) :
    QWidget(parent),
    ui(new Ui::PaletteForm)
{
    ui->setupUi(this);

    // ---------------- JOREN - PALLETTE -------------

        parentForPaletteButtons = parent;

        currentPaletteColumn = 0;
        currentPaletteRow = 0;

        addPaletteButton(QColor(0,0,0));
        addPaletteButton(QColor(255,0,0));
        addPaletteButton(QColor(0,255,0));
        addPaletteButton(QColor(0,0,255));

        // Button For Adding

        //connect(ui->color_add_button, &QPushButton::clicked, this, &PaletteForm::addPalette);
}

void PaletteForm::addPalette(QColor color)
{
    addPaletteButton(color);
}

void PaletteForm::addPaletteButton(QColor color)
{
    PalettePushButton* paletteButton = new PalettePushButton(this, color);
    connect(paletteButton, &PalettePushButton::sendColor, this, &PaletteForm::onPaletteButtonClick);
    ui->palette_grid->addWidget(paletteButton, currentPaletteRow, currentPaletteColumn);

    qDebug("%d, %d", (int)currentPaletteColumn, (int)currentPaletteRow);

    currentPaletteColumn++;
    if (currentPaletteColumn > 3)
    {
        currentPaletteRow++;
        currentPaletteColumn = 0;
    }
}

PaletteForm::~PaletteForm()
{
    delete ui;
}
