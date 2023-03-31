#ifndef MAIN_VISIBILITYBOX_H
#define MAIN_VISIBILITYBOX_H

#include <QCheckBox>

class VisibilityBox : public QCheckBox
{
    Q_OBJECT

    int layerNumber;

public:

    explicit VisibilityBox(QWidget *parent = nullptr);
    explicit VisibilityBox(int layer, QWidget *parent = nullptr);

public slots:

    virtual void onPress(bool);

signals:

    void checkClicked(int, bool);
};

#endif // MAIN_VISIBILITYBOX_H
