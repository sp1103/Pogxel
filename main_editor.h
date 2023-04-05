/*!
 * The main window of the Pogxel Sprite Editor
 * All ui classes are subordinate, and collected under it.
 *
 * \authors Joren Larm, Charles Knudson, Isaac Glover, Samuel Powell, Spencer Robinson, Reviewed By Samuel Powell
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
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class Editor; }
QT_END_NAMESPACE

/*!
 * \brief The Editor class Handles all editor concerns, delegating various sections of this task to dock widgets
 */
class Editor : public QMainWindow
{
    Q_OBJECT

public:

    /*!
     * \brief Editor Initializes the editor to default
     * \param canvasModel The data model for the drawing canvas
     * \param parent The parent of the editor window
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

    QTimer* errorTimer;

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

    /*!
     * \brief sendError Receives an error message to be reported to the user.
     * \param errorMessage The message to be displayed.
     */
    void onSendError(const QString& error);

    /*!
     * \brief onErrorTimeout Stops displaying any error messages currently being display
     */
    void onErrorTimeout();

signals:

    /*!
     * \brief changeColor Signal for informing other forms of the current color
     * \param newColor The newly selected color
     */
    void changeColor(QColor newColor);

    /**
     * \brief onionShortcutPressed emitted when the onion skin should be toggled.
     */
    void onionShortcutPressed();

};
#endif // MAIN_EDITOR_H
