#ifndef LAYERBUTTON_H
#define LAYERBUTTON_H

#include <QPushButton>

class LayerButton : public QPushButton
{
    Q_OBJECT

    int layerNumber;

public:

    explicit LayerButton(QWidget *parent = nullptr);
    explicit LayerButton(int layer, const QString &text, QWidget *parent = nullptr);

public slots:

    virtual void onPress();

signals:

    void buttonClicked(int);
};

#endif // LAYERBUTTON_H
