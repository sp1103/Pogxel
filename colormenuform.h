/*!
 * This form handles concerns of changing the current color
 * It provides a color dialog for the user pick from a gradient.
 * It provides a palette to allow the user to collect desired colors.
 *
 * \authors Joren Larm
 * \date 4/1/2023
*/

#ifndef COLORMENUFORM_H
#define COLORMENUFORM_H

#include "qcolordialog.h"
#include <QWidget>

namespace Ui {
class ColorMenuForm;
}

/*!
 * \brief The Form_ColorMenu class This is the widget of the dock titled "Color" It manages tasks to that effect.
 */
class ColorMenuForm : public QWidget
{
    Q_OBJECT

public:
    /*!
     * \brief Form_ColorMenu Initializes this form to default settings
     * \param parent Represents the parent of this widget
     */
    explicit ColorMenuForm(QWidget *parent = nullptr);

    /*!
     * Procedure responsible for handling allocated resources upon destruction of this form
    */
    ~ColorMenuForm();

private:

    /*!
     * \brief ui Member under which all ui elements are collected with the exception of the color dialog
     */
    Ui::ColorMenuForm *ui;

    /*!
     * \brief currentColor Tracks the color that the user has currently selected
     */
    QColor currentColor;

    int opacity;

    /*!
     * \brief colorDialogOptionsWidget
     */
    QColorDialog *colorDialogOptionsWidget;

    /*!
     * \brief currentPaletteColumn Tracks the column that the next palette button should be placed in
     */
    size_t currentPaletteColumn;

    /*!
     * \brief currentPaletteRow Tracks the row that the next palette button should be placed in
     */
    size_t currentPaletteRow;

    /*!
     * \brief Updates the visual appearance of the color pick button
     * \param color The color the menu should be updated to display
    */
    void updateColorDisplay(const QColor& color);

private slots:

    void onPaletteButtonClick(QColor color);

    /*!
     * \brief onAddPaletteButton Procedure for adding a palette button at the request of the user
     */
    void onAddPaletteButton();

    /*!
     * \brief setColor Procedure for activating and changing the color based on the color dialog
     */
    void setColor();

    /*!
     * \brief onOpacitySliderMoved Procedure for matching the opacity of the color according to the user
     * \param position The position of the slider from 0, 99
     */
    void onOpacitySliderValueChanged(int value);

signals:

    /*!
     * \brief colorChange Signal for notifying other elements of a user's changes to the current color
     * \param color The new current color
     */
    void colorChange(const QColor& color);

};

#endif // COLORMENUFORM_H
