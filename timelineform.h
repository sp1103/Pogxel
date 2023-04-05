/*!
 * This form handles concerns of adding, deleting and switching frames of an animation.
 * It also handles the playing and stopping of an animation
 * It provides a display to that effect.
 *
 * \authors Charles Knudson, Reviewed by: Isaac Glover
 * \date 4/3/2023
*/

#ifndef TIMELINEFORM_H
#define TIMELINEFORM_H

#include <QWidget>
#include <QRadioButton>
#include <QButtonGroup>
#include <QDir>
#include "sequence.h"

namespace Ui {
class TimelineForm;
}

/*!
 * brief The TimelineForm class is the widget of the dock titled "Timeline" It manages tasks to that effect.
*/
class TimelineForm : public QWidget
{
    Q_OBJECT

public:
    /*!
     * \brief TimelineForm Initializes the timeline to default settings
     * \param parent The parent of this form
     */
    explicit TimelineForm(QWidget *parent = nullptr);

    /*!
     * \brief Procedure responsible for disposing the timeline's allocated resources
    */
    ~TimelineForm();

private:

    /*!
     * \brief ui Member for organizing the visual elements of a timeline
     */
    Ui::TimelineForm *ui;

    /*!
     * \brief sequence Pointer for the sequence model the timeline form owns
     */
    Sequence* sequence;

    /*!
     * \brief frameSelectors Buttons for selecting individual frames of a sequence
     */
    QButtonGroup* frameSelectors;

    /*!
     * \brief lastFilePath Convenience item for storing directories if one has been used
     */
    QString lastFilePath;

    /*!
     * \brief setPath grabs the last used path if it exists
     */
    QString getPath();


    /*!
     * \brief addFrameSelector Adds a button to select a frame of a sequence
     */
    void addFrameSelector();

    /*!
     * \brief removeFrameSelector Removes a button for selecting a frame of a sequence
     */
    void removeFrameSelector();

    /*!
     * \brief initSequence initializes a new sequence and buttons and connects all signals
     */
    void initSequence();

    /*!
     * \brief saveSequenceToFile Saves the current sequence to a new file.
     * \param path The filepath to save at.
     * \return
     */
    bool saveSequenceToFile(const QString& path);

    /*!
     * \brief loadSequenceFromFile Loads a sequence from the file and opens it.
     * \param path The filepath of the sequence.
     * \return
     */
    bool loadSequenceFromFile(const QString& path);

signals:

    /*!
     * \brief activeScene
     * \param scene
     */
    void activeScene(QGraphicsScene* scene);


    /*!
     * \brief frameRateChanged
     * \param frameString
     */
    void frameRateChanged(const QString& frameString);

    /*!
     * \brief toggleOnionSkin Tells the workspace to toggle onion skin
     */
    void toggleOnionSkin(QList<QPixmap>);

    /*!
     * \brief sendError Sends an error message to be reported to the user.
     * \param errorMessage The message to be displayed.
     */
    void sendError(const QString& message);

public slots:
    // relays to propagate signals from Ui user interactions

    /*!
     * \brief onActiveScene
     * \param scene
     */
    void onActiveScene(QGraphicsScene* scene);

    /*!
     * \brief onFrameSelected
     * \param buttonID
     * \param checked
     */
    void onFrameSelected(int buttonID, bool checked);

    /*!
     * \brief onSaveFile Handles the event that the user wants to save a file
     */
    void onSaveFile();

    /*!
     * \brief onLoadFile Handles the event that the user wants to load a file
     */
    void onLoadFile();

    /*!
     * \brief onNewProject reinitializes to starting state when user clicks "new"
     * \param size The seize of the new project
     */
    void onNewProject(int size);

    /*!
     * \brief onImportPng Called when importPng has been clicked. Imports a given png to a layer.
     */
    void onImportPng();

    /*!
     * \brief onExportSpritesheet Called when export spritesheet has been clicked. This exports the current file to a spritesheet.
     */
    void onExportSpritesheet();

    /*!
     * \brief onOnionShortcutPressed toggles the onion skin button.
     */
    void onOnionShortcutPressed();

    /*!
     * \brief onSendError Passes an error message from the sequence to the editor.
     * \param message The error message to be sent.
     */
    void onSendError(const QString& message);
};

#endif // TIMELINEFORM_H
