#ifndef FORM_LAYERS_H
#define FORM_LAYERS_H

#include <QWidget>
#include <QPushButton>
#include <QCheckBox>

namespace Ui {
class LayersForm;
}

class LayersForm : public QWidget
{
    Q_OBJECT

    QPushButton* currentLayer;
    QVector<QPushButton*> layerButtons;
    QVector<QCheckBox*> layerChecks;

public:
    explicit LayersForm(QWidget *parent = nullptr);
    ~LayersForm();

public slots:

    void setUp();
    void addLayer();
    void layerClicked(int);
    void checkBoxClicked(int, bool);
    void displayLayers(int);

signals:

    void layerAdded();
    void layerSelected(int);
    void layerVisibility(int, bool);

private:
    Ui::LayersForm *ui;

    void addLayerToDisplay();
};

#endif // FORM_LAYERS_H
