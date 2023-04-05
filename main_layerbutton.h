/*!
 * Layer buttons permit access to the layers of the currently selected frame,
 * they allow selection of the layer they represent
 *
 * \author Isaac Glover, Documentation by Joren Larm, Reviewed by Samuel Powell
 * \date 4/4/2023
*/

#ifndef MAIN_LAYERBUTTON_H
#define MAIN_LAYERBUTTON_H

#include <QPushButton>

/*!
 * \brief The LayerButton class the selection control for a particular layer
 */
class LayerButton : public QPushButton
{
    Q_OBJECT

    /*!
     * \brief layerNumber The index of the layer this instance selects
     */
    int layerNumber;

public:

    /*!
     * \brief LayerButton Initializes the layer button to default function
     * \param parent The parent of the layer button
     */
    explicit LayerButton(QWidget *parent = nullptr);

    /*!
     * \brief LayerButton Initializes a layer as is seen in the project, with a layer name, controlling the layer with the index passed
     * \param layer The index representing the layer being handled
     * \param text The name of the layer being handled
     * \param parent The parent of the layer button in the ui
     */
    explicit LayerButton(int layer, const QString &text, QWidget *parent = nullptr);

public slots:

    /*!
     * \brief onPress Informs the layers widget that this layer has been clicked on
     */
    virtual void onPress();

signals:

    /*!
     * \brief buttonClicked signal utilized by onPress to notify the layers widget
     */
    void buttonClicked(int);
};

#endif // MAIN_LAYERBUTTON_H
