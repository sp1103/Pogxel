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

    // Slider For Opacity

    connect(ui->opacity_slider, &QAbstractSlider::valueChanged, this, &Form_ColorMenu::onOpacitySliderValueChanged);
}

Form_ColorMenu::~Form_ColorMenu()
{
    delete ui;
    delete colorDialogOptionsWidget;
}

void Form_ColorMenu::updateColorDisplay(const QColor& color)
{
    QString style = QString("background-color:rgb(%1, %2, %3)")
            .arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));
    ui->pick_color_button->setStyleSheet(style);
}

void Form_ColorMenu::onPaletteButtonClick(QColor color)
{
    qDebug("Color %d %d %d", color.red(), color.green(), color.blue());

    updateColorDisplay(color);

    currentColor = color;
    currentColor.setAlpha(opacity);

    qDebug("Set Color: %d %d %d %d", currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha());

    emit colorChange(currentColor);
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

        updateColorDisplay(color);

        currentColor = color;
        currentColor.setAlpha(opacity);

        qDebug("Set Color: %d %d %d %d", currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha());

        emit colorChange(currentColor);
    }
}

void Form_ColorMenu::onOpacitySliderValueChanged(int value)
{
    qDebug("Slider Value %d", value);

    opacity =  (255 * (value / 100.0));

    qDebug("Opacity %d", opacity);

    currentColor.setAlpha(255 * (value + 1) * (1.0 / 100.0));

    qDebug("Set alpha Color: %d %d %d %d", currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha());

    emit colorChange(currentColor);
}

