/*!
 * Visibility Buttons allow visibility control of the layers of the currently selected frame,
 * they allow hiding/unhiding of the layer they represent
 *
 * \author Isaac Glover, Documentation by Joren Larm, Reviewed by Samuel Powell
 * \date 4/4/2023
*/

#ifndef MAIN_VISIBILITYBOX_H
#define MAIN_VISIBILITYBOX_H

#include <QCheckBox>

class VisibilityBox : public QCheckBox
{
    Q_OBJECT

    /*!
     * \brief layerNumber The index of the layer this checkbox hides/unhides
     */
    int layerNumber;

public:

    /*!
     * \brief VisibilityBox
     * \param parent
     */
    explicit VisibilityBox(QWidget *parent = nullptr);

    /*!
     * \brief VisibilityBox
     * \param layer
     * \param parent
     */
    explicit VisibilityBox(int layer, QWidget *parent = nullptr);

public slots:

    /*!
     * \brief onPress Handles the toggling of checkbox
     */
    virtual void onPress(bool);

signals:

    /*!
     * \brief checkClicked Signal for notifying a change in visibility
     * int The layer index
     * bool True -> Visible, False -> Hidden
     */
    void checkClicked(int, bool);
};

#endif // MAIN_VISIBILITYBOX_H
