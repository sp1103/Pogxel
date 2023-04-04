/*!
 * This class defines a kind of push button with functionality
 * specifically for the palette form
 *
 * \author Joren Larm
 * \date 4/4/2023
*/

#ifndef MODEL_PALETTEPUSHBUTTON_H
#define MODEL_PALETTEPUSHBUTTON_H

#include <QPushButton>
#include <QObject>

/*!
 * \brief The PalettePushButton class
 */
class PalettePushButton : public QPushButton
{
    Q_OBJECT

    /*!
     * \brief paletteColor
     */
    QColor paletteColor;

public:
    /*!
     * \brief PalettePushButton Initializes a palette button to a particular color
     * \param parent The parent of the palette button
     * \param color The color of the palette button
     */
    PalettePushButton(QWidget* parent, QColor color);

private slots:
    /*!
     * \brief prepareToSendcolor Slot used to emit a signal with color info
     */
    void prepareToSendcolor();

signals:
    /*!
     * \brief sendColor Used to notify other forms of a color change
     * \param color The current color
     */
    void sendColor(QColor color);

};

#endif // MODEL_PALETTEPUSHBUTTON_H
