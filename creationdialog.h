#ifndef CREATIONDIALOG_H
#define CREATIONDIALOG_H

#include <QDialog>

namespace Ui {
class CreationDialog;
}

class CreationDialog : public QDialog
{
    Q_OBJECT

    int pixelCount;

public:
    explicit CreationDialog(QWidget *parent = nullptr);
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
