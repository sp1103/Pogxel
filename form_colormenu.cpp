#include "form_colormenu.h"
#include "ui_form_colormenu.h"
#include "model_palettepushbutton.h"


Form_ColorMenu::Form_ColorMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Form_ColorMenu)
{
    ui->setupUi(this);

    currentPaletteColumn = 0;
    currentPaletteRow = 0;

    currentColor = QColor(0, 0, 0);
    onAddPaletteButton();
    currentColor = QColor(255, 0, 0);
    onAddPaletteButton();
    currentColor = QColor(0,255,0);
    onAddPaletteButton();
    currentColor = QColor(0, 0, 255);
    onAddPaletteButton();
    currentColor = QColor(0, 0, 0);

    colorDialogOptionsWidget = new QColorDialog;

    // Button For Adding

    connect(ui->add_color_button, &QAbstractButton::clicked, this, &Form_ColorMenu::onAddPaletteButton);

    // Button For Color Dialog

    connect(ui->pick_color_button, &QAbstractButton::clicked, this, &Form_ColorMenu::setColor);

}

Form_ColorMenu::~Form_ColorMenu()
{
    delete ui;
    delete colorDialogOptionsWidget;
}

void Form_ColorMenu::onPaletteButtonClick(QColor color)
{
    qDebug("Color %d %d %d", color.red(), color.green(), color.blue());
    QString style = QString("background-color:rgb(%1, %2, %3)").arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));
    ui->pick_color_button->setStyleSheet(style);

    currentColor = color;
    emit colorChange(color);
}

void Form_ColorMenu::onAddPaletteButton()
{
    PalettePushButton* paletteButton = new PalettePushButton(ui->scrollAreaWidgetContents, currentColor);
    connect(paletteButton, &PalettePushButton::sendColor, this, &Form_ColorMenu::onPaletteButtonClick);
    ui->palette_grid->addWidget(paletteButton, currentPaletteRow, currentPaletteColumn);

    qDebug("%d, %d", (int)currentPaletteColumn, (int)currentPaletteRow);

    currentPaletteColumn++;
    if (currentPaletteColumn > 3)
    {
        currentPaletteRow++;
        currentPaletteColumn = 0;
    }

}

void Form_ColorMenu::setColor()
{
    const QColorDialog::ColorDialogOptions options = QFlag(colorDialogOptionsWidget->options());
    const QColor color = QColorDialog::getColor(Qt::green, this, "Select Color", options);

    if (color.isValid()) {
        qDebug("color is valid");
        qDebug("Color: %d %d %d", color.red(), color.green(), color.blue());

        currentColor = color;

        QString style = QString("background-color:rgb(%1, %2, %3)")
                .arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));

        ui->pick_color_button->setStyleSheet(style);
        emit colorChange(color);
    }
}
