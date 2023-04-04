/*!
 * The Creation Dialog is used for setting up canvas parameters like height and width
 *
 * \authors Isaac Glover, Joren Larm (Merge Reconstruction)
 * \date 4/3/2023
*/

#ifndef CREATIONDIALOG_H
#define CREATIONDIALOG_H

#include <QDialog>

namespace Ui {
class CreationDialog;
}

/*!
 * \brief The CreationDialog class Responsible for setting up a new canvas
 */
class CreationDialog : public QDialog
{
    Q_OBJECT

    int pixelCount;

public:
    /*!
     * \brief CreationDialog Initializes the dialog to default
     * \param parent Parent of the creation dialog
     */
    explicit CreationDialog(QWidget *parent = nullptr);

    /*!
     * Procedure for handling allocated resources upon destruction
    */
    ~CreationDialog();

private slots:

    /**
     * @brief onComboBoxChanged Changes the value in pixelCount to match the new selected value
     */
    void onComboBoxChanged(int index);

    /**
     * @brief onAccept Tells the editor to create a canvas on accept.
     */
    void onAccept();

signals:

    /**
     * @brief createCanvas Tells the program to create a canvas with pixel count given by the int.
     */
    void createCanvas(int);

private:
    Ui::CreationDialog *ui;
};

#endif // CREATIONDIALOG_H
