/*!
 * This form handles concerns of adding, deleting and switching layers
 * It provides a display to that effect.
 *
 * \authors Isaac Glover, Joren Larm
 * \date 4/1/2023
*/

#ifndef FORM_LAYERS_H
#define FORM_LAYERS_H

#include "qlabel.h"
#include <QWidget>
#include <QPushButton>
#include <QCheckBox>

namespace Ui {
class LayersForm;
}

/*!
 * \brief The LayersForm class
 */
class LayersForm : public QWidget
{
    Q_OBJECT

    // Whatever layer is currently being edited
    QPushButton* currentLayer;

    // Layer selection buttons
    QList<QPushButton*> layerButtons;

    // Visibility controls
    QList<QCheckBox*> layerChecks;

    // Layer previews
    QList<QLabel*> layerDisplays;

public:

    /*!
     * \brief LayersForm Procedure for initializing the layer form to default
     * \param parent The parent of this form
     */
    explicit LayersForm(QWidget *parent = nullptr);

    /*!
     * \brief The procedure for handling any allocated resources upon destruction
    */
    ~LayersForm();

public slots:

    //Sets the layers up with a default of one layer
    void onSetUp();

    //Adds a layer to the display. Requires a QPixmap which displays the pixels on the added layer.
    void onAddLayerButton();

    /*!
     * \brief layerClicked Called when the layer is clicked. Requires an int representing the index of the layer.
     * \param int Index of layer clicked
     */
    void onLayerClickedButton(int);

    /*!
     * \brief checkBoxClicked Called when the visibility checkbox is clicked. Requires an int representing the index of the layer.
     * \param int Layer index
     * \param bool True -> Visible, False -> Hidden
     */
    void onCheckBoxClicked(int, bool);

    /*!
     * \brief displayLayers Displays the given number of layers. Requires a list of pixmaps representing the layers to be set.
     * \param layers A list of layers to display
     */
    void onDisplayLayers(const QList<QPixmap>& layers);

    /*!
     * \brief onUpdatedLayer Update the pixmap
     * \param Layer Index of updated layer
     * \param QPixmap A map representign the new layer
     */
    void onUpdatedLayer(int, QPixmap);

    /*!
     * \brief deleteLayer Tells the workspace to delete the current layer
     */
    void onDeleteLayerButton();

signals:

    /*!
     * \brief layerAdded Called when a layer has been added to the list of layers.
     */
    void layerAdded();

    /*!
     * \brief layerSelected Called when a layer has been selected.
     */
    void layerSelected(int);

    /*!
     * \brief layerVisibility Called when a layers visibility has been changed. Gives the index of the layer.
     * \param int Layer index
     * \param bool True -> Visible, False -> Hidden
     */
    void layerVisibility(int, bool);

    /*!
     * \brief deleteCurrentLayer Called to tell the main workspace to delete the current layer
     */
    void deleteCurrentLayer();

private:
    /*!
     * \brief ui Member for organizing the visual appearance of the layers form
     */
    Ui::LayersForm *ui;

    /*!
     * \brief addLayerToDisplay Helper used to add widgets to the form.
     */
    void addLayerToDisplay(QPixmap, int);
};

#endif // FORM_LAYERS_H
