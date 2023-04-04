/*!
 * The main window of the Pogxel Sprite Editor
 * All ui classes are subordinate, and collected under it.
 *
 * \authors Joren Larm, Charles Knudson, Isaac Glover, Samuel Powell, Spencer Robinson
 * \date 4/3/2023
*/

#ifndef MAIN_EDITOR_H
#define MAIN_EDITOR_H

#include <QMainWindow>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QPushButton>
#include <QCheckBox>
#include "creationdialog.h"
#include "main_workspace.h"
#include "model_colorselection.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Editor; }
QT_END_NAMESPACE

/*!
 * \brief The Editor class
 */
class Editor : public QMainWindow
{
    Q_OBJECT

public:

    /*!
     * \brief Editor
     * \param canvasModel
     * \param parent
     */
    Editor(MainWorkspace& canvasModel, QWidget *parent = nullptr);

    /*!
     * \brief Procedure for handling heap allocated resources upon destruction
    */
    ~Editor();

private:
    /*!
     * \brief ui The member for organizing all ui elements in the main window
     */
    Ui::Editor *ui;


    CreationDialog creationDialog;

    /*!
     * \brief colorWheel
     */
    ColorSelection colorWheel;

protected:

    /*!
     * \brief keyPressEvent
     * \param event
     */
    void keyPressEvent(QKeyEvent* event);

public slots:

    /*!
     * \brief onDisplayScene
     * \param scene
     */
    void onDisplayScene(QGraphicsScene* scene);

signals:

    /*!
     * \brief changeColor
     */
    void changeColor(QColor);

    /**
     * @brief onionShortcutPressed emitted when the onion skin should be toggled.
     */
    void onionShortcutPressed();

};
#endif // MAIN_EDITOR_H
