#include "colormenuform.h"
#include "ui_colormenuform.h"
#include "palettepushbutton.h"


ColorMenuForm::ColorMenuForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ColorMenuForm)
{
    ui->setupUi(this);

    currentPaletteColumn = 0;
    currentPaletteRow = 0;
    opacity = 255;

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

    connect(ui->add_color_button, &QAbstractButton::clicked, this, &ColorMenuForm::onAddPaletteButton);

    // Button For Color Dialog

    connect(ui->pick_color_button, &QAbstractButton::clicked, this, &ColorMenuForm::setColor);

    // Slider For Opacity

    connect(ui->opacity_slider, &QAbstractSlider::valueChanged, this, &ColorMenuForm::onOpacitySliderValueChanged);
}

ColorMenuForm::~ColorMenuForm()
{
    delete ui;
    delete colorDialogOptionsWidget;
}

void ColorMenuForm::updateColorDisplay(const QColor& color)
{
    QString style = QString("background-color:rgb(%1, %2, %3)")
            .arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));
    ui->pick_color_button->setStyleSheet(style);
}

void ColorMenuForm::onPaletteButtonClick(QColor color)
{
    qDebug("Color %d %d %d", color.red(), color.green(), color.blue());

    updateColorDisplay(color);

    currentColor = color;
    currentColor.setAlpha(opacity);

    qDebug("Set Color: %d %d %d %d", currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha());

    emit colorChange(currentColor);
}

void ColorMenuForm::onAddPaletteButton()
{
    PalettePushButton* paletteButton = new PalettePushButton(ui->scrollAreaWidgetContents, currentColor);
    connect(paletteButton, &PalettePushButton::sendColor, this, &ColorMenuForm::onPaletteButtonClick);
    ui->palette_grid->addWidget(paletteButton, currentPaletteRow, currentPaletteColumn);

    qDebug("%d, %d", (int)currentPaletteColumn, (int)currentPaletteRow);

    currentPaletteColumn++;
    if (currentPaletteColumn > 3)
    {
        currentPaletteRow++;
        currentPaletteColumn = 0;
    }

}

void ColorMenuForm::setColor()
{
    const QColorDialog::ColorDialogOptions options = QFlag(colorDialogOptionsWidget->options());
    const QColor color = QColorDialog::getColor(Qt::green, this, "Select Color", options);

    if (color.isValid()) {
        qDebug("color is valid");
        qDebug("Color: %d %d %d", color.red(), color.green(), color.blue());

        updateColorDisplay(color);

        currentColor = color;
        currentColor.setAlpha(opacity);

        qDebug("Set Color: %d %d %d %d", currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha());

        emit colorChange(currentColor);
    }
}

void ColorMenuForm::onOpacitySliderValueChanged(int value)
{
    qDebug("Slider Value %d", value);

    opacity = value;

    qDebug("Opacity %d", opacity);

    currentColor.setAlpha(opacity);

    qDebug("Set alpha Color: %d %d %d %d", currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha());

    emit colorChange(currentColor);
}

