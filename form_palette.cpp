/// TODO Deprecated

#include "form_palette.h"
#include "ui_form_palette.h"
#include "model_palettepushbutton.h"

PaletteForm::PaletteForm(QWidget* parent) :
    QWidget(parent),
    ui(new Ui::PaletteForm)
{
    ui->setupUi(this);

    // ---------------- JOREN - PALLETTE -------------

        currentPaletteColumn = 0;
        currentPaletteRow = 0;

        addPaletteButton(QColor(0,0,0));
        addPaletteButton(QColor(255,0,0));
        addPaletteButton(QColor(0,255,0));
        addPaletteButton(QColor(0,0,255));

        // Button For Adding

        //connect(ui->color_add_button, &QPushButton::clicked, this, &PaletteForm::addPalette);
}

PaletteForm::~PaletteForm()
{
    delete ui;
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

// emits signal when one of the existing palette colors is clicked with the color of that button
void PaletteForm::onPaletteButtonClick(QColor color)
{
    emit setCurrentColor(color);
}
