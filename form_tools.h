/*!
 * This form handles concerns of switching from pencil to eraser.
 * It also handles the playing and stopping of an animation
 * It provides a display to that effect.
 *
 * \authors Isaac Glover, Joren Larm
 * \date 4/3/2023
*/

#ifndef FORM_TOOLS_H
#define FORM_TOOLS_H

#include <QWidget>
#include <ToolsEnum.h>

namespace Ui {
class ToolsForm;
}

/*!
 * \brief The ToolsForm class manages tasks related to switching and selecting tools
 */
class ToolsForm : public QWidget
{
    Q_OBJECT

    enum Tools {pencilTool = 1, eraserTool = 0};

public:

    /*!
     * \brief ToolsForm Initializes tools form to default
     * \param parent Parent of the tools form
     */
    explicit ToolsForm(QWidget *parent = nullptr);

    /*!
     * Procedure for managing allocated resources upon destruction
    */
    ~ToolsForm();

public slots:

    /*!
     * \brief onPenToolClicked Handles switching to the pen tool
     */
    void onPenToolClicked();

    /*!
     * \brief onEraserToolClicked Handles switching to the eraser tool
     */
    void onEraserToolClicked();

signals:

    /*!
     * \brief toolSelected For notifying other classes of a change in tool
     */
    void toolSelected(ToolsEnum::Tools toolType);

private:



    /*!
     * \brief ui Member for organizing the visual elements of the ui
     */
    Ui::ToolsForm *ui;
};

#endif // FORM_TOOLS_H
